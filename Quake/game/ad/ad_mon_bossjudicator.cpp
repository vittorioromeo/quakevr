// ad_mon_bossjudicator.cpp -- the game code of QuakeC's ad/ad_mon_bossjudicator.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
namespace g
{
} // namespace g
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
namespace qb
{
} // namespace qb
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
	// self.lip = random();
	self.set (&qfields::lip, qbi::random ());
	// if (self.lip < 0.25) sound (self, ad_CHAN_WEAPON, "weapons/sword1a.wav", 1, ad_ATTN_NORM);
	if (self->lip < 0.25f)
	{
		qc::sound (self, G->TRUE_, qstr::weapons_sword1a_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (self.lip < 0.5) sound (self, ad_CHAN_WEAPON, "weapons/sword2a.wav", 1, ad_ATTN_NORM);
	if (self->lip < 0.5f)
	{
		qc::sound (self, G->TRUE_, qstr::weapons_sword2a_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if (self.lip < 0.75) sound (self, ad_CHAN_WEAPON, "weapons/sword1b.wav", 1, ad_ATTN_NORM);
	if (self->lip < 0.75f)
	{
		qc::sound (self, G->TRUE_, qstr::weapons_sword1b_wav, 1.0f, G->TRUE_);
		// };
		return;
	}
	// else sound (self, ad_CHAN_WEAPON, "weapons/sword2b.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::weapons_sword2b_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_bossjudicator.qc:185
void ad_judge_WaveSetupHP (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_WaveSetupHP);
	float t0;
	// if (self.ad_bosswave >= self.ad_bosswavetotal) {
	if (self->ad_bosswave >= self->ad_bosswavetotal)
	{
		// self.health = self.ad_bosswaveqty;
		self.set (&qfields::health, self->ad_bosswaveqty);
		// self.ad_bosswavetrig = -1000;
		self.set (&qfields::ad_bosswavetrig, -1000.0f);
		// else {
		// self.health = ((self.ad_bosswavetotal - self.ad_bosswave) + 1) * self.ad_bosswaveqty;
	}
	else
	{
		t0 = (self->ad_bosswavetotal - self->ad_bosswave) + 1.0f;
		t0 = t0 * self->ad_bosswaveqty;
		self.set (&qfields::health, t0);
		// self.ad_bosswavetrig = self.health - self.ad_bosswaveqty;
		t0 = self->health - self->ad_bosswaveqty;
		self.set (&qfields::ad_bosswavetrig, t0);
		// dprint("\b[BOSS]\b Wave ("); dprint(ftos(self.ad_bosswave));
	}
	// dprint(" / "); dprint(ftos(self.ad_bosswavetotal));
	// dprint(") HP ("); dprint(ftos(self.health));
	// dprint(") Trig ("); dprint(ftos(self.ad_bosswavetrig));
	// dprint(")\n");
	game::dprint (qstr::wave,
	              self->ad_bosswave,
	              qstr::space_slash_space,
	              self->ad_bosswavetotal,
	              qstr::hp,
	              self->health,
	              qstr::trig,
	              self->ad_bosswavetrig,
	              qstr::nl);
	// };
}

// ad/ad_mon_bossjudicator.qc:211
float ad_judge_WaveCheck ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_WaveCheck);
	const Ent self = game::self ();
	// if (self.style == ad_JUDGE_PHASE3) return ad_TRUE;
	if (self->style == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return G->TRUE_;
	}
	// if (self.health > 1 && self.health < self.ad_bosswavetrig) {
	if (self->health > 1.0f && self->health < self->ad_bosswavetrig)
	{
		// self.noise = "";
		self.set (&qfields::noise, qstr::empty);
		// if (self.ad_bosswave == 1) self.noise = self.noise1;
		switch (qcpp_case (self->ad_bosswave))
		{
			case 1:
				self.set (&qfields::noise, self->noise1);
				// else if(self.ad_bosswave == 2) self.noise = self.noise2;
				break;
			case 2:
				self.set (&qfields::noise, self->noise2);
				// else if(self.ad_bosswave == 3) self.noise = self.noise3;
				break;
			case 3:
				self.set (&qfields::noise, self->noise3);
				// else if(self.ad_bosswave == 4) self.noise = self.noise4;
				break;
			case 4:
				self.set (&qfields::noise, self->noise4);
				break;
		}
		// if (self.noise != "") ad_trigger_strs(self.noise, self);
		if (QI (QCPP_SNE (self->noise, qstr::empty)))
		{
			qc::ad_trigger_strs (self->noise, G->self);
		}
		// self.ad_bosswave = self.ad_bosswave + 1;
		self.set (&qfields::ad_bosswave, self->ad_bosswave + 1.0f);
		// ad_judge_WaveSetupHP();
		qc::ad_judge_WaveSetupHP (self);
		// self.style = ad_JUDGE_PHASE3; // Summon mode
		self.set (&qfields::style, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return ad_TRUE;
		return G->TRUE_;
	}
	// return ad_FALSE;
	return 0.0f;
}

// ad/ad_mon_bossjudicator.qc:239
float ad_judge_CheckTether (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_CheckTether);
	float ad_currentdist, t0;
	// if (self.ad_classtype == ad_CT_MONJUSTICE) return ad_FALSE;
	if (self->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		return 0.0f;
	}
	// ad_currentdist = vlen(self.origin - self.ad_movelast.origin);
	ad_currentdist = qbi::vlen (self->origin - E (self->ad_movelast)->origin);
	// if (ad_currentdist < self.ad_tetherrange) return ad_FALSE;
	if (ad_currentdist < self->ad_tetherrange)
	{
		return 0.0f;
	}
	// if (ad_infront(self.ad_movelast) && ad_infront(ad_SUB_entEnemyTarget()) )
	t0 = qc::ad_infront (self, self->ad_movelast);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::ad_infront (self, Ent (QI (qc::ad_SUB_entEnemyTarget (self).bits ())));
	}
	if (t0 && F (OFS_RETURN))
	{
		// return ad_FALSE;
		return 0.0f;
	}
	// else return ad_TRUE;
	return G->TRUE_;
}

// ad/ad_mon_bossjudicator.qc:260
void ad_JudgeCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_JudgeCheckAttack);
	float t1;
	int t0;
	// if (self.enemy.flags & ad_FL_MONSTER) {
	if ((float)((int)E (E (G->self)->enemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		// if (self.ad_enemydist > self.ad_meleerange) self.ad_attack_state = ad_AS_MISSILE;
		if (E (G->self)->ad_enemydist > E (G->self)->ad_meleerange)
		{
			game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// return;
			return;
		}
		// else self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (self.enemy.flags & ad_FL_CLIENT && self.enemy.ad_moditems & ad_IT_ARTBLASTBELT)
	t0 = QI ((float)((int)E (E (G->self)->enemy)->flags & (int)G->FL_CLIENT_));
	t1 = QF (t0) != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (E (G->self)->enemy)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	}
	if (QF (t0) && t1)
	{
		// self.ad_attack_chance = random();
		F (OFS_RETURN) = qbi::random ();
		game::self ().set (&qfields::ad_attack_chance, F (OFS_RETURN));
		// else self.ad_attack_chance = 0;
	}
	else
	{
		game::self ().set (&qfields::ad_attack_chance, 0.0f);
		// if (self.ad_enemydist < ad_MONAI_MELEEJUDGE && self.ad_attack_chance < 0.5) {
	}
	t0 = QI (E (G->self)->ad_enemydist < G->MAX_CHARMER_DISTANCE_);
	if (t0)
	{
		t1 = E (G->self)->ad_attack_chance < 0.5f;
	}
	if (QF (t0) && t1)
	{
		// self.ad_attack_state = ad_AS_MELEE;
		game::self ().set (&qfields::ad_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (!ad_enemy_vis) return;
	if (!QI (G->ad_enemy_vis))
	{
		return;
	}
	// if (ad_visblocked(self.enemy)) return;
	t0 = QI (qc::ad_visblocked (game::self (), Ent (QI (E (G->self)->enemy.bits ()))) != 0.0f);
	if (t0)
	{
		return;
	}
	// if ( self.jump_flag < time && ad_infront(self.enemy) ) {
	t0 = QI (E (G->self)->jump_flag < G->time);
	if (t0)
	{
		F (OFS_RETURN) = qc::ad_infront (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
	}
	if (QF (t0) && F (OFS_RETURN))
	{
		// if (self.enemy.origin_z <= self.origin_z) {
		if (E (E (G->self)->enemy)->origin.z <= E (G->self)->origin.z)
		{
			// if (self.ad_enemydist > self.ad_jumprange_x &&
			t1 = E (G->self)->ad_jumprange.x;
			t0 = QI (E (G->self)->ad_enemydist > t1);
			if (t0)
			{
				// self.ad_enemydist < self.ad_jumprange_y) {
				t1 = E (G->self)->ad_enemydist < E (G->self)->ad_jumprange.y;
			}
			if (QF (t0) && t1)
			{
				// ad_SUB_AttackFinished (random());
				qc::ad_SUB_AttackFinished (game::self (), qbi::random ());
				// self.ad_jumptouch = world;  // Reset last object touched
				game::self ().set (&qfields::ad_jumptouch, G->world);
				// self.count = 0;    // Number of times jumped
				game::self ().set (&qfields::count, 0.0f);
				// self.ad_th_jump ();
				QCALLD (E (G->self)->ad_th_jump);
				// return;
				return;
			}
			// if (time < self.ad_attack_finished) return;
		}
	}
	if (G->time < E (G->self)->ad_attack_finished)
	{
		return;
	}
	// self.ad_attack_state = ad_AS_MISSILE;
	game::self ().set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_SUB_AttackFinished (2 + random());
	qc::ad_SUB_AttackFinished (game::self (), 2.0f + qbi::random ());
	// };
}

// ad/ad_mon_bossjudicator.qc:325
void ad_justice_create_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_justice_create_attachment);
	// if (!self.ad_attachment) {
	if (!self->ad_attachment)
	{
		// self.ad_attachment = spawn();
		self.set (&qfields::ad_attachment, bi::spawn ());
		// self.ad_attachment.owner = self;
		self->ad_attachment.set (&qfields::owner, self);
		// self.ad_attachment.ad_classtype = ad_CT_ATTACHMENT;
		self->ad_attachment.set (&qfields::ad_classtype, G->VR_WZ_REACH_);
	}
	// };
}

// ad/ad_mon_bossjudicator.qc:335
void ad_justice_finish_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_justice_finish_attachment);
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// setmodel(self.ad_attachment, "");
		bi::setmodel (self->ad_attachment, qstr::empty);
		// self.ad_attachment.state = ad_STATE_OFF;
		self->ad_attachment.set (&qfields::state, G->VR_ATT_DAGGER_);
	}
	// };
}

// ad/ad_mon_bossjudicator.qc:344
void ad_justice_remove_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_justice_remove_attachment);
	// if (self.ad_attachment) {
	if (self->ad_attachment)
	{
		// self.ad_attachment.think = ad_SUB_Remove;
		self->ad_attachment.set (&qfields::think, G->ad_SUB_Remove);
		// self.ad_attachment.nextthink = time + 0.1;
		self->ad_attachment.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// };
}

// ad/ad_mon_bossjudicator.qc:353
void ad_justice_update_attachment (Ent self, float ad_att_frame)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_justice_update_attachment);
	int t0;
	glm::vec3 v0;
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// self.ad_attachment.origin = self.origin + ad_attack_vector(self.ad_meleeoffset);
	t0 = self->ad_attachment.ofs ();
	v0 = self->origin;
	v0 = v0 + qc::ad_attack_vector (self->ad_meleeoffset);
	Ent (t0).set (&qfields::origin, v0);
	// setorigin(self.ad_attachment, self.ad_attachment.origin);
	bi::setorigin (self->ad_attachment, E (self->ad_attachment)->origin);
	// self.ad_attachment.frame = ad_att_frame;
	self->ad_attachment.set (&qfields::frame, ad_att_frame);
	// };
}

// ad/ad_mon_bossjudicator.qc:363
void ad_justice_setup_attachment (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_justice_setup_attachment);
	// if (!self.ad_attachment) ad_justice_create_attachment();
	if (!self->ad_attachment)
	{
		qc::ad_justice_create_attachment (self);
	}
	// self.ad_attachment.state = ad_STATE_ON;
	self->ad_attachment.set (&qfields::state, G->TRUE_);
	// setmodel(self.ad_attachment, self.ad_weaponglow);
	bi::setmodel (self->ad_attachment, self->ad_weaponglow);
	// self.ad_attachment.skin = 0;
	self->ad_attachment.set (&qfields::skin, 0.0f);
	// ad_justice_update_attachment(0);
	qc::ad_justice_update_attachment (self, 0.0f);
	// };
}

// ad/ad_mon_bossjudicator.qc:377
void ad_judge_standframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_standframe);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E (G->self)->state == G->IID_V_SPHERE_)
	{
		return;
	}
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_judge_standframe;
	game::self ().set (&qfields::think, G->ad_judge_standframe);
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	// if (self.ad_walkframe == 0) ad_monster_idle_sound();
	if (E (G->self)->ad_walkframe == 0.0f)
	{
		qc::ad_monster_idle_sound (game::self ());
	}
	// self.frame = $stand1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, 79.0f + E (G->self)->ad_walkframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	t1 = QCPP_ADDRESS (G->self, fld::ad_walkframe, 610219);
	QCPP_STOREP (t1, QI (E (G->self)->ad_walkframe + 1.0f));
	// if (self.ad_walkframe > 15) {
	if (E (G->self)->ad_walkframe > 15.0f)
	{
		// self.ad_walkframe = 0;
		game::self ().set (&qfields::ad_walkframe, 0.0f);
		// if (self.goalentity && time > (self.ad_pausetime+0.5)) self.lip = 0;
		t0 = E (G->self)->goalentity.bits ();
		if (QI (t0))
		{
			t1 = QI (G->time > (E (G->self)->ad_pausetime + 0.5f));
		}
		if (t0 && QF (t1))
		{
			game::self ().set (&qfields::lip, 0.0f);
			// else self.lip = random();
		}
		else
		{
			F (OFS_RETURN) = qbi::random ();
			game::self ().set (&qfields::lip, F (OFS_RETURN));
			// if (self.lip < ad_MON_IDLE_ANIMATION) {
		}
		if (!(E (G->self)->lip < G->VR_CARRY_GRIP_WINDOW_))
		{
			return;
		}
		// if (self.ad_pausetime > 0)
		if (E (G->self)->ad_pausetime > 0.0f)
		{
			// self.ad_pausetime = self.ad_pausetime + 0.5;
			game::self ().set (&qfields::ad_pausetime, E (G->self)->ad_pausetime + 0.5f);
		}
		// self.lip = self.lefty;
		game::self ().set (&qfields::lip, E (G->self)->lefty);
		// while (self.lefty == self.lip) {
		for (;;)
		{
			frame.loop ();
			if (!(E (G->self)->lefty == E (G->self)->lip))
				break;
			// self.lefty = rint(random()*3); }
			F (OFS_RETURN) = qbi::rint (qbi::random () * 3.0f);
			game::self ().set (&qfields::lefty, F (OFS_RETURN));
		}
		// if (self.lefty <= 1) {
		if (E (G->self)->lefty <= 1.0f)
		{
			// self.state = ad_JUDGE_TAUNT;
			game::self ().set (&qfields::state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// ad_judge_checksword(ad_JUDGE_SWSHOULDER,ad_JUDGE_SFXSWOOSH);
			qc::ad_judge_checksword (G->VR_ATT_DAGGER_, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// else if (self.lefty <= 2) {
			return;
		}
		if (E (G->self)->lefty <= 2.0f)
		{
			// self.state = ad_JUDGE_IDLEC;
			game::self ().set (&qfields::state, G->AID_LAVA_NAILS_);
			// ad_judge_checksword(ad_JUDGE_SWSHOULDER,ad_JUDGE_SFXSWOOSH);
			qc::ad_judge_checksword (G->VR_ATT_DAGGER_, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// else {
			return;
		}
		// if (self.ad_attack_switch == ad_FALSE) {
		if (!(E (G->self)->ad_attack_switch == G->cVR_OffHand))
		{
			return;
		}
		// self.state = ad_JUDGE_IDLED;
		game::self ().set (&qfields::state, G->AID_PLASMA_);
		// self.cnt = 0;
		game::self ().set (&qfields::cnt, 0.0f);
		// ad_judge_checksword(ad_JUDGE_SWFLOOR,ad_JUDGE_SFXSWOOSH);
		qc::ad_judge_checksword (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// };
		return;
	}
	// else ad_ai_stand();
	qc::ad_ai_stand ();
	// };
}

// ad/ad_mon_bossjudicator.qc:438
void ad_judge_tauntframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_tauntframe);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E (G->self)->state == G->IID_V_SPHERE_)
	{
		return;
	}
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS (G->self, fld::nextthink, 610302);
	QCPP_STOREP (t1, QI (G->time + 0.100000001f));
	// self.think = ad_judge_tauntframe;
	game::self ().set (&qfields::think, G->ad_judge_tauntframe);
	// if (self.ad_pausetime > 0) self.ad_pausetime = self.ad_pausetime + 0.1;
	if (E (G->self)->ad_pausetime > 0.0f)
	{
		t1 = QCPP_ADDRESS (G->self, fld::ad_pausetime, 610311);
		QCPP_STOREP (t1, QI (E (G->self)->ad_pausetime + 0.100000001f));
	}
	// if (self.ad_walkframe == 3 || self.ad_walkframe == 12) ad_judge_sword_sound();
	t0 = E (G->self)->ad_walkframe == 3.0f;
	if (!QI (t0))
	{
		t1 = QI (E (G->self)->ad_walkframe == 12.0f);
	}
	if (t0 || QF (t1))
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
		// self.ad_walkframe = self.ad_walkframe + 1;
	}
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 16 ) self.ad_th_stand();
	if (E (G->self)->ad_walkframe > 16.0f)
	{
		QCALLD (E (G->self)->ad_th_stand);
		// };
		return;
	}
	// else ad_ai_stand();
	qc::ad_ai_stand ();
	// };
}

// ad/ad_mon_bossjudicator.qc:468
void ad_judge_idleCframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_idleCframe);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E (G->self)->state == G->IID_V_SPHERE_)
	{
		return;
	}
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS (G->self, fld::nextthink, 610361);
	QCPP_STOREP (t1, QI (G->time + 0.100000001f));
	// self.think = ad_judge_idleCframe;
	game::self ().set (&qfields::think, G->ad_judge_idleCframe);
	// if (self.ad_pausetime > 0) self.ad_pausetime = self.ad_pausetime + 0.1;
	if (E (G->self)->ad_pausetime > 0.0f)
	{
		t1 = QCPP_ADDRESS (G->self, fld::ad_pausetime, 610370);
		QCPP_STOREP (t1, QI (E (G->self)->ad_pausetime + 0.100000001f));
	}
	// if (self.ad_walkframe == 1 || self.ad_walkframe == 22) ad_judge_sword_sound();
	t0 = E (G->self)->ad_walkframe == 1.0f;
	if (!QI (t0))
	{
		t1 = QI (E (G->self)->ad_walkframe == 22.0f);
	}
	if (t0 || QF (t1))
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
		// self.ad_walkframe = self.ad_walkframe + 1;
	}
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 24 ) self.ad_th_stand();
	if (E (G->self)->ad_walkframe > 24.0f)
	{
		QCALLD (E (G->self)->ad_th_stand);
		// };
		return;
	}
	// else ad_ai_stand();
	qc::ad_ai_stand ();
	// };
}

// ad/ad_mon_bossjudicator.qc:496
void ad_judge_idleDframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_idleDframe);
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E (G->self)->state == G->IID_V_SPHERE_)
	{
		return;
	}
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_judge_idleDframe;
	game::self ().set (&qfields::think, G->ad_judge_idleDframe);
	// if (self.ad_pausetime > 0) self.ad_pausetime = self.ad_pausetime + 0.1;
	if (E (G->self)->ad_pausetime > 0.0f)
	{
		game::self ().set (&qfields::ad_pausetime, E (G->self)->ad_pausetime + 0.100000001f);
	}
	// self.frame = $idleD1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, 181.0f + E (G->self)->ad_walkframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 13 ) {
	if (E (G->self)->ad_walkframe > 13.0f)
	{
		// if (random() < self.ad_attack_chance) {
		F (OFS_RETURN) = qbi::random ();
		if (F (OFS_RETURN) < E (G->self)->ad_attack_chance)
		{
			// self.state = ad_JUDGE_STAND;
			game::self ().set (&qfields::state, G->TRUE_);
			// ad_judge_checksword(ad_JUDGE_SWSHOULDER,ad_JUDGE_SFXSWOOSH);
			qc::ad_judge_checksword (G->VR_ATT_DAGGER_, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
			// else self.ad_walkframe = 0;
		}
		else
		{
			game::self ().set (&qfields::ad_walkframe, 0.0f);
			// self.ad_attack_chance = self.ad_attack_chance + 0.2;
		}
		game::self ().set (&qfields::ad_attack_chance, E (G->self)->ad_attack_chance + 0.200000003f);
		// };
		return;
	}
	// else ad_ai_stand();
	qc::ad_ai_stand ();
	// };
}

