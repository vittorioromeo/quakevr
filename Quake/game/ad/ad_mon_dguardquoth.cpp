// ad_mon_dguardquoth.cpp -- the game code of QuakeC's ad/ad_mon_dguardquoth.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/ad_mon_dguardquoth.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_dguardquoth.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_dguardq_stand1 = 14121;
constexpr int ad_dguardq_stand2 = 14122;
constexpr int ad_dguardq_stand3 = 14123;
constexpr int ad_dguardq_stand4 = 14124;
constexpr int ad_dguardq_stand5 = 14125;
constexpr int ad_dguardq_stand6 = 14126;
constexpr int ad_dguardq_stand7 = 14127;
constexpr int ad_dguardq_stand8 = 14128;
constexpr int ad_dguardq_stand9 = 14129;
constexpr int ad_dguardq_walk1 = 14130;
constexpr int ad_dguardq_walk2 = 14131;
constexpr int ad_dguardq_walk3 = 14132;
constexpr int ad_dguardq_walk4 = 14133;
constexpr int ad_dguardq_walk5 = 14134;
constexpr int ad_dguardq_walk6 = 14135;
constexpr int ad_dguardq_walk7 = 14136;
constexpr int ad_dguardq_walk8 = 14137;
constexpr int ad_dguardq_walk9 = 14138;
constexpr int ad_dguardq_walk10 = 14139;
constexpr int ad_dguardq_walk11 = 14140;
constexpr int ad_dguardq_walk12 = 14141;
constexpr int ad_dguardq_walk13 = 14142;
constexpr int ad_dguardq_walk14 = 14143;
constexpr int ad_dguardq_walk15 = 14144;
constexpr int ad_dguardq_walk16 = 14145;
constexpr int ad_dguardq_walk17 = 14146;
constexpr int ad_dguardq_walk18 = 14147;
constexpr int ad_dguardq_walk19 = 14148;
constexpr int ad_dguardq_walk20 = 14149;
constexpr int ad_dguardq_run1 = 14150;
constexpr int ad_dguardq_run2 = 14151;
constexpr int ad_dguardq_run3 = 14152;
constexpr int ad_dguardq_run4 = 14153;
constexpr int ad_dguardq_run5 = 14154;
constexpr int ad_dguardq_run6 = 14155;
constexpr int ad_dguardq_run7 = 14156;
constexpr int ad_dguardq_run8 = 14157;
constexpr int ad_dguardq_smashforward = 14158;
constexpr int ad_dguardq_meleesmash = 14159;
constexpr int ad_dguardq_smash1 = 14160;
constexpr int ad_dguardq_smash2 = 14161;
constexpr int ad_dguardq_smash3 = 14162;
constexpr int ad_dguardq_smash4 = 14163;
constexpr int ad_dguardq_smash5 = 14164;
constexpr int ad_dguardq_smash6 = 14165;
constexpr int ad_dguardq_smash7 = 14166;
constexpr int ad_dguardq_smash8 = 14167;
constexpr int ad_dguardq_smash9 = 14168;
constexpr int ad_dguardq_smash10 = 14169;
constexpr int ad_dguardq_smash11 = 14170;
constexpr int ad_dguardq_smash12 = 14171;
constexpr int ad_dguardq_smash13 = 14172;
constexpr int ad_dguardq_smash14 = 14173;
constexpr int ad_dguardq_char_b1 = 14174;
constexpr int ad_dguardq_char_b2 = 14175;
constexpr int ad_dguardq_char_b3 = 14176;
constexpr int ad_dguardq_char_b4 = 14177;
constexpr int ad_dguardq_char_b5 = 14178;
constexpr int ad_dguardq_char_b6 = 14179;
constexpr int ad_dguardq_fireball = 14180;
constexpr int ad_dguardq_magicb1 = 14181;
constexpr int ad_dguardq_magicb2 = 14182;
constexpr int ad_dguardq_magicb3 = 14183;
constexpr int ad_dguardq_magicb4 = 14184;
constexpr int ad_dguardq_magicb5 = 14185;
constexpr int ad_dguardq_magicb6 = 14186;
constexpr int ad_dguardq_magicb7 = 14187;
constexpr int ad_dguardq_magicb8 = 14188;
constexpr int ad_dguardq_magicb9 = 14189;
constexpr int ad_dguardq_magicb10 = 14190;
constexpr int ad_dguardq_magicb11 = 14191;
constexpr int ad_dguardq_magicb12 = 14192;
constexpr int ad_dguardq_magicb13 = 14193;
constexpr int ad_dguardq_pain1 = 14194;
constexpr int ad_dguardq_pain2 = 14195;
constexpr int ad_dguardq_pain3 = 14196;
constexpr int ad_dguardq_pain4 = 14197;
constexpr int ad_dguardq_pain5 = 14198;
constexpr int ad_dguardq_pain = 14199;
constexpr int ad_dguardq_die1 = 14200;
constexpr int ad_dguardq_die2 = 14201;
constexpr int ad_dguardq_die3 = 14202;
constexpr int ad_dguardq_die4 = 14203;
constexpr int ad_dguardq_die5 = 14204;
constexpr int ad_dguardq_die6 = 14205;
constexpr int ad_dguardq_die7 = 14206;
constexpr int ad_dguardq_die8 = 14207;
constexpr int ad_dguardq_die9 = 14208;
constexpr int ad_dguardq_die10 = 14209;
constexpr int ad_dguardq_die11 = 14210;
constexpr int ad_dguardq_die12 = 14211;
constexpr int ad_dguardq_dieb1 = 14212;
constexpr int ad_dguardq_dieb2 = 14213;
constexpr int ad_dguardq_dieb3 = 14214;
constexpr int ad_dguardq_dieb4 = 14215;
constexpr int ad_dguardq_dieb5 = 14216;
constexpr int ad_dguardq_dieb6 = 14217;
constexpr int ad_dguardq_dieb7 = 14218;
constexpr int ad_dguardq_dieb8 = 14219;
constexpr int ad_dguardq_dieb9 = 14220;
constexpr int ad_dguardq_die = 14221;
constexpr int ad_dguardq_sword_sound = 14222;
constexpr int ad_monster_death_guard = 14223;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dguard_death1_wav {68969}; // "dguard/death1.wav"
constexpr game::StrImm dguard_death2_wav {68970}; // "dguard/death2.wav"
constexpr game::StrImm dguard_fire_wav {68959}; // "dguard/fire.wav"
constexpr game::StrImm dguard_hit_wav {67646}; // "dguard/hit.wav"
constexpr game::StrImm dguard_idle_wav {68962}; // "dguard/idle.wav"
constexpr game::StrImm dguard_pain1_wav {68967}; // "dguard/pain1.wav"
constexpr game::StrImm dguard_pain2_wav {68968}; // "dguard/pain2.wav"
constexpr game::StrImm dguard_sight1_wav {68963}; // "dguard/sight1.wav"
constexpr game::StrImm dguard_sight2_wav {68964}; // "dguard/sight2.wav"
constexpr game::StrImm dguard_sight3_wav {68965}; // "dguard/sight3.wav"
constexpr game::StrImm dguard_sight4_wav {68966}; // "dguard/sight4.wav"
constexpr game::StrImm dguard_slash_wav {68958}; // "dguard/slash.wav"
constexpr game::StrImm dguard_slhit_wav {68955}; // "dguard/slhit.wav"
constexpr game::StrImm dguard_slmiss1_wav {68956}; // "dguard/slmiss1.wav"
constexpr game::StrImm dguard_slmiss2_wav {68957}; // "dguard/slmiss2.wav"
constexpr game::StrImm progs_gib_knfoot_l_mdl {68455}; // "progs/gib_knfoot_l.mdl"
constexpr game::StrImm progs_gib_knfoot_r_mdl {68456}; // "progs/gib_knfoot_r.mdl"
constexpr game::StrImm progs_h_dguardq_mdl {68961}; // "progs/h_dguardq.mdl"
constexpr game::StrImm progs_mon_dguardq_mdl {68960}; // "progs/mon_dguardq.mdl"
constexpr game::StrImm progs_w_hknightsword_mdl {68718}; // "progs/w_hknightsword.mdl"
constexpr game::StrImm was_slaughtered_by_a_death_guard {68971}; // " was slaughtered by a Death Guard\n"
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

