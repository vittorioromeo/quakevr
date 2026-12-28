// ad_mon_steelclaw.cpp -- the game code of QuakeC's ad/ad_mon_steelclaw.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_steelclaw.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_steelclaw.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ad_movespeed = 3089;
constexpr int pos1 = 530;
constexpr int ad_pain_finished = 3035;
constexpr int ad_jumprange_x = 3540;
constexpr int ad_jumprange_y = 3541;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_steelc_idle1 = 17354;
constexpr int ad_steelc_idle2 = 17355;
constexpr int ad_steelc_idle3 = 17356;
constexpr int ad_steelc_idle4 = 17357;
constexpr int ad_steelc_idle5 = 17358;
constexpr int ad_steelc_idle6 = 17359;
constexpr int ad_steelc_idle7 = 17360;
constexpr int ad_steelc_idle8 = 17361;
constexpr int ad_steelc_idle9 = 17362;
constexpr int ad_steelc_idle10 = 17363;
constexpr int ad_steelc_idle11 = 17364;
constexpr int ad_steelc_idle12 = 17365;
constexpr int ad_steelc_idle13 = 17366;
constexpr int ad_steelc_walk1 = 17367;
constexpr int ad_steelc_walk2 = 17368;
constexpr int ad_steelc_walk3 = 17369;
constexpr int ad_steelc_walk4 = 17370;
constexpr int ad_steelc_walk5 = 17371;
constexpr int ad_steelc_walk6 = 17372;
constexpr int ad_steelc_walk7 = 17373;
constexpr int ad_steelc_walk8 = 17374;
constexpr int ad_steelc_runpause = 17375;
constexpr int ad_steelc_runp1 = 17376;
constexpr int ad_steelc_runp2 = 17377;
constexpr int ad_steelc_runp3 = 17378;
constexpr int ad_steelc_runp4 = 17379;
constexpr int ad_steelc_runp5 = 17380;
constexpr int ad_steelc_runp6 = 17381;
constexpr int ad_steelc_runp7 = 17382;
constexpr int ad_steelc_runp8 = 17383;
constexpr int ad_steelc_runp9 = 17384;
constexpr int ad_steelc_runp10 = 17385;
constexpr int ad_steelc_runp11 = 17386;
constexpr int ad_steelc_runp12 = 17387;
constexpr int ad_steelc_runp13 = 17388;
constexpr int ad_steelc_checkpause = 17389;
constexpr int ad_steelc_run1 = 17390;
constexpr int ad_steelc_run2 = 17391;
constexpr int ad_steelc_run3 = 17392;
constexpr int ad_steelc_run4 = 17393;
constexpr int ad_steelc_run5 = 17394;
constexpr int ad_steelc_run6 = 17395;
constexpr int ad_steelc_run7 = 17396;
constexpr int ad_steelc_run8 = 17397;
constexpr int ad_steelc_slide1 = 17398;
constexpr int ad_steelc_slide2 = 17399;
constexpr int ad_steelc_slide3 = 17400;
constexpr int ad_steelc_slide4 = 17401;
constexpr int ad_steelc_slide5 = 17402;
constexpr int ad_steelc_slide6 = 17403;
constexpr int ad_steelc_slide7 = 17404;
constexpr int ad_steelc_slide8 = 17405;
constexpr int ad_steelc_melee = 17406;
constexpr int ad_steelc_bite1 = 17407;
constexpr int ad_steelc_bite2 = 17408;
constexpr int ad_steelc_bite3 = 17409;
constexpr int ad_steelc_bite4 = 17410;
constexpr int ad_steelc_bite5 = 17411;
constexpr int ad_steelc_bite6 = 17412;
constexpr int ad_steelc_bite7 = 17413;
constexpr int ad_steelc_bite8 = 17414;
constexpr int ad_steelc_bite9 = 17415;
constexpr int ad_steelc_JumpTouch = 17416;
constexpr int ad_steelc_leap1 = 17417;
constexpr int ad_steelc_leap2 = 17418;
constexpr int ad_steelc_leap3 = 17419;
constexpr int ad_steelc_leap4 = 17420;
constexpr int ad_steelc_leap5 = 17421;
constexpr int ad_steelc_leap6 = 17422;
constexpr int ad_steelc_leap7 = 17423;
constexpr int ad_steelc_leap8 = 17424;
constexpr int ad_steelc_leap9 = 17425;
constexpr int ad_steelc_leap10 = 17426;
constexpr int ad_steelc_paind1 = 17427;
constexpr int ad_steelc_paind2 = 17428;
constexpr int ad_steelc_paind3 = 17429;
constexpr int ad_steelc_paind4 = 17430;
constexpr int ad_steelc_paind5 = 17431;
constexpr int ad_steelc_painu1 = 17432;
constexpr int ad_steelc_painu2 = 17433;
constexpr int ad_steelc_painu3 = 17434;
constexpr int ad_steelc_painu4 = 17435;
constexpr int ad_steelc_pain = 17436;
constexpr int ad_steelc_die1 = 17437;
constexpr int ad_steelc_die2 = 17438;
constexpr int ad_steelc_die3 = 17439;
constexpr int ad_steelc_die4 = 17440;
constexpr int ad_steelc_die5 = 17441;
constexpr int ad_steelc_die6 = 17442;
constexpr int ad_steelc_die7 = 17443;
constexpr int ad_steelc_die8 = 17444;
constexpr int ad_steelc_die9 = 17445;
constexpr int ad_steelc_die10 = 17446;
constexpr int ad_steelc_die = 17447;
constexpr int ad_monster_steelclaw = 17448;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm progs_gib_steelbody_mdl {69573}; // "progs/gib_steelbody.mdl"
constexpr game::StrImm progs_gib_steelleg_mdl {69572}; // "progs/gib_steelleg.mdl"
constexpr game::StrImm progs_h_steelclaw_mdl {69571}; // "progs/h_steelclaw.mdl"
constexpr game::StrImm progs_mon_steelclaw_mdl {69570}; // "progs/mon_steelclaw.mdl"
constexpr game::StrImm steelclaw_attackmunch_wav {69565}; // "steelclaw/attackmunch.wav"
constexpr game::StrImm steelclaw_attacktear_wav {69566}; // "steelclaw/attacktear.wav"
constexpr game::StrImm steelclaw_death1_wav {69578}; // "steelclaw/death1.wav"
constexpr game::StrImm steelclaw_idle1_wav {69574}; // "steelclaw/idle1.wav"
constexpr game::StrImm steelclaw_idle2_wav {69575}; // "steelclaw/idle2.wav"
constexpr game::StrImm steelclaw_jumpattack1_wav {69568}; // "steelclaw/jumpattack1.wav"
constexpr game::StrImm steelclaw_jumpattack2_wav {69569}; // "steelclaw/jumpattack2.wav"
constexpr game::StrImm steelclaw_jumphit_wav {69567}; // "steelclaw/jumphit.wav"
constexpr game::StrImm steelclaw_jumpland_wav {69579}; // "steelclaw/jumpland.wav"
constexpr game::StrImm steelclaw_pain1_wav {69576}; // "steelclaw/pain1.wav"
constexpr game::StrImm steelclaw_pain2_wav {69577}; // "steelclaw/pain2.wav"
constexpr game::StrImm steelclaw_sight1_wav {69580}; // "steelclaw/sight1.wav"
constexpr game::StrImm was_bled_out_by_a_steelclaw {69581}; // " was bled out by a Steelclaw\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_mon_steelclaw.qc:72
void ad_steelc_runpause ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_steelc_runpause);
	// if (!self.enemy) return;
	if (!E (G->self)->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (self.jump_flag < time) self.ad_th_run();
	if (E (G->self)->jump_flag < G->time)
	{
		QCALLD (E (G->self)->ad_th_run);
	}
	// self.ad_enemydist = ad_range_distance(self.enemy, ad_FALSE);
	F (OFS_RETURN) = qc::ad_range_distance (game::self (), Ent (QI (E (G->self)->enemy.bits ())), G->cVR_OffHand);
	game::self ().set (&qfields::ad_enemydist, F (OFS_RETURN));
	// if (self.ad_enemydist < ad_MONAI_RUNPAUSE) self.ad_th_run();
	if (E (G->self)->ad_enemydist < G->VR_HANDGUARD_MAIN_)
	{
		QCALLD (E (G->self)->ad_th_run);
	}
	// };
}