// ad/ad_mon_bossjudicator.qc:528
void ad_judge_walkframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_walkframe);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E (G->self)->state == G->IID_V_SPHERE_)
	{
		return;
	}
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS (G->self, fld::nextthink, 610464);
	QCPP_STOREP (t1, QI (G->time + 0.100000001f));
	// self.think = ad_judge_walkframe;
	game::self ().set (&qfields::think, G->ad_judge_walkframe);
	// self.ad_attack_switch = ad_TRUE;
	game::self ().set (&qfields::ad_attack_switch, G->TRUE_);
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	// if (self.ad_walkframe == 0 || self.ad_walkframe == 7) ad_monster_footstep(ad_FALSE);
	t0 = E (G->self)->ad_walkframe == 0.0f;
	if (!QI (t0))
	{
		t1 = QI (E (G->self)->ad_walkframe == 7.0f);
	}
	if (t0 || QF (t1))
	{
		qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	}
	// if (self.ad_walkframe == 3) ad_monster_idle_sound();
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
		// self.ad_walkframe = self.ad_walkframe + 1;
	}
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 11) self.ad_walkframe = 0;
	if (E (G->self)->ad_walkframe > 11.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	// if (self.ad_classtype == ad_CT_MONJUDGE) ad_ai_walk(ad_JUDGESPD_WALK);
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		qc::ad_ai_walk (G->ad_JUDGESPD_WALK);
		// };
		return;
	}
	// else ad_ai_walk(ad_JUSTICESPD_WALK);
	qc::ad_ai_walk (G->ad_JUSTICESPD_WALK);
	// };
}

// ad/ad_mon_bossjudicator.qc:559
void ad_judge_runframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_runframe);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E (G->self)->state == G->IID_V_SPHERE_)
	{
		return;
	}
	// if (self.ad_classtype == ad_CT_MONJUDGE) {
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		// if (ad_judge_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
		F (OFS_RETURN) = qc::ad_judge_WaveCheck ();
		if (F (OFS_RETURN) == G->TRUE_)
		{
			QCALLD (E (G->self)->ad_th_summon);
			return;
		}
		// self.nextthink = time + 0.1;
	}
	t1 = QCPP_ADDRESS (G->self, fld::nextthink, 610535);
	QCPP_STOREP (t1, QI (G->time + 0.100000001f));
	// self.think = ad_judge_runframe;
	game::self ().set (&qfields::think, G->ad_judge_runframe);
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	// if (self.ad_walkframe == 0 || self.ad_walkframe == 4) ad_monster_footstep(ad_FALSE);
	t0 = E (G->self)->ad_walkframe == 0.0f;
	if (!QI (t0))
	{
		t1 = QI (E (G->self)->ad_walkframe == 4.0f);
	}
	if (t0 || QF (t1))
	{
		qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	}
	// if (self.ad_walkframe == 2) ad_monster_idle_sound();
	if (E (G->self)->ad_walkframe == 2.0f)
	{
		qc::ad_monster_idle_sound (game::self ());
	}
	// self.frame = $run1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, 56.0f + E (G->self)->ad_walkframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 5) self.ad_walkframe = 0;
	if (E (G->self)->ad_walkframe > 5.0f)
	{
		game::self ().set (&qfields::ad_walkframe, 0.0f);
	}
	// if (self.ad_classtype == ad_CT_MONJUSTICE) {
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		// if (self.health < (self.max_health*0.5)) ad_ai_run(28);
		if (E (G->self)->health < (E (G->self)->max_health * 0.5f))
		{
			qc::ad_ai_run (28.0f);
			// else ad_ai_run(24);
			return;
		}
		qc::ad_ai_run (24.0f);
		// };
		return;
	}
	// if (ad_judge_CheckTether()) ad_ai_run(0);
	t0 = qc::ad_judge_CheckTether (game::self ()) != 0.0f;
	if (QI (t0))
	{
		qc::ad_ai_run (0.0f);
		// };
		return;
	}
	// else ad_ai_run(24);
	qc::ad_ai_run (24.0f);
	// };
}

// ad/ad_mon_bossjudicator.qc:601
void ad_judge_fistframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_fistframe);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E (G->self)->state == G->IID_V_SPHERE_)
	{
		return;
	}
	// if (self.ad_classtype == ad_CT_MONJUSTICE) return;
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		return;
	}
	// if (ad_judge_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
	F (OFS_RETURN) = qc::ad_judge_WaveCheck ();
	if (F (OFS_RETURN) == G->TRUE_)
	{
		QCALLD (E (G->self)->ad_th_summon);
		return;
	}
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS (G->self, fld::nextthink, 610611);
	QCPP_STOREP (t1, QI (G->time + 0.100000001f));
	// self.think = ad_judge_fistframe;
	game::self ().set (&qfields::think, G->ad_judge_fistframe);
	// if (self.ad_walkframe >= 0  && self.ad_walkframe <= 7) ad_ai_face();
	t0 = E (G->self)->ad_walkframe >= 0.0f;
	if (QI (t0))
	{
		t1 = QI (E (G->self)->ad_walkframe <= 7.0f);
	}
	if (t0 && QF (t1))
	{
		qc::ad_ai_face (game::self ());
	}
	// self.frame = $fist1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, 67.0f + E (G->self)->ad_walkframe);
	// if (self.ad_walkframe == 0) {
	if (E (G->self)->ad_walkframe == 0.0f)
	{
		// sound (self, ad_CHAN_WEAPON, "judge/smash_roar.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->TRUE_, qstr::judge_smash_roar_wav, 1.0f, G->TRUE_);
		// else if (self.ad_walkframe == 6 && self.enemy) {
	}
	else if ((E (G->self)->ad_walkframe == 6.0f) && E (G->self)->enemy.bits ())
	{
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_FALSE);
		F (OFS_RETURN) = qc::ad_range_distance (game::self (), Ent (QI (E (G->self)->enemy.bits ())), G->cVR_OffHand);
		game::self ().set (&qfields::ad_enemydist, F (OFS_RETURN));
		// if (self.ad_enemydist > ad_MONAI_MELEEJUDGE)
		if (E (G->self)->ad_enemydist > G->MAX_CHARMER_DISTANCE_)
		{
			// self.ad_attack_sidestep = ad_TRUE;
			game::self ().set (&qfields::ad_attack_sidestep, G->TRUE_);
		}
		// else if (self.ad_walkframe == 7) {
	}
	else if (E (G->self)->ad_walkframe == 7.0f)
	{
		// ad_ai_chargenoturn(4);
		qc::ad_ai_chargenoturn (game::self (), 4.0f);
		// self.ad_meleehitsound = "judge/smash_ground.wav";
		game::self ().set (&qfields::ad_meleehitsound, qstr::judge_smash_ground_wav);
		// ad_ai_shockwave(ad_MONAI_JUDGEIMPACT, ad_MONAI_JUDGESMASHDMG, ad_MONAI_JUDGERADIUS, ad_MONAI_JUDGEFORWARD, ad_MONAI_JUDGEUP);
		qc::ad_ai_shockwave (G->ad_MONAI_JUDGEIMPACT,
		                     G->IID_LAVA_NAILGUN_,
		                     G->FL_ONGROUND_,
		                     G->VR_THROW_MISSILE_SPEED_,
		                     G->VR_SHOVE_FRICTION_);
	}
	// if (self.ad_attack_sidestep) {
	if (E (G->self)->ad_attack_sidestep != 0.0f)
	{
		// self.ad_walkframe = 0;
		game::self ().set (&qfields::ad_walkframe, 0.0f);
		// if (random() < 0.7) self.ad_th_jump();
		t0 = qbi::random () < 0.699999988f;
		if (QI (t0))
		{
			QCALLD (E (G->self)->ad_th_jump);
			// else self.ad_th_missile();
			return;
		}
		QCALLD (E (G->self)->ad_th_missile);
		// };
		return;
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 11) self.ad_th_run();
	if (E (G->self)->ad_walkframe > 11.0f)
	{
		QCALLD (E (G->self)->ad_th_run);
	}
	// };
}

// ad/ad_mon_bossjudicator.qc:660
void ad_judge_chargeframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_chargeframe);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E (G->self)->state == G->IID_V_SPHERE_)
	{
		return;
	}
	// if (self.ad_classtype == ad_CT_MONJUDGE) return;
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		return;
	}
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS (G->self, fld::nextthink, 610703);
	QCPP_STOREP (t1, QI (G->time + 0.100000001f));
	// self.think = ad_judge_chargeframe;
	game::self ().set (&qfields::think, G->ad_judge_chargeframe);
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	// if (self.ad_walkframe == 2 || self.ad_walkframe == 8) ad_judge_sword_sound();
	t0 = E (G->self)->ad_walkframe == 2.0f;
	if (!QI (t0))
	{
		t1 = QI (E (G->self)->ad_walkframe == 8.0f);
	}
	if (t0 || QF (t1))
	{
		qc::ad_judge_sword_sound (game::self ());
		// else if (self.ad_walkframe == 0 || self.ad_walkframe == 3 ||
	}
	else
	{
		t0 = E (G->self)->ad_walkframe == 0.0f;
		if (!QI (t0))
		{
			t1 = QI (E (G->self)->ad_walkframe == 3.0f);
		}
		t0 = t0 || QF (t1);
		if (!QI (t0))
		{
			// self.ad_walkframe == 6 || self.ad_walkframe == 9) ad_monster_footstep(ad_FALSE);
			t1 = QI (E (G->self)->ad_walkframe == 6.0f);
		}
		t0 = t0 || QF (t1);
		if (!QI (t0))
		{
			t1 = QI (E (G->self)->ad_walkframe == 9.0f);
		}
		if (t0 || QF (t1))
		{
			qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
		}
		// if (self.ad_walkframe == 1 || self.ad_walkframe == 2) ad_ai_melee();
	}
	t0 = E (G->self)->ad_walkframe == 1.0f;
	if (!QI (t0))
	{
		t1 = QI (E (G->self)->ad_walkframe == 2.0f);
	}
	if (t0 || QF (t1))
	{
		qc::ad_ai_melee ();
		// else if (self.ad_walkframe >= 5 && self.frame <= 9) ad_ai_melee();
	}
	else
	{
		t0 = E (G->self)->ad_walkframe >= 5.0f;
		if (QI (t0))
		{
			t1 = QI (E (G->self)->frame <= 9.0f);
		}
		if (t0 && QF (t1))
		{
			qc::ad_ai_melee ();
		}
		// self.frame = $charge1 + self.ad_walkframe;
	}
	game::self ().set (&qfields::frame, 234.0f + E (G->self)->ad_walkframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 11) self.ad_th_run();
	if (E (G->self)->ad_walkframe > 11.0f)
	{
		QCALLD (E (G->self)->ad_th_run);
		// };
		return;
	}
	// if (self.health < (self.max_health*0.5)) ad_ai_faceforward(28);
	if (E (G->self)->health < (E (G->self)->max_health * 0.5f))
	{
		qc::ad_ai_faceforward (game::self (), 28.0f);
		// };
		return;
	}
	// else ad_ai_faceforward(20);
	qc::ad_ai_faceforward (game::self (), 20.0f);
	// };
}

// ad/ad_mon_bossjudicator.qc:698
void ad_judge_swingframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_swingframe);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E (G->self)->state == G->IID_V_SPHERE_)
	{
		return;
	}
	// if (self.ad_classtype == ad_CT_MONJUDGE) {
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		// if (ad_judge_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
		F (OFS_RETURN) = qc::ad_judge_WaveCheck ();
		if (F (OFS_RETURN) == G->TRUE_)
		{
			QCALLD (E (G->self)->ad_th_summon);
			return;
		}
		// self.nextthink = time + 0.1;
	}
	t1 = QCPP_ADDRESS (G->self, fld::nextthink, 610797);
	QCPP_STOREP (t1, QI (G->time + 0.100000001f));
	// self.think = ad_judge_swingframe;
	game::self ().set (&qfields::think, G->ad_judge_swingframe);
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	// ad_ai_face();
	qc::ad_ai_face (game::self ());
	// if (self.ad_walkframe >= 1 && self.ad_walkframe <= 4) {
	t0 = E (G->self)->ad_walkframe >= 1.0f;
	if (QI (t0))
	{
		t1 = QI (E (G->self)->ad_walkframe <= 4.0f);
	}
	if (t0 && QF (t1))
	{
		// if (self.ad_classtype == ad_CT_MONJUDGE) ad_ai_forward(ad_JUDGESPD_SWING/4);
		if (E (G->self)->ad_classtype == G->ad_CT_MONJUDGE)
		{
			qc::ad_ai_forward (game::self (), 7.8499999f);
			// else ad_ai_forward(ad_JUSTICESPD_SWING/4);
		}
		else
		{
			qc::ad_ai_forward (game::self (), 6.125f);
			// if (self.ad_walkframe == 2 || self.ad_walkframe == 7) ad_judge_sword_sound();
		}
	}
	t0 = E (G->self)->ad_walkframe == 2.0f;
	if (!QI (t0))
	{
		t1 = QI (E (G->self)->ad_walkframe == 7.0f);
	}
	if (t0 || QF (t1))
	{
		qc::ad_judge_sword_sound (game::self ());
		// else if (self.ad_walkframe == 3 || self.ad_walkframe == 8) {
	}
	else
	{
		t0 = E (G->self)->ad_walkframe == 3.0f;
		if (!QI (t0))
		{
			t1 = QI (E (G->self)->ad_walkframe == 8.0f);
		}
		if (t0 || QF (t1))
		{
			// if (self.ad_classtype == ad_CT_MONJUDGE)
			if (E (G->self)->ad_classtype == G->ad_CT_MONJUDGE)
			{
				// self.ad_meleehitsound = "judge/smash_hit.wav";
				game::self ().set (&qfields::ad_meleehitsound, qstr::judge_smash_hit_wav);
				// else self.ad_meleehitsound = "justice/smash_hit.wav";
			}
			else
			{
				game::self ().set (&qfields::ad_meleehitsound, qstr::justice_smash_hit_wav);
				// self.ad_meleecontact = ad_TRUE;
			}
			game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
			// ad_ai_meleesmash(ad_MONAI_JUDGESWINGDMG);
			qc::ad_ai_meleesmash (G->VR_GRAB_AMMO_POUCH_);
		}
		// self.frame = $swing1 + self.ad_walkframe;
	}
	game::self ().set (&qfields::frame, 132.0f + E (G->self)->ad_walkframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 11) self.ad_th_run();
	if (E (G->self)->ad_walkframe > 11.0f)
	{
		QCALLD (E (G->self)->ad_th_run);
	}
	// };
}

// ad/ad_mon_bossjudicator.qc:743
void ad_judge_smashframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_smashframe);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E (G->self)->state == G->IID_V_SPHERE_)
	{
		return;
	}
	// if (self.ad_classtype == ad_CT_MONJUDGE) {
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		// if (ad_judge_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
		F (OFS_RETURN) = qc::ad_judge_WaveCheck ();
		if (F (OFS_RETURN) == G->TRUE_)
		{
			QCALLD (E (G->self)->ad_th_summon);
			return;
		}
		// self.nextthink = time + 0.1;
	}
	t1 = QCPP_ADDRESS (G->self, fld::nextthink, 610881);
	QCPP_STOREP (t1, QI (G->time + 0.100000001f));
	// self.think = ad_judge_smashframe;
	game::self ().set (&qfields::think, G->ad_judge_smashframe);
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	// ad_ai_face();
	qc::ad_ai_face (game::self ());
	// if (self.ad_walkframe >= 1 && self.ad_walkframe <= 5) {
	t0 = E (G->self)->ad_walkframe >= 1.0f;
	if (QI (t0))
	{
		t1 = QI (E (G->self)->ad_walkframe <= 5.0f);
	}
	if (t0 && QF (t1))
	{
		// if (self.ad_classtype == ad_CT_MONJUDGE) ad_ai_forward(ad_JUDGESPD_SMASH/5);
		if (E (G->self)->ad_classtype == G->ad_CT_MONJUDGE)
		{
			qc::ad_ai_forward (game::self (), 5.85999966f);
			// else ad_ai_forward(ad_JUSTICESPD_SMASH/5);
		}
		else
		{
			qc::ad_ai_forward (game::self (), 4.57999992f);
			// if (self.ad_walkframe == 3) ad_judge_sword_sound();
		}
	}
	if (E (G->self)->ad_walkframe == 3.0f)
	{
		qc::ad_judge_sword_sound (game::self ());
		// else if (self.ad_walkframe == 5) {
	}
	else if (E (G->self)->ad_walkframe == 5.0f)
	{
		// if (self.ad_classtype == ad_CT_MONJUDGE)
		if (E (G->self)->ad_classtype == G->ad_CT_MONJUDGE)
		{
			// self.ad_meleehitsound = "judge/smash_hitheavy.wav";
			game::self ().set (&qfields::ad_meleehitsound, qstr::judge_smash_hitheavy_wav);
			// else self.ad_meleehitsound = "justice/smash_hitheavy.wav";
		}
		else
		{
			game::self ().set (&qfields::ad_meleehitsound, qstr::justice_smash_hitheavy_wav);
			// self.ad_meleecontact = ad_TRUE;
		}
		game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
		// ad_ai_meleesmash(ad_MONAI_JUDGESMASHDMG);
		qc::ad_ai_meleesmash (G->IID_LAVA_NAILGUN_);
	}
	// self.frame = $smash1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, 1.0f + E (G->self)->ad_walkframe);
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 9) self.ad_th_run();
	if (E (G->self)->ad_walkframe > 9.0f)
	{
		QCALLD (E (G->self)->ad_th_run);
	}
	// };
}

// ad/ad_mon_bossjudicator.qc:790
void ad_judge_firemagicA (Ent self, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_firemagicA);
	int t0, t1;
	glm::vec3 ad_org, ad_dir, v0;
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "justice/magic_fire.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::justice_magic_fire_wav, 1.0f, G->TRUE_);
	// ad_ai_trackenemy();
	qc::ad_ai_trackenemy (self);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_meleeoffset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_meleeoffset);
	// ad_dir = normalize(self.enemy.origin - ad_org);
	ad_dir = qbi::normalize (E (self->enemy)->origin - ad_org);
	// self.ad_attack_speed = ad_SPEED_JUSTICEMISSILE + (ad_skill * ad_SPEED_JUSTICESKILL) + random()*10;
	t0 = QI (G->GH_HOLD_SPEED_ + (G->ad_skill * G->ad_CG_PROJGRENADES));
	t1 = QI (qbi::random () * 10.0f);
	t0 = QI (QF (t0) + QF (t1));
	self.set (&qfields::ad_attack_speed, QF (t0));
	// ad_Launch_Missile (ad_org, ad_dir, '0 0 0', ad_CT_PROJ_JUSTICER, self.ad_attack_speed);
	qc::ad_Launch_Missile (self, ad_org, ad_dir, glm::vec3 (0.0f, 0.0f, 0.0f), G->ad_CT_PROJ_JUSTICER, self->ad_attack_speed);
	// };
}

// ad/ad_mon_bossjudicator.qc:815
void ad_judge_magicAframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_magicAframe);
	float t0;
	int t1;
	glm::vec3 v0;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E (G->self)->state == G->IID_V_SPHERE_)
	{
		return;
	}
	// if (self.ad_classtype == ad_CT_MONJUDGE) return;
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		return;
	}
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS (G->self, fld::nextthink, 610995);
	QCPP_STOREP (t1, QI (G->time + 0.100000001f));
	// self.think = ad_judge_magicAframe;
	game::self ().set (&qfields::think, G->ad_judge_magicAframe);
	// ad_ai_face();
	qc::ad_ai_face (game::self ());
	// if (self.ad_walkframe == 0) {
	if (E (G->self)->ad_walkframe == 0.0f)
	{
		// sound (self, ad_CHAN_WEAPON, "justice/magic_attack.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->TRUE_, qstr::justice_magic_attack_wav, 1.0f, G->TRUE_);
		// self.frame = $magicA1;
		game::self ().set (&qfields::frame, 226.0f);
		// ad_justice_setup_attachment();
		qc::ad_justice_setup_attachment (game::self ());
		// self.ad_attack_track = self.enemy.origin;
		v0 = E (E (G->self)->enemy)->origin;
		game::self ().set (&qfields::ad_attack_track, v0);
		// else if (self.ad_walkframe >= 1 && self.ad_walkframe <= 3) {
	}
	else
	{
		t0 = E (G->self)->ad_walkframe >= 1.0f;
		if (QI (t0))
		{
			t1 = QI (E (G->self)->ad_walkframe <= 3.0f);
		}
		if (t0 && QF (t1))
		{
			// self.frame = $magicA2;
			game::self ().set (&qfields::frame, 227.0f);
			// ad_justice_update_attachment(self.ad_walkframe);
			qc::ad_justice_update_attachment (game::self (), E (G->self)->ad_walkframe);
			// ad_particle_implode(self.ad_attachment.origin, 20+random()*20, 100, 100, ad_PARTICLE_BURST_YELLOW);
			t0 = E (G->self)->ad_attachment.bits ();
			t1 = QI (qbi::random () * 20.0f);
			qc::ad_particle_implode (game::self (), E (QI (t0))->origin, 20.0f + QF (t1), 100.0f, 100.0f, G->TRUE_);
			// ad_ai_trackenemy();
			qc::ad_ai_trackenemy (game::self ());
			// else if (self.ad_walkframe >= 4 && self.ad_walkframe <= 7) {
		}
		else
		{
			t0 = E (G->self)->ad_walkframe >= 4.0f;
			if (QI (t0))
			{
				t1 = QI (E (G->self)->ad_walkframe <= 7.0f);
			}
			if (t0 && QF (t1))
			{
				// self.frame = $magicA3 + (self.ad_walkframe-4);
				game::self ().set (&qfields::frame, 228.0f + (E (G->self)->ad_walkframe + -4.0f));
				// ad_justice_update_attachment(self.ad_walkframe);
				qc::ad_justice_update_attachment (game::self (), E (G->self)->ad_walkframe);
				// ad_judge_firemagicA(self.ad_walkframe-4);
				qc::ad_judge_firemagicA (game::self (), E (G->self)->ad_walkframe + -4.0f);
				// else if (self.ad_walkframe == 8) {
			}
			else if (E (G->self)->ad_walkframe == 8.0f)
			{
				// self.frame = $magicA7;
				game::self ().set (&qfields::frame, 232.0f);
				// ad_SpawnExplosion(ad_EXPLODE_BURST_SMOKE, self.ad_attachment.origin, ad_SOUND_RESIST_ROCKET);
				qc::ad_SpawnExplosion (G->IID_EARTHQUAKE_,
				                       E (E (G->self)->ad_attachment)->origin,
				                       Str (G->ad_SOUND_RESIST_ROCKET));
				// ad_justice_finish_attachment();
				qc::ad_justice_finish_attachment (game::self ());
				// else self.ad_th_run();
			}
			else
			{
				QCALLD (E (G->self)->ad_th_run);
				// self.ad_walkframe = self.ad_walkframe + 1;
			}
		}
	}
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// };
}

