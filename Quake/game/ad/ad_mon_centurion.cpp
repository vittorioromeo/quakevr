// ad_mon_centurion.cpp -- the game code of QuakeC's ad/ad_mon_centurion.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "projectile_speeds.h"
#include "decls/ad_mon_centurion.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_items.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_centurion.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int velocity_x = 16;
constexpr int velocity_y = 17;
constexpr int velocity_z = 18;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_centurionhover = 13099;
constexpr int ad_cent_stand1 = 13100;
constexpr int ad_cent_stand2 = 13101;
constexpr int ad_cent_stand3 = 13102;
constexpr int ad_cent_stand4 = 13103;
constexpr int ad_cent_stand5 = 13104;
constexpr int ad_cent_stand6 = 13105;
constexpr int ad_cent_stand7 = 13106;
constexpr int ad_cent_stand8 = 13107;
constexpr int ad_cent_walk1 = 13108;
constexpr int ad_cent_walk2 = 13109;
constexpr int ad_cent_walk3 = 13110;
constexpr int ad_cent_walk4 = 13111;
constexpr int ad_cent_walk5 = 13112;
constexpr int ad_cent_walk6 = 13113;
constexpr int ad_cent_walk7 = 13114;
constexpr int ad_cent_walk8 = 13115;
constexpr int ad_cent_run1 = 13116;
constexpr int ad_cent_run2 = 13117;
constexpr int ad_cent_run3 = 13118;
constexpr int ad_cent_run4 = 13119;
constexpr int ad_cent_run5 = 13120;
constexpr int ad_cent_run6 = 13121;
constexpr int ad_cent_run7 = 13122;
constexpr int ad_cent_run8 = 13123;
constexpr int ad_cent_fire = 13124;
constexpr int ad_cent_atk1 = 13125;
constexpr int ad_cent_atk2 = 13126;
constexpr int ad_cent_atk3 = 13127;
constexpr int ad_cent_atk4 = 13128;
constexpr int ad_cent_atk5 = 13129;
constexpr int ad_cent_atk6 = 13130;
constexpr int ad_cent_atk7 = 13131;
constexpr int ad_cent_atk8 = 13132;
constexpr int ad_cent_atk9 = 13133;
constexpr int ad_cent_atk10 = 13134;
constexpr int ad_cent_atk11 = 13135;
constexpr int ad_cent_atk12 = 13136;
constexpr int ad_cent_atk13 = 13137;
constexpr int ad_cent_atk14 = 13138;
constexpr int ad_cent_paina1 = 13139;
constexpr int ad_cent_paina2 = 13140;
constexpr int ad_cent_paina3 = 13141;
constexpr int ad_cent_paina4 = 13142;
constexpr int ad_cent_painb1 = 13143;
constexpr int ad_cent_painb2 = 13144;
constexpr int ad_cent_painb3 = 13145;
constexpr int ad_cent_painb4 = 13146;
constexpr int ad_cent_painb5 = 13147;
constexpr int ad_cent_painc1 = 13148;
constexpr int ad_cent_painc2 = 13149;
constexpr int ad_cent_painc3 = 13150;
constexpr int ad_cent_painc4 = 13151;
constexpr int ad_cent_painc5 = 13152;
constexpr int ad_cent_painc6 = 13153;
constexpr int ad_cent_painc7 = 13154;
constexpr int ad_cent_painc8 = 13155;
constexpr int ad_cent_paind1 = 13156;
constexpr int ad_cent_paind2 = 13157;
constexpr int ad_cent_paind3 = 13158;
constexpr int ad_cent_paind4 = 13159;
constexpr int ad_cent_paind5 = 13160;
constexpr int ad_cent_paind6 = 13161;
constexpr int ad_cent_paind7 = 13162;
constexpr int ad_cent_paind8 = 13163;
constexpr int ad_cent_paind9 = 13164;
constexpr int ad_cent_paind10 = 13165;
constexpr int ad_cent_paind11 = 13166;
constexpr int ad_cent_paind12 = 13167;
constexpr int ad_cent_paind13 = 13168;
constexpr int ad_cent_paind14 = 13169;
constexpr int ad_cent_paind15 = 13170;
constexpr int ad_cent_paind16 = 13171;
constexpr int ad_cent_paind17 = 13172;
constexpr int ad_cent_paind18 = 13173;
constexpr int ad_cent_paind19 = 13174;
constexpr int ad_cent_pain = 13175;
constexpr int ad_cent_crash = 13176;
constexpr int ad_cent_die1 = 13177;
constexpr int ad_cent_die2 = 13178;
constexpr int ad_cent_die3 = 13179;
constexpr int ad_cent_die4 = 13180;
constexpr int ad_cent_die5 = 13181;
constexpr int ad_cent_die6 = 13182;
constexpr int ad_cent_die7 = 13183;
constexpr int ad_cent_die8 = 13184;
constexpr int ad_cent_die9 = 13185;
constexpr int ad_cent_die10 = 13186;
constexpr int ad_cent_die11 = 13187;
constexpr int ad_cent_die12 = 13188;
constexpr int ad_cent_die13 = 13189;
constexpr int ad_cent_die14 = 13190;
constexpr int ad_cent_fdie1 = 13191;
constexpr int ad_cent_fdie2 = 13192;
constexpr int ad_cent_fdie3 = 13193;
constexpr int ad_cent_fdie4 = 13194;
constexpr int ad_cent_fdie5 = 13195;
constexpr int ad_cent_fdie6 = 13196;
constexpr int ad_cent_fdie7 = 13197;
constexpr int ad_cent_fdie8 = 13198;
constexpr int ad_cent_fdie9 = 13199;
constexpr int ad_cent_fdie10 = 13200;
constexpr int ad_cent_fdie11 = 13201;
constexpr int ad_cent_die = 13202;
constexpr int ad_monster_centurion = 13203;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm enforcer_cent_hover_wav {68882}; // "enforcer/cent_hover.wav"
constexpr game::StrImm enforcer_death1_wav {55588}; // "enforcer/death1.wav"
constexpr game::StrImm enforcer_elim_pg_load_wav {68759}; // "enforcer/elim_pg_load.wav"
constexpr game::StrImm enforcer_idle1_wav {55591}; // "enforcer/idle1.wav"
constexpr game::StrImm enforcer_pain1_wav {55592}; // "enforcer/pain1.wav"
constexpr game::StrImm enforcer_pain2_wav {55593}; // "enforcer/pain2.wav"
constexpr game::StrImm enforcer_sight1_wav {53647}; // "enforcer/sight1.wav"
constexpr game::StrImm enforcer_sight2_wav {53648}; // "enforcer/sight2.wav"
constexpr game::StrImm enforcer_sight3_wav {53649}; // "enforcer/sight3.wav"
constexpr game::StrImm enforcer_sight4_wav {53650}; // "enforcer/sight4.wav"
constexpr game::StrImm progs_h_centurion_mdl {68884}; // "progs/h_centurion.mdl"
constexpr game::StrImm progs_mon_centurion_mdl {68883}; // "progs/mon_centurion.mdl"
constexpr game::StrImm was_vaporized_by_a_centurion_nl {68888}; // " was vaporized by a Centurion\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_centurion.qc:35
void ad_centurionhover (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_centurionhover);
	float t0, t1;
	// if (self.waitmin < time) {
	if (self->waitmin < G->time)
	{
		// self.waitmin = time + 4 + random()*4;
		t0 = G->time + 4.0f;
		t1 = qbi::random () * 4.0f;
		t0 = t0 + t1;
		self.set (&qfields::waitmin, t0);
		// sound(self, ad_CHAN_ITEM, "enforcer/cent_hover.wav", 1, ad_ATTN_IDLE);
		qc::sound (self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, qstr::enforcer_cent_hover_wav, 1.0f, qk::ATTN_IDLE);
	}
	// };
}