// ad/ad_mon_steelclaw.qc:100
void ad_steelc_checkpause (float ad_dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_steelc_checkpause);
	int t0, t1;
	// if (!self.enemy) return;
	if (!E (G->self)->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// self.ad_movespeed = self.ad_movespeed + 1;
	t1 = QCPP_ADDRESS (G->self, fld::ad_movespeed, 585035);
	QCPP_STOREP (t1, QI (E (G->self)->ad_movespeed + 1.0f));
	// ad_ai_run(ad_dist + self.ad_movespeed);
	qc::ad_ai_run (ad_dist + E (G->self)->ad_movespeed);
	// if (self.ad_enemydist < ad_MONAI_RUNPAUSE) return;
	if (E (G->self)->ad_enemydist < G->VR_HANDGUARD_MAIN_)
	{
		return;
	}
	// if (self.ad_movespeed > 7 && random() < 0.2) {
	t0 = QI (E (G->self)->ad_movespeed > 7.0f);
	if (t0)
	{
		t1 = QI (qbi::random () < 0.200000003f);
	}
	if (QF (t0) && QF (t1))
	{
		// self.jump_flag = time + random();
		F (OFS_RETURN) = qbi::random ();
		game::self ().set (&qfields::jump_flag, G->time + F (OFS_RETURN));
		// self.think = ad_steelc_runp1;
		game::self ().set (&qfields::think, G->ad_steelc_runp1);
	}
	// };
}

// ad/ad_mon_steelclaw.qc:120
static void ad_steelc_run1_act (Ent)
{
	// void() ad_steelc_run1 =[ $walk1, ad_steelc_run2 ] {self.ad_movespeed = 0; ad_monster_idle_sound();ad_steelc_checkpause(8);};
	game::self ().set (&qfields::ad_movespeed, 0.0f);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_steelc_checkpause (8.0f);
}