// ad/ad_mon_bossjudicator.qc:862
void ad_judge_fireflamewall (Ent self, float ad_fire_explode)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_fireflamewall);
	float ad_expl_type, ad_targetang, ad_fire_life;
	int t1;
	glm::vec3 ad_org, ad_eorg, ad_torg, ad_dir, ad_ang, v0;
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// ad_ai_face();
	qc::ad_ai_face (self);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// ad_eorg = ad_org + ad_attack_vector('16 0 16');
	ad_eorg = ad_org + qc::ad_attack_vector (glm::vec3 (16.0f, 0.0f, 16.0f));
	// if (ad_fire_explode == ad_TRUE) {
	if (ad_fire_explode == G->TRUE_)
	{
		// self.ad_proj_attarc = 1 + ad_skill;
		self.set (&qfields::ad_proj_attarc, 1.0f + G->ad_skill);
		// if (self.ad_proj_attarc > 3) self.ad_proj_attarc = 3;
		if (self->ad_proj_attarc > 3.0f)
		{
			self.set (&qfields::ad_proj_attarc, 3.0f);
		}
		// self.ad_proj_attarc = -self.ad_proj_attarc;
		self.set (&qfields::ad_proj_attarc, 0.0f - self->ad_proj_attarc);
		// if (random() < 0.5) ad_expl_type = ad_EXPLODE_MED;
		t1 = QI (qbi::random () < 0.5f);
		if (t1)
		{
			ad_expl_type = G->VR_ATT_DAGGER_;
			// else ad_expl_type = ad_EXPLODE_BIG;
		}
		else
		{
			ad_expl_type = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
			// ad_SpawnExplosion(ad_expl_type, ad_eorg, "justice/flame_explode.wav");
		}
		qc::ad_SpawnExplosion (ad_expl_type, ad_eorg, qstr::justice_flame_explode_wav);
		// else {
		// sound (self, ad_CHAN_WEAPON, "justice/flame_fire.wav", 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound (self, G->TRUE_, qstr::justice_flame_fire_wav, 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_SpawnProjectileSmoke(ad_eorg, 200, 50, 250);
		t1 = QI (qbi::random () > 0.5f);
		if (t1)
		{
			qc::ad_SpawnProjectileSmoke (ad_eorg, 200.0f, 50.0f, 250.0f);
		}
		// makevectors (self.angles);
	}
	bi::makevectors (self->angles);
	// ad_torg = self.enemy.origin + (v_right * (self.ad_proj_attarc*24));
	v0 = E (self->enemy)->origin;
	ad_torg = v0 + (G->v_right * (self->ad_proj_attarc * 24.0f));
	// ad_targetang = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, ad_torg, ad_SPEED_FLAME);
	ad_targetang = qc::ad_SUB_Elevation (self, G->IID_LAVA_NAILGUN_, self->origin, ad_torg, G->VR_TRAILER_CLEAN_RADIUS_);
	// ad_ang = vectoangles(ad_torg - ad_org);
	ad_ang = bi::vectoangles (ad_torg - ad_org);
	// ad_ang_x = -ad_targetang; // Negative = upwards angle
	ad_ang.x = 0.0f - ad_targetang;
	// makevectors (ad_ang);
	bi::makevectors (ad_ang);
	// ad_dir = (v_forward + (v_up * (random()*0.2)) ) * ad_SPEED_FLAME;
	t1 = QI (qbi::random () * 0.200000003f);
	ad_dir = (G->v_forward + (G->v_up * QF (t1))) * G->VR_TRAILER_CLEAN_RADIUS_;
	// ad_fire_life = (ad_LIFE_FLAME/2) + random() + random();
	t1 = QI (2.5f + qbi::random ());
	ad_fire_life = QF (t1) + qbi::random ();
	// if (random() < 0.5) self.ad_part_exitpuff = ad_FALSE;
	t1 = QI (qbi::random () < 0.5f);
	if (t1)
	{
		self.set (&qfields::ad_part_exitpuff, 0.0f);
		// else self.ad_part_exitpuff = ad_TRUE;
	}
	else
	{
		self.set (&qfields::ad_part_exitpuff, G->TRUE_);
		// ad_Launch_Flame (self, ad_org, ad_dir, ad_FLAME_RED, -1, ad_fire_life, ad_SPEED_FLAME);
	}
	qc::ad_Launch_Flame (self, ad_org, ad_dir, G->cVR_OffHand, -1.0f, ad_fire_life, G->VR_TRAILER_CLEAN_RADIUS_);
	// self.ad_proj_attarc = self.ad_proj_attarc + 1;
	self.set (&qfields::ad_proj_attarc, self->ad_proj_attarc + 1.0f);
	// };
}

// ad/ad_mon_bossjudicator.qc:922
void ad_judge_flamewall (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_flamewall);
	float t0;
	int t1;
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (self->state == G->IID_V_SPHERE_)
	{
		return;
	}
	// if (self.ad_classtype == ad_CT_MONJUDGE) return;
	if (self->ad_classtype == G->ad_CT_MONJUDGE)
	{
		return;
	}
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_judge_flamewall;
	self.set (&qfields::think, G->ad_judge_flamewall);
	// self.frame = $flame1 + self.ad_walkframe;
	t1 = QCPP_ADDRESS (self, fld::frame, 611198);
	QCPP_STOREP (t1, QI (43.0f + self->ad_walkframe));
	// if (self.ad_walkframe >= 0 && self.ad_walkframe <=6) ad_ai_face();
	t0 = self->ad_walkframe >= 0.0f;
	if (QI (t0))
	{
		t1 = QI (self->ad_walkframe <= 6.0f);
	}
	if (t0 && QF (t1))
	{
		qc::ad_ai_face (self);
	}
	// if (self.ad_walkframe == 0) {
	if (self->ad_walkframe == 0.0f)
	{
		// self.ad_attack_rage = 1;
		self.set (&qfields::ad_attack_rage, 1.0f);
		// sound (self, ad_CHAN_WEAPON, "justice/flame_attack.wav", 1, ad_ATTN_NORM);
		qc::sound (self, G->TRUE_, qstr::justice_flame_attack_wav, 1.0f, G->TRUE_);
		// else if (self.ad_walkframe == 6) {
	}
	else if (self->ad_walkframe == 6.0f)
	{
		// self.ad_attack_count = ad_SpriteCount_Flame(self.ad_proj_attqty);
		self.set (&qfields::ad_attack_count, qc::ad_SpriteCount_Flame (self->ad_proj_attqty));
		// ad_judge_fireflamewall(ad_TRUE);
		qc::ad_judge_fireflamewall (self, G->TRUE_);
		// else if (self.ad_walkframe >= 12) {
	}
	else if (self->ad_walkframe >= 12.0f)
	{
		// ad_ai_face();
		qc::ad_ai_face (self);
		// self.ad_attack_timer = time + 1 + random();
		t0 = G->time + 1.0f;
		t0 = t0 + qbi::random ();
		self.set (&qfields::ad_attack_timer, t0);
		// self.ad_attack_state = ad_AS_STRAIGHT;
		self.set (&qfields::ad_attack_state, G->TRUE_);
		// self.think = self.ad_th_run;
		self.set (&qfields::think, self->ad_th_run);
		// else if (self.ad_walkframe >= 7 && self.ad_walkframe <= 10) {
	}
	else
	{
		t0 = self->ad_walkframe >= 7.0f;
		if (QI (t0))
		{
			t1 = QI (self->ad_walkframe <= 10.0f);
		}
		if (t0 && QF (t1))
		{
			// if (ad_visblocked_wide(self.enemy, self.ad_attack_offset, '0 0 0')) {
			t0 = qc::ad_visblocked_wide (self, self->enemy, self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, 0.0f)) != 0.0f;
			if (QI (t0))
			{
				// self.ad_walkframe = 11;
				self.set (&qfields::ad_walkframe, 11.0f);
				// self.frame = $flame1 + self.ad_walkframe;
				self.set (&qfields::frame, 43.0f + self->ad_walkframe);
				// else {
				// self.ad_attack_count = self.ad_attack_count - 1;
			}
			else
			{
				self.set (&qfields::ad_attack_count, self->ad_attack_count - 1.0f);
				// if (self.ad_attack_count > 0) {
				if (self->ad_attack_count > 0.0f)
				{
					// if (self.ad_walkframe == 10) self.ad_walkframe = 6;
					if (self->ad_walkframe == 10.0f)
					{
						self.set (&qfields::ad_walkframe, 6.0f);
					}
					// ad_judge_fireflamewall(ad_FALSE);
					qc::ad_judge_fireflamewall (self, G->cVR_OffHand);
					// self.nextthink = time + 0.05;
					self.set (&qfields::nextthink, G->time + 0.0500000007f);
					// else {
					// self.ad_walkframe = 11;
				}
				else
				{
					self.set (&qfields::ad_walkframe, 11.0f);
					// self.frame = $flame1 + self.ad_walkframe;
					self.set (&qfields::frame, 43.0f + self->ad_walkframe);
					// self.ad_attack_rage = self.ad_attack_rage + 1;
					self.set (&qfields::ad_attack_rage, self->ad_attack_rage + 1.0f);
					// if (self.ad_attack_rage <= 3-ad_skill) {
					if (self->ad_attack_rage <= (3.0f - G->ad_skill))
					{
						// self.ad_attack_count = ad_SpriteCount_Flame(self.ad_proj_attqty);
						self.set (&qfields::ad_attack_count, qc::ad_SpriteCount_Flame (self->ad_proj_attqty));
						// if (ad_HazardProjectile_CheckLimit(self, self.ad_attack_count)) {
						t0 = qc::ad_HazardProjectile_CheckLimit (self, self->ad_attack_count) != 0.0f;
						if (QI (t0))
						{
							// self.ad_walkframe = 1;
							self.set (&qfields::ad_walkframe, 1.0f);
						}
						// self.ad_walkframe = self.ad_walkframe + 1;
					}
				}
			}
		}
	}
	self.set (&qfields::ad_walkframe, self->ad_walkframe + 1.0f);
	// };
}

// ad/ad_mon_bossjudicator.qc:1002
void ad_judge_firemagicB (Ent self, float ad_offset)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_firemagicB);
	float ad_projcol, ad_fire_col;
	int t0;
	glm::vec3 ad_org, ad_dir, ad_fire_pat, v0;
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "judge/magic_fire.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::judge_magic_fire_wav, 1.0f, G->TRUE_);
	// self.ad_attack_speed = ad_SPEED_JUDGEMISSILE + (ad_skill * ad_SPEED_JUDGESKILL);
	self.set (&qfields::ad_attack_speed, G->ad_CG_OGRE + (G->ad_skill * G->MIN_CHARMER_DISTANCE_));
	// ad_ai_trackenemy();
	qc::ad_ai_trackenemy (self);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_meleeoffset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_meleeoffset);
	// ad_fire_pat = '0 0 0';
	ad_fire_pat = glm::vec3 (0.0f, 0.0f, 0.0f);
	// ad_fire_pat_y = -2 + ad_offset;
	ad_fire_pat.y = -2.0f + ad_offset;
	// ad_org = ad_org + ad_attack_vector(ad_fire_pat*16);
	ad_org = ad_org + qc::ad_attack_vector (ad_fire_pat * 16.0f);
	// ad_dir = v_forward + (v_right * (ad_fire_pat_y*0.2));
	ad_dir = G->v_forward + (G->v_right * (ad_fire_pat.y * 0.200000003f));
	// ad_projcol = ad_CT_PROJ_JUDGER;
	ad_projcol = G->ad_CT_PROJ_JUDGER;
	// ad_fire_col = ad_FLAME_RED;
	ad_fire_col = G->cVR_OffHand;
	// if (ad_offset <= ad_skill)
	if (ad_offset <= G->ad_skill)
	{
		// ad_Launch_Missile (ad_org, ad_dir, '0 0 0', ad_projcol, self.ad_attack_speed);
		qc::ad_Launch_Missile (self, ad_org, ad_dir, glm::vec3 (0.0f, 0.0f, 0.0f), ad_projcol, self->ad_attack_speed);
	}
	// if (ad_offset == 0) {
	if (ad_offset == 0.0f)
	{
		// if (random() < 0.1 && ad_HazardProjectile_CheckLimit(self, 1)) {
		t0 = QI (qbi::random () < 0.100000001f);
		if (t0)
		{
			F (OFS_RETURN) = qc::ad_HazardProjectile_CheckLimit (self, 1.0f);
		}
		if (QF (t0) && F (OFS_RETURN))
		{
			// ad_dir = v_forward * (100 + (100 * random()));
			t0 = QI (100.0f * qbi::random ());
			ad_dir = G->v_forward * (100.0f + QF (t0));
			// ad_Launch_Flame (self, ad_org, ad_dir, ad_fire_col, ad_FLAME_TINY, -1, ad_SPEED_FLAME);
			qc::ad_Launch_Flame (self, ad_org, ad_dir, ad_fire_col, G->TRUE_, -1.0f, G->VR_TRAILER_CLEAN_RADIUS_);
			// else ad_SpawnVelocitySmoke(ad_org, ad_dir+v_up, 200, 50);
			return;
		}
		qc::ad_SpawnVelocitySmoke (ad_org, ad_dir + G->v_up, 200.0f, 50.0f);
		// };
		return;
	}
	// else ad_SpawnVelocitySmoke(ad_org, ad_dir+v_up, 200, 50);
	qc::ad_SpawnVelocitySmoke (ad_org, ad_dir + G->v_up, 200.0f, 50.0f);
	// };
}

// ad/ad_mon_bossjudicator.qc:1055
void ad_judge_magicBframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_magicBframe);
	float t0;
	int t1;
	glm::vec3 v0;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E (G->self)->state == G->IID_V_SPHERE_)
	{
		return;
	}
	// if (self.ad_classtype == ad_CT_MONJUSTICE) return;
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		return;
	}
	// if (ad_judge_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
	F (OFS_RETURN) = qc::ad_judge_WaveCheck ();
	if (F (OFS_RETURN) == G->TRUE_)
	{
		QCALLD (E (G->self)->ad_th_summon);
		return;
	}
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_judge_magicBframe;
	game::self ().set (&qfields::think, G->ad_judge_magicBframe);
	// ad_ai_face();
	qc::ad_ai_face (game::self ());
	// self.frame = $magicB1 + self.ad_walkframe;
	t1 = QCPP_ADDRESS (G->self, fld::frame, 611422);
	QCPP_STOREP (t1, QI (200.0f + E (G->self)->ad_walkframe));
	// if (self.ad_walkframe == 0) {
	if (E (G->self)->ad_walkframe == 0.0f)
	{
		// sound (self, ad_CHAN_WEAPON, "judge/magic_attack.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->TRUE_, qstr::judge_magic_attack_wav, 1.0f, G->TRUE_);
		// self.ad_attack_track = self.enemy.origin;
		v0 = E (E (G->self)->enemy)->origin;
		game::self ().set (&qfields::ad_attack_track, v0);
		// else if (self.ad_walkframe >= 1 && self.ad_walkframe <= 4) {
	}
	else
	{
		t0 = E (G->self)->ad_walkframe >= 1.0f;
		if (QI (t0))
		{
			t1 = QI (E (G->self)->ad_walkframe <= 4.0f);
		}
		if (t0 && QF (t1))
		{
			// ad_ai_trackenemy();
			qc::ad_ai_trackenemy (game::self ());
			// else if (self.ad_walkframe >= 5 && self.ad_walkframe <= 8) {
		}
		else
		{
			t0 = E (G->self)->ad_walkframe >= 5.0f;
			if (QI (t0))
			{
				t1 = QI (E (G->self)->ad_walkframe <= 8.0f);
			}
			if (t0 && QF (t1))
			{
				// ad_judge_firemagicB(self.ad_walkframe-5);
				qc::ad_judge_firemagicB (game::self (), E (G->self)->ad_walkframe + -5.0f);
			}
			// self.ad_walkframe = self.ad_walkframe + 1;
		}
	}
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 13) self.ad_th_run();
	if (E (G->self)->ad_walkframe > 13.0f)
	{
		QCALLD (E (G->self)->ad_th_run);
	}
	// };
}

// ad/ad_mon_bossjudicator.qc:1095
void ad_judge_fireflameline (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_fireflameline);
	float ad_fire_col;
	glm::vec3 ad_org, ad_dir, v0;
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// ad_ai_face();
	qc::ad_ai_face (self);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset2);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset2);
	// ad_dir = v_forward;
	ad_dir = G->v_forward;
	// ad_fire_col = ad_FLAME_RED;
	ad_fire_col = G->cVR_OffHand;
	// ad_Launch_Trail (ad_org, ad_dir, ad_fire_col, "");
	qc::ad_Launch_Trail (self, ad_org, ad_dir, ad_fire_col, qstr::empty);
	// };
}

// ad/ad_mon_bossjudicator.qc:1117
void ad_judge_flameline ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_flameline);
	float t0;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E (G->self)->state == G->IID_V_SPHERE_)
	{
		return;
	}
	// if (self.ad_classtype == ad_CT_MONJUSTICE) return;
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		return;
	}
	// if (ad_judge_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
	F (OFS_RETURN) = qc::ad_judge_WaveCheck ();
	if (F (OFS_RETURN) == G->TRUE_)
	{
		QCALLD (E (G->self)->ad_th_summon);
		return;
	}
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_judge_flameline;
	game::self ().set (&qfields::think, G->ad_judge_flameline);
	// if (self.ad_walkframe <= 6) ad_ai_face();
	if (E (G->self)->ad_walkframe <= 6.0f)
	{
		qc::ad_ai_face (game::self ());
	}
	// self.frame = $flameT1 + self.ad_walkframe;
	game::self ().set (&qfields::frame, 214.0f + E (G->self)->ad_walkframe);
	// if (self.ad_walkframe == 0) {
	if (E (G->self)->ad_walkframe == 0.0f)
	{
		// sound (self, ad_CHAN_WEAPON, "judge/flame_attack.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->TRUE_, qstr::judge_flame_attack_wav, 1.0f, G->TRUE_);
		// else if (self.ad_walkframe == 6) {
	}
	else if (E (G->self)->ad_walkframe == 6.0f)
	{
		// ad_judge_fireflameline();
		qc::ad_judge_fireflameline (game::self ());
		// else if (self.ad_walkframe > 11) {
	}
	else if (E (G->self)->ad_walkframe > 11.0f)
	{
		// self.ad_attack_timer = time + 1 + random();
		t0 = G->time + 1.0f;
		t0 = t0 + qbi::random ();
		game::self ().set (&qfields::ad_attack_timer, t0);
		// self.ad_attack_state = ad_AS_STRAIGHT;
		game::self ().set (&qfields::ad_attack_state, G->TRUE_);
		// self.think = self.ad_th_run;
		game::self ().set (&qfields::think, E (G->self)->ad_th_run);
	}
	// self.ad_walkframe = self.ad_walkframe + 1;
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// };
}