// ad/ad_mon_centurion.qc:65
static void ad_cent_run1_act (Ent)
{
	QCPP_VM ();
	// void() ad_cent_run1 =[ $stand1, ad_cent_run2 ] {
	float t0, t1;
	// ad_centurionhover();ad_monster_idle_sound();
	qc::ad_centurionhover (game::self ());
	qc::ad_monster_idle_sound (game::self ());
	// if (self.ad_meleeattack < time) {
	if (E (G->self)->ad_meleeattack < G->time)
	{
		// self.ad_meleeattack = time + 4 + (random() * 4);
		t0 = G->time + 4.0f;
		t1 = qbi::random () * 4.0f;
		t0 = t0 + t1;
		game::self ().set (&qfields::ad_meleeattack, t0);
		// self.lefty = rint(1 - self.lefty);
		game::self ().set (&qfields::lefty, qbi::rint (1.0f - E (G->self)->lefty));
	}
	// ad_ai_run(8);};
	qc::ad_ai_run (8.0f);
}

// ad/ad_mon_centurion.qc:82
void ad_cent_fire (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_fire);
	float t0;
	glm::vec3 ad_org, ad_vec, v0;
	// if (VR_AimCone_Wait(ad_cent_fire, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_cent_fire, qk::VR_AIM_NARROW) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_MUZZLEFLASH));
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_PLASMA_FIRE, 1, ad_ATTN_NORM);
	qc::sound (self, qk::CHAN_WEAPON, Str (G->ad_SOUND_PLASMA_FIRE), 1.0f, qk::ATTN_NORM);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// ad_vec = ad_SUB_orgEnemyTarget() - '0 0 12';
	ad_vec = qc::ad_SUB_orgEnemyTarget (self) - glm::vec3 (0.0f, 0.0f, 12.0f);
	// ad_vec = normalize(ad_vec - self.origin);
	ad_vec = qbi::normalize (ad_vec - self->origin);
	// ad_launch_plasma(ad_org, ad_vec, ad_CT_MONCENTURION, ad_SPEED_PLASMA);
	qc::ad_launch_plasma (self, ad_org, ad_vec, qk::ad_CT_MONCENTURION, projectile::rifleSpeed);
	// };
}