// ad/ad_mon_steelclaw.qc:143
void ad_steelc_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_steelc_melee);
	float ad_ldmg;
	int t0;
	// if (!self.enemy) return;
	if (!E (G->self)->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// ad_ai_charge(10);         // Get closer for extra bite
	qc::ad_ai_charge (game::self (), 10.0f);
	// ad_ai_damagebreakable(10);       // Damage any breakables
	qc::ad_ai_damagebreakable (10.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEESTEELCLAW,ad_FALSE), ad_FALSE, ad_FALSE)) return; // Too far away // AD support: reach and melee arc (fight.qc
	F (OFS_PARM0) = qc::ad_ai_checkmelee (game::self (), G->VR_MELEE_TIPJUMP_, G->cVR_OffHand);
	F (OFS_PARM1) = G->cVR_OffHand;
	F (OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL (585147, 3, qct::VR_MeleeBlow);
	if (!QI (F (OFS_RETURN)))
	{
		return;
	}
	// if (!self.enemy.takedamage) return;
	if (!QI (E (E (G->self)->enemy)->takedamage))
	{
		return;
	}
	// if (random() < 0.5) sound(self, ad_CHAN_WEAPON, "steelclaw/attackmunch.wav", ad_TRUE, ad_TRUE);
	t0 = QI (qbi::random () < 0.5f);
	if (t0)
	{
		qc::sound (G->self, G->TRUE_, qstr::steelclaw_attackmunch_wav, G->TRUE_, G->TRUE_);
		// else sound(self, ad_CHAN_WEAPON, "steelclaw/attacktear.wav", ad_TRUE, ad_TRUE);
	}
	else
	{
		qc::sound (G->self, G->TRUE_, qstr::steelclaw_attacktear_wav, G->TRUE_, G->TRUE_);
		// ad_ldmg = (random() + random() + random()) * 3;
	}
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	ad_ldmg = QF (t0) * 3.0f;
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_ldmg, G->TRUE_);
	// ad_spawn_touchblood (self, self.enemy, ad_ldmg*3);
	qc::ad_spawn_touchblood (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_ldmg * 3.0f);
	// };
}

// ad/ad_mon_steelclaw.qc:172
static void ad_steelc_bite3_act (Ent self)
{
	QCPP_VM ();
	// void() ad_steelc_bite3 = [ $atkup7, ad_steelc_bite4 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// if (!ad_ai_checkmelee(ad_MONAI_MELEESPIDER,ad_FALSE) && self.health > 0)
	if (!qc::ad_ai_checkmelee (self, G->VR_MELEE_TIPJUMP_, G->cVR_OffHand) && self->health > 0.0f)
	{
		// self.think = ad_steelc_bite9;};
		self.set (&qfields::think, G->ad_steelc_bite9);
	}
}