// ad/ad_mon_dguardquoth.qc:130
void ad_dguardq_smashforward (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_smashforward);
	// void() ad_dguardq_smashforward = { ad_ai_face(); ad_ai_forward(1); };
	qc::ad_ai_face (self);
	qc::ad_ai_forward (self, 1.0f);
}

// ad/ad_mon_dguardquoth.qc:134
void ad_dguardq_meleesmash ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_meleesmash);
	float ad_melee_dmg, t0;
	// ad_melee_dmg = 30;
	ad_melee_dmg = 30.0f;
	// ad_ai_damagebreakable(ad_melee_dmg * 3);
	qc::ad_ai_damagebreakable (ad_melee_dmg * 3.0f);
	// if (VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEEDGUARDQ,ad_FALSE), ad_FALSE, ad_FALSE) && ad_CanDamage (self.enemy, self)) { // AD support: reach and melee arc
	F (OFS_PARM0) = qc::ad_ai_checkmelee (game::self (), qk::ad_MONAI_MELEEDGUARDQ, 0.0f);
	F (OFS_PARM1) = 0.0f;
	F (OFS_PARM2) = 0.0f;
	QCPP_CALL (557661, 3, qct::VR_MeleeBlow);
	t0 = F (OFS_RETURN);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::ad_CanDamage (Ent (QI (E (G->self)->enemy.bits ())), G->self);
	}
	if (t0 && F (OFS_RETURN))
	{
		// if (self.enemy.health < ad_melee_dmg) ad_melee_dmg = ad_melee_dmg * 3;
		if (E (E (G->self)->enemy)->health < ad_melee_dmg)
		{
			ad_melee_dmg = ad_melee_dmg * 3.0f;
		}
		// ad_T_Damage (self.enemy, self, self, ad_melee_dmg, ad_DAMARMOR);
		qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_melee_dmg, qk::ad_DAMARMOR);
		// ad_SpawnMeatSpray (self, self.enemy, ad_crandom() * 100);
		t0 = qc::ad_crandom () * 100.0f;
		qc::ad_SpawnMeatSpray (G->self, Ent (QI (E (G->self)->enemy.bits ())), t0);
		// ad_SpawnMeatSpray (self, self.enemy, ad_crandom() * 100);
		t0 = qc::ad_crandom () * 100.0f;
		qc::ad_SpawnMeatSpray (G->self, Ent (QI (E (G->self)->enemy.bits ())), t0);
		// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
		if (E (G->self)->ad_poisonous != 0.0f)
		{
			qc::ad_PoisonDeBuff (Ent (QI (E (G->self)->enemy.bits ())));
		}
		// sound(self, ad_CHAN_WEAPON, "dguard/slhit.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::dguard_slhit_wav, 1.0f, qk::ATTN_NORM);
		// };
		return;
	}
	// if (random() < 0.5)
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		// sound(self, ad_CHAN_WEAPON, "dguard/slmiss1.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, qk::CHAN_WEAPON, qstr::dguard_slmiss1_wav, 1.0f, qk::ATTN_NORM);
		// };
		return;
	}
	// else sound(self, ad_CHAN_WEAPON, "dguard/slmiss2.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, qk::CHAN_WEAPON, qstr::dguard_slmiss2_wav, 1.0f, qk::ATTN_NORM);
	// };
}