// ad/ad_mon_centurion.qc:106
static void ad_cent_atk6_act (Ent self)
{
	// void() ad_cent_atk6 =[ $attack6, ad_cent_atk7 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// if (self.health > 1) ad_cent_fire();};
	if (self->health > 1.0f)
	{
		qc::ad_cent_fire (self);
	}
}

// ad/ad_mon_centurion.qc:111
static void ad_cent_atk10_act (Ent self)
{
	// void() ad_cent_atk10 =[ $attack6, ad_cent_atk11 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// if (self.health > 1) ad_cent_fire();};
	if (self->health > 1.0f)
	{
		qc::ad_cent_fire (self);
	}
}

// ad/ad_mon_centurion.qc:164
void ad_cent_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_pain);
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// self.lip = random ();
		self.set (&qfields::lip, qbi::random ());
		// if (self.lip < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		if (self->lip < 0.5f)
		{
			qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound, 1.0f, qk::ATTN_NORM);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound (self, qk::CHAN_VOICE, self->ad_pain_sound2, 1.0f, qk::ATTN_NORM);
			// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) {
		}
		if (self->ad_pain_check == 1.0f || self->ad_pain_check == 2.0f)
		{
			// if (self.lip < 0.3) ad_cent_paina1 ();
			if (self->lip < 0.300000012f)
			{
				game::playFrame (G->ad_cent_paina1);
				// };
				return;
			}
			// else if (self.lip < 0.6) ad_cent_painb1 ();
			if (self->lip < 0.600000024f)
			{
				game::playFrame (G->ad_cent_painb1);
				// };
				return;
			}
			// else ad_cent_painc1 ();
			game::playFrame (G->ad_cent_painc1);
		}
		// };
	}
}

// ad/ad_mon_centurion.qc:187
void ad_cent_crash (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_crash);
	float t0;
	glm::vec3 v0;
	// if (self.state) {
	if (self->state != 0.0f)
	{
		// if (random() < 0.5) ad_SpawnProjectileSmoke(self.origin, 150, 50, 150);
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			qc::ad_SpawnProjectileSmoke (self->origin, 150.0f, 50.0f, 150.0f);
			// else {
			// self.oldorigin = self.origin + ad_vecrand(0,32,ad_TRUE);
		}
		else
		{
			v0 = self->origin;
			v0 = v0 + qc::ad_vecrand (0.0f, 32.0f, 1.0f);
			self.set (&qfields::oldorigin, v0);
			// ad_SpawnExplosion(ad_EXPLODE_BURST_SMOKE, self.oldorigin, "");
			qc::ad_SpawnExplosion (qk::ad_EXPLODE_BURST_SMOKE, self->oldorigin, qstr::empty);
			// if (self.flags & ad_FL_ONGROUND) {
		}
		if ((float)((int)self->flags & (int)qk::FL_ONGROUND) != 0.0f)
		{
			// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_WOOD, 1, ad_ATTN_NORM);
			qc::sound (self, qk::CHAN_WEAPON, Str (G->ad_GIB_SOUND_WOOD), 1.0f, qk::ATTN_NORM);
			// self.state = ad_FALSE;
			self.set (&qfields::state, 0.0f);
		}
		// };
	}
}