// ad/ad_mon_steelclaw.qc:186
void ad_steelc_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_steelc_JumpTouch);
	float t0;
	// if (self.health <= 0) return;
	if (E (G->self)->health <= 0.0f)
	{
		return;
	}
	// ad_ai_jumpbreakable(20);   // Damage any breakables
	qc::ad_ai_jumpbreakable (20.0f);
	// self.touch = ad_SUB_Null;   // No more touching
	game::self ().set (&qfields::touch, G->ad_SUB_Null);
	// self.count = self.count + 1; // Total amount of touch jumps
	game::self ().set (&qfields::count, E (G->self)->count + 1.0f);
	// self.think = self.ad_th_jumpexit; // Exit frame
	game::self ().set (&qfields::think, E (G->self)->ad_th_jumpexit);
	// self.ad_jumptouch = other;   // Keep track of touch target
	game::self ().set (&qfields::ad_jumptouch, G->other);
	// if (self.ad_classgroup != other.ad_classgroup && other.takedamage) {
	t0 = E (G->self)->ad_classgroup != E (G->other)->ad_classgroup;
	if (t0 && E (G->other)->takedamage)
	{
		// sound (self, ad_CHAN_VOICE, "steelclaw/jumphit.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::steelclaw_jumphit_wav, 1.0f, G->TRUE_);
		// ad_BleedDeBuff(other);
		qc::ad_BleedDeBuff (G->other);
		// ad_spawn_touchblood (self, self.enemy, 100);
		qc::ad_spawn_touchblood (G->self, Ent (QI (E (G->self)->enemy.bits ())), 100.0f);
	}
	// if (!checkbottom(self)) {
	t0 = bi::checkbottom (G->self);
	if (!QI (t0))
	{
		// if (self.flags & ad_FL_ONGROUND) {
		if ((float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// if (self.count < 2)  self.think = self.ad_th_jump;
			if (E (G->self)->count < 2.0f)
			{
				game::self ().set (&qfields::think, E (G->self)->ad_th_jump);
			}
			// self.nextthink = time + 0.1;
		}
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_steelclaw.qc:215
static void ad_steelc_leap1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_steelc_leap1 =[ $jump1, ad_steelc_leap2 ] {ad_ai_face();
	float t0;
	qc::ad_ai_face (self);
	// self.jump_flag = time + ad_MONAI_JUMPSTEELTIME; // Stop jumping so much
	self.set (&qfields::jump_flag, G->time + G->TRUE_);
	// if (random() > 0.5) {
	t0 = qbi::random () > 0.5f;
	if (QI (t0))
	{
		// self.volume = 0.5 + (random()*0.5);
		t0 = qbi::random () * 0.5f;
		self.set (&qfields::volume, 0.5f + t0);
		// if (self.lefty < 1) sound (self, ad_CHAN_VOICE, "steelclaw/jumpattack1.wav", self.volume, ad_ATTN_NORM);
		if (self->lefty < 1.0f)
		{
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::steelclaw_jumpattack1_wav, self->volume, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, "steelclaw/jumpattack2.wav", self.volume, ad_ATTN_NORM);
		}
		else
		{
			qc::sound (self, G->VR_ATT_DAGGER_, qstr::steelclaw_jumpattack2_wav, self->volume, G->TRUE_);
			// self.lefty = 1 - self.lefty;
		}
		self.set (&qfields::lefty, 1.0f - self->lefty);
	}
	// };
}

// ad/ad_mon_steelclaw.qc:225
static void ad_steelc_leap3_act (Ent self)
{
	QCPP_VM ();
	// void() ad_steelc_leap3 =[ $jump5, ad_steelc_leap4 ] {ad_ai_face();
	float t0;
	glm::vec3 v0;
	qc::ad_ai_face (self);
	// self.ad_attack_speed = self.ad_jumpdist_x + (random()*self.ad_jumpdist_z);
	t0 = self->ad_jumpdist.x;
	F (OFS_RETURN) = qbi::random ();
	t0 = t0 + (F (OFS_RETURN) * self->ad_jumpdist.z);
	self.set (&qfields::ad_attack_speed, t0);
	// self.pos2 = self.enemy.origin + '0 0 24';
	v0 = E (self->enemy)->origin + glm::vec3 (0.0f, 0.0f, 24.0f);
	self.set (&qfields::pos2, v0);
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.pos2, self.ad_attack_speed);
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, G->IID_LAVA_NAILGUN_, self->origin, self->pos2, self->ad_attack_speed));
	// self.pos1 = vectoangles(self.pos2 - self.origin);
	self.set (&qfields::pos1, bi::vectoangles (self->pos2 - self->origin));
	// self.pos1_x = -self.ad_attack_elev;
	QSETF (self, fld::pos1, 585347, 0.0f - self->ad_attack_elev);
	// makevectors (self.pos1);
	bi::makevectors (self->pos1);
	// self.velocity = v_forward * self.ad_attack_speed;
	v0 = G->v_forward * self->ad_attack_speed;
	self.set (&qfields::velocity, v0);
	// self.jump_flag = time + ad_MONAI_JUMPSTEELTIME; // Stop jumping so much
	self.set (&qfields::jump_flag, G->time + G->TRUE_);
	// self.touch = ad_steelc_JumpTouch;
	self.set (&qfields::touch, G->ad_steelc_JumpTouch);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_);
	self.set (&qfields::flags, t0);
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_steelclaw.qc:244
static void ad_steelc_leap7_act (Ent self)
{
	QCPP_VM ();
	// void() ad_steelc_leap7 =[ $jump10, ad_steelc_leap8 ] {
	float t0, t1;
	// if (ad_CheckZeroVector(self.velocity) || self.oldorigin == self.origin) {
	t0 = qc::ad_CheckZeroVector (self->velocity);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = qveq (self->oldorigin, self->origin);
	}
	if (t0 || t1)
	{
		// self.ideal_yaw = random() * 360; //random jump angle
		t0 = qbi::random () * 360.0f;
		self.set (&qfields::ideal_yaw, t0);
		// self.think = ad_steelc_leap3;
		self.set (&qfields::think, G->ad_steelc_leap3);
	}
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_steelclaw.qc:274
void ad_steelc_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_steelc_pain);
	float t0;
	int t1;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// if (random() < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound2, 1.0f, G->TRUE_);
			// self.ad_pain_finished = time + 1;
		}
		t1 = QCPP_ADDRESS (self, fld::ad_pain_finished, 585449);
		QCPP_STOREP (t1, QI (G->time + 1.0f));
		// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) {
		t0 = self->ad_pain_check == 1.0f;
		if (!QI (t0))
		{
			t1 = QI (self->ad_pain_check == 2.0f);
		}
		if (t0 || QF (t1))
		{
			// if (self.ad_pain_check == 2) {
			if (self->ad_pain_check == 2.0f)
			{
				// self.ad_pain_finished = time + 0.4;
				t1 = QCPP_ADDRESS (self, fld::ad_pain_finished, 585462);
				QCPP_STOREP (t1, QI (G->time + 0.400000006f));
				// self.ad_axhitme = 0;
				self.set (&qfields::ad_axhitme, 0.0f);
			}
			// if ( self.frame > $atkup8 && self.frame < $atkloop10 ) ad_steelc_painu1();
			t0 = self->frame > 65.0f;
			if (QI (t0))
			{
				t1 = QI (self->frame < 79.0f);
			}
			if (t0 && QF (t1))
			{
				game::playFrame (G->ad_steelc_painu1);
				// };
				return;
			}
			// else ad_steelc_paind1();
			game::playFrame (G->ad_steelc_paind1);
		}
		// };
	}
}

// ad/ad_mon_steelclaw.qc:312
void ad_steelc_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_steelc_die);
	// self.max_health = ad_MON_NOGIBVELOCITY;
	game::self ().set (&qfields::max_health, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, game::Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, G->TRUE_);
		// ad_steelc_die1();
		game::playFrame (G->ad_steelc_die1);
	}
	// };
}