// ad/ad_mon_dguardquoth.qc:166
static void ad_dguardq_smash1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dguardq_smash1 =[ $magica1, ad_dguardq_smash2 ] {
	// self.ad_attack_state = ad_AS_STRAIGHT;
	self.set (&qfields::ad_attack_state, qk::AS_STRAIGHT);
	// sound(self, ad_CHAN_VOICE, "dguard/slash.wav", 1, ad_ATTN_NORM);
	qc::sound (self, qk::CHAN_VOICE, qstr::dguard_slash_wav, 1.0f, qk::ATTN_NORM);
	// ad_dguardq_smashforward();
	qc::ad_dguardq_smashforward (self);
	// };
}

// ad/ad_mon_dguardquoth.qc:195
static void ad_dguardq_char_b4_act (Ent)
{
	QCPP_VM ();
	// void() ad_dguardq_char_b4 = [ $char_b4, ad_dguardq_char_b5 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(20); ad_ai_melee();};
	qc::ad_monster_footstep (game::self (), 0.0f);
	qc::ad_ai_charge (game::self (), 20.0f);
	qc::ad_ai_melee ();
}

// ad/ad_mon_dguardquoth.qc:203
void ad_dguardq_fireball (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_fireball);
	float t0;
	glm::vec3 ad_org, ad_dir, ad_vec, v0;
	// if (VR_AimCone_Wait(ad_dguardq_fireball, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_dguardq_fireball, qk::VR_AIM_NARROW) != 0.0f;
	if (QI (t0))
	{
		return;
	}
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
	// if ( !ad_visxray(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 -16', ad_FALSE) ) {
	I (OFS_RETURN) = qc::ad_SUB_entEnemyTarget (self).ofs ();
	t0 = qc::ad_visxray (self, Ent (QI (F (OFS_RETURN))), self->ad_attack_offset, glm::vec3 (0.0f, 0.0f, -16.0f), 0.0f);
	if (!QI (t0))
	{
		// self.think = self.ad_th_run;
		self.set (&qfields::think, self->ad_th_run);
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// ad_dir = self.ad_attack_track - '0 0 16';
	ad_dir = self->ad_attack_track - glm::vec3 (0.0f, 0.0f, 16.0f);
	// ad_vec = normalize(ad_dir - ad_org);
	ad_vec = qbi::normalize (ad_dir - ad_org);
	// self.ad_attack_speed = ad_SPEED_DGQFB + (ad_skill * ad_SPEED_DGQFBSKILL);
	self.set (&qfields::ad_attack_speed, qk::ad_SPEED_DGQFB + (G->ad_skill * qk::ad_SPEED_DGQFBSKILL));
	// ad_Launch_Missile (ad_org, ad_vec, '0 0 0', ad_CT_PROJ_DGUARDQ, self.ad_attack_speed);
	qc::ad_Launch_Missile (self, ad_org, ad_vec, glm::vec3 (0.0f, 0.0f, 0.0f), qk::ad_CT_PROJ_DGUARDQ, self->ad_attack_speed);
	// };
}

// ad/ad_mon_dguardquoth.qc:231
static void ad_dguardq_magicb1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dguardq_magicb1 =[ $magicb1, ad_dguardq_magicb2 ] {
	glm::vec3 v0;
	// self.ad_attack_track = self.enemy.origin;
	v0 = E (self->enemy)->origin;
	self.set (&qfields::ad_attack_track, v0);
	// sound(self, ad_CHAN_WEAPON, "dguard/fire.wav", 1, ad_ATTN_NORM);
	qc::sound (self, qk::CHAN_WEAPON, qstr::dguard_fire_wav, 1.0f, qk::ATTN_NORM);
	// };
}