// ad/ad_mon_centurion.qc:206
static void ad_cent_die3_act (Ent)
{
	QCPP_VM ();
	// void() ad_cent_die3 =[ $death3, ad_cent_die4 ] {ad_monster_check_gib();
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();ad_cent_crash();};
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
	qc::ad_cent_crash (game::self ());
}

// ad/ad_mon_centurion.qc:223
static void ad_cent_fdie3_act (Ent)
{
	QCPP_VM ();
	// void() ad_cent_fdie3 =[ $fdeath3, ad_cent_fdie4 ] {ad_monster_check_gib();
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();ad_cent_crash();};
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
	qc::ad_cent_crash (game::self ());
}

// ad/ad_mon_centurion.qc:236
void ad_cent_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_cent_die);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// sound(self, ad_CHAN_ITEM, ad_SOUND_EMPTY, 1, ad_ATTN_IDLE);
	qc::sound (G->self, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, Str (G->ad_SOUND_EMPTY), 1.0f, qk::ATTN_IDLE);
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// self.state = ad_TRUE;
		game::self ().set (&qfields::state, 1.0f);
		// sound (self, ad_CHAN_VOICE, "enforcer/death1.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::enforcer_death1_wav, 1.0f, qk::ATTN_NORM);
		// self.velocity_x = -200 + 400*random();
		t0 = 400.0f * qbi::random ();
		QSETF (G->self, fld::velocity_x, 551572, -200.0f + t0);
		// self.velocity_y = -200 + 400*random();
		t0 = 400.0f * qbi::random ();
		QSETF (G->self, fld::velocity_y, 551577, -200.0f + t0);
		// self.velocity_z = 100 + 100*random();
		t0 = 100.0f * qbi::random ();
		QSETF (G->self, fld::velocity_z, 551582, 100.0f + t0);
		// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
		t0 = E (G->self)->flags - (float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND);
		game::self ().set (&qfields::flags, t0);
		// ad_SpawnExplosion(ad_EXPLODE_BIG, self.origin, ad_SOUND_REXP3);
		qc::ad_SpawnExplosion (G->QVR_HS_LEFT_SHOULDER_HOLSTER_, E (G->self)->origin, Str (G->ad_SOUND_REXP3));
		// if (random() > 0.5) ad_cent_die1 ();
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			game::playFrame (G->ad_cent_die1);
			// };
			return;
		}
		// else ad_cent_fdie1 ();
		game::playFrame (G->ad_cent_fdie1);
	}
	// };
}