// ad/ad_mon_steelclaw.qc:328
void ad_monster_steelclaw ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_steelclaw);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_steelclaw.mdl";
	self.set (&qfields::mdl, qstr::progs_mon_steelclaw_mdl);
	// self.ad_headmdl = "progs/h_steelclaw.mdl";  // Front Jaws
	self.set (&qfields::ad_headmdl, qstr::progs_h_steelclaw_mdl);
	// self.ad_gib1mdl = "progs/gib_steelleg.mdl"; // Single Leg
	self.set (&qfields::ad_gib1mdl, qstr::progs_gib_steelleg_mdl);
	// self.ad_gib2mdl = "progs/gib_steelbody.mdl"; // Back Body
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_steelbody_mdl);
	// precache_model (self.mdl);
	bi::precache_model (self->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (self->ad_headmdl);
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (self->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (self->ad_gib2mdl);
	// self.ad_gib1frame = 9;
	self.set (&qfields::ad_gib1frame, 9.0f);
	// self.ad_idle_sound = "steelclaw/idle1.wav";
	self.set (&qfields::ad_idle_sound, qstr::steelclaw_idle1_wav);
	// self.ad_idle_sound2 = "steelclaw/idle2.wav";
	self.set (&qfields::ad_idle_sound2, qstr::steelclaw_idle2_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound (self.ad_idle_sound2);
	bi::precache_sound (self->ad_idle_sound2);
	// self.ad_pain_sound = "steelclaw/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::steelclaw_pain1_wav);
	// self.ad_pain_sound2 = "steelclaw/pain2.wav";
	self.set (&qfields::ad_pain_sound2, qstr::steelclaw_pain2_wav);
	// precache_sound(self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound(self.ad_pain_sound2);
	bi::precache_sound (self->ad_pain_sound2);
	// self.ad_death_sound = "steelclaw/death1.wav";
	self.set (&qfields::ad_death_sound, qstr::steelclaw_death1_wav);
	// precache_sound(self.ad_death_sound);
	bi::precache_sound (self->ad_death_sound);
	// precache_sound("steelclaw/attackmunch.wav");
	bi::precache_sound (qstr::steelclaw_attackmunch_wav);
	// precache_sound("steelclaw/attacktear.wav");
	bi::precache_sound (qstr::steelclaw_attacktear_wav);
	// precache_sound("steelclaw/jumpattack1.wav");
	bi::precache_sound (qstr::steelclaw_jumpattack1_wav);
	// precache_sound("steelclaw/jumpattack2.wav");
	bi::precache_sound (qstr::steelclaw_jumpattack2_wav);
	// precache_sound("steelclaw/jumphit.wav");
	bi::precache_sound (qstr::steelclaw_jumphit_wav);
	// precache_sound("steelclaw/jumpland.wav");
	bi::precache_sound (qstr::steelclaw_jumpland_wav);
	// self.ad_sight_sound = "steelclaw/sight1.wav";
	self.set (&qfields::ad_sight_sound, qstr::steelclaw_sight1_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TINY;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->TRUE_);
	}
	// if (self.health < 1) self.health = 75;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 75.0f);
	}
	// self.ad_gibhealth = -20;
	self.set (&qfields::ad_gibhealth, -20.0f);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_idlemoreoften = ad_TRUE;   // More creepy idle sounds
	self.set (&qfields::ad_idlemoreoften, G->TRUE_);
	// self.ad_pain_flinch = 10;    // Always flinch
	self.set (&qfields::ad_pain_flinch, 10.0f);
	// self.ad_steptype = ad_FS_TYPELIGHT;
	self.set (&qfields::ad_steptype, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.ad_poisonous = ad_FALSE;    // Never poisonous
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_pain_longanim = ad_TRUE;   // can be chopped with shadow axe
	self.set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_blockudeath = ad_TRUE;   // No humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_meleeoffset = '24 0 20';  // Bite attack offset
	self.set (&qfields::ad_meleeoffset, glm::vec3 (24.0f, 0.0f, 20.0f));
	// self.ad_movespeed = 1;     // Can never be a turret
	self.set (&qfields::ad_movespeed, 1.0f);
	// self.ad_deathstring = " was bled out by a Steelclaw\n";
	self.set (&qfields::ad_deathstring, qstr::was_bled_out_by_a_steelclaw);
	// if (ad_CheckZeroVector(self.ad_jumpdist)) self.ad_jumpdist = '650 0 50';
	t0 = qc::ad_CheckZeroVector (self->ad_jumpdist) != 0.0f;
	if (QI (t0))
	{
		self.set (&qfields::ad_jumpdist, glm::vec3 (650.0f, 0.0f, 50.0f));
	}
	// if (self.ad_jumprange_x <= 0) self.ad_jumprange_x = ad_MONAI_JUMPSTEELNEAR;
	if (self->ad_jumprange.x <= 0.0f)
	{
		QSETF (G->self, fld::ad_jumprange_x, 585619, G->VR_SHOVE_MINSPEED_);
	}
	// if (self.ad_jumprange_y <= self.ad_jumprange_x) self.ad_jumprange_y = ad_MONAI_JUMPSTEELFAR;
	if (self->ad_jumprange.y <= self->ad_jumprange.x)
	{
		QSETF (G->self, fld::ad_jumprange_y, 585625, G->VR_THROW_MISSILE_SPEED_);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_SteelclawCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_SteelclawCheckAttack);
	// self.ad_th_stand = ad_steelc_idle1;
	self.set (&qfields::ad_th_stand, G->ad_steelc_idle1);
	// self.ad_th_walk = ad_steelc_walk1;
	self.set (&qfields::ad_th_walk, G->ad_steelc_walk1);
	// self.ad_th_run = ad_steelc_run1;
	self.set (&qfields::ad_th_run, G->ad_steelc_run1);
	// self.ad_th_melee = ad_steelc_bite1;
	self.set (&qfields::ad_th_melee, G->ad_steelc_bite1);
	// self.ad_th_slide = ad_steelc_slide1;
	self.set (&qfields::ad_th_slide, G->ad_steelc_slide1);
	// self.ad_th_jump = ad_steelc_leap1;
	self.set (&qfields::ad_th_jump, G->ad_steelc_leap1);
	// self.ad_th_jumpexit = ad_steelc_leap9;
	self.set (&qfields::ad_th_jumpexit, G->ad_steelc_leap9);
	// self.ad_th_pain = ad_steelc_pain;
	self.set (&qfields::ad_th_pain, G->ad_steelc_pain);
	// self.ad_th_die = ad_steelc_die;
	self.set (&qfields::ad_th_die, G->ad_steelc_die);
	// self.ad_classtype = ad_CT_MONSTEELCLAW;
	self.set (&qfields::ad_classtype, G->ad_CT_MONSTEELCLAW);
	// self.ad_classgroup = ad_CG_SPIDER;
	self.set (&qfields::ad_classgroup, G->ad_CG_SPIDER);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_steelclaw[] = {
	// ad/ad_mon_steelclaw.qc:46
	{fnum::ad_steelc_idle1, 0, fnum::ad_steelc_idle2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $idle1
	{fnum::ad_steelc_idle2, 1, fnum::ad_steelc_idle3, [] (Ent) { qc::ad_ai_stand (); }}, // $idle2
	{fnum::ad_steelc_idle3, 2, fnum::ad_steelc_idle4, [] (Ent) { qc::ad_ai_stand (); }}, // $idle3
	{fnum::ad_steelc_idle4, 3, fnum::ad_steelc_idle5, [] (Ent) { qc::ad_ai_stand (); }}, // $idle4
	{fnum::ad_steelc_idle5, 4, fnum::ad_steelc_idle6, [] (Ent) { qc::ad_ai_stand (); }}, // $idle5
	{fnum::ad_steelc_idle6, 5, fnum::ad_steelc_idle7, [] (Ent) { qc::ad_ai_stand (); }}, // $idle6
	{fnum::ad_steelc_idle7, 6, fnum::ad_steelc_idle8, [] (Ent) { qc::ad_ai_stand (); }}, // $idle7
	{fnum::ad_steelc_idle8, 7, fnum::ad_steelc_idle9, [] (Ent) { qc::ad_ai_stand (); }}, // $idle8
	{fnum::ad_steelc_idle9, 8, fnum::ad_steelc_idle10, [] (Ent) { qc::ad_ai_stand (); }}, // $idle9
	{fnum::ad_steelc_idle10, 9, fnum::ad_steelc_idle11, [] (Ent) { qc::ad_ai_stand (); }}, // $idle10
	{fnum::ad_steelc_idle11, 10, fnum::ad_steelc_idle12, [] (Ent) { qc::ad_ai_stand (); }}, // $idle11
	{fnum::ad_steelc_idle12, 11, fnum::ad_steelc_idle13, [] (Ent) { qc::ad_ai_stand (); }}, // $idle12
	{fnum::ad_steelc_idle13, 12, fnum::ad_steelc_idle1, [] (Ent) { qc::ad_ai_stand (); }}, // $idle13

	// ad/ad_mon_steelclaw.qc:61
	{fnum::ad_steelc_walk1, 42, fnum::ad_steelc_walk2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_walk (4.0f); }}, // $walk1
	{fnum::ad_steelc_walk2, 44, fnum::ad_steelc_walk3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (3.0f); }}, // $walk3
	{fnum::ad_steelc_walk3, 46, fnum::ad_steelc_walk4, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk5
	{fnum::ad_steelc_walk4, 48, fnum::ad_steelc_walk5, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk7
	{fnum::ad_steelc_walk5, 50, fnum::ad_steelc_walk6, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk9
	{fnum::ad_steelc_walk6, 52, fnum::ad_steelc_walk7, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (3.0f); }}, // $walk11
	{fnum::ad_steelc_walk7, 54, fnum::ad_steelc_walk8, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk13
	{fnum::ad_steelc_walk8, 56, fnum::ad_steelc_walk1, [] (Ent) { qc::ad_ai_walk (5.0f); }}, // $walk15

	// ad/ad_mon_steelclaw.qc:84
	{fnum::ad_steelc_runp1, 0, fnum::ad_steelc_runp2, [] (Ent) { qc::ad_steelc_runpause (); }}, // $idle1
	{fnum::ad_steelc_runp2, 1, fnum::ad_steelc_runp3, [] (Ent) { qc::ad_steelc_runpause (); }}, // $idle2
	{fnum::ad_steelc_runp3, 2, fnum::ad_steelc_runp4, [] (Ent) { qc::ad_steelc_runpause (); }}, // $idle3
	{fnum::ad_steelc_runp4, 3, fnum::ad_steelc_runp5, [] (Ent) { qc::ad_steelc_runpause (); }}, // $idle4
	{fnum::ad_steelc_runp5, 4, fnum::ad_steelc_runp6, [] (Ent) { qc::ad_steelc_runpause (); }}, // $idle5
	{fnum::ad_steelc_runp6, 5, fnum::ad_steelc_runp7, [] (Ent) { qc::ad_steelc_runpause (); }}, // $idle6
	{fnum::ad_steelc_runp7, 6, fnum::ad_steelc_runp8, [] (Ent) { qc::ad_steelc_runpause (); }}, // $idle7
	{fnum::ad_steelc_runp8, 7, fnum::ad_steelc_runp9, [] (Ent) { qc::ad_steelc_runpause (); }}, // $idle8
	{fnum::ad_steelc_runp9, 8, fnum::ad_steelc_runp10, [] (Ent) { qc::ad_steelc_runpause (); }}, // $idle9
	{fnum::ad_steelc_runp10, 9, fnum::ad_steelc_runp11, [] (Ent) { qc::ad_steelc_runpause (); }}, // $idle10
	{fnum::ad_steelc_runp11, 10, fnum::ad_steelc_runp12, [] (Ent) { qc::ad_steelc_runpause (); }}, // $idle11
	{fnum::ad_steelc_runp12, 11, fnum::ad_steelc_runp13, [] (Ent) { qc::ad_steelc_runpause (); }}, // $idle12
	{fnum::ad_steelc_runp13, 12, fnum::ad_steelc_runp1, [] (Ent) { qc::ad_steelc_runpause (); }}, // $idle13

	// ad/ad_mon_steelclaw.qc:120
	{fnum::ad_steelc_run1, 42, fnum::ad_steelc_run2, ad_steelc_run1_act}, // $walk1
	{fnum::ad_steelc_run2, 44, fnum::ad_steelc_run3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_steelc_checkpause (6.0f); }}, // $walk3
	{fnum::ad_steelc_run3, 46, fnum::ad_steelc_run4, [] (Ent) { qc::ad_steelc_checkpause (8.0f); }}, // $walk5
	{fnum::ad_steelc_run4, 48, fnum::ad_steelc_run5, [] (Ent) { qc::ad_steelc_checkpause (10.0f); }}, // $walk7
	{fnum::ad_steelc_run5, 50, fnum::ad_steelc_run6, [] (Ent) { qc::ad_steelc_checkpause (8.0f); }}, // $walk9
	{fnum::ad_steelc_run6, 52, fnum::ad_steelc_run7, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_steelc_checkpause (6.0f); }}, // $walk11
	{fnum::ad_steelc_run7, 54, fnum::ad_steelc_run8, [] (Ent) { qc::ad_steelc_checkpause (8.0f); }}, // $walk13
	{fnum::ad_steelc_run8, 56, fnum::ad_steelc_run1, [] (Ent) { qc::ad_steelc_checkpause (10.0f); }}, // $walk15

	// ad/ad_mon_steelclaw.qc:130
	{fnum::ad_steelc_slide1, 42, fnum::ad_steelc_slide2, [] (Ent self) { qc::ad_ai_run_slide (self, 6.0f); qc::ad_monster_idle_sound (self); }}, // $walk1
	{fnum::ad_steelc_slide2, 44, fnum::ad_steelc_slide3, [] (Ent self) { qc::ad_ai_run_slide (self, 4.0f); }}, // $walk3
	{fnum::ad_steelc_slide3, 46, fnum::ad_steelc_slide4, [] (Ent self) { qc::ad_ai_run_slide (self, 6.0f); }}, // $walk5
	{fnum::ad_steelc_slide4, 48, fnum::ad_steelc_slide5, [] (Ent self) { qc::ad_ai_run_slide (self, 4.0f); }}, // $walk7
	{fnum::ad_steelc_slide5, 50, fnum::ad_steelc_slide6, [] (Ent self) { qc::ad_ai_run_slide (self, 6.0f); }}, // $walk9
	{fnum::ad_steelc_slide6, 52, fnum::ad_steelc_slide7, [] (Ent self) { qc::ad_ai_run_slide (self, 4.0f); }}, // $walk11
	{fnum::ad_steelc_slide7, 54, fnum::ad_steelc_slide8, [] (Ent self) { qc::ad_ai_run_slide (self, 6.0f); }}, // $walk13
	{fnum::ad_steelc_slide8, 56, fnum::ad_steelc_run1, [] (Ent) { qc::ad_ai_run (4.0f); }}, // $walk15

	// ad/ad_mon_steelclaw.qc:170
	{fnum::ad_steelc_bite1, 58, fnum::ad_steelc_bite2, [] (Ent self) { qc::ad_ai_face (self); }}, // $atkup1
	{fnum::ad_steelc_bite2, 62, fnum::ad_steelc_bite3, [] (Ent self) { qc::ad_ai_face (self); }}, // $atkup5
	{fnum::ad_steelc_bite3, 64, fnum::ad_steelc_bite4, ad_steelc_bite3_act}, // $atkup7
	{fnum::ad_steelc_bite4, 70, fnum::ad_steelc_bite5, [] (Ent self) { qc::ad_ai_face (self); }}, // $atkloop1
	{fnum::ad_steelc_bite5, 72, fnum::ad_steelc_bite6, [] (Ent self) { qc::ad_ai_face (self); }}, // $atkloop3
	{fnum::ad_steelc_bite6, 74, fnum::ad_steelc_bite7, [] (Ent) { qc::ad_steelc_melee (); }}, // $atkloop5
	{fnum::ad_steelc_bite7, 76, fnum::ad_steelc_bite8}, // $atkloop7
	{fnum::ad_steelc_bite8, 64, fnum::ad_steelc_bite9}, // $atkup7
	{fnum::ad_steelc_bite9, 60, fnum::ad_steelc_run1}, // $atkup3

	// ad/ad_mon_steelclaw.qc:215
	{fnum::ad_steelc_leap1, 80, fnum::ad_steelc_leap2, ad_steelc_leap1_act}, // $jump1
	{fnum::ad_steelc_leap2, 82, fnum::ad_steelc_leap3, [] (Ent self) { qc::ad_ai_face (self); }}, // $jump3
	{fnum::ad_steelc_leap3, 84, fnum::ad_steelc_leap4, ad_steelc_leap3_act}, // $jump5
	{fnum::ad_steelc_leap4, 86, fnum::ad_steelc_leap5}, // $jump7
	{fnum::ad_steelc_leap5, 87, fnum::ad_steelc_leap6}, // $jump8
	{fnum::ad_steelc_leap6, 88, fnum::ad_steelc_leap7}, // $jump9
	{fnum::ad_steelc_leap7, 89, fnum::ad_steelc_leap8, ad_steelc_leap7_act}, // $jump10
	{fnum::ad_steelc_leap8, 90, fnum::ad_steelc_leap9, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $jump11
	{fnum::ad_steelc_leap9, 92, fnum::ad_steelc_leap10, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $jump13
	{fnum::ad_steelc_leap10, 94, fnum::ad_steelc_run1, [] (Ent self) { qc::ad_ai_resetangles (self); }}, // $jump15

	// ad/ad_mon_steelclaw.qc:259
	{fnum::ad_steelc_paind1, 96, fnum::ad_steelc_paind2}, // $paindown1
	{fnum::ad_steelc_paind2, 98, fnum::ad_steelc_paind3}, // $paindown3
	{fnum::ad_steelc_paind3, 100, fnum::ad_steelc_paind4}, // $paindown5
	{fnum::ad_steelc_paind4, 102, fnum::ad_steelc_paind5}, // $paindown7
	{fnum::ad_steelc_paind5, 104, fnum::ad_steelc_run1}, // $paindown9

	// ad/ad_mon_steelclaw.qc:267
	{fnum::ad_steelc_painu1, 106, fnum::ad_steelc_painu2}, // $painup1
	{fnum::ad_steelc_painu2, 108, fnum::ad_steelc_painu3}, // $painup3
	{fnum::ad_steelc_painu3, 110, fnum::ad_steelc_painu4}, // $painup5
	{fnum::ad_steelc_painu4, 111, fnum::ad_steelc_run1}, // $painup6

	// ad/ad_mon_steelclaw.qc:298
	{fnum::ad_steelc_die1, 114, fnum::ad_steelc_die2}, // $death1
	{fnum::ad_steelc_die2, 116, fnum::ad_steelc_die3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $death3
	{fnum::ad_steelc_die3, 118, fnum::ad_steelc_die4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $death5
	{fnum::ad_steelc_die4, 120, fnum::ad_steelc_die5}, // $death7
	{fnum::ad_steelc_die5, 122, fnum::ad_steelc_die6}, // $death9
	{fnum::ad_steelc_die6, 124, fnum::ad_steelc_die7}, // $death11
	{fnum::ad_steelc_die7, 126, fnum::ad_steelc_die8}, // $death13
	{fnum::ad_steelc_die8, 128, fnum::ad_steelc_die9}, // $death15
	{fnum::ad_steelc_die9, 130, fnum::ad_steelc_die10, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $death17
	{fnum::ad_steelc_die10, 132, fnum::ad_steelc_die10, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death19
};
// clang-format on
extern const game::FrameTable ad_mon_steelclaw_frames {frames_ad_mon_steelclaw, (int)Q_COUNTOF (frames_ad_mon_steelclaw)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_steelc_runpause ()
{
	float* const qg = qcvm->globals;
	qc::ad_steelc_runpause ();
	QCPP_DONEG ();
}
void ad_steelc_checkpause ()
{
	float* const qg = qcvm->globals;
	qc::ad_steelc_checkpause (F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_steelc_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_steelc_melee ();
	QCPP_DONEG ();
}
void ad_steelc_JumpTouch ()
{
	float* const qg = qcvm->globals;
	qc::ad_steelc_JumpTouch ();
	QCPP_DONEG ();
}
void ad_steelc_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_steelc_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_steelc_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_steelc_die ();
	QCPP_DONEG ();
}
void ad_monster_steelclaw ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_steelclaw ();
	QCPP_DONEG ();
}
} // namespace qct