// ad/ad_mon_bossjudicator.qc:1159
void ad_judge_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_JumpTouch);
	float ad_ldmg, t0;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E (G->self)->state == G->IID_V_SPHERE_)
	{
		return;
	}
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	// ad_ai_jumpbreakable(30);   // Damage any breakables
	qc::ad_ai_jumpbreakable (30.0f);
	// self.touch = ad_SUB_Null;   // No more touching
	game::self ().set (&qfields::touch, G->ad_SUB_Null);
	// self.count = self.count + 1; // Total amount of touch jumps
	game::self ().set (&qfields::count, E (G->self)->count + 1.0f);
	// self.think = self.ad_th_jumpexit; // Exit frame
	game::self ().set (&qfields::think, E (G->self)->ad_th_jumpexit);
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// if (self.ad_jumptouch == other) self.jump_flag = time + ad_MONAI_JUMPTIMEOUT;
	if (E (G->self)->ad_jumptouch == G->other)
	{
		game::self ().set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
	}
	// self.ad_jumptouch = other;   // Keep track of touch target
	game::self ().set (&qfields::ad_jumptouch, G->other);
	// if (self.ad_classtype != other.ad_classtype && other.takedamage) {
	t0 = E (G->self)->ad_classtype != E (G->other)->ad_classtype;
	if (t0 && E (G->other)->takedamage)
	{
		// if ( vlen(self.velocity) > 300 ) {
		t0 = qbi::vlen (E (G->self)->velocity) > 300.0f;
		if (QI (t0))
		{
			// ad_ldmg = 20 + 10*random();
			t0 = 10.0f * qbi::random ();
			ad_ldmg = 20.0f + t0;
			// ad_T_Damage (other, self, self, ad_ldmg, ad_DAMARMOR);
			qc::ad_T_Damage (G->other, G->self, G->self, ad_ldmg, G->TRUE_);
			// ad_SpawnMeatSpray(self, other, ad_FALSE);
			qc::ad_SpawnMeatSpray (G->self, G->other, G->cVR_OffHand);
			// ad_SpawnMeatSpray(self, other, ad_FALSE);
			qc::ad_SpawnMeatSpray (G->self, G->other, G->cVR_OffHand);
			// ad_SpawnMeatSpray(self, other, ad_FALSE);
			qc::ad_SpawnMeatSpray (G->self, G->other, G->cVR_OffHand);
		}
		// if (self.health < 1) return; // QVR: dead of its own blow (a barrel's blast): its death's frames stand (VR_Leap_BlowEnded)
	}
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (!checkbottom(self)) {
	t0 = bi::checkbottom (G->self);
	if (!QI (t0))
	{
		// if (self.flags & ad_FL_ONGROUND) {
		if (!((float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f))
		{
			return;
		}
		// if (self.count < 2) self.think = self.ad_th_jump;
		if (!(E (G->self)->count < 2.0f))
		{
			return;
		}
		game::self ().set (&qfields::think, E (G->self)->ad_th_jump);
		// };
		return;
	}
	// else self.ad_th_jumpexit();
	QCALLD (E (G->self)->ad_th_jumpexit);
	// };
}

// ad/ad_mon_bossjudicator.qc:1204
void ad_judge_jump1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_jump1);
	// void() ad_judge_jump1 = [ $jump1, ad_judge_jump2 ] {ad_ai_face();};
	self.state (96.0f, G->ad_judge_jump2);
	qc::ad_ai_face (self);
}

// ad/ad_mon_bossjudicator.qc:1205
void ad_judge_jump2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_jump2);
	int t0;
	glm::vec3 v0;
	// void() ad_judge_jump2 = [ $jump2, ad_judge_jump3 ] {
	self.state (97.0f, G->ad_judge_jump3);
	// ad_ai_face();
	qc::ad_ai_face (self);
	// self.touch = ad_judge_JumpTouch;
	self.set (&qfields::touch, G->ad_judge_JumpTouch);
	// if (self.ad_classtype == ad_CT_MONJUDGE) {
	if (self->ad_classtype == G->ad_CT_MONJUDGE)
	{
		// self.jump_flag = time + ad_MONAI_JUMPJUDGETIME;
		self.set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
		// sound (self, ad_CHAN_WEAPON, "judge/leap1.wav", 1, ad_ATTN_NORM);
		qc::sound (self, G->TRUE_, qstr::judge_leap1_wav, 1.0f, G->TRUE_);
		// else {
		// self.jump_flag = time + ad_MONAI_JUMPJUSTICETIME;
	}
	else
	{
		self.set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
		// sound (self, ad_CHAN_WEAPON, "justice/leap1.wav", 1, ad_ATTN_NORM);
		qc::sound (self, G->TRUE_, qstr::justice_leap1_wav, 1.0f, G->TRUE_);
		// makevectors (self.angles);
	}
	bi::makevectors (self->angles);
	// self.velocity = (v_forward*self.ad_jumpdist_x) + ('0 0 1'*self.ad_jumpdist_z);
	v0 = G->v_forward * self->ad_jumpdist.x;
	v0 = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * self->ad_jumpdist.z);
	self.set (&qfields::velocity, v0);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = QI (self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_));
	self.set (&qfields::flags, QF (t0));
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_bossjudicator.qc:1224
void ad_judge_jump3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_jump3);
	// void() ad_judge_jump3 = [ $jump3, ad_judge_jump4 ] {};
	game::self ().state (98.0f, G->ad_judge_jump4);
}

// ad/ad_mon_bossjudicator.qc:1225
void ad_judge_jump4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_jump4);
	// void() ad_judge_jump4 = [ $jump4, ad_judge_jump5 ] {};
	game::self ().state (99.0f, G->ad_judge_jump5);
}

// ad/ad_mon_bossjudicator.qc:1226
void ad_judge_jump5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_jump5);
	float t0, t1;
	// void() ad_judge_jump5 = [ $jump5, ad_judge_jump5 ] {
	self.state (100.0f, G->ad_judge_jump5);
	// if (ad_CheckZeroVector(self.velocity) || self.oldorigin == self.origin) {
	t0 = qc::ad_CheckZeroVector (self->velocity);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = qveq (self->oldorigin, self->origin);
	}
	if (t0 || t1)
	{
		// self.ideal_yaw = random() * 360;  //random jump angle
		t0 = qbi::random () * 360.0f;
		self.set (&qfields::ideal_yaw, t0);
		// self.think = self.ad_th_jumpexit;
		self.set (&qfields::think, self->ad_th_jumpexit);
	}
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_bossjudicator.qc:1237
void ad_judge_jump6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_jump6);
	// void() ad_judge_jump6 = [ $jump6, ad_judge_jump7 ] {ad_monster_footstep(ad_FALSE);};
	self.state (101.0f, G->ad_judge_jump7);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_bossjudicator.qc:1238
void ad_judge_jump7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_jump7);
	// void() ad_judge_jump7 = [ $jump7, ad_judge_run ] {
	self.state (102.0f, G->ad_judge_run);
	// self.ad_attack_state = ad_AS_STRAIGHT; ad_ai_resetangles(); ad_ai_face(); };
	self.set (&qfields::ad_attack_state, G->TRUE_);
	qc::ad_ai_resetangles (self);
	qc::ad_ai_face (self);
}

// ad/ad_mon_bossjudicator.qc:1243
void ad_judge_jump ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_jump);
	// self.ad_attack_active = ad_TRUE;
	game::self ().set (&qfields::ad_attack_active, G->TRUE_);
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	// if (self.ad_classtype == ad_CT_MONJUDGE) {
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		// if (ad_judge_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
		F (OFS_RETURN) = qc::ad_judge_WaveCheck ();
		if (F (OFS_RETURN) == G->TRUE_)
		{
			QCALLD (E (G->self)->ad_th_summon);
			return;
		}
		// self.state = ad_JUDGE_JUMP;
	}
	game::self ().set (&qfields::state, G->IID_ROCKETS_);
	// self.ad_pain_finished = time + 1;
	game::self ().set (&qfields::ad_pain_finished, G->time + 1.0f);
	// ad_judge_checksword(ad_JUDGE_SWHAND, ad_JUDGE_SFXDEF);
	qc::ad_judge_checksword (G->QVR_HS_LEFT_SHOULDER_HOLSTER_, G->cVR_OffHand);
	// };
}

// ad/ad_mon_bossjudicator.qc:1264
void ad_judge_stand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_stand);
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	// if (self.ad_pausetime > 0 && self.ad_weaponstate != ad_JUDGE_SWSHOULDER)
	if (E (G->self)->ad_pausetime > 0.0f && E (G->self)->ad_weaponstate != G->VR_ATT_DAGGER_)
	{
		// self.ad_pausetime = self.ad_pausetime + 0.5;
		game::self ().set (&qfields::ad_pausetime, E (G->self)->ad_pausetime + 0.5f);
	}
	// self.state = ad_JUDGE_STAND;
	game::self ().set (&qfields::state, G->TRUE_);
	// ad_judge_checksword(ad_JUDGE_SWSHOULDER, ad_JUDGE_SFXDEF);
	qc::ad_judge_checksword (G->VR_ATT_DAGGER_, G->cVR_OffHand);
	// };
}

// ad/ad_mon_bossjudicator.qc:1277
void ad_judge_walk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_walk);
	// self.state = ad_JUDGE_WALK;
	game::self ().set (&qfields::state, G->MOVETYPE_BOUNCE_);
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	// if (self.ad_move_altwalk > 0) ad_judge_checksword(ad_JUDGE_SWHAND, ad_JUDGE_SFXDEF);
	if (E (G->self)->ad_move_altwalk > 0.0f)
	{
		qc::ad_judge_checksword (G->QVR_HS_LEFT_SHOULDER_HOLSTER_, G->cVR_OffHand);
		// };
		return;
	}
	// else ad_judge_checksword(ad_JUDGE_SWBACK, ad_JUDGE_SFXDEF);
	qc::ad_judge_checksword (G->TRUE_, G->cVR_OffHand);
	// };
}

// ad/ad_mon_bossjudicator.qc:1290
void ad_judge_run ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_run);
	// if (!self.ad_attack_active) self.jump_flag = time + 2;
	if (!QI (E (G->self)->ad_attack_active))
	{
		game::self ().set (&qfields::jump_flag, G->time + 2.0f);
	}
	// self.ad_attack_active = ad_TRUE;
	game::self ().set (&qfields::ad_attack_active, G->TRUE_);
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	// if (self.ad_classtype == ad_CT_MONJUDGE) {
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		// if (ad_judge_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
		F (OFS_RETURN) = qc::ad_judge_WaveCheck ();
		if (F (OFS_RETURN) == G->TRUE_)
		{
			QCALLD (E (G->self)->ad_th_summon);
			return;
		}
		// self.state = ad_JUDGE_RUN;
	}
	game::self ().set (&qfields::state, G->VR_GRAB_AMMO_POUCH_);
	// ad_judge_checksword(ad_JUDGE_SWHAND, ad_JUDGE_SFXDEF);
	qc::ad_judge_checksword (G->QVR_HS_LEFT_SHOULDER_HOLSTER_, G->cVR_OffHand);
	// };
}

// ad/ad_mon_bossjudicator.qc:1309
void ad_judge_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_melee);
	// self.ad_attack_active = ad_TRUE;
	game::self ().set (&qfields::ad_attack_active, G->TRUE_);
	// self.ad_attack_sidestep = ad_FALSE;
	game::self ().set (&qfields::ad_attack_sidestep, 0.0f);
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	// if (self.ad_classtype == ad_CT_MONJUDGE) {
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		// if (ad_judge_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
		F (OFS_RETURN) = qc::ad_judge_WaveCheck ();
		if (F (OFS_RETURN) == G->TRUE_)
		{
			QCALLD (E (G->self)->ad_th_summon);
			return;
		}
		// self.state = ad_JUDGE_MELEE;
	}
	game::self ().set (&qfields::state, G->VR_MELEE_JUMP_);
	// self.ad_pain_finished = time + 1;
	game::self ().set (&qfields::ad_pain_finished, G->time + 1.0f);
	// ad_judge_checksword(ad_JUDGE_SWHAND, ad_JUDGE_SFXDEF);
	qc::ad_judge_checksword (G->QVR_HS_LEFT_SHOULDER_HOLSTER_, G->cVR_OffHand);
	// };
}

// ad/ad_mon_bossjudicator.qc:1330
void ad_judge_range ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_range);
	int t0;
	// self.ad_attack_active = ad_TRUE;
	game::self ().set (&qfields::ad_attack_active, G->TRUE_);
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	// if (self.ad_classtype == ad_CT_MONJUDGE) {
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		// if (ad_judge_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
		F (OFS_RETURN) = qc::ad_judge_WaveCheck ();
		if (F (OFS_RETURN) == G->TRUE_)
		{
			QCALLD (E (G->self)->ad_th_summon);
			return;
		}
		// if (self.ad_classtype == ad_CT_MONJUDGE) {
	}
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		// if (self.enemy.flags & ad_FL_MONSTER) self.state = ad_JUDGE_MAGICB;
		if ((float)((int)E (E (G->self)->enemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			game::self ().set (&qfields::state, G->FL_MONSTER_);
			// else {
			// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
		}
		else
		{
			F (OFS_RETURN) = qc::ad_range_distance (game::self (), Ent (QI (E (G->self)->enemy.bits ())), G->TRUE_);
			game::self ().set (&qfields::ad_enemydist, F (OFS_RETURN));
			// if (self.ad_enemydist < ad_MONAI_FLAMELINEJUDGE) self.state = ad_JUDGE_LINE;
			if (E (G->self)->ad_enemydist < G->GH_HOLD_SPEED_)
			{
				game::self ().set (&qfields::state, G->IID_LAVA_NAILS_);
				// else self.state = ad_JUDGE_MAGICB;
			}
			else
			{
				game::self ().set (&qfields::state, G->FL_MONSTER_);
				// if (self.ad_attack_timer < time) {
			}
			if (E (G->self)->ad_attack_timer < G->time)
			{
				// if ( !(ad_HazardProjectile_CheckLimit(self, ad_FLAME_TRCOUNT)) )
				t0 = QI (qc::ad_HazardProjectile_CheckLimit (G->self, G->IID_EMPATHY_SHIELDS_));
				if (!t0)
				{
					// self.state = ad_JUDGE_MAGICB;
					game::self ().set (&qfields::state, G->FL_MONSTER_);
				}
				// else self.state = ad_JUDGE_MAGICB;
			}
			else
			{
				game::self ().set (&qfields::state, G->FL_MONSTER_);
				// else {
				// if (self.enemy.flags & ad_FL_MONSTER) self.state = ad_JUDGE_MAGICA;
			}
		}
	}
	else if ((float)((int)E (E (G->self)->enemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
	{
		game::self ().set (&qfields::state, G->IID_LAVA_NAILGUN_);
		// else {
		// self.ad_attack_chance = 0.6 - (ad_skill * 0.1);
	}
	else
	{
		game::self ().set (&qfields::ad_attack_chance, 0.600000024f - (G->ad_skill * 0.100000001f));
		// if (random() > self.ad_attack_chance) self.state = ad_JUDGE_FLAME;
		F (OFS_RETURN) = qbi::random ();
		if (F (OFS_RETURN) > E (G->self)->ad_attack_chance)
		{
			game::self ().set (&qfields::state, G->IID_PLASMA_GUN_);
			// else self.state = ad_JUDGE_MAGICA;
		}
		else
		{
			game::self ().set (&qfields::state, G->IID_LAVA_NAILGUN_);
			// if (self.enemy.origin_z > (self.origin_z+ad_MONAI_STEPLARGE))
		}
		if (E (E (G->self)->enemy)->origin.z > (E (G->self)->origin.z + G->FL_MONSTER_))
		{
			// self.state = ad_JUDGE_MAGICA;
			game::self ().set (&qfields::state, G->IID_LAVA_NAILGUN_);
		}
		// if (self.ad_attack_timer < time) {
		if (E (G->self)->ad_attack_timer < G->time)
		{
			// self.ad_attack_count = ad_SpriteCount_Flame(self.ad_proj_attqty);
			F (OFS_RETURN) = qc::ad_SpriteCount_Flame (E (G->self)->ad_proj_attqty);
			game::self ().set (&qfields::ad_attack_count, F (OFS_RETURN));
			// if ( !(ad_HazardProjectile_CheckLimit(self, self.ad_attack_count)) )
			t0 = QI (qc::ad_HazardProjectile_CheckLimit (G->self, E (G->self)->ad_attack_count));
			if (!t0)
			{
				// self.state = ad_JUDGE_MAGICA;
				game::self ().set (&qfields::state, G->IID_LAVA_NAILGUN_);
			}
			// else self.state = ad_JUDGE_MAGICA;
		}
		else
		{
			game::self ().set (&qfields::state, G->IID_LAVA_NAILGUN_);
			// self.ad_pain_finished = time + 1;
		}
	}
	game::self ().set (&qfields::ad_pain_finished, G->time + 1.0f);
	// ad_judge_checksword(ad_JUDGE_SWHAND, ad_JUDGE_SFXDEF);
	qc::ad_judge_checksword (G->QVR_HS_LEFT_SHOULDER_HOLSTER_, G->cVR_OffHand);
	// };
}

// ad/ad_mon_bossjudicator.qc:1403
void ad_judge_finishsword ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_finishsword);
	int t0;
	// self.ad_walkframe = self.ad_attack_chance = 0;
	game::self ().set (&qfields::ad_attack_chance, 0.0f);
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	// if (self.state == ad_JUDGE_STAND) ad_judge_standframe();
	if (E (G->self)->state == G->TRUE_)
	{
		qc::ad_judge_standframe ();
		// };
		return;
	}
	// else if (self.state == ad_JUDGE_TAUNT) ad_judge_tauntframe();
	if (E (G->self)->state == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		qc::ad_judge_tauntframe ();
		// };
		return;
	}
	// else if (self.state == ad_JUDGE_IDLEC) ad_judge_idleCframe();
	if (E (G->self)->state == G->AID_LAVA_NAILS_)
	{
		qc::ad_judge_idleCframe ();
		// };
		return;
	}
	// else if (self.state == ad_JUDGE_IDLED) ad_judge_idleDframe();
	if (E (G->self)->state == G->AID_PLASMA_)
	{
		qc::ad_judge_idleDframe ();
		// };
		return;
	}
	// else if (self.state == ad_JUDGE_WALK) ad_judge_walkframe();
	if (E (G->self)->state == G->MOVETYPE_BOUNCE_)
	{
		qc::ad_judge_walkframe ();
		// };
		return;
	}
	// else if (self.state == ad_JUDGE_MELEE) {
	if (E (G->self)->state == G->VR_MELEE_JUMP_)
	{
		// if (self.ad_classtype == ad_CT_MONJUDGE) {
		if (E (G->self)->ad_classtype == G->ad_CT_MONJUDGE)
		{
			// if (self.enemy.flags & ad_FL_MONSTER) ad_judge_smashframe();
			if ((float)((int)E (E (G->self)->enemy)->flags & (int)G->FL_MONSTER_) != 0.0f)
			{
				qc::ad_judge_smashframe ();
				// else if (ad_ai_checkmelee(self.ad_meleerange, ad_MONAI_MELEEZTALL))
				return;
			}
			t0 = QI (qc::ad_ai_checkmelee (game::self (), E (G->self)->ad_meleerange, G->QVR_VRBITS0_OFFHAND_RELOADING_) !=
			         0.0f);
			if (t0)
			{
				// ad_judge_swingframe();
				qc::ad_judge_swingframe ();
				// else ad_judge_fistframe();
				return;
			}
			qc::ad_judge_fistframe ();
			// else {
			return;
		}
		// self.ad_enemydist = ad_range_distance(self.enemy, ad_TRUE);
		F (OFS_RETURN) = qc::ad_range_distance (game::self (), Ent (QI (E (G->self)->enemy.bits ())), G->TRUE_);
		game::self ().set (&qfields::ad_enemydist, F (OFS_RETURN));
		// if (self.ad_enemydist < ad_MONAI_CLOSEJUSTICE) ad_judge_smashframe();
		if (E (G->self)->ad_enemydist < G->VR_SHOVE_MINSPEED_)
		{
			qc::ad_judge_smashframe ();
			// else ad_judge_chargeframe();
			return;
		}
		qc::ad_judge_chargeframe ();
		// };
		return;
	}
	// else if (self.state == ad_JUDGE_JUMP) ad_judge_jump1();
	if (E (G->self)->state == G->IID_ROCKETS_)
	{
		qc::ad_judge_jump1 (game::self ());
		// };
		return;
	}
	// else if (self.state == ad_JUDGE_MAGICA) ad_judge_magicAframe();
	if (E (G->self)->state == G->IID_LAVA_NAILGUN_)
	{
		qc::ad_judge_magicAframe ();
		// };
		return;
	}
	// else if (self.state == ad_JUDGE_MAGICB) ad_judge_magicBframe();
	if (E (G->self)->state == G->FL_MONSTER_)
	{
		qc::ad_judge_magicBframe ();
		// };
		return;
	}
	// else if (self.state == ad_JUDGE_LINE) ad_judge_flameline();
	if (E (G->self)->state == G->IID_LAVA_NAILS_)
	{
		qc::ad_judge_flameline ();
		// };
		return;
	}
	// else if (self.state == ad_JUDGE_FLAME) ad_judge_flamewall();
	if (E (G->self)->state == G->IID_PLASMA_GUN_)
	{
		qc::ad_judge_flamewall (game::self ());
		// };
		return;
	}
	// else ad_judge_runframe();
	qc::ad_judge_runframe ();
	// };
}

// ad/ad_mon_bossjudicator.qc:1440
void ad_judge_movesword ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_movesword);
	float t0;
	// if (self.ad_classtype == ad_CT_MONJUDGE) {
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		// if (ad_judge_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
		F (OFS_RETURN) = qc::ad_judge_WaveCheck ();
		if (F (OFS_RETURN) == G->TRUE_)
		{
			QCALLD (E (G->self)->ad_th_summon);
			return;
		}
		// self.nextthink = time + 0.1;
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_judge_movesword;
	game::self ().set (&qfields::think, G->ad_judge_movesword);
	// if (self.ad_walkframe == 2) {
	if (E (G->self)->ad_walkframe == 2.0f)
	{
		// if (self.ad_blendsfx == ad_JUDGE_SFXDRAW) {
		if (E (G->self)->ad_blendsfx == G->TRUE_)
		{
			// if (self.ad_classtype == ad_CT_MONJUDGE)
			if (E (G->self)->ad_classtype == G->ad_CT_MONJUDGE)
			{
				// self.ad_customsound = "judge/sword_draw.wav";
				game::self ().set (&qfields::ad_customsound, qstr::judge_sword_draw_wav);
				// else self.ad_customsound = "justice/sword_draw.wav";
			}
			else
			{
				game::self ().set (&qfields::ad_customsound, qstr::justice_sword_draw_wav);
				// sound (self, ad_CHAN_WEAPON, self.ad_customsound, 1, ad_ATTN_NORM);
			}
			qc::sound (G->self, G->TRUE_, Str (QI (E (G->self)->ad_customsound.bits ())), 1.0f, G->TRUE_);
			// else if (self.ad_blendsfx == ad_JUDGE_SFXSHEATH) {
		}
		else if (E (G->self)->ad_blendsfx == G->VR_ATT_DAGGER_)
		{
			// if (self.ad_classtype == ad_CT_MONJUDGE)
			if (E (G->self)->ad_classtype == G->ad_CT_MONJUDGE)
			{
				// self.ad_customsound = "judge/sword_sheath.wav";
				game::self ().set (&qfields::ad_customsound, qstr::judge_sword_sheath_wav);
				// else self.ad_customsound = "justice/sword_sheath.wav";
			}
			else
			{
				game::self ().set (&qfields::ad_customsound, qstr::justice_sword_sheath_wav);
				// sound (self, ad_CHAN_WEAPON, self.ad_customsound, 1, ad_ATTN_NORM);
			}
			qc::sound (G->self, G->TRUE_, Str (QI (E (G->self)->ad_customsound.bits ())), 1.0f, G->TRUE_);
			// else if (self.ad_blendsfx == ad_JUDGE_SFXSWOOSH) ad_judge_sword_sound();
		}
		else if (E (G->self)->ad_blendsfx == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			qc::ad_judge_sword_sound (game::self ());
		}
		// if (self.ad_blenddir == 1) self.frame = self.ad_blendstart + self.ad_walkframe;
	}
	if (E (G->self)->ad_blenddir == 1.0f)
	{
		t0 = E (G->self)->ad_blendstart + E (G->self)->ad_walkframe;
		game::self ().set (&qfields::frame, t0);
		// else self.frame = self.ad_blendstart + (4-self.ad_walkframe);
	}
	else
	{
		t0 = E (G->self)->ad_blendstart + (4.0f - E (G->self)->ad_walkframe);
		game::self ().set (&qfields::frame, t0);
		// self.ad_walkframe = self.ad_walkframe + 1;
	}
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 4) ad_judge_finishsword();
	if (E (G->self)->ad_walkframe > 4.0f)
	{
		qc::ad_judge_finishsword ();
	}
	// };
}