// ad/ad_mon_centurion.qc:263
void ad_monster_centurion ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_centurion);
	const Ent self = game::self ();
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == 1.0f)
	{
		return;
	}
	// self.mdl = "progs/mon_centurion.mdl";
	self.set (&qfields::mdl, qstr::progs_mon_centurion_mdl);
	// self.ad_headmdl = "progs/h_centurion.mdl";
	self.set (&qfields::ad_headmdl, qstr::progs_h_centurion_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (ad_MODEL_PROJ_PLASMA);
	bi::precache_model (Str (G->ad_MODEL_PROJ_PLASMA));
	// precache_sound ("enforcer/death1.wav");
	bi::precache_sound (qstr::enforcer_death1_wav);
	// self.ad_pain_sound = "enforcer/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::enforcer_pain1_wav);
	// self.ad_pain_sound2 = "enforcer/pain2.wav";
	self.set (&qfields::ad_pain_sound2, qstr::enforcer_pain2_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound (self.ad_pain_sound2);
	bi::precache_sound (self->ad_pain_sound2);
	// self.ad_idle_sound = "enforcer/idle1.wav";
	self.set (&qfields::ad_idle_sound, qstr::enforcer_idle1_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// self.ad_sight_sound = "enforcer/sight1.wav";
	self.set (&qfields::ad_sight_sound, qstr::enforcer_sight1_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// precache_sound ("enforcer/sight2.wav");
	bi::precache_sound (qstr::enforcer_sight2_wav);
	// precache_sound ("enforcer/sight3.wav");
	bi::precache_sound (qstr::enforcer_sight3_wav);
	// precache_sound ("enforcer/sight4.wav");
	bi::precache_sound (qstr::enforcer_sight4_wav);
	// precache_sound ("enforcer/elim_pg_load.wav");
	bi::precache_sound (qstr::enforcer_elim_pg_load_wav);
	// precache_sound (ad_SOUND_PLASMA_FIRE);
	bi::precache_sound (Str (G->ad_SOUND_PLASMA_FIRE));
	// precache_sound (ad_SOUND_PLASMA_HIT);
	bi::precache_sound (Str (G->ad_SOUND_PLASMA_HIT));
	// precache_sound ("enforcer/cent_hover.wav");
	bi::precache_sound (qstr::enforcer_cent_hover_wav);
	// precache_sound (ad_GIB_SOUND_WOOD);
	bi::precache_sound (Str (G->ad_GIB_SOUND_WOOD));
	// if (self.ad_poisonous) {
	if (self->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		self.set (&qfields::ad_gibtype, qk::ad_GIBTYPE_POISON);
		// precache_model (ad_MODEL_PROJ_PLASMAGRN);
		bi::precache_model (Str (G->ad_MODEL_PROJ_PLASMAGRN));
	}
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, qk::ad_BBOX_TALL);
	}
	// if (self.health < 1) self.health = 120;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 120.0f);
	}
	// self.ad_gibhealth = -35;
	self.set (&qfields::ad_gibhealth, -35.0f);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.yaw_speed = 35;    // Can turn really fast
	self.set (&qfields::yaw_speed, 35.0f);
	// self.ad_pain_flinch = 60;    // high pain tolerance
	self.set (&qfields::ad_pain_flinch, 60.0f);
	// self.ad_pain_longanim = ad_FALSE;   // Not using D pain, too slow
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_steptype = ad_FS_FLYING;   // Silent feet
	self.set (&qfields::ad_steptype, qk::ad_FS_FLYING);
	// if (self.height < 1) self.height = ad_MONAI_ABOVEDIST; // Custom height
	if (self->height < 1.0f)
	{
		self.set (&qfields::height, qk::ad_MONAI_ABOVEDIST);
	}
	// if (!self.ad_exactskin) self.ad_randomskin = 6;
	if (!QI (self->ad_exactskin))
	{
		self.set (&qfields::ad_randomskin, 6.0f);
	}
	// if (self.ammo_cells < 0) self.ammo_cells = 0;
	if (self->ammo_cells < 0.0f)
	{
		self.set (&qfields::ammo_cells, 0.0f);
		// else if (self.ammo_cells == 0) self.ammo_cells = 3;
	}
	else if (self->ammo_cells == 0.0f)
	{
		self.set (&qfields::ammo_cells, 3.0f);
	}
	// self.ad_attack_offset = '28 8.5 24';
	self.set (&qfields::ad_attack_offset, glm::vec3 (28.0f, 8.5f, 24.0f));
	// self.ad_deathstring = " was vaporized by a Centurion\n";
	self.set (&qfields::ad_deathstring, qstr::was_vaporized_by_a_centurion_nl);
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_CenturionCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_CenturionCheckAttack);
	// self.ad_th_stand = ad_cent_stand1;
	self.set (&qfields::ad_th_stand, G->ad_cent_stand1);
	// self.ad_th_walk = ad_cent_walk1;
	self.set (&qfields::ad_th_walk, G->ad_cent_walk1);
	// self.ad_th_run = ad_cent_run1;
	self.set (&qfields::ad_th_run, G->ad_cent_run1);
	// self.ad_th_pain = ad_cent_pain;
	self.set (&qfields::ad_th_pain, G->ad_cent_pain);
	// self.ad_th_die = ad_cent_die;
	self.set (&qfields::ad_th_die, G->ad_cent_die);
	// self.ad_th_missile = ad_cent_atk1;
	self.set (&qfields::ad_th_missile, G->ad_cent_atk1);
	// self.ad_classtype = ad_CT_MONCENTURION;
	self.set (&qfields::ad_classtype, qk::ad_CT_MONCENTURION);
	// self.ad_classgroup = ad_CG_ENFORCER;
	self.set (&qfields::ad_classgroup, qk::ad_CG_ENFORCER);
	// self.ad_classmove = ad_MON_MOVEFLY;
	self.set (&qfields::ad_classmove, qk::ad_MON_MOVEFLY);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_centurion[] = {
	// ad/ad_mon_centurion.qc:43
	{fnum::ad_cent_stand1, 0, fnum::ad_cent_stand2, [] (Ent self) { qc::ad_centurionhover (self); qc::ad_monster_idle_sound (game::self ()); qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_cent_stand2, 1, fnum::ad_cent_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand2
	{fnum::ad_cent_stand3, 2, fnum::ad_cent_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand3
	{fnum::ad_cent_stand4, 3, fnum::ad_cent_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand4
	{fnum::ad_cent_stand5, 4, fnum::ad_cent_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $stand5
	{fnum::ad_cent_stand6, 5, fnum::ad_cent_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $stand6
	{fnum::ad_cent_stand7, 6, fnum::ad_cent_stand8, [] (Ent) { qc::ad_ai_stand (); }}, // $stand7
	{fnum::ad_cent_stand8, 7, fnum::ad_cent_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $stand8

	// ad/ad_mon_centurion.qc:54
	{fnum::ad_cent_walk1, 0, fnum::ad_cent_walk2, [] (Ent self) { qc::ad_centurionhover (self); qc::ad_monster_idle_sound (game::self ()); qc::ad_ai_walk (4.0f); }}, // $stand1
	{fnum::ad_cent_walk2, 1, fnum::ad_cent_walk3, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $stand2
	{fnum::ad_cent_walk3, 2, fnum::ad_cent_walk4, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $stand3
	{fnum::ad_cent_walk4, 3, fnum::ad_cent_walk5, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $stand4
	{fnum::ad_cent_walk5, 4, fnum::ad_cent_walk6, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $stand5
	{fnum::ad_cent_walk6, 5, fnum::ad_cent_walk7, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $stand6
	{fnum::ad_cent_walk7, 6, fnum::ad_cent_walk8, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $stand7
	{fnum::ad_cent_walk8, 7, fnum::ad_cent_walk1, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $stand8

	// ad/ad_mon_centurion.qc:65
	{fnum::ad_cent_run1, 0, fnum::ad_cent_run2, ad_cent_run1_act}, // $stand1
	{fnum::ad_cent_run2, 1, fnum::ad_cent_run3, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $stand2
	{fnum::ad_cent_run3, 2, fnum::ad_cent_run4, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $stand3
	{fnum::ad_cent_run4, 3, fnum::ad_cent_run5, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $stand4
	{fnum::ad_cent_run5, 4, fnum::ad_cent_run6, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $stand5
	{fnum::ad_cent_run6, 5, fnum::ad_cent_run7, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $stand6
	{fnum::ad_cent_run7, 6, fnum::ad_cent_run8, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $stand7
	{fnum::ad_cent_run8, 7, fnum::ad_cent_run1, [] (Ent) { qc::ad_ai_run (8.0f); }}, // $stand8

	// ad/ad_mon_centurion.qc:100
	{fnum::ad_cent_atk1, 8, fnum::ad_cent_atk2, [] (Ent self) { qc::sound (self, qk::CHAN_WEAPON, qstr::enforcer_elim_pg_load_wav, 1.0f, qk::ATTN_NORM); }}, // $attack1
	{fnum::ad_cent_atk2, 9, fnum::ad_cent_atk3, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack2
	{fnum::ad_cent_atk3, 10, fnum::ad_cent_atk4, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack3
	{fnum::ad_cent_atk4, 11, fnum::ad_cent_atk5, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack4
	{fnum::ad_cent_atk5, 12, fnum::ad_cent_atk6, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack5
	{fnum::ad_cent_atk6, 13, fnum::ad_cent_atk7, ad_cent_atk6_act}, // $attack6
	{fnum::ad_cent_atk7, 14, fnum::ad_cent_atk8}, // $attack7
	{fnum::ad_cent_atk8, 15, fnum::ad_cent_atk9}, // $attack8
	{fnum::ad_cent_atk9, 12, fnum::ad_cent_atk10, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack5
	{fnum::ad_cent_atk10, 13, fnum::ad_cent_atk11, ad_cent_atk10_act}, // $attack6
	{fnum::ad_cent_atk11, 14, fnum::ad_cent_atk12}, // $attack7
	{fnum::ad_cent_atk12, 15, fnum::ad_cent_atk13}, // $attack8
	{fnum::ad_cent_atk13, 16, fnum::ad_cent_atk14, [] (Ent self) { qc::ad_ai_face (self); }}, // $attack9
	{fnum::ad_cent_atk14, 17, fnum::ad_cent_run1, [] (Ent self) { QCPP_VM (); qc::ad_ai_face (self); qc::ad_SUB_CheckRefire (self, G->ad_cent_atk1); }}, // $attack10

	// ad/ad_mon_centurion.qc:119
	{fnum::ad_cent_paina1, 43, fnum::ad_cent_paina2}, // $paina1
	{fnum::ad_cent_paina2, 44, fnum::ad_cent_paina3}, // $paina2
	{fnum::ad_cent_paina3, 45, fnum::ad_cent_paina4}, // $paina3
	{fnum::ad_cent_paina4, 46, fnum::ad_cent_run1}, // $paina4

	// ad/ad_mon_centurion.qc:125
	{fnum::ad_cent_painb1, 47, fnum::ad_cent_painb2}, // $painb1
	{fnum::ad_cent_painb2, 48, fnum::ad_cent_painb3}, // $painb2
	{fnum::ad_cent_painb3, 49, fnum::ad_cent_painb4}, // $painb3
	{fnum::ad_cent_painb4, 50, fnum::ad_cent_painb5}, // $painb4
	{fnum::ad_cent_painb5, 51, fnum::ad_cent_run1}, // $painb5

	// ad/ad_mon_centurion.qc:132
	{fnum::ad_cent_painc1, 52, fnum::ad_cent_painc2}, // $painc1
	{fnum::ad_cent_painc2, 53, fnum::ad_cent_painc3}, // $painc2
	{fnum::ad_cent_painc3, 54, fnum::ad_cent_painc4}, // $painc3
	{fnum::ad_cent_painc4, 55, fnum::ad_cent_painc5}, // $painc4
	{fnum::ad_cent_painc5, 56, fnum::ad_cent_painc6}, // $painc5
	{fnum::ad_cent_painc6, 57, fnum::ad_cent_painc7}, // $painc6
	{fnum::ad_cent_painc7, 58, fnum::ad_cent_painc8}, // $painc7
	{fnum::ad_cent_painc8, 59, fnum::ad_cent_run1}, // $painc8

	// ad/ad_mon_centurion.qc:142
	{fnum::ad_cent_paind1, 60, fnum::ad_cent_paind2}, // $paind1
	{fnum::ad_cent_paind2, 61, fnum::ad_cent_paind3}, // $paind2
	{fnum::ad_cent_paind3, 62, fnum::ad_cent_paind4}, // $paind3
	{fnum::ad_cent_paind4, 63, fnum::ad_cent_paind5, [] (Ent self) { qc::ad_ai_painforward (self, 2.0f); }}, // $paind4
	{fnum::ad_cent_paind5, 64, fnum::ad_cent_paind6, [] (Ent self) { qc::ad_ai_painforward (self, 1.0f); }}, // $paind5
	{fnum::ad_cent_paind6, 65, fnum::ad_cent_paind7}, // $paind6
	{fnum::ad_cent_paind7, 66, fnum::ad_cent_paind8}, // $paind7
	{fnum::ad_cent_paind8, 67, fnum::ad_cent_paind9}, // $paind8
	{fnum::ad_cent_paind9, 68, fnum::ad_cent_paind10}, // $paind9
	{fnum::ad_cent_paind10, 69, fnum::ad_cent_paind11}, // $paind10
	{fnum::ad_cent_paind11, 70, fnum::ad_cent_paind12, [] (Ent self) { qc::ad_ai_painforward (self, 1.0f); }}, // $paind11
	{fnum::ad_cent_paind12, 71, fnum::ad_cent_paind13, [] (Ent self) { qc::ad_ai_painforward (self, 1.0f); }}, // $paind12
	{fnum::ad_cent_paind13, 72, fnum::ad_cent_paind14, [] (Ent self) { qc::ad_ai_painforward (self, 1.0f); }}, // $paind13
	{fnum::ad_cent_paind14, 73, fnum::ad_cent_paind15}, // $paind14
	{fnum::ad_cent_paind15, 74, fnum::ad_cent_paind16}, // $paind15
	{fnum::ad_cent_paind16, 75, fnum::ad_cent_paind17, [] (Ent self) { qc::ad_ai_pain (self, 1.0f); }}, // $paind16
	{fnum::ad_cent_paind17, 76, fnum::ad_cent_paind18, [] (Ent self) { qc::ad_ai_pain (self, 1.0f); }}, // $paind17
	{fnum::ad_cent_paind18, 77, fnum::ad_cent_paind19}, // $paind18
	{fnum::ad_cent_paind19, 78, fnum::ad_cent_run1}, // $paind19

	// ad/ad_mon_centurion.qc:204
	{fnum::ad_cent_die1, 18, fnum::ad_cent_die2, [] (Ent self) { qc::ad_cent_crash (self); }}, // $death1
	{fnum::ad_cent_die2, 19, fnum::ad_cent_die3, [] (Ent) { qc::ad_monster_check_gib (); qc::ad_cent_crash (game::self ()); }}, // $death2
	{fnum::ad_cent_die3, 20, fnum::ad_cent_die4, ad_cent_die3_act}, // $death3
	{fnum::ad_cent_die4, 21, fnum::ad_cent_die5, [] (Ent self) { qc::ad_cent_crash (self); }}, // $death4
	{fnum::ad_cent_die5, 22, fnum::ad_cent_die6, [] (Ent self) { qc::ad_cent_crash (self); }}, // $death5
	{fnum::ad_cent_die6, 23, fnum::ad_cent_die7, [] (Ent self) { qc::ad_cent_crash (self); }}, // $death6
	{fnum::ad_cent_die7, 24, fnum::ad_cent_die8, [] (Ent self) { qc::ad_cent_crash (self); }}, // $death7
	{fnum::ad_cent_die8, 25, fnum::ad_cent_die9, [] (Ent self) { qc::ad_cent_crash (self); }}, // $death8
	{fnum::ad_cent_die9, 26, fnum::ad_cent_die10, [] (Ent self) { qc::ad_cent_crash (self); }}, // $death9
	{fnum::ad_cent_die10, 27, fnum::ad_cent_die11, [] (Ent self) { qc::ad_cent_crash (self); }}, // $death10
	{fnum::ad_cent_die11, 28, fnum::ad_cent_die12, [] (Ent self) { qc::ad_cent_crash (self); }}, // $death11
	{fnum::ad_cent_die12, 29, fnum::ad_cent_die13, [] (Ent self) { qc::ad_cent_crash (self); }}, // $death12
	{fnum::ad_cent_die13, 30, fnum::ad_cent_die14, [] (Ent self) { qc::ad_monster_death_postcheck (self); qc::ad_cent_crash (self); }}, // $death13
	{fnum::ad_cent_die14, 31, fnum::ad_cent_die14, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death14

	// ad/ad_mon_centurion.qc:221
	{fnum::ad_cent_fdie1, 32, fnum::ad_cent_fdie2, [] (Ent self) { qc::ad_cent_crash (self); }}, // $fdeath1
	{fnum::ad_cent_fdie2, 33, fnum::ad_cent_fdie3, [] (Ent) { qc::ad_monster_check_gib (); qc::ad_cent_crash (game::self ()); }}, // $fdeath2
	{fnum::ad_cent_fdie3, 34, fnum::ad_cent_fdie4, ad_cent_fdie3_act}, // $fdeath3
	{fnum::ad_cent_fdie4, 35, fnum::ad_cent_fdie5, [] (Ent self) { qc::ad_cent_crash (self); }}, // $fdeath4
	{fnum::ad_cent_fdie5, 36, fnum::ad_cent_fdie6, [] (Ent self) { qc::ad_cent_crash (self); }}, // $fdeath5
	{fnum::ad_cent_fdie6, 37, fnum::ad_cent_fdie7, [] (Ent self) { qc::ad_cent_crash (self); }}, // $fdeath6
	{fnum::ad_cent_fdie7, 38, fnum::ad_cent_fdie8, [] (Ent self) { qc::ad_cent_crash (self); }}, // $fdeath7
	{fnum::ad_cent_fdie8, 39, fnum::ad_cent_fdie9, [] (Ent self) { qc::ad_cent_crash (self); }}, // $fdeath8
	{fnum::ad_cent_fdie9, 40, fnum::ad_cent_fdie10, [] (Ent self) { qc::ad_cent_crash (self); }}, // $fdeath9
	{fnum::ad_cent_fdie10, 41, fnum::ad_cent_fdie11, [] (Ent self) { qc::ad_monster_death_postcheck (self); qc::ad_cent_crash (self); }}, // $fdeath10
	{fnum::ad_cent_fdie11, 42, fnum::ad_cent_fdie11, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $fdeath11
};
// clang-format on
extern const game::FrameTable ad_mon_centurion_frames {frames_ad_mon_centurion, (int)Q_COUNTOF (frames_ad_mon_centurion)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_centurionhover ()
{
	float* const qg = qcvm->globals;
	qc::ad_centurionhover (game::self ());
	QCPP_DONEG ();
}
void ad_cent_fire ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_fire (game::self ());
	QCPP_DONEG ();
}
void ad_cent_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_cent_crash ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_crash (game::self ());
	QCPP_DONEG ();
}
void ad_cent_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_cent_die ();
	QCPP_DONEG ();
}
void ad_monster_centurion ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_centurion ();
	QCPP_DONEG ();
}
} // namespace qct