// ad/ad_mon_dguardquoth.qc:258
void ad_dguardq_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_pain);
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// if (random() < 0.5)
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
			qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound, 1.0f, qk::ATTN_NORM);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound2, 1.0f, qk::ATTN_NORM);
			// if (self.ad_pain_check == 1) ad_dguardq_pain1 ();
		}
		if (self->ad_pain_check == 1.0f)
		{
			game::playFrame (G->ad_dguardq_pain1);
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 0.5;
			self.set (&qfields::ad_pain_finished, G->time + 0.5f);
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// ad_dguardq_pain1 ();
			game::playFrame (G->ad_dguardq_pain1);
		}
		// };
	}
}

// ad/ad_mon_dguardquoth.qc:280
static void ad_dguardq_die3_act (Ent)
{
	// void() ad_dguardq_die3 =[ $death3, ad_dguardq_die4 ] {ad_monster_check_gib();
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; ad_ai_forward(7);};
	game::self ().set (&qfields::solid, 0.0f);
	qc::ad_ai_forward (game::self (), 7.0f);
}

// ad/ad_mon_dguardquoth.qc:306
void ad_dguardq_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_die);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, qk::CHAN_VOICE, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, qk::ATTN_NORM);
		// if (random() > 0.5) ad_dguardq_die1 (); // Forward - standard
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			game::playFrame (G->ad_dguardq_die1);
			// };
			return;
		}
		// else ad_dguardq_dieb1 ();     // Backward - standard
		game::playFrame (G->ad_dguardq_dieb1);
	}
	// };
}

// ad/ad_mon_dguardquoth.qc:320
void ad_dguardq_sword_sound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dguardq_sword_sound);
	// self.lip = random();
	self.set (&qfields::lip, qbi::random ());
	// if (self.lip < 0.25) sound (self, ad_CHAN_WEAPON, "weapons/sword1a.wav", 1, ad_ATTN_NORM);
	if (self->lip < 0.25f)
	{
		qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_sword1a_wav, 1.0f, qk::ATTN_NORM);
		// };
		return;
	}
	// else if (self.lip < 0.5) sound (self, ad_CHAN_WEAPON, "weapons/sword2a.wav", 1, ad_ATTN_NORM);
	if (self->lip < 0.5f)
	{
		qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_sword2a_wav, 1.0f, qk::ATTN_NORM);
		// };
		return;
	}
	// else if (self.lip < 0.75) sound (self, ad_CHAN_WEAPON, "weapons/sword1b.wav", 1, ad_ATTN_NORM);
	if (self->lip < 0.75f)
	{
		qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_sword1b_wav, 1.0f, qk::ATTN_NORM);
		// };
		return;
	}
	// else sound (self, ad_CHAN_WEAPON, "weapons/sword2b.wav", 1, ad_ATTN_NORM);
	qc::sound (self, qk::CHAN_WEAPON, qstr::weapons_sword2b_wav, 1.0f, qk::ATTN_NORM);
	// };
}