// ad/ad_mon_bossjudicator.qc:1477
void ad_judge_checksword (float ad_finalstate, float ad_soundtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_checksword);
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.state == ad_JUDGE_DEAD) return;
	if (E (G->self)->state == G->IID_V_SPHERE_)
	{
		return;
	}
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	// self.ad_walkframe = 0;
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	// if (ad_finalstate == self.ad_weaponstate) ad_judge_finishsword();
	if (ad_finalstate == E (G->self)->ad_weaponstate)
	{
		qc::ad_judge_finishsword ();
		// };
		return;
	}
	// self.ad_blendstart = $drawA1; self.ad_blenddir = 1;
	game::self ().set (&qfields::ad_blendstart, 122.0f);
	game::self ().set (&qfields::ad_blenddir, 1.0f);
	// self.ad_blendsfx = ad_soundtype;
	game::self ().set (&qfields::ad_blendsfx, ad_soundtype);
	// if (self.ad_weaponstate == ad_JUDGE_SWBACK) {
	if (E (G->self)->ad_weaponstate == G->TRUE_)
	{
		// if (ad_finalstate == ad_JUDGE_SWSHOULDER) {
		if (ad_finalstate == G->VR_ATT_DAGGER_)
		{
			// if (ad_soundtype == 0) self.ad_blendsfx = ad_JUDGE_SFXDRAW;
			if (ad_soundtype == 0.0f)
			{
				game::self ().set (&qfields::ad_blendsfx, G->TRUE_);
			}
			// self.ad_blendstart = $drawC1; self.ad_blenddir = -1; }
			game::self ().set (&qfields::ad_blendstart, 158.0f);
			game::self ().set (&qfields::ad_blenddir, -1.0f);
			// else if (ad_finalstate == ad_JUDGE_SWHAND) {
		}
		else if (ad_finalstate == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// if (ad_soundtype == 0) self.ad_blendsfx = ad_JUDGE_SFXDRAW;
			if (ad_soundtype == 0.0f)
			{
				game::self ().set (&qfields::ad_blendsfx, G->TRUE_);
			}
			// self.ad_blendstart = $drawA1; self.ad_blenddir = 1; }
			game::self ().set (&qfields::ad_blendstart, 122.0f);
			game::self ().set (&qfields::ad_blenddir, 1.0f);
			// else if (ad_finalstate == ad_JUDGE_SWFLOOR) {
		}
		else if (ad_finalstate == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// if (ad_soundtype == 0) self.ad_blendsfx = ad_JUDGE_SFXSHEATH;
			if (ad_soundtype == 0.0f)
			{
				game::self ().set (&qfields::ad_blendsfx, G->VR_ATT_DAGGER_);
			}
			// self.ad_blendstart = $drawD1; self.ad_blenddir = 1;
			game::self ().set (&qfields::ad_blendstart, 176.0f);
			game::self ().set (&qfields::ad_blenddir, 1.0f);
		}
		// else if (self.ad_weaponstate == ad_JUDGE_SWSHOULDER) {
	}
	else if (E (G->self)->ad_weaponstate == G->VR_ATT_DAGGER_)
	{
		// if (ad_finalstate == ad_JUDGE_SWBACK) {
		if (ad_finalstate == G->TRUE_)
		{
			// if (ad_soundtype == 0) self.ad_blendsfx = ad_JUDGE_SFXSHEATH;
			if (ad_soundtype == 0.0f)
			{
				game::self ().set (&qfields::ad_blendsfx, G->VR_ATT_DAGGER_);
			}
			// self.ad_blendstart = $drawC1; self.ad_blenddir = 1; }
			game::self ().set (&qfields::ad_blendstart, 158.0f);
			game::self ().set (&qfields::ad_blenddir, 1.0f);
			// else if (ad_finalstate == ad_JUDGE_SWHAND) {
		}
		else if (ad_finalstate == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// if (ad_soundtype == 0) self.ad_blendsfx = ad_JUDGE_SFXSHEATH;
			if (ad_soundtype == 0.0f)
			{
				game::self ().set (&qfields::ad_blendsfx, G->VR_ATT_DAGGER_);
			}
			// self.ad_blendstart = $drawB1; self.ad_blenddir = -1; }
			game::self ().set (&qfields::ad_blendstart, 127.0f);
			game::self ().set (&qfields::ad_blenddir, -1.0f);
			// else if (ad_finalstate == ad_JUDGE_SWFLOOR) {
		}
		else if (ad_finalstate == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// if (ad_soundtype == 0) self.ad_blendsfx = ad_JUDGE_SFXSHEATH;
			if (ad_soundtype == 0.0f)
			{
				game::self ().set (&qfields::ad_blendsfx, G->VR_ATT_DAGGER_);
			}
			// self.ad_blendstart = $drawD1; self.ad_blenddir = 1;
			game::self ().set (&qfields::ad_blendstart, 176.0f);
			game::self ().set (&qfields::ad_blenddir, 1.0f);
		}
		// else if (self.ad_weaponstate == ad_JUDGE_SWHAND) {
	}
	else if (E (G->self)->ad_weaponstate == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// if (ad_finalstate == ad_JUDGE_SWBACK) {
		if (ad_finalstate == G->TRUE_)
		{
			// if (ad_soundtype == 0) self.ad_blendsfx = ad_JUDGE_SFXDRAW;
			if (ad_soundtype == 0.0f)
			{
				game::self ().set (&qfields::ad_blendsfx, G->TRUE_);
			}
			// self.ad_blendstart = $drawA1; self.ad_blenddir = -1; }
			game::self ().set (&qfields::ad_blendstart, 122.0f);
			game::self ().set (&qfields::ad_blenddir, -1.0f);
			// else if (ad_finalstate == ad_JUDGE_SWSHOULDER) {
		}
		else if (ad_finalstate == G->VR_ATT_DAGGER_)
		{
			// if (ad_soundtype == 0) self.ad_blendsfx = ad_JUDGE_SFXSHEATH;
			if (ad_soundtype == 0.0f)
			{
				game::self ().set (&qfields::ad_blendsfx, G->VR_ATT_DAGGER_);
			}
			// self.ad_blendstart = $drawB1; self.ad_blenddir = 1; }
			game::self ().set (&qfields::ad_blendstart, 127.0f);
			game::self ().set (&qfields::ad_blenddir, 1.0f);
			// else if (ad_finalstate == ad_JUDGE_SWFLOOR) {
		}
		else if (ad_finalstate == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
		{
			// if (ad_soundtype == 0) self.ad_blendsfx = ad_JUDGE_SFXSHEATH;
			if (ad_soundtype == 0.0f)
			{
				game::self ().set (&qfields::ad_blendsfx, G->VR_ATT_DAGGER_);
			}
			// self.ad_blendstart = $drawE1; self.ad_blenddir = -1;
			game::self ().set (&qfields::ad_blendstart, 195.0f);
			game::self ().set (&qfields::ad_blenddir, -1.0f);
		}
		// else if (self.ad_weaponstate == ad_JUDGE_SWFLOOR) {
	}
	else if (E (G->self)->ad_weaponstate == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		// if (ad_finalstate == ad_JUDGE_SWBACK) {
		if (ad_finalstate == G->TRUE_)
		{
			// if (ad_soundtype == 0) self.ad_blendsfx = ad_JUDGE_SFXDRAW;
			if (ad_soundtype == 0.0f)
			{
				game::self ().set (&qfields::ad_blendsfx, G->TRUE_);
			}
			// self.ad_blendstart = $drawD1; self.ad_blenddir = -1; }
			game::self ().set (&qfields::ad_blendstart, 176.0f);
			game::self ().set (&qfields::ad_blenddir, -1.0f);
			// else if (ad_finalstate == ad_JUDGE_SWSHOULDER) {
		}
		else if (ad_finalstate == G->VR_ATT_DAGGER_)
		{
			// if (ad_soundtype == 0) self.ad_blendsfx = ad_JUDGE_SFXSHEATH;
			if (ad_soundtype == 0.0f)
			{
				game::self ().set (&qfields::ad_blendsfx, G->VR_ATT_DAGGER_);
			}
			// self.ad_blendstart = $drawD1; self.ad_blenddir = -1; }
			game::self ().set (&qfields::ad_blendstart, 176.0f);
			game::self ().set (&qfields::ad_blenddir, -1.0f);
			// else if (ad_finalstate == ad_JUDGE_SWHAND) {
		}
		else if (ad_finalstate == G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
		{
			// if (ad_soundtype == 0) self.ad_blendsfx = ad_JUDGE_SFXSHEATH;
			if (ad_soundtype == 0.0f)
			{
				game::self ().set (&qfields::ad_blendsfx, G->VR_ATT_DAGGER_);
			}
			// self.ad_blendstart = $drawE1; self.ad_blenddir = -1; }
			game::self ().set (&qfields::ad_blendstart, 195.0f);
			game::self ().set (&qfields::ad_blenddir, -1.0f);
		}
		// self.ad_weaponstate = ad_finalstate;
	}
	game::self ().set (&qfields::ad_weaponstate, ad_finalstate);
	// ad_judge_movesword();
	qc::ad_judge_movesword ();
	// };
}

// ad/ad_mon_bossjudicator.qc:1571
void ad_Spawn_judgeMinFX (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Spawn_judgeMinFX);
	float t0;
	// self.lip = random() * 5;
	t0 = qbi::random () * 5.0f;
	self.set (&qfields::lip, t0);
	// if (self.lip < 1) self.noise = "misc/r_tele1.wav";
	if (self->lip < 1.0f)
	{
		self.set (&qfields::noise, qstr::misc_r_tele1_wav);
		// else if (self.lip < 2) self.noise = "misc/r_tele2.wav";
	}
	else if (self->lip < 2.0f)
	{
		self.set (&qfields::noise, qstr::misc_r_tele2_wav);
		// else if (self.lip < 3) self.noise = "misc/r_tele3.wav";
	}
	else if (self->lip < 3.0f)
	{
		self.set (&qfields::noise, qstr::misc_r_tele3_wav);
		// else if (self.lip < 4) self.noise = "misc/r_tele4.wav";
	}
	else if (self->lip < 4.0f)
	{
		self.set (&qfields::noise, qstr::misc_r_tele4_wav);
		// else self.noise = "misc/r_tele5.wav";
	}
	else
	{
		self.set (&qfields::noise, qstr::misc_r_tele5_wav);
		// sound (self, ad_CHAN_VOICE, self.noise, 1, ad_ATTN_NORM);
	}
	qc::sound (self, G->VR_ATT_DAGGER_, self->noise, 1.0f, G->TRUE_);
	// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte (ad_MSG_BROADCAST, ad_TE_TELEPORT);
	qc::WriteByte (to::everyoneLossy (), G->IID_WETSUIT_);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_x);
	qc::WriteCoord (to::everyoneLossy (), self->origin.x);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_y);
	qc::WriteCoord (to::everyoneLossy (), self->origin.y);
	// WriteCoord (ad_MSG_BROADCAST, self.origin_z);
	qc::WriteCoord (to::everyoneLossy (), self->origin.z);
	// };
}

// ad/ad_mon_bossjudicator.qc:1593
void ad_Fire_judgePlasma (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Fire_judgePlasma);
	glm::vec3 ad_org, ad_ovec, ad_rndvec, ad_destvec, v0;
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// ad_ovec = self.ad_attack_offset3 + (random() * self.ad_attack_offset4);
	v0 = self->ad_attack_offset3;
	F (OFS_RETURN) = qbi::random ();
	ad_ovec = v0 + (F (OFS_RETURN) * self->ad_attack_offset4);
	// ad_org = self.origin + ad_attack_vector(ad_ovec);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_ovec);
	// ad_rndvec = ad_vecrand(0,50,ad_TRUE);
	ad_rndvec = qc::ad_vecrand (0.0f, 50.0f, G->TRUE_);
	// ad_destvec = normalize(ad_rndvec);
	ad_destvec = qbi::normalize (ad_rndvec);
	// ad_launch_plasma(ad_org, ad_destvec, ad_CT_SUMMONLIGHT, ad_SPEED_REFLECTION);
	qc::ad_launch_plasma (self, ad_org, ad_destvec, G->ad_CT_SUMMONLIGHT, G->VR_TRAILER_CLEAN_RADIUS_);
	// };
}

// ad/ad_mon_bossjudicator.qc:1606
void ad_Spawn_judgeMin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Spawn_judgeMin);
	const Ent self = game::self ();
	float t0, t2;
	int t1;
	glm::vec3 v0;
	// ad_Fire_judgePlasma();
	qc::ad_Fire_judgePlasma (self);
	// self.lip = self.ad_attack_summon;
	self.set (&qfields::lip, self->ad_attack_summon);
	// while(self.lip > 0) {
	for (;;)
	{
		frame.loop ();
		if (!(self->lip > 0.0f))
			break;
		// self.ad_bossminchain.think = ad_Spawn_judgeMinFX;
		self->ad_bossminchain.set (&qfields::think, G->ad_Spawn_judgeMinFX);
		// self.ad_bossminchain.nextthink = time + 0.01 + random()*0.3;
		t0 = self->ad_bossminchain.bits ();
		t1 = QI (G->time + 0.00999999978f);
		t2 = qbi::random () * 0.300000012f;
		t1 = QI (QF (t1) + t2);
		Ent (QI (t0)).set (&qfields::nextthink, QF (t1));
		// self.pos1 = self.ad_bossminchain.origin;
		v0 = E (self->ad_bossminchain)->origin;
		self.set (&qfields::pos1, v0);
		// self.aflag = ad_find_minionspace(self.pos1);
		self.set (&qfields::aflag, qc::ad_find_minionspace (self->pos1));
		// if (self.aflag == ad_TRUE)
		if (self->aflag == G->TRUE_)
		{
			// ad_minion_gaunt(self.pos1, self.enemy, 0);
			qc::ad_minion_gaunt (self->pos1, self->enemy, 0.0f);
		}
		// self.ad_bossminchain = self.ad_bossminchain.ad_entchain;
		self.set (&qfields::ad_bossminchain, E (self->ad_bossminchain)->ad_entchain);
		// self.lip = self.lip - 1;
		self.set (&qfields::lip, self->lip - 1.0f);
	}
	// }
	// };
}

// ad/ad_mon_bossjudicator.qc:1630
void ad_Setup_judgeMin (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Setup_judgeMin);
	float t3;
	glm::vec3 ad_org, ad_ovec, v0;
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// ad_ovec = self.ad_attack_offset3 + (random() * self.ad_attack_offset4);
	v0 = self->ad_attack_offset3;
	F (OFS_RETURN) = qbi::random ();
	ad_ovec = v0 + (F (OFS_RETURN) * self->ad_attack_offset4);
	// ad_org = self.origin + ad_attack_vector(ad_ovec);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_ovec);
	// ad_particle_implode(ad_org, 20+random()*20, 75, 75, ad_PARTICLE_BURST_BLUE);
	t3 = qbi::random () * 20.0f;
	qc::ad_particle_implode (self, ad_org, 20.0f + t3, 75.0f, 75.0f, G->FL_CLIENT_);
	// ad_Fire_judgePlasma();
	qc::ad_Fire_judgePlasma (self);
	// self.lip = self.ad_attack_summon;
	self.set (&qfields::lip, self->ad_attack_summon);
	// while(self.lip > 0) {
	for (;;)
	{
		frame.loop ();
		if (!(self->lip > 0.0f))
			break;
		// self.pos1 = self.ad_bossminchain.origin - ad_org;
		v0 = E (self->ad_bossminchain)->origin - ad_org;
		self.set (&qfields::pos1, v0);
		// self.pos2 = ad_vecrand(0,50,ad_TRUE);
		self.set (&qfields::pos2, qc::ad_vecrand (0.0f, 50.0f, G->TRUE_));
		// self.ad_pos3 = normalize(self.pos1 + self.pos2);
		self.set (&qfields::ad_pos3, qbi::normalize (self->pos1 + self->pos2));
		// traceline(ad_org, ad_org + self.ad_pos3 * 600, ad_FALSE, self);
		bi::traceline (ad_org, ad_org + (self->ad_pos3 * 600.0f), G->cVR_OffHand, self);
		// WriteByte (ad_MSG_BROADCAST, ad_SVC_TEMPENTITY);
		qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
		// WriteByte (ad_MSG_BROADCAST, ad_TE_LIGHTNING2);
		qc::WriteByte (to::everyoneLossy (), G->QVR_HS_RIGHT_HIP_HOLSTER_);
		// WriteEntity (ad_MSG_BROADCAST, self.ad_bossminchain); WriteByte (ad_MSG_BROADCAST, 0);
		qc::WriteEntity (to::everyoneLossy (), self->ad_bossminchain);
		qc::WriteByte (to::everyoneLossy (), 0.0f);
		// WriteCoord (ad_MSG_BROADCAST, ad_org_x);
		qc::WriteCoord (to::everyoneLossy (), ad_org.x);
		// WriteCoord (ad_MSG_BROADCAST, ad_org_y);
		qc::WriteCoord (to::everyoneLossy (), ad_org.y);
		// WriteCoord (ad_MSG_BROADCAST, ad_org_z);
		qc::WriteCoord (to::everyoneLossy (), ad_org.z);
		// WriteCoord (ad_MSG_BROADCAST, trace_endpos_x);
		qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.x);
		// WriteCoord (ad_MSG_BROADCAST, trace_endpos_y);
		qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.y);
		// WriteCoord (ad_MSG_BROADCAST, trace_endpos_z);
		qc::WriteCoord (to::everyoneLossy (), G->trace_endpos.z);
		// if (random() < 0.5) {
		t3 = qbi::random () < 0.5f;
		if (QI (t3))
		{
			// if (random() < 0.5) sound (self.ad_bossminchain, ad_CHAN_BODY, "judge/elec_arch1.wav", 1, ad_ATTN_NORM);
			t3 = qbi::random () < 0.5f;
			if (QI (t3))
			{
				qc::sound (self->ad_bossminchain, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::judge_elec_arch1_wav, 1.0f, G->TRUE_);
				// else sound (self.ad_bossminchain, ad_CHAN_BODY, "judge/elec_arch2.wav", 1, ad_ATTN_NORM);
			}
			else
			{
				qc::sound (self->ad_bossminchain, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::judge_elec_arch2_wav, 1.0f, G->TRUE_);
				// self.ad_bossminchain = self.ad_bossminchain.ad_entchain;
			}
		}
		self.set (&qfields::ad_bossminchain, E (self->ad_bossminchain)->ad_entchain);
		// self.lip = self.lip - 1;
		self.set (&qfields::lip, self->lip - 1.0f);
	}
	// }
	// };
}

// ad/ad_mon_bossjudicator.qc:1679
void ad_judge_summonframe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_summonframe);
	float t0;
	int t1;
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS (G->self, fld::nextthink, 612514);
	QCPP_STOREP (t1, QI (G->time + 0.100000001f));
	// self.think = ad_judge_summonframe;
	game::self ().set (&qfields::think, G->ad_judge_summonframe);
	// self.ad_part_exitbusy = ad_TRUE;
	game::self ().set (&qfields::ad_part_exitbusy, G->TRUE_);
	// if (self.ad_walkframe < 4 || self.ad_walkframe > 9) ad_ai_face();
	t0 = E (G->self)->ad_walkframe < 4.0f;
	if (!QI (t0))
	{
		t1 = QI (E (G->self)->ad_walkframe > 9.0f);
	}
	if (t0 || QF (t1))
	{
		qc::ad_ai_face (game::self ());
	}
	// if (self.ad_walkframe >= 0 && self.ad_walkframe <= 3) {
	t0 = E (G->self)->ad_walkframe >= 0.0f;
	if (QI (t0))
	{
		t1 = QI (E (G->self)->ad_walkframe <= 3.0f);
	}
	if (t0 && QF (t1))
	{
		// self.frame = $summon1 + self.ad_walkframe;
		game::self ().set (&qfields::frame, 33.0f + E (G->self)->ad_walkframe);
		// if (self.ad_walkframe == 0)
		if (E (G->self)->ad_walkframe == 0.0f)
		{
			// sound (self, ad_CHAN_WEAPON, "judge/summon.wav", 1, ad_ATTN_NORM);
			qc::sound (G->self, G->TRUE_, qstr::judge_summon_wav, 1.0f, G->TRUE_);
		}
		// else if (self.ad_walkframe >= 4 && self.ad_walkframe <= 9) {
	}
	else
	{
		t0 = E (G->self)->ad_walkframe >= 4.0f;
		if (QI (t0))
		{
			t1 = QI (E (G->self)->ad_walkframe <= 9.0f);
		}
		if (t0 && QF (t1))
		{
			// self.frame = $summon1 + self.ad_walkframe;
			t1 = QCPP_ADDRESS (G->self, fld::frame, 612558);
			QCPP_STOREP (t1, QI (33.0f + E (G->self)->ad_walkframe));
			// if (self.ad_walkframe == 9 && self.ad_attack_count == 1) ad_Spawn_judgeMin();
			t0 = E (G->self)->ad_walkframe == 9.0f;
			if (QI (t0))
			{
				t1 = QI (E (G->self)->ad_attack_count == 1.0f);
			}
			if (t0 && QF (t1))
			{
				qc::ad_Spawn_judgeMin ();
				// else ad_Setup_judgeMin();
			}
			else
			{
				qc::ad_Setup_judgeMin (game::self ());
				// if (self.ad_walkframe > 8) {
			}
		}
	}
	if (E (G->self)->ad_walkframe > 8.0f)
	{
		// self.ad_attack_count = self.ad_attack_count - 1;
		game::self ().set (&qfields::ad_attack_count, E (G->self)->ad_attack_count - 1.0f);
		// if (self.ad_attack_count > 0) self.ad_walkframe = 3;
		if (E (G->self)->ad_attack_count > 0.0f)
		{
			game::self ().set (&qfields::ad_walkframe, 3.0f);
			// else self.frame = $summon1 + (13-self.ad_walkframe);
		}
		else
		{
			game::self ().set (&qfields::frame, 33.0f + (13.0f - E (G->self)->ad_walkframe));
			// self.ad_walkframe = self.ad_walkframe + 1;
		}
	}
	game::self ().set (&qfields::ad_walkframe, E (G->self)->ad_walkframe + 1.0f);
	// if (self.ad_walkframe > 13) {
	if (E (G->self)->ad_walkframe > 13.0f)
	{
		// self.ad_walkframe = 0;
		game::self ().set (&qfields::ad_walkframe, 0.0f);
		// ad_Resist_ChangeType(self, ad_FALSE);
		qc::ad_Resist_ChangeType (G->self, G->cVR_OffHand);
		// self.style = ad_JUDGE_PHASE2; // Fight mode
		game::self ().set (&qfields::style, G->VR_ATT_DAGGER_);
		// self.ad_part_exitbusy = ad_FALSE;
		game::self ().set (&qfields::ad_part_exitbusy, 0.0f);
		// self.ad_th_run();
		QCALLD (E (G->self)->ad_th_run);
	}
	// };
}

// ad/ad_mon_bossjudicator.qc:1727
void ad_judge_summon ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_summon);
	// if (self.ad_classtype == ad_CT_MONJUSTICE) {
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		// self.think = self.ad_th_run; return;
		game::self ().set (&qfields::think, E (G->self)->ad_th_run);
		return;
	}
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = ad_judge_summonframe;
	game::self ().set (&qfields::think, G->ad_judge_summonframe);
	// ad_Resist_ChangeType(self, ad_TRUE);
	qc::ad_Resist_ChangeType (G->self, G->TRUE_);
	// self.ad_attack_state = ad_AS_STRAIGHT;
	game::self ().set (&qfields::ad_attack_state, G->TRUE_);
	// self.lip = self.ad_attack_summon;
	game::self ().set (&qfields::lip, E (G->self)->ad_attack_summon);
	// while (self.lip > 0) {
	for (;;)
	{
		frame.loop ();
		if (!(E (G->self)->lip > 0.0f))
			break;
		// self.cnt = 4; // Try 4 times, no infinite loops
		game::self ().set (&qfields::cnt, 4.0f);
		// while (self.cnt > 0) {
		for (;;)
		{
			frame.loop ();
			if (!(E (G->self)->cnt > 0.0f))
				break;
			// self.pos2 = ad_vecrand(self.ad_bossminbase, self.ad_bossminrnd, ad_TRUE);
			QSETV (OFS_RETURN, qc::ad_vecrand (E (G->self)->ad_bossminbase, E (G->self)->ad_bossminrnd, G->TRUE_));
			QSETV3 (G->self, fld::pos2, 612639, QV (OFS_RETURN));
			// if (self.pos2_z < self.maxs_z) self.pos2_z = self.maxs_z;
			if (E (G->self)->pos2.z < E (G->self)->maxs.z)
			{
				QSETF (G->self, fld::pos2_z, 612646, E (G->self)->maxs.z);
			}
			// self.pos1 = self.origin + self.pos2;
			game::self ().set (&qfields::pos1, E (G->self)->origin + E (G->self)->pos2);
			// self.aflag = ad_find_minionspace(self.pos1);
			F (OFS_RETURN) = qc::ad_find_minionspace (E (G->self)->pos1);
			game::self ().set (&qfields::aflag, F (OFS_RETURN));
			// self.cnt = self.cnt - 1;
			game::self ().set (&qfields::cnt, E (G->self)->cnt - 1.0f);
			// if (self.aflag == ad_TRUE) self.cnt = -10;
			if (!(E (G->self)->aflag == G->TRUE_))
				continue;
			game::self ().set (&qfields::cnt, -10.0f);
		}
		// }
		// if (self.cnt == -10) self.ad_bossminchain.origin = self.pos1;
		if (E (G->self)->cnt == -10.0f)
		{
			Ent (E (G->self)->ad_bossminchain).set (&qfields::origin, E (G->self)->pos1);
			// else self.ad_bossminchain.origin = self.origin;
		}
		else
		{
			Ent (E (G->self)->ad_bossminchain).set (&qfields::origin, E (G->self)->origin);
			// self.ad_bossminchain = self.ad_bossminchain.ad_entchain;
		}
		game::self ().set (&qfields::ad_bossminchain, E (E (G->self)->ad_bossminchain)->ad_entchain);
		// self.lip = self.lip - 1;
		game::self ().set (&qfields::lip, E (G->self)->lip - 1.0f);
	}
	// }
	// self.ad_walkframe = 0; self.ad_attack_count = 2;
	game::self ().set (&qfields::ad_walkframe, 0.0f);
	game::self ().set (&qfields::ad_attack_count, 2.0f);
	// ad_judge_summonframe();
	qc::ad_judge_summonframe ();
	// };
}

// ad/ad_mon_bossjudicator.qc:1774
void ad_judge_painA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_painA1);
	// void() ad_judge_painA1 =[ $painA1, ad_judge_painA2 ] {};
	game::self ().state (63.0f, G->ad_judge_painA2);
}

// ad/ad_mon_bossjudicator.qc:1775
void ad_judge_painA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_painA2);
	// void() ad_judge_painA2 =[ $painA2, ad_judge_painA3 ] {};
	game::self ().state (64.0f, G->ad_judge_painA3);
}

// ad/ad_mon_bossjudicator.qc:1776
void ad_judge_painA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_painA3);
	// void() ad_judge_painA3 =[ $painA3, ad_judge_painA4 ] {};
	game::self ().state (65.0f, G->ad_judge_painA4);
}

// ad/ad_mon_bossjudicator.qc:1777
void ad_judge_painA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_painA4);
	// void() ad_judge_painA4 =[ $painA4, ad_judge_run ] {};
	game::self ().state (66.0f, G->ad_judge_run);
}

// ad/ad_mon_bossjudicator.qc:1781
void ad_judge_pain (Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_pain);
	float t0;
	int t1;
	// if (self.ad_classtype == ad_CT_MONJUSTICE) ad_justice_finish_attachment();
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		qc::ad_justice_finish_attachment (game::self ());
	}
	// if (self.ad_classtype == ad_CT_MONJUDGE) {
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		// if (ad_judge_WaveCheck() == ad_TRUE) {self.ad_th_summon(); return;}
		F (OFS_RETURN) = qc::ad_judge_WaveCheck ();
		if (F (OFS_RETURN) == G->TRUE_)
		{
			QCALLD (E (G->self)->ad_th_summon);
			return;
		}
		// ad_monster_pain_check(ad_attacker, ad_damage);
	}
	qc::ad_monster_pain_check (game::self (), ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E (G->self)->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_pain_sound.bits ())), 1.0f, G->TRUE_);
		// self.ad_pain_finished = time + 2;
		t1 = QCPP_ADDRESS (G->self, fld::ad_pain_finished, 612728);
		QCPP_STOREP (t1, QI (G->time + 2.0f));
		// if (self.ad_pain_check == 1 || self.ad_pain_check == 2)
		t0 = E (G->self)->ad_pain_check == 1.0f;
		if (!QI (t0))
		{
			t1 = QI (E (G->self)->ad_pain_check == 2.0f);
		}
		if (t0 || QF (t1))
		{
			// ad_judge_painA1 ();
			qc::ad_judge_painA1 ();
		}
		// };
	}
}

// ad/ad_mon_bossjudicator.qc:1807
void ad_judge_dieA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_dieA1);
	// void() ad_judge_dieA1 =[ $deathA1, ad_judge_dieA2 ] {};
	game::self ().state (112.0f, G->ad_judge_dieA2);
}

// ad/ad_mon_bossjudicator.qc:1808
void ad_judge_dieA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_dieA2);
	// void() ad_judge_dieA2 =[ $deathA2, ad_judge_dieA3 ] {ad_monster_check_gib();};
	game::self ().state (113.0f, G->ad_judge_dieA3);
	qc::ad_monster_check_gib ();
}

// ad/ad_mon_bossjudicator.qc:1809
void ad_judge_dieA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_dieA3);
	// void() ad_judge_dieA3 =[ $deathA3, ad_judge_dieA4 ] {ad_monster_check_gib();self.solid = ad_SOLID_NOT;};
	game::self ().state (114.0f, G->ad_judge_dieA4);
	qc::ad_monster_check_gib ();
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_bossjudicator.qc:1810
void ad_judge_dieA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_dieA4);
	// void() ad_judge_dieA4 =[ $deathA4, ad_judge_dieA5 ] {};
	game::self ().state (115.0f, G->ad_judge_dieA5);
}

// ad/ad_mon_bossjudicator.qc:1811
void ad_judge_dieA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_dieA5);
	// void() ad_judge_dieA5 =[ $deathA5, ad_judge_dieA6 ] {};
	game::self ().state (116.0f, G->ad_judge_dieA6);
}

// ad/ad_mon_bossjudicator.qc:1812
void ad_judge_dieA6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_dieA6);
	// void() ad_judge_dieA6 =[ $deathA6, ad_judge_dieA7 ] {
	self.state (117.0f, G->ad_judge_dieA7);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_METALA, 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, Str (G->ad_GIB_SOUND_METALA), 1.0f, G->TRUE_);
}

// ad/ad_mon_bossjudicator.qc:1814
void ad_judge_dieA7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_dieA7);
	// void() ad_judge_dieA7 =[ $deathA7, ad_judge_dieA8 ] {};
	game::self ().state (118.0f, G->ad_judge_dieA8);
}

// ad/ad_mon_bossjudicator.qc:1815
void ad_judge_dieA8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_dieA8);
	// void() ad_judge_dieA8 =[ $deathA8, ad_judge_dieA9 ] {};
	game::self ().state (119.0f, G->ad_judge_dieA9);
}

// ad/ad_mon_bossjudicator.qc:1816
void ad_judge_dieA9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_dieA9);
	// void() ad_judge_dieA9 =[ $deathA9, ad_judge_dieA10 ] {ad_monster_death_postcheck();};
	self.state (120.0f, G->ad_judge_dieA10);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_bossjudicator.qc:1817
void ad_judge_dieA10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_dieA10);
	// void() ad_judge_dieA10 =[ $deathA10, ad_judge_dieA10 ] {ad_monster_deadbody_check();};
	self.state (121.0f, G->ad_judge_dieA10);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_bossjudicator.qc:1820
void ad_judge_dieB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_dieB1);
	// void() ad_judge_dieB1 =[ $deathB1, ad_judge_dieB2 ] {};
	game::self ().state (103.0f, G->ad_judge_dieB2);
}

// ad/ad_mon_bossjudicator.qc:1821
void ad_judge_dieB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_dieB2);
	// void() ad_judge_dieB2 =[ $deathB2, ad_judge_dieB3 ] {ad_monster_check_gib();};
	game::self ().state (104.0f, G->ad_judge_dieB3);
	qc::ad_monster_check_gib ();
}

// ad/ad_mon_bossjudicator.qc:1822
void ad_judge_dieB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_dieB3);
	// void() ad_judge_dieB3 =[ $deathB3, ad_judge_dieB4 ] {ad_monster_check_gib();self.solid = ad_SOLID_NOT;};
	game::self ().state (105.0f, G->ad_judge_dieB4);
	qc::ad_monster_check_gib ();
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_bossjudicator.qc:1823
void ad_judge_dieB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_dieB4);
	// void() ad_judge_dieB4 =[ $deathB4, ad_judge_dieB5 ] {};
	game::self ().state (106.0f, G->ad_judge_dieB5);
}

// ad/ad_mon_bossjudicator.qc:1824
void ad_judge_dieB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_dieB5);
	// void() ad_judge_dieB5 =[ $deathB5, ad_judge_dieB6 ] {};
	game::self ().state (107.0f, G->ad_judge_dieB6);
}

// ad/ad_mon_bossjudicator.qc:1825
void ad_judge_dieB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_dieB6);
	// void() ad_judge_dieB6 =[ $deathB6, ad_judge_dieB7 ] {};
	game::self ().state (108.0f, G->ad_judge_dieB7);
}

// ad/ad_mon_bossjudicator.qc:1826
void ad_judge_dieB7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_dieB7);
	// void() ad_judge_dieB7 =[ $deathB7, ad_judge_dieB8 ] {
	self.state (109.0f, G->ad_judge_dieB8);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_METALA, 1, ad_ATTN_NORM);};
	qc::sound (self, G->TRUE_, Str (G->ad_GIB_SOUND_METALA), 1.0f, G->TRUE_);
}

// ad/ad_mon_bossjudicator.qc:1828
void ad_judge_dieB8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_dieB8);
	// void() ad_judge_dieB8 =[ $deathB8, ad_judge_dieB9 ] {ad_monster_death_postcheck();};
	self.state (110.0f, G->ad_judge_dieB9);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_bossjudicator.qc:1829
void ad_judge_dieB9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_dieB9);
	// void() ad_judge_dieB9 =[ $deathB9, ad_judge_dieB9 ] {ad_monster_deadbody_check();};
	self.state (111.0f, G->ad_judge_dieB9);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_bossjudicator.qc:1833
void ad_judge_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_die);
	int t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// self.state = ad_JUDGE_DEAD; // Finally Judge Dead!
	game::self ().set (&qfields::state, G->IID_V_SPHERE_);
	// self.effects = 0;   // Remove effects on death
	game::self ().set (&qfields::effects, 0.0f);
	// if (self.ad_classtype == ad_CT_MONJUSTICE) {
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		// ad_justice_finish_attachment();
		qc::ad_justice_finish_attachment (game::self ());
		// ad_justice_remove_attachment();
		qc::ad_justice_remove_attachment (game::self ());
	}
	// if (self.ad_classtype == ad_CT_MONJUDGE) {
	if (E (G->self)->ad_classtype == G->ad_CT_MONJUDGE)
	{
		// if (self.ad_message2 != "") ad_trigger_strs(self.ad_message2,self);
		if (QI (QCPP_SNE (E (G->self)->ad_message2, qstr::empty)))
		{
			qc::ad_trigger_strs (Str (QI (E (G->self)->ad_message2.bits ())), G->self);
		}
		// if (!self.ad_gibbed) {
	}
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_judge_dieA1 ();
		t0 = QI (qbi::random () > 0.5f);
		if (t0)
		{
			qc::ad_judge_dieA1 ();
			// };
			return;
		}
		// else ad_judge_dieB1 ();
		qc::ad_judge_dieB1 ();
	}
	// };
}

// ad/ad_mon_bossjudicator.qc:1864
float ad_judge_minionsetup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_minionsetup);
	int ad_min_prev, ad_min_first;
	// self.lip = self.ad_attack_summon;
	self.set (&qfields::lip, self->ad_attack_summon);
	// ad_min_prev = ad_min_first = world;
	ad_min_first = G->world.ofs ();
	ad_min_prev = G->world.ofs ();
	// while(self.lip > 0) {
	for (;;)
	{
		frame.loop ();
		if (!(self->lip > 0.0f))
			break;
		// ad_newmis = spawn();
		G->ad_newmis = Ent (bi::spawn ().ofs ());
		// ad_newmis.origin = self.origin;
		G->ad_newmis.set (&qfields::origin, self->origin);
		// ad_newmis.owner = self;
		G->ad_newmis.set (&qfields::owner, self);
		// if (!ad_min_first) ad_min_first = ad_newmis;
		if (!ad_min_first)
		{
			ad_min_first = G->ad_newmis.ofs ();
		}
		// if (!ad_min_prev) ad_min_prev = ad_newmis;
		if (!ad_min_prev)
		{
			ad_min_prev = G->ad_newmis.ofs ();
			// else {
			// ad_min_prev.ad_entchain = ad_newmis;
		}
		else
		{
			Ent (ad_min_prev).set (&qfields::ad_entchain, G->ad_newmis);
			// ad_min_prev = ad_newmis;
			ad_min_prev = G->ad_newmis.ofs ();
			// self.lip = self.lip - 1;
		}
		self.set (&qfields::lip, self->lip - 1.0f);
	}
	// }
	// if (ad_min_first) {
	if (ad_min_first)
	{
		// ad_newmis.ad_entchain = ad_min_first;
		G->ad_newmis.set (&qfields::ad_entchain, Ent (ad_min_first));
		// self.ad_bossminchain = ad_min_first;
		self.set (&qfields::ad_bossminchain, Ent (ad_min_first));
		// return ad_FALSE;
		return 0.0f;
	}
	// else return ad_TRUE;
	return G->TRUE_;
}

// ad/ad_mon_bossjudicator.qc:1899
void ad_judge_spawntether (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_spawntether);
	// self.ad_movelast = spawn();
	self.set (&qfields::ad_movelast, bi::spawn ());
	// self.ad_movelast.owner = self;
	self->ad_movelast.set (&qfields::owner, self);
	// self.ad_movelast.ad_classtype = ad_CT_TETHERENT;
	self->ad_movelast.set (&qfields::ad_classtype, G->ad_CT_TETHERENT);
	// self.ad_movelast.movetype = ad_MOVETYPE_NONE;
	self->ad_movelast.set (&qfields::movetype, 0.0f);
	// self.ad_movelast.solid = ad_SOLID_NOT;
	self->ad_movelast.set (&qfields::solid, 0.0f);
	// self.ad_movelast.origin = self.origin;
	self->ad_movelast.set (&qfields::origin, self->origin);
	// setsize (self.ad_movelast, ad_VEC_ORIGIN, ad_VEC_ORIGIN);
	bi::setsize (self->ad_movelast, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// };
}