// ad/ad_mon_dguardquoth.qc:332
void ad_monster_death_guard ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_death_guard);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == 1.0f)
	{
		return;
	}
	// self.mdl = "progs/mon_dguardq.mdl";   // dguard.mdl (quoth)
	self.set (&qfields::mdl, qstr::progs_mon_dguardq_mdl);
	// self.ad_headmdl = "progs/h_dguardq.mdl";  // h_dguard.mdl (quoth)
	self.set (&qfields::ad_headmdl, qstr::progs_h_dguardq_mdl);
	// self.ad_gib1mdl = "progs/w_hknightsword.mdl"; // Unique sword
	self.set (&qfields::ad_gib1mdl, qstr::progs_w_hknightsword_mdl);
	// self.ad_gib2mdl = "progs/gib_knfoot_l.mdl"; // left foot
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_knfoot_l_mdl);
	// self.ad_gib3mdl = "progs/gib_knfoot_r.mdl"; // right foot
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_knfoot_r_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (ad_MODEL_PROJ_DGUARDQ);  // fireball.mdl (quoth)
	bi::precache_model (Str (G->ad_MODEL_PROJ_DGUARDQ));
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (self->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (self->ad_gib3mdl);
	// self.ad_gib1sound = ad_GIB_IMPACT_METALA;
	self.set (&qfields::ad_gib1sound, qk::ad_GIB_IMPACT_METALA);
	// if (random() < 0.5) self.ad_gib2mdl = ad_string_null;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		self.set (&qfields::ad_gib2mdl, G->ad_string_null);
	}
	// if (random() < 0.5) self.ad_gib3mdl = ad_string_null;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		self.set (&qfields::ad_gib3mdl, G->ad_string_null);
	}
	// self.ad_idle_sound = "dguard/idle.wav";
	self.set (&qfields::ad_idle_sound, qstr::dguard_idle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// self.ad_sight_count = 4;
	self.set (&qfields::ad_sight_count, 4.0f);
	// self.ad_sight_sound = "dguard/sight1.wav";
	self.set (&qfields::ad_sight_sound, qstr::dguard_sight1_wav);
	// self.ad_sight_sound2 = "dguard/sight2.wav";
	self.set (&qfields::ad_sight_sound2, qstr::dguard_sight2_wav);
	// self.ad_sight_sound3 = "dguard/sight3.wav";
	self.set (&qfields::ad_sight_sound3, qstr::dguard_sight3_wav);
	// self.ad_sight_sound4 = "dguard/sight4.wav";
	self.set (&qfields::ad_sight_sound4, qstr::dguard_sight4_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// precache_sound (self.ad_sight_sound2);
	bi::precache_sound (self->ad_sight_sound2);
	// precache_sound (self.ad_sight_sound3);
	bi::precache_sound (self->ad_sight_sound3);
	// precache_sound (self.ad_sight_sound4);
	bi::precache_sound (self->ad_sight_sound4);
	// self.ad_pain_sound = "dguard/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::dguard_pain1_wav);
	// self.ad_pain_sound2 = "dguard/pain2.wav";
	self.set (&qfields::ad_pain_sound2, qstr::dguard_pain2_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound (self.ad_pain_sound2);
	bi::precache_sound (self->ad_pain_sound2);
	// self.ad_death_sound = "dguard/death1.wav";
	self.set (&qfields::ad_death_sound, qstr::dguard_death1_wav);
	// self.ad_death_sound2 = "dguard/death2.wav";
	self.set (&qfields::ad_death_sound2, qstr::dguard_death2_wav);
	// precache_sound (self.ad_death_sound);
	bi::precache_sound (self->ad_death_sound);
	// precache_sound (self.ad_death_sound2);
	bi::precache_sound (self->ad_death_sound2);
	// precache_sound ("dguard/fire.wav");
	bi::precache_sound (qstr::dguard_fire_wav);
	// precache_sound ("dguard/hit.wav");
	bi::precache_sound (qstr::dguard_hit_wav);
	// precache_sound ("dguard/slash.wav");
	bi::precache_sound (qstr::dguard_slash_wav);
	// precache_sound ("dguard/slhit.wav");
	bi::precache_sound (qstr::dguard_slhit_wav);
	// precache_sound ("dguard/slmiss1.wav");
	bi::precache_sound (qstr::dguard_slmiss1_wav);
	// precache_sound ("dguard/slmiss2.wav");
	bi::precache_sound (qstr::dguard_slmiss2_wav);
	// precache_sound ("weapons/sword1a.wav");
	bi::precache_sound (qstr::weapons_sword1a_wav);
	// precache_sound ("weapons/sword1b.wav");
	bi::precache_sound (qstr::weapons_sword1b_wav);
	// precache_sound ("weapons/sword2a.wav");
	bi::precache_sound (qstr::weapons_sword2a_wav);
	// precache_sound ("weapons/sword2b.wav");
	bi::precache_sound (qstr::weapons_sword2b_wav);
	// self.solid = ad_SOLID_NOT;     // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;   // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, qk::ad_BBOX_TALL);
	}
	// if (self.health < 1) self.health = 125;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 125.0f);
	}
	// self.ad_gibhealth = -40;     // Not easy to gib
	self.set (&qfields::ad_gibhealth, -40.0f);
	// self.ad_gibbed = ad_FALSE;     // Still in one piece
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 40;     // Medium pain threshold
	self.set (&qfields::ad_pain_flinch, 40.0f);
	// self.ad_pain_timeout = 1.25;    // Higher than a knight
	self.set (&qfields::ad_pain_timeout, 1.25f);
	// self.ad_pain_longanim = ad_TRUE;    // can be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, 1.0f);
	// self.ad_steptype = ad_FS_TYPEMEDIUM;   // Lighter than Hell Knight
	self.set (&qfields::ad_steptype, qk::ad_FS_TYPEMEDIUM);
	// self.ad_attack_explosive = ad_TRUE;   // Has explosive attack
	self.set (&qfields::ad_attack_explosive, 1.0f);
	// self.ad_attack_offset = '20 0 24';   // End of sword
	self.set (&qfields::ad_attack_offset, glm::vec3 (20.0f, 0.0f, 24.0f));
	// self.ad_poisonous = ad_FALSE;     // No support for this
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_deathstring = " was slaughtered by a Death Guard\n";
	self.set (&qfields::ad_deathstring, qstr::was_slaughtered_by_a_death_guard);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_DGuardQCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_DGuardQCheckAttack);
	// self.ad_th_stand = ad_dguardq_stand1;  // Idling on feet
	self.set (&qfields::ad_th_stand, G->ad_dguardq_stand1);
	// self.ad_th_walk = ad_dguardq_walk1;  // Walking
	self.set (&qfields::ad_th_walk, G->ad_dguardq_walk1);
	// self.ad_th_run = ad_dguardq_run1;   // Running
	self.set (&qfields::ad_th_run, G->ad_dguardq_run1);
	// self.ad_th_melee = ad_dguardq_smash1;  // Sword attack
	self.set (&qfields::ad_th_melee, G->ad_dguardq_smash1);
	// self.ad_th_charge = ad_dguardq_char_b1; // Charge attack
	self.set (&qfields::ad_th_charge, G->ad_dguardq_char_b1);
	// self.ad_th_missile = ad_dguardq_magicb1; // Fireball
	self.set (&qfields::ad_th_missile, G->ad_dguardq_magicb1);
	// self.ad_th_pain = ad_dguardq_pain;  // Stumble and pain
	self.set (&qfields::ad_th_pain, G->ad_dguardq_pain);
	// self.ad_th_die = ad_dguardq_die;   // Face meets floor
	self.set (&qfields::ad_th_die, G->ad_dguardq_die);
	// self.ad_classtype = ad_CT_MONDGUARDQ;
	self.set (&qfields::ad_classtype, qk::ad_CT_MONDGUARDQ);
	// self.ad_classgroup = ad_CG_DKNIGHT;  // Classic tincan!
	self.set (&qfields::ad_classgroup, qk::ad_CG_DKNIGHT);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, qk::ad_MON_MOVEWALK);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_dguardquoth[] = {
	// ad/ad_mon_dguardquoth.qc:85
	{fnum::ad_dguardq_stand1, 0, fnum::ad_dguardq_stand2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_dguardq_stand2, 1, fnum::ad_dguardq_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand2
	{fnum::ad_dguardq_stand3, 2, fnum::ad_dguardq_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand3
	{fnum::ad_dguardq_stand4, 3, fnum::ad_dguardq_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand4
	{fnum::ad_dguardq_stand5, 4, fnum::ad_dguardq_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $stand5
	{fnum::ad_dguardq_stand6, 5, fnum::ad_dguardq_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $stand6
	{fnum::ad_dguardq_stand7, 6, fnum::ad_dguardq_stand8, [] (Ent) { qc::ad_ai_stand (); }}, // $stand7
	{fnum::ad_dguardq_stand8, 7, fnum::ad_dguardq_stand9, [] (Ent) { qc::ad_ai_stand (); }}, // $stand8
	{fnum::ad_dguardq_stand9, 8, fnum::ad_dguardq_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $stand9

	// ad/ad_mon_dguardquoth.qc:96
	{fnum::ad_dguardq_walk1, 9, fnum::ad_dguardq_walk2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_walk (2.0f); }}, // $walk1
	{fnum::ad_dguardq_walk2, 10, fnum::ad_dguardq_walk3, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_walk (5.0f); }}, // $walk2
	{fnum::ad_dguardq_walk3, 11, fnum::ad_dguardq_walk4, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk3
	{fnum::ad_dguardq_walk4, 12, fnum::ad_dguardq_walk5, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk4
	{fnum::ad_dguardq_walk5, 13, fnum::ad_dguardq_walk6, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk5
	{fnum::ad_dguardq_walk6, 14, fnum::ad_dguardq_walk7, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk6
	{fnum::ad_dguardq_walk7, 15, fnum::ad_dguardq_walk8, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk7
	{fnum::ad_dguardq_walk8, 16, fnum::ad_dguardq_walk9, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk8
	{fnum::ad_dguardq_walk9, 17, fnum::ad_dguardq_walk10, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk9
	{fnum::ad_dguardq_walk10, 18, fnum::ad_dguardq_walk11, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk10
	{fnum::ad_dguardq_walk11, 19, fnum::ad_dguardq_walk12, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_walk (3.0f); }}, // $walk11
	{fnum::ad_dguardq_walk12, 20, fnum::ad_dguardq_walk13, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk12
	{fnum::ad_dguardq_walk13, 21, fnum::ad_dguardq_walk14, [] (Ent) { qc::ad_ai_walk (6.0f); }}, // $walk13
	{fnum::ad_dguardq_walk14, 22, fnum::ad_dguardq_walk15, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk14
	{fnum::ad_dguardq_walk15, 23, fnum::ad_dguardq_walk16, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk15
	{fnum::ad_dguardq_walk16, 24, fnum::ad_dguardq_walk17, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk16
	{fnum::ad_dguardq_walk17, 25, fnum::ad_dguardq_walk18, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk17
	{fnum::ad_dguardq_walk18, 26, fnum::ad_dguardq_walk19, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk18
	{fnum::ad_dguardq_walk19, 27, fnum::ad_dguardq_walk20, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk19
	{fnum::ad_dguardq_walk20, 28, fnum::ad_dguardq_walk1, [] (Ent) { qc::ad_ai_walk (2.0f); }}, // $walk20

	// ad/ad_mon_dguardquoth.qc:118
	{fnum::ad_dguardq_run1, 29, fnum::ad_dguardq_run2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_run (20.0f); }}, // $run1
	{fnum::ad_dguardq_run2, 30, fnum::ad_dguardq_run3, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_run (25.0f); }}, // $run2
	{fnum::ad_dguardq_run3, 31, fnum::ad_dguardq_run4, [] (Ent) { qc::ad_ai_run (18.0f); }}, // $run3
	{fnum::ad_dguardq_run4, 32, fnum::ad_dguardq_run5, [] (Ent) { qc::ad_ai_run (16.0f); }}, // $run4
	{fnum::ad_dguardq_run5, 33, fnum::ad_dguardq_run6, [] (Ent) { qc::ad_ai_run (14.0f); }}, // $run5
	{fnum::ad_dguardq_run6, 34, fnum::ad_dguardq_run7, [] (Ent self) { qc::ad_monster_footstep (self, 0.0f); qc::ad_ai_run (25.0f); }}, // $run6
	{fnum::ad_dguardq_run7, 35, fnum::ad_dguardq_run8, [] (Ent) { qc::ad_ai_run (21.0f); }}, // $run7
	{fnum::ad_dguardq_run8, 36, fnum::ad_dguardq_run1, [] (Ent) { qc::ad_ai_run (13.0f); }}, // $run8

	// ad/ad_mon_dguardquoth.qc:166
	{fnum::ad_dguardq_smash1, 79, fnum::ad_dguardq_smash2, ad_dguardq_smash1_act}, // $magica1
	{fnum::ad_dguardq_smash2, 80, fnum::ad_dguardq_smash3, [] (Ent self) { qc::ad_dguardq_smashforward (self); }}, // $magica2
	{fnum::ad_dguardq_smash3, 81, fnum::ad_dguardq_smash4, [] (Ent self) { qc::ad_dguardq_smashforward (self); }}, // $magica3
	{fnum::ad_dguardq_smash4, 82, fnum::ad_dguardq_smash5, [] (Ent self) { qc::ad_dguardq_smashforward (self); }}, // $magica4
	{fnum::ad_dguardq_smash5, 83, fnum::ad_dguardq_smash6, [] (Ent self) { qc::ad_dguardq_smashforward (self); }}, // $magica5
	{fnum::ad_dguardq_smash6, 84, fnum::ad_dguardq_smash7, [] (Ent self) { qc::ad_dguardq_smashforward (self); }}, // $magica6
	{fnum::ad_dguardq_smash7, 85, fnum::ad_dguardq_smash8, [] (Ent self) { qc::ad_dguardq_smashforward (self); }}, // $magica7
	{fnum::ad_dguardq_smash8, 86, fnum::ad_dguardq_smash9, [] (Ent self) { qc::ad_dguardq_smashforward (self); }}, // $magica8
	{fnum::ad_dguardq_smash9, 87, fnum::ad_dguardq_smash10, [] (Ent self) { qc::ad_dguardq_smashforward (self); }}, // $magica9
	{fnum::ad_dguardq_smash10, 88, fnum::ad_dguardq_smash11, [] (Ent self) { qc::ad_dguardq_smashforward (self); qc::ad_dguardq_meleesmash (); }}, // $magica10
	{fnum::ad_dguardq_smash11, 89, fnum::ad_dguardq_smash12}, // $magica11
	{fnum::ad_dguardq_smash12, 90, fnum::ad_dguardq_smash13}, // $magica12
	{fnum::ad_dguardq_smash13, 91, fnum::ad_dguardq_smash14}, // $magica13
	{fnum::ad_dguardq_smash14, 92, fnum::ad_dguardq_run1, [] (Ent self) { qc::ad_ai_face (self); }}, // $magica14

	// ad/ad_mon_dguardquoth.qc:192
	{fnum::ad_dguardq_char_b1, 106, fnum::ad_dguardq_char_b2, [] (Ent self) { qc::ad_ai_charge (self, 24.0f); qc::ad_ai_melee (); }}, // $char_b1
	{fnum::ad_dguardq_char_b2, 107, fnum::ad_dguardq_char_b3, [] (Ent self) { qc::ad_dguardq_sword_sound (self); qc::ad_ai_charge (game::self (), 29.0f); qc::ad_ai_melee (); }}, // $char_b2
	{fnum::ad_dguardq_char_b3, 108, fnum::ad_dguardq_char_b4, [] (Ent self) { qc::ad_ai_charge (self, 22.0f); qc::ad_ai_melee (); }}, // $char_b3
	{fnum::ad_dguardq_char_b4, 109, fnum::ad_dguardq_char_b5, ad_dguardq_char_b4_act}, // $char_b4
	{fnum::ad_dguardq_char_b5, 110, fnum::ad_dguardq_char_b6, [] (Ent self) { qc::ad_ai_charge (self, 18.0f); qc::ad_ai_melee (); }}, // $char_b5
	{fnum::ad_dguardq_char_b6, 111, fnum::ad_dguardq_run1, [] (Ent self) { qc::ad_ai_charge (self, 20.0f); qc::ad_ai_melee (); }}, // $char_b6

	// ad/ad_mon_dguardquoth.qc:231
	{fnum::ad_dguardq_magicb1, 93, fnum::ad_dguardq_magicb2, ad_dguardq_magicb1_act}, // $magicb1
	{fnum::ad_dguardq_magicb2, 94, fnum::ad_dguardq_magicb3, [] (Ent self) { qc::ad_ai_trackenemy (self); }}, // $magicb2
	{fnum::ad_dguardq_magicb3, 95, fnum::ad_dguardq_magicb4, [] (Ent self) { qc::ad_ai_trackenemy (self); }}, // $magicb3
	{fnum::ad_dguardq_magicb4, 96, fnum::ad_dguardq_magicb5, [] (Ent self) { qc::ad_ai_trackenemy (self); }}, // $magicb4
	{fnum::ad_dguardq_magicb5, 97, fnum::ad_dguardq_magicb6, [] (Ent self) { qc::ad_ai_trackenemy (self); }}, // $magicb5
	{fnum::ad_dguardq_magicb6, 98, fnum::ad_dguardq_magicb7, [] (Ent self) { qc::ad_ai_trackenemy (self); }}, // $magicb6
	{fnum::ad_dguardq_magicb7, 99, fnum::ad_dguardq_magicb8, [] (Ent self) { qc::ad_ai_trackenemy (self); }}, // $magicb7
	{fnum::ad_dguardq_magicb8, 100, fnum::ad_dguardq_magicb9, [] (Ent self) { qc::ad_ai_trackenemy (self); }}, // $magicb8
	{fnum::ad_dguardq_magicb9, 101, fnum::ad_dguardq_magicb10, [] (Ent self) { qc::ad_ai_trackenemy (self); qc::ad_dguardq_fireball (self); }}, // $magicb9
	{fnum::ad_dguardq_magicb10, 102, fnum::ad_dguardq_magicb11}, // $magicb10
	{fnum::ad_dguardq_magicb11, 103, fnum::ad_dguardq_magicb12}, // $magicb11
	{fnum::ad_dguardq_magicb12, 104, fnum::ad_dguardq_magicb13}, // $magicb12
	{fnum::ad_dguardq_magicb13, 105, fnum::ad_dguardq_run1, [] (Ent self) { qc::ad_ai_face (self); }}, // $magicb13

	// ad/ad_mon_dguardquoth.qc:250
	{fnum::ad_dguardq_pain1, 37, fnum::ad_dguardq_pain2}, // $pain1
	{fnum::ad_dguardq_pain2, 38, fnum::ad_dguardq_pain3}, // $pain2
	{fnum::ad_dguardq_pain3, 39, fnum::ad_dguardq_pain4}, // $pain3
	{fnum::ad_dguardq_pain4, 40, fnum::ad_dguardq_pain5}, // $pain4
	{fnum::ad_dguardq_pain5, 41, fnum::ad_dguardq_run1}, // $pain5

	// ad/ad_mon_dguardquoth.qc:278
	{fnum::ad_dguardq_die1, 42, fnum::ad_dguardq_die2, [] (Ent self) { qc::ad_ai_forward (self, 10.0f); }}, // $death1
	{fnum::ad_dguardq_die2, 43, fnum::ad_dguardq_die3, [] (Ent) { qc::ad_monster_check_gib (); qc::ad_ai_forward (game::self (), 8.0f); }}, // $death2
	{fnum::ad_dguardq_die3, 44, fnum::ad_dguardq_die4, ad_dguardq_die3_act}, // $death3
	{fnum::ad_dguardq_die4, 45, fnum::ad_dguardq_die5}, // $death4
	{fnum::ad_dguardq_die5, 46, fnum::ad_dguardq_die6}, // $death5
	{fnum::ad_dguardq_die6, 47, fnum::ad_dguardq_die7}, // $death6
	{fnum::ad_dguardq_die7, 48, fnum::ad_dguardq_die8}, // $death7
	{fnum::ad_dguardq_die8, 49, fnum::ad_dguardq_die9, [] (Ent self) { qc::ad_ai_forward (self, 10.0f); }}, // $death8
	{fnum::ad_dguardq_die9, 50, fnum::ad_dguardq_die10, [] (Ent self) { qc::ad_ai_forward (self, 11.0f); }}, // $death9
	{fnum::ad_dguardq_die10, 51, fnum::ad_dguardq_die11}, // $death10
	{fnum::ad_dguardq_die11, 52, fnum::ad_dguardq_die12, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $death11
	{fnum::ad_dguardq_die12, 53, fnum::ad_dguardq_die12, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death12

	// ad/ad_mon_dguardquoth.qc:293
	{fnum::ad_dguardq_dieb1, 54, fnum::ad_dguardq_dieb2}, // $deathb1
	{fnum::ad_dguardq_dieb2, 55, fnum::ad_dguardq_dieb3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $deathb2
	{fnum::ad_dguardq_dieb3, 56, fnum::ad_dguardq_dieb4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $deathb3
	{fnum::ad_dguardq_dieb4, 57, fnum::ad_dguardq_dieb5}, // $deathb4
	{fnum::ad_dguardq_dieb5, 58, fnum::ad_dguardq_dieb6}, // $deathb5
	{fnum::ad_dguardq_dieb6, 59, fnum::ad_dguardq_dieb7}, // $deathb6
	{fnum::ad_dguardq_dieb7, 60, fnum::ad_dguardq_dieb8}, // $deathb7
	{fnum::ad_dguardq_dieb8, 61, fnum::ad_dguardq_dieb9, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $deathb8
	{fnum::ad_dguardq_dieb9, 62, fnum::ad_dguardq_dieb9, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $deathb9
};
// clang-format on
extern const game::FrameTable ad_mon_dguardquoth_frames {frames_ad_mon_dguardquoth,
                                                         (int)Q_COUNTOF (frames_ad_mon_dguardquoth)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_dguardq_smashforward ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_smashforward (game::self ());
	QCPP_DONEG ();
}
void ad_dguardq_meleesmash ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_meleesmash ();
	QCPP_DONEG ();
}
void ad_dguardq_fireball ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_fireball (game::self ());
	QCPP_DONEG ();
}
void ad_dguardq_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_dguardq_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_die ();
	QCPP_DONEG ();
}
void ad_dguardq_sword_sound ()
{
	float* const qg = qcvm->globals;
	qc::ad_dguardq_sword_sound (game::self ());
	QCPP_DONEG ();
}
void ad_monster_death_guard ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_death_guard ();
	QCPP_DONEG ();
}
} // namespace qct