// ad/ad_mon_bossjudicator.qc:1914
void ad_judge_readyframe (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_readyframe);
	// self.takedamage = ad_DAMAGE_AIM; // Can take damage
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.style = ad_JUDGE_PHASE2;  // Time to fight!
	self.set (&qfields::style, G->VR_ATT_DAGGER_);
	// ad_Resist_ChangeType(self,ad_FALSE); // restore resistance
	qc::ad_Resist_ChangeType (self, G->cVR_OffHand);
	// ad_monster_targets();
	qc::ad_monster_targets (self);
	// };
}

// ad/ad_mon_bossjudicator.qc:1931
void ad_judge_awake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_judge_awake);
	const Ent self = game::self ();
	float t0;
	// if (self.ad_classtype == ad_CT_MONJUSTICE) return;
	if (self->ad_classtype == G->ad_CT_MONJUSTICE)
	{
		return;
	}
	// self.use = ad_SUB_Null;   // No more triggers
	self.set (&qfields::use, G->ad_SUB_Null);
	// self.style = ad_JUDGE_PHASE1;  // Bursting intro sequence
	self.set (&qfields::style, G->TRUE_);
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	self.set (&qfields::flags, G->FL_MONSTER_);
	// self.frame = $stand1; self.skin = self.ad_exactskin;
	self.set (&qfields::frame, 79.0f);
	self.set (&qfields::skin, self->ad_exactskin);
	// ad_monster_bbox();     // Setup bounding box
	qc::ad_monster_bbox (self);
	// self.takedamage = ad_DAMAGE_NO; // Still immune to damage
	self.set (&qfields::takedamage, 0.0f);
	// self.yaw_speed = 20;   // Average Speed
	self.set (&qfields::yaw_speed, 20.0f);
	// self.velocity = '0 0 0';  // Make sure stationary
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.ad_walkframe = 0;    // reset for animation
	self.set (&qfields::ad_walkframe, 0.0f);
	// self.ad_attack_summon = ad_skill + 1; // Total amount of minions
	self.set (&qfields::ad_attack_summon, G->ad_skill + 1.0f);
	// if (self.ad_tetherrange < 32) self.ad_tetherrange = ad_MONAI_MAXJUDGE;
	if (self->ad_tetherrange < 32.0f)
	{
		self.set (&qfields::ad_tetherrange, G->VR_SHOVE_FRICTION_);
	}
	// if (self.ad_bossminbase <= 64) self.ad_bossminbase = ad_MONAI_BOSS_SUMDIST;
	if (self->ad_bossminbase <= 64.0f)
	{
		self.set (&qfields::ad_bossminbase, G->VR_HANDGUARD_MAIN_);
	}
	// if (self.ad_bossminrnd <= 64) self.ad_bossminrnd = ad_MONAI_BOSS_SUMRND;
	if (self->ad_bossminrnd <= 64.0f)
	{
		self.set (&qfields::ad_bossminrnd, G->VR_HANDGUARD_MAIN_);
	}
	// if (self.ad_attack_summon > 3) self.ad_attack_summon = 3;
	if (self->ad_attack_summon > 3.0f)
	{
		self.set (&qfields::ad_attack_summon, 3.0f);
	}
	// if (ad_judge_minionsetup()) {
	t0 = qc::ad_judge_minionsetup (self) != 0.0f;
	if (QI (t0))
	{
		// dprint("\b[JUDGE]\b Cannot create minion chain!\n");
		bi::dprint (qstr::cannot_create_minion_chain_nl);
		// ad_spawn_marker(self.origin+'0 0 32', ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->origin + glm::vec3 (0.0f, 0.0f, 32.0f), G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide (G->self);
		// return;
		return;
	}
	// if (self.ad_tethertarget == "") {
	if (QCPP_SEQ (self->ad_tethertarget, qstr::empty))
	{
		// dprint("\b[JUDGE]\b Generated tetherpoint!\n");
		bi::dprint (qstr::generated_tetherpoint_nl);
		// ad_judge_spawntether();
		qc::ad_judge_spawntether (self);
		// else self.ad_movelast = find(world,targetname,self.ad_tethertarget);
	}
	else
	{
		self.set (&qfields::ad_movelast, bi::find (G->world, fld::targetname, self->ad_tethertarget));
		// if (!self.ad_movelast) {
	}
	if (!self->ad_movelast)
	{
		// dprint("\b[JUDGE]\b Tether target not found!\n");
		bi::dprint (qstr::tether_target_not_found_nl);
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->origin, G->cVR_OffHand);
		// ad_entity_hide(self);
		qc::ad_entity_hide (G->self);
		// return;
		return;
	}
	// ad_spawn_marker(self.ad_movelast.origin+'0 0 8', ad_SPNMARK_RED);
	qc::ad_spawn_marker (E (self->ad_movelast)->origin + glm::vec3 (0.0f, 0.0f, 8.0f), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if (self.ad_nospawndamage == 0)
	if (self->ad_nospawndamage == 0.0f)
	{
		// ad_spawn_tdeath(self.origin, self);
		qc::ad_spawn_tdeath (self->origin, G->self);
	}
	// if (!(self.spawnflags & ad_MON_SPAWN_NOGFX))
	if (!QI ((float)((int)self->spawnflags & (int)G->FL_MONSTER_)))
	{
		// ad_spawn_tfog(self.origin);
		qc::ad_spawn_tfog (self->origin);
	}
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, self.mdl);     // Setup model
	bi::setmodel (G->self, self->mdl);
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs); // Restore BB size
	bi::setsize (G->self, self->ad_bbmins, self->ad_bbmaxs);
	// if (self.ad_delaymonstercount) {
	if (self->ad_delaymonstercount != 0.0f)
	{
		// self.ad_nomonstercount = self.ad_delaymonstercount = 0;
		self.set (&qfields::ad_delaymonstercount, 0.0f);
		self.set (&qfields::ad_nomonstercount, 0.0f);
		// total_monsters = total_monsters + 1;
		G->total_monsters = G->total_monsters + 1.0f;
		// ad_update_hud_totals(ad_HUD_MONSTERS);
		qc::ad_update_hud_totals (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// ad_Resist_Save(self);    // Save for Later
	qc::ad_Resist_Save (G->self);
	// ad_Resist_ChangeType(self,ad_TRUE); // resist everything
	qc::ad_Resist_ChangeType (G->self, G->TRUE_);
	// self.deadflag = ad_DEAD_NO;
	self.set (&qfields::deadflag, 0.0f);
	// self.ad_liquidbase = self.ad_liquidcheck = 0;
	self.set (&qfields::ad_liquidcheck, 0.0f);
	self.set (&qfields::ad_liquidbase, 0.0f);
	// self.ad_dmgcombined = self.ad_dmgtimeframe = 0;
	self.set (&qfields::ad_dmgtimeframe, 0.0f);
	self.set (&qfields::ad_dmgcombined, 0.0f);
	// if (self.ad_bosswave < 1) self.ad_bosswavetotal = 4;
	if (self->ad_bosswave < 1.0f)
	{
		self.set (&qfields::ad_bosswavetotal, 4.0f);
		// else self.ad_bosswavetotal = self.ad_bosswave;
	}
	else
	{
		self.set (&qfields::ad_bosswavetotal, self->ad_bosswave);
		// self.ad_bosswave = 1;
	}
	self.set (&qfields::ad_bosswave, 1.0f);
	// if (self.ad_bosswaveqty < 1) self.ad_bosswaveqty = 500;
	if (self->ad_bosswaveqty < 1.0f)
	{
		self.set (&qfields::ad_bosswaveqty, 500.0f);
	}
	// self.max_health = self.ad_bosswavetotal * self.ad_bosswaveqty;
	t0 = self->ad_bosswavetotal * self->ad_bosswaveqty;
	self.set (&qfields::max_health, t0);
	// ad_judge_WaveSetupHP();
	qc::ad_judge_WaveSetupHP (self);
	// self.ad_pain_finished = time + 3;  // Make pain go away
	self.set (&qfields::ad_pain_finished, G->time + 3.0f);
	// self.ad_attack_finished = time + 2; // Reset attack system
	self.set (&qfields::ad_attack_finished, G->time + 2.0f);
	// self.enemy = self.goalentity = self.ad_movetarget = world;
	self.set (&qfields::ad_movetarget, G->world);
	self.set (&qfields::goalentity, G->world);
	self.set (&qfields::enemy, G->world);
	// if (self.message != "") {
	if (QI (QCPP_SNE (self->message, qstr::empty)))
	{
		// ad_trigger_strs(self.message, self);
		qc::ad_trigger_strs (self->message, G->self);
		// self.message = "";
		self.set (&qfields::message, qstr::empty);
	}
	// self.ad_message2 = self.target;
	self.set (&qfields::ad_message2, self->target);
	// self.target = self.ad_target2 = self.ad_deathtarget = "";
	self.set (&qfields::ad_deathtarget, qstr::empty);
	self.set (&qfields::ad_target2, qstr::empty);
	self.set (&qfields::target, qstr::empty);
	// ad_judge_readyframe();
	qc::ad_judge_readyframe (self);
	// };
}

// ad/ad_mon_bossjudicator.qc:2045
void ad_monster_judicator (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_judicator);
	float t0, t1;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_judge.mdl";   // Judicator Knight
	self.set (&qfields::mdl, qstr::progs_mon_judge_mdl);
	// self.ad_headmdl = "progs/h_judge.mdl";   // Bloody head
	self.set (&qfields::ad_headmdl, qstr::progs_h_judge_mdl);
	// self.ad_gib1mdl = "progs/w_judgesword.mdl"; // Broken sword
	self.set (&qfields::ad_gib1mdl, qstr::progs_w_judgesword_mdl);
	// self.ad_gib2mdl = "progs/gib_judgeboot.mdl"; // Boot lying down
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_judgeboot_mdl);
	// self.ad_gib3mdl = "progs/gib_judgeshould.mdl"; // Shoulder pad
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_judgeshould_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (self->ad_gib3mdl);
	// self.ad_gib1sound = ad_GIB_IMPACT_METALA;
	self.set (&qfields::ad_gib1sound, G->IID_ANTIGRAV_);
	// self.ad_idle_sound = "judge/idle1.wav";
	self.set (&qfields::ad_idle_sound, qstr::judge_idle1_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_model (ad_MODEL_PROJ_RINGSHOCK);
	bi::precache_model (Str (G->ad_MODEL_PROJ_RINGSHOCK));
	// precache_sound ("judge/smash_roar.wav");
	bi::precache_sound (qstr::judge_smash_roar_wav);
	// precache_sound ("judge/smash_ground.wav");
	bi::precache_sound (qstr::judge_smash_ground_wav);
	// precache_sound ("judge/smash_hit.wav");
	bi::precache_sound (qstr::judge_smash_hit_wav);
	// precache_sound ("judge/smash_hitheavy.wav");
	bi::precache_sound (qstr::judge_smash_hitheavy_wav);
	// if (self.spawnflags & ad_MON_JUDGE_BLUE) self.skin = 1;
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		self.set (&qfields::skin, 1.0f);
		// else self.skin = 0;
	}
	else
	{
		self.set (&qfields::skin, 0.0f);
		// ad_PreCache_Flame();
	}
	qc::ad_PreCache_Flame ();
	// precache_model (ad_MODEL_PROJ_JUDGER);
	bi::precache_model (Str (G->ad_MODEL_PROJ_JUDGER));
	// precache_sound ("judge/magic_attack.wav");
	bi::precache_sound (qstr::judge_magic_attack_wav);
	// precache_sound ("judge/magic_fire.wav");
	bi::precache_sound (qstr::judge_magic_fire_wav);
	// precache_sound ("judge/magic_hit.wav");
	bi::precache_sound (qstr::judge_magic_hit_wav);
	// precache_sound ("judge/flame_attack.wav");
	bi::precache_sound (qstr::judge_flame_attack_wav);
	// precache_sound ("judge/leap1.wav");
	bi::precache_sound (qstr::judge_leap1_wav);
	// self.ad_sight_sound = "judge/sight1.wav";
	self.set (&qfields::ad_sight_sound, qstr::judge_sight1_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.ad_pain_sound = "judge/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::judge_pain1_wav);
	// self.ad_death_sound = "judge/death1.wav";
	self.set (&qfields::ad_death_sound, qstr::judge_death1_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (self->ad_death_sound);
	// precache_sound ("judge/elec_arch1.wav");
	bi::precache_sound (qstr::judge_elec_arch1_wav);
	// precache_sound ("judge/elec_arch2.wav");
	bi::precache_sound (qstr::judge_elec_arch2_wav);
	// precache_sound ("judge/summon.wav");
	bi::precache_sound (qstr::judge_summon_wav);
	// precache_sound ("judge/sword_draw.wav");
	bi::precache_sound (qstr::judge_sword_draw_wav);
	// precache_sound ("judge/sword_sheath.wav");
	bi::precache_sound (qstr::judge_sword_sheath_wav);
	// precache_sound ("weapons/sword1a.wav");
	bi::precache_sound (qstr::weapons_sword1a_wav);
	// precache_sound ("weapons/sword1b.wav");
	bi::precache_sound (qstr::weapons_sword1b_wav);
	// precache_sound ("weapons/sword2a.wav");
	bi::precache_sound (qstr::weapons_sword2a_wav);
	// precache_sound ("weapons/sword2b.wav");
	bi::precache_sound (qstr::weapons_sword2b_wav);
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_XMASSIVE;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->IID_EMPATHY_SHIELDS_);
	}
	// self.ad_gibhealth = -60;
	self.set (&qfields::ad_gibhealth, -60.0f);
	// self.ad_gibbed = ad_FALSE;    // Starts complete
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 400;    // Really low chance of pain
	self.set (&qfields::ad_pain_flinch, 400.0f);
	// self.ad_pain_longanim = ad_FALSE;   // No axe advantage
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_pain_timeout = 2;    // High pain level
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// if (self.ad_infightextra <= 0) self.ad_infightextra = 4; // High infighting damage
	if (self->ad_infightextra <= 0.0f)
	{
		self.set (&qfields::ad_infightextra, 4.0f);
	}
	// self.ad_steptype = ad_FS_TYPELARGE;  // Giant feet
	self.set (&qfields::ad_steptype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.ad_poisonous = ad_FALSE;    // No Poison version
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_no_liquiddmg = ad_TRUE;   // Immune to slime/lava
	self.set (&qfields::ad_no_liquiddmg, G->TRUE_);
	// self.style = ad_JUDGE_PHASE0;   // No waves setup
	self.set (&qfields::style, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// self.state = ad_JUDGE_STAND;   // Default state
	self.set (&qfields::state, G->TRUE_);
	// self.ad_weaponstate = ad_JUDGE_SWSHOULDER;// Default sword position
	self.set (&qfields::ad_weaponstate, G->VR_ATT_DAGGER_);
	// self.ad_attack_switch = ad_FALSE;   // Avoid idleD if patrolling
	self.set (&qfields::ad_attack_switch, 0.0f);
	// self.ad_move_altwalk = ad_FALSE;   // No alternative walk
	self.set (&qfields::ad_move_altwalk, 0.0f);
	// self.ad_attack_active = ad_FALSE;   // Not started combat yet
	self.set (&qfields::ad_attack_active, 0.0f);
	// self.ad_meleerange = ad_MONAI_CLOSEJUDGE; // swing/smash range
	self.set (&qfields::ad_meleerange, G->VR_SHOVE_MINSPEED_);
	// self.ad_meleecontact = ad_FALSE;   // Smash contact sound
	self.set (&qfields::ad_meleecontact, 0.0f);
	// self.ad_meleeoffset = '24 0 32';  // Arrow spawn height
	self.set (&qfields::ad_meleeoffset, glm::vec3 (24.0f, 0.0f, 32.0f));
	// self.ad_attack_offset = '32 0 -16'; // Firewall ground explosion
	self.set (&qfields::ad_attack_offset, glm::vec3 (32.0f, 0.0f, -16.0f));
	// self.ad_attack_offset2 = '48 0 0';  // Fireline starting point
	self.set (&qfields::ad_attack_offset2, glm::vec3 (48.0f, 0.0f, 0.0f));
	// self.ad_attack_offset3 = '24 8 112'; // Hilt of summon sword
	self.set (&qfields::ad_attack_offset3, glm::vec3 (24.0f, 8.0f, 112.0f));
	// self.ad_attack_offset4 = '-16 -12 32'; // Movement vector along sword
	self.set (&qfields::ad_attack_offset4, glm::vec3 (-16.0f, -12.0f, 32.0f));
	// self.ad_deathstring = " was judged unworthy by The Judicator\n";
	self.set (&qfields::ad_deathstring, qstr::was_judged_unworthy_by_the_judicator);
	// self.ad_attack_count = self.ad_attack_timer = 0;
	self.set (&qfields::ad_attack_timer, 0.0f);
	self.set (&qfields::ad_attack_count, 0.0f);
	// self.ad_part_exitpuff = self.ad_part_exitsound = ad_TRUE;
	self.set (&qfields::ad_part_exitsound, G->TRUE_);
	self.set (&qfields::ad_part_exitpuff, G->TRUE_);
	// self.ad_part_exitfade = self.ad_part_exitbusy = ad_FALSE;
	self.set (&qfields::ad_part_exitbusy, 0.0f);
	self.set (&qfields::ad_part_exitfade, 0.0f);
	// if (self.ad_proj_trqty <= 1) self.ad_proj_trqty = 32;
	if (self->ad_proj_trqty <= 1.0f)
	{
		self.set (&qfields::ad_proj_trqty, 32.0f);
	}
	// if (self.ad_proj_trdist <= 1) self.ad_proj_trdist = 32;
	if (self->ad_proj_trdist <= 1.0f)
	{
		self.set (&qfields::ad_proj_trdist, 32.0f);
	}
	// if (self.ad_proj_limit > ad_PROJ_MAXLIMIT) self.ad_proj_limit = ad_PROJ_MAXLIMIT;
	if (self->ad_proj_limit > G->FL_MONSTER_)
	{
		self.set (&qfields::ad_proj_limit, G->FL_MONSTER_);
	}
	// if (ad_CheckZeroVector(self.ad_proj_attqty)) self.ad_proj_attqty = '3 2 7';
	t0 = qc::ad_CheckZeroVector (self->ad_proj_attqty) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::ad_proj_attqty, glm::vec3 (3.0f, 2.0f, 7.0f));
	}
	// if (ad_CheckZeroVector(self.ad_jumpdist)) self.ad_jumpdist = '450 0 225';
	t0 = qc::ad_CheckZeroVector (self->ad_jumpdist) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::ad_jumpdist, glm::vec3 (450.0f, 0.0f, 225.0f));
	}
	// if (self.ad_jumprange_x <= 0) self.ad_jumprange_x = ad_MONAI_JUMPJUDGENEAR;
	if (self->ad_jumprange.x <= 0.0f)
	{
		QSETF (self, fld::ad_jumprange_x, 613282, G->MAX_CHARMER_DISTANCE_);
	}
	// if (self.ad_jumprange_y <= self.ad_jumprange_x) self.ad_jumprange_y = ad_MONAI_JUMPJUDGEFAR;
	t1 = self->ad_jumprange.x;
	if (self->ad_jumprange.y <= t1)
	{
		QSETF (self, fld::ad_jumprange_y, 613288, G->VR_GRENSHOT_KNOCK_MIN_);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0.75;
	self.set (&qfields::ad_resist_cells, 0.75f);
	self.set (&qfields::ad_resist_rockets, 0.75f);
	// self.ad_reflectlightning = ad_TRUE; // Reflect lightning strikes
	self.set (&qfields::ad_reflectlightning, G->TRUE_);
	// self.ad_reflectplasma = ad_TRUE;  // Reflect plasma projectiles
	self.set (&qfields::ad_reflectplasma, G->TRUE_);
	// self.ad_th_checkattack = ad_JudgeCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_JudgeCheckAttack);
	// self.ad_th_stand = ad_judge_stand;
	self.set (&qfields::ad_th_stand, G->ad_judge_stand);
	// self.ad_th_walk = ad_judge_walk;
	self.set (&qfields::ad_th_walk, G->ad_judge_walk);
	// self.ad_th_run = ad_judge_run;
	self.set (&qfields::ad_th_run, G->ad_judge_run);
	// self.ad_th_melee = ad_judge_melee;
	self.set (&qfields::ad_th_melee, G->ad_judge_melee);
	// self.ad_th_charge = ad_SUB_Null;
	self.set (&qfields::ad_th_charge, G->ad_SUB_Null);
	// self.ad_th_missile = ad_judge_range;
	self.set (&qfields::ad_th_missile, G->ad_judge_range);
	// self.ad_th_jump = ad_judge_jump;
	self.set (&qfields::ad_th_jump, G->ad_judge_jump);
	// self.ad_th_jumpexit = ad_judge_jump6;
	self.set (&qfields::ad_th_jumpexit, G->ad_judge_jump6);
	// self.ad_th_summon = ad_judge_summon;
	self.set (&qfields::ad_th_summon, G->ad_judge_summon);
	// self.ad_th_pain = ad_judge_pain;
	self.set (&qfields::ad_th_pain, G->ad_judge_pain);
	// self.ad_th_die = ad_judge_die;
	self.set (&qfields::ad_th_die, G->ad_judge_die);
	// self.ad_classtype = ad_CT_MONJUDGE;
	self.set (&qfields::ad_classtype, G->ad_CT_MONJUDGE);
	// self.ad_classgroup = ad_CG_DCAPTAIN;
	self.set (&qfields::ad_classgroup, G->ad_CG_DCAPTAIN);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// self.health = self.max_health = ad_MEGADEATH;
	self.set (&qfields::max_health, G->ad_MEGADEATH);
	self.set (&qfields::health, G->ad_MEGADEATH);
	// self.ad_pain_finished = ad_LARGE_TIMER;
	self.set (&qfields::ad_pain_finished, G->ad_LARGE_TIMER);
	// self.takedamage = ad_DAMAGE_NO; // Immune to damage
	self.set (&qfields::takedamage, 0.0f);
	// self.flags = ad_FL_MONSTER;  // Reset flag (no user settings)
	self.set (&qfields::flags, G->FL_MONSTER_);
	// self.ad_bossflag = ad_TRUE;   // Boss flag (like FL_MONSTER)
	self.set (&qfields::ad_bossflag, G->TRUE_);
	// self.ad_reflectaxe = ad_TRUE;   // Prevent axe damage
	self.set (&qfields::ad_reflectaxe, G->TRUE_);
	// ad_setup_passivestate_boss(self);
	qc::ad_setup_passivestate_boss (self);
	// if (self.targetname == "") {
	if (QCPP_SEQ (self->targetname, qstr::empty))
	{
		// dprint("\b[JUDGE]\b Missing targetname name!\n");
		bi::dprint (qstr::missing_targetname_name_nl);
		// ad_spawn_marker(self.origin, ad_SPNMARK_YELLOW);
		qc::ad_spawn_marker (self->origin, G->cVR_OffHand);
		// return;
		return;
	}
	// if (self.ad_tethertarget == "") {
	if (QCPP_SEQ (self->ad_tethertarget, qstr::empty))
	{
		// dprint("\b[JUDGE]\b Missing tether target!\n");
		bi::dprint (qstr::missing_tether_target_nl);
	}
	// if (self.ad_nomonstercount > 0 || self.ad_delaymonstercount > 0) {
	if (self->ad_nomonstercount > 0.0f || self->ad_delaymonstercount > 0.0f)
	{
		// if (world.ad_no_moncountdevmsg <= 0) {
		if (E (G->world)->ad_no_moncountdevmsg <= 0.0f)
		{
			// dprint("\b[JUDGE]\b ("); dprint(self.targetname);
			// dprint(") - no monster count\n");
			game::dprint (qstr::dot_dot_dot_dot_dot_dot, self->targetname, qstr::no_monster_count_nl);
		}
		// else total_monsters = total_monsters + 1;
	}
	else
	{
		G->total_monsters = G->total_monsters + 1.0f;
		// self.frame = 0; self.ad_exactskin = self.skin;
	}
	self.set (&qfields::frame, 0.0f);
	self.set (&qfields::ad_exactskin, self->skin);
	// ad_monster_devmarker(self);
	qc::ad_monster_devmarker (self);
	// self.use = ad_judge_awake;
	self.set (&qfields::use, G->ad_judge_awake);
	// };
}

// ad/ad_mon_bossjudicator.qc:2229
void ad_monster_justice ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_justice);
	const Ent self = game::self ();
	int t0;
	// self.mdl = "progs/mon_justice.mdl";    // Justice Knight
	self.set (&qfields::mdl, qstr::progs_mon_justice_mdl);
	// self.ad_headmdl = "progs/h_justice.mdl";   // Bloody head
	self.set (&qfields::ad_headmdl, qstr::progs_h_justice_mdl);
	// self.ad_gib1mdl = "progs/w_justicesword.mdl";  // Broken sword
	self.set (&qfields::ad_gib1mdl, qstr::progs_w_justicesword_mdl);
	// self.ad_gib2mdl = "progs/gib_justiceboot.mdl";  // Boot lying down
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_justiceboot_mdl);
	// self.ad_gib3mdl = "progs/gib_justiceshould.mdl"; // Shoulder pad
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_justiceshould_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (self->ad_gib3mdl);
	// self.ad_gib1sound = ad_GIB_IMPACT_METALA;
	self.set (&qfields::ad_gib1sound, G->IID_ANTIGRAV_);
	// self.ad_idle_sound = "justice/idle1.wav";
	self.set (&qfields::ad_idle_sound, qstr::justice_idle1_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound ("justice/smash_hit.wav");
	bi::precache_sound (qstr::justice_smash_hit_wav);
	// precache_sound ("justice/smash_hitheavy.wav");
	bi::precache_sound (qstr::justice_smash_hitheavy_wav);
	// ad_PreCache_Flame();
	qc::ad_PreCache_Flame ();
	// precache_model (ad_MODEL_PROJ_JUDGER);
	bi::precache_model (Str (G->ad_MODEL_PROJ_JUDGER));
	// self.ad_weaponglow = "progs/s_judgemagic.spr";
	self.set (&qfields::ad_weaponglow, qstr::progs_s_judgemagic_spr);
	// precache_model (self.ad_weaponglow);
	bi::precache_model (self->ad_weaponglow);
	// precache_sound ("justice/magic_attack.wav");
	bi::precache_sound (qstr::justice_magic_attack_wav);
	// precache_sound ("justice/magic_fire.wav");
	bi::precache_sound (qstr::justice_magic_fire_wav);
	// precache_sound ("justice/magic_hit.wav");
	bi::precache_sound (qstr::justice_magic_hit_wav);
	// precache_sound ("justice/flame_attack.wav");
	bi::precache_sound (qstr::justice_flame_attack_wav);
	// precache_sound ("justice/flame_fire.wav");
	bi::precache_sound (qstr::justice_flame_fire_wav);
	// precache_sound ("justice/flame_explode.wav");
	bi::precache_sound (qstr::justice_flame_explode_wav);
	// precache_sound ("justice/leap1.wav");
	bi::precache_sound (qstr::justice_leap1_wav);
	// self.ad_sight_sound = "justice/sight1.wav";
	self.set (&qfields::ad_sight_sound, qstr::justice_sight1_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.ad_pain_sound = "justice/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::justice_pain1_wav);
	// self.ad_death_sound = "justice/death1.wav";
	self.set (&qfields::ad_death_sound, qstr::justice_death1_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (self->ad_death_sound);
	// precache_sound ("justice/sword_draw.wav");
	bi::precache_sound (qstr::justice_sword_draw_wav);
	// precache_sound ("justice/sword_sheath.wav");
	bi::precache_sound (qstr::justice_sword_sheath_wav);
	// precache_sound ("weapons/sword1a.wav");
	bi::precache_sound (qstr::weapons_sword1a_wav);
	// precache_sound ("weapons/sword1b.wav");
	bi::precache_sound (qstr::weapons_sword1b_wav);
	// precache_sound ("weapons/sword2a.wav");
	bi::precache_sound (qstr::weapons_sword2a_wav);
	// precache_sound ("weapons/sword2b.wav");
	bi::precache_sound (qstr::weapons_sword2b_wav);
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_JUSTICE;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->IID_ANTIGRAV_);
	}
	// if (self.health < 1) self.health = 600;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 600.0f);
	}
	// self.ad_gibhealth = -60;
	self.set (&qfields::ad_gibhealth, -60.0f);
	// self.ad_gibbed = ad_FALSE;    // Starts complete
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 400;    // Really low chance of pain
	self.set (&qfields::ad_pain_flinch, 400.0f);
	// self.ad_pain_longanim = ad_FALSE;   // No axe advantage
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_pain_timeout = 2;    // High pain level
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// if (self.ad_infightextra <= 0) self.ad_infightextra = 2; // High infighting damage
	if (self->ad_infightextra <= 0.0f)
	{
		self.set (&qfields::ad_infightextra, 2.0f);
	}
	// self.ad_steptype = ad_FS_TYPELARGE;  // Giant feet
	self.set (&qfields::ad_steptype, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.ad_poisonous = ad_FALSE;    // No Poison version
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.state = ad_JUDGE_STAND;    // Default state
	self.set (&qfields::state, G->TRUE_);
	// self.ad_weaponstate = ad_JUDGE_SWSHOULDER; // Default sword position
	self.set (&qfields::ad_weaponstate, G->VR_ATT_DAGGER_);
	// self.ad_attack_switch = ad_FALSE;    // Avoid idleD if patrolling
	self.set (&qfields::ad_attack_switch, 0.0f);
	// self.ad_attack_active = ad_FALSE;   // Not started combat yet
	self.set (&qfields::ad_attack_active, 0.0f);
	// self.ad_meleerange = ad_MONAI_CLOSEJUDGE; // swing/smash range
	self.set (&qfields::ad_meleerange, G->VR_SHOVE_MINSPEED_);
	// self.ad_meleecontact = ad_FALSE;   // Smash contact sound
	self.set (&qfields::ad_meleecontact, 0.0f);
	// self.ad_meleeoffset = '24 0 32';  // Arrow spawn height
	self.set (&qfields::ad_meleeoffset, glm::vec3 (24.0f, 0.0f, 32.0f));
	// self.ad_attack_offset = '32 0 -16'; // Firewall ground explosion
	self.set (&qfields::ad_attack_offset, glm::vec3 (32.0f, 0.0f, -16.0f));
	// self.ad_deathstring = " was cut down by The Sword of Justice\n";
	self.set (&qfields::ad_deathstring, qstr::was_cut_down_by_the_sword);
	// self.ad_attack_count = self.ad_attack_timer = 0;
	self.set (&qfields::ad_attack_timer, 0.0f);
	self.set (&qfields::ad_attack_count, 0.0f);
	// self.ad_part_exitpuff = self.ad_part_exitsound = ad_TRUE;
	self.set (&qfields::ad_part_exitsound, G->TRUE_);
	self.set (&qfields::ad_part_exitpuff, G->TRUE_);
	// self.ad_part_exitfade = self.ad_part_exitbusy = ad_FALSE;
	self.set (&qfields::ad_part_exitbusy, 0.0f);
	self.set (&qfields::ad_part_exitfade, 0.0f);
	// if (self.ad_proj_limit > ad_PROJ_MAXLIMIT) self.ad_proj_limit = ad_PROJ_MAXLIMIT;
	if (self->ad_proj_limit > G->FL_MONSTER_)
	{
		self.set (&qfields::ad_proj_limit, G->FL_MONSTER_);
	}
	// if (ad_CheckZeroVector(self.ad_proj_attqty)) self.ad_proj_attqty = '3 2 7';
	t0 = QI (qc::ad_CheckZeroVector (self->ad_proj_attqty) != 0.0f);
	if (t0)
	{
		self.set (&qfields::ad_proj_attqty, glm::vec3 (3.0f, 2.0f, 7.0f));
	}
	// if (ad_CheckZeroVector(self.ad_jumpdist)) self.ad_jumpdist = '500 0 250';
	t0 = QI (qc::ad_CheckZeroVector (self->ad_jumpdist) != 0.0f);
	if (t0)
	{
		self.set (&qfields::ad_jumpdist, glm::vec3 (500.0f, 0.0f, 250.0f));
	}
	// if (self.ad_jumprange_x <= 0) self.ad_jumprange_x = ad_MONAI_JUMPJUSTICENEAR;
	if (self->ad_jumprange.x <= 0.0f)
	{
		QSETF (G->self, fld::ad_jumprange_x, 613548, G->MAX_CHARMER_DISTANCE_);
	}
	// if (self.ad_jumprange_y <= self.ad_jumprange_x) self.ad_jumprange_y = ad_MONAI_JUMPJUSTICEFAR;
	if (self->ad_jumprange.y <= self->ad_jumprange.x)
	{
		QSETF (G->self, fld::ad_jumprange_y, 613554, G->VR_BUZZ_FLING_);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_JusticeCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_JusticeCheckAttack);
	// self.ad_th_stand = ad_judge_stand;
	self.set (&qfields::ad_th_stand, G->ad_judge_stand);
	// self.ad_th_walk = ad_judge_walk;
	self.set (&qfields::ad_th_walk, G->ad_judge_walk);
	// self.ad_th_run = ad_judge_run;
	self.set (&qfields::ad_th_run, G->ad_judge_run);
	// self.ad_th_melee = ad_judge_melee;
	self.set (&qfields::ad_th_melee, G->ad_judge_melee);
	// self.ad_th_charge = ad_judge_chargeframe;
	self.set (&qfields::ad_th_charge, G->ad_judge_chargeframe);
	// self.ad_th_missile = ad_judge_range;
	self.set (&qfields::ad_th_missile, G->ad_judge_range);
	// self.ad_th_jump = ad_judge_jump;
	self.set (&qfields::ad_th_jump, G->ad_judge_jump);
	// self.ad_th_jumpexit = ad_judge_jump6;
	self.set (&qfields::ad_th_jumpexit, G->ad_judge_jump6);
	// self.ad_th_pain = ad_judge_pain;
	self.set (&qfields::ad_th_pain, G->ad_judge_pain);
	// self.ad_th_die = ad_judge_die;
	self.set (&qfields::ad_th_die, G->ad_judge_die);
	// self.ad_classtype = ad_CT_MONJUSTICE;
	self.set (&qfields::ad_classtype, G->ad_CT_MONJUSTICE);
	// self.ad_classgroup = ad_CG_DCAPTAIN;
	self.set (&qfields::ad_classgroup, G->ad_CG_DCAPTAIN);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// }
}

// ad/ad_mon_bossjudicator.qc:2357
void ad_monster_baron ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_baron);
	// void() ad_monster_baron = { ad_monster_justice(); };
	qc::ad_monster_justice ();
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_judge_sword_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_sword_sound (game::self ());
	QCPP_DONEG ();
}
void ad_judge_WaveSetupHP ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_WaveSetupHP (game::self ());
	QCPP_DONEG ();
}
void ad_judge_WaveCheck ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_judge_WaveCheck ();
}
void ad_judge_CheckTether ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_judge_CheckTether (game::self ());
}
void ad_JudgeCheckAttack ()
{
	float* const qg = qcvm->globals;
	qc::ad_JudgeCheckAttack ();
	QCPP_DONEG ();
}
void ad_justice_create_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_justice_create_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_justice_finish_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_justice_finish_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_justice_remove_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_justice_remove_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_justice_update_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_justice_update_attachment (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_justice_setup_attachment ()
{
	float* const qg = qcvm->globals;
	qc::ad_justice_setup_attachment (game::self ());
	QCPP_DONEG ();
}
void ad_judge_standframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_standframe ();
	QCPP_DONEG ();
}
void ad_judge_tauntframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_tauntframe ();
	QCPP_DONEG ();
}
void ad_judge_idleCframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_idleCframe ();
	QCPP_DONEG ();
}
void ad_judge_idleDframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_idleDframe ();
	QCPP_DONEG ();
}
void ad_judge_walkframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_walkframe ();
	QCPP_DONEG ();
}
void ad_judge_runframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_runframe ();
	QCPP_DONEG ();
}
void ad_judge_fistframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_fistframe ();
	QCPP_DONEG ();
}
void ad_judge_chargeframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_chargeframe ();
	QCPP_DONEG ();
}
void ad_judge_swingframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_swingframe ();
	QCPP_DONEG ();
}
void ad_judge_smashframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_smashframe ();
	QCPP_DONEG ();
}
void ad_judge_firemagicA ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_firemagicA (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_judge_magicAframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_magicAframe ();
	QCPP_DONEG ();
}
void ad_judge_fireflamewall ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_fireflamewall (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_judge_flamewall ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_flamewall (game::self ());
	QCPP_DONEG ();
}
void ad_judge_firemagicB ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_firemagicB (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_judge_magicBframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_magicBframe ();
	QCPP_DONEG ();
}
void ad_judge_fireflameline ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_fireflameline (game::self ());
	QCPP_DONEG ();
}
void ad_judge_flameline ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_flameline ();
	QCPP_DONEG ();
}
void ad_judge_JumpTouch ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_JumpTouch ();
	QCPP_DONEG ();
}
void ad_judge_jump1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_jump1 (game::self ());
	QCPP_DONEG ();
}
void ad_judge_jump2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_jump2 (game::self ());
	QCPP_DONEG ();
}
void ad_judge_jump3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_jump3 ();
	QCPP_DONEG ();
}
void ad_judge_jump4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_jump4 ();
	QCPP_DONEG ();
}
void ad_judge_jump5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_jump5 (game::self ());
	QCPP_DONEG ();
}
void ad_judge_jump6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_jump6 (game::self ());
	QCPP_DONEG ();
}
void ad_judge_jump7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_jump7 (game::self ());
	QCPP_DONEG ();
}
void ad_judge_jump ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_jump ();
	QCPP_DONEG ();
}
void ad_judge_stand ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_stand ();
	QCPP_DONEG ();
}
void ad_judge_walk ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_walk ();
	QCPP_DONEG ();
}
void ad_judge_run ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_run ();
	QCPP_DONEG ();
}
void ad_judge_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_melee ();
	QCPP_DONEG ();
}
void ad_judge_range ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_range ();
	QCPP_DONEG ();
}
void ad_judge_finishsword ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_finishsword ();
	QCPP_DONEG ();
}
void ad_judge_movesword ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_movesword ();
	QCPP_DONEG ();
}
void ad_judge_checksword ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_checksword (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_Spawn_judgeMinFX ()
{
	float* const qg = qcvm->globals;
	qc::ad_Spawn_judgeMinFX (game::self ());
	QCPP_DONEG ();
}
void ad_Fire_judgePlasma ()
{
	float* const qg = qcvm->globals;
	qc::ad_Fire_judgePlasma (game::self ());
	QCPP_DONEG ();
}
void ad_Spawn_judgeMin ()
{
	float* const qg = qcvm->globals;
	qc::ad_Spawn_judgeMin ();
	QCPP_DONEG ();
}
void ad_Setup_judgeMin ()
{
	float* const qg = qcvm->globals;
	qc::ad_Setup_judgeMin (game::self ());
	QCPP_DONEG ();
}
void ad_judge_summonframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_summonframe ();
	QCPP_DONEG ();
}
void ad_judge_summon ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_summon ();
	QCPP_DONEG ();
}
void ad_judge_painA1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_painA1 ();
	QCPP_DONEG ();
}
void ad_judge_painA2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_painA2 ();
	QCPP_DONEG ();
}
void ad_judge_painA3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_painA3 ();
	QCPP_DONEG ();
}
void ad_judge_painA4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_painA4 ();
	QCPP_DONEG ();
}
void ad_judge_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_pain (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_judge_dieA1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_dieA1 ();
	QCPP_DONEG ();
}
void ad_judge_dieA2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_dieA2 ();
	QCPP_DONEG ();
}
void ad_judge_dieA3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_dieA3 ();
	QCPP_DONEG ();
}
void ad_judge_dieA4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_dieA4 ();
	QCPP_DONEG ();
}
void ad_judge_dieA5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_dieA5 ();
	QCPP_DONEG ();
}
void ad_judge_dieA6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_dieA6 (game::self ());
	QCPP_DONEG ();
}
void ad_judge_dieA7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_dieA7 ();
	QCPP_DONEG ();
}
void ad_judge_dieA8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_dieA8 ();
	QCPP_DONEG ();
}
void ad_judge_dieA9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_dieA9 (game::self ());
	QCPP_DONEG ();
}
void ad_judge_dieA10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_dieA10 (game::self ());
	QCPP_DONEG ();
}
void ad_judge_dieB1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_dieB1 ();
	QCPP_DONEG ();
}
void ad_judge_dieB2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_dieB2 ();
	QCPP_DONEG ();
}
void ad_judge_dieB3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_dieB3 ();
	QCPP_DONEG ();
}
void ad_judge_dieB4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_dieB4 ();
	QCPP_DONEG ();
}
void ad_judge_dieB5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_dieB5 ();
	QCPP_DONEG ();
}
void ad_judge_dieB6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_dieB6 ();
	QCPP_DONEG ();
}
void ad_judge_dieB7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_dieB7 (game::self ());
	QCPP_DONEG ();
}
void ad_judge_dieB8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_dieB8 (game::self ());
	QCPP_DONEG ();
}
void ad_judge_dieB9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_dieB9 (game::self ());
	QCPP_DONEG ();
}
void ad_judge_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_die ();
	QCPP_DONEG ();
}
void ad_judge_minionsetup ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_judge_minionsetup (game::self ());
}
void ad_judge_spawntether ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_spawntether (game::self ());
	QCPP_DONEG ();
}
void ad_judge_readyframe ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_readyframe (game::self ());
	QCPP_DONEG ();
}
void ad_judge_awake ()
{
	float* const qg = qcvm->globals;
	qc::ad_judge_awake ();
	QCPP_DONEG ();
}
void ad_monster_judicator ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_judicator (game::self ());
	QCPP_DONEG ();
}
void ad_monster_justice ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_justice ();
	QCPP_DONEG ();
}
void ad_monster_baron ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_baron ();
	QCPP_DONEG ();
}
} // namespace qct
