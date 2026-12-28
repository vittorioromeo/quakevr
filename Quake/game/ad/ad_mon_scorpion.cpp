// ad_mon_scorpion.cpp -- the game code of QuakeC's ad/ad_mon_scorpion.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_scorpion.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_scorpion.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int pos1 = 530;
constexpr int angles_y = 20;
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
constexpr int ad_pinch_idle1 = 16914;
constexpr int ad_pinch_idle2 = 16915;
constexpr int ad_pinch_idle3 = 16916;
constexpr int ad_pinch_idle4 = 16917;
constexpr int ad_pinch_idle5 = 16918;
constexpr int ad_pinch_idle6 = 16919;
constexpr int ad_pinch_idle7 = 16920;
constexpr int ad_pinch_idle8 = 16921;
constexpr int ad_pinch_idle9 = 16922;
constexpr int ad_pinch_idle10 = 16923;
constexpr int ad_pinch_walk1 = 16924;
constexpr int ad_pinch_walk2 = 16925;
constexpr int ad_pinch_walk3 = 16926;
constexpr int ad_pinch_walk4 = 16927;
constexpr int ad_pinch_walk5 = 16928;
constexpr int ad_pinch_walk6 = 16929;
constexpr int ad_pinch_walk7 = 16930;
constexpr int ad_pinch_walk8 = 16931;
constexpr int ad_pinch_run1 = 16932;
constexpr int ad_pinch_run2 = 16933;
constexpr int ad_pinch_run3 = 16934;
constexpr int ad_pinch_run4 = 16935;
constexpr int ad_pinch_run5 = 16936;
constexpr int ad_pinch_run6 = 16937;
constexpr int ad_pinch_run7 = 16938;
constexpr int ad_pinch_run8 = 16939;
constexpr int ad_pinch_melee = 16940;
constexpr int ad_pinch_claw1 = 16941;
constexpr int ad_pinch_claw2 = 16942;
constexpr int ad_pinch_claw3 = 16943;
constexpr int ad_pinch_claw4 = 16944;
constexpr int ad_pinch_claw5 = 16945;
constexpr int ad_pinch_claw6 = 16946;
constexpr int ad_pinch_claw7 = 16947;
constexpr int ad_pinch_claw8 = 16948;
constexpr int ad_pinch_claw9 = 16949;
constexpr int ad_pinch_claw10 = 16950;
constexpr int ad_pinch_tailsound = 16951;
constexpr int ad_pinch_tailspike = 16952;
constexpr int ad_pinch_tail1 = 16953;
constexpr int ad_pinch_tail2 = 16954;
constexpr int ad_pinch_tail3 = 16955;
constexpr int ad_pinch_tail4 = 16956;
constexpr int ad_pinch_tail5 = 16957;
constexpr int ad_pinch_tail6 = 16958;
constexpr int ad_pinch_tail7 = 16959;
constexpr int ad_pinch_tail8 = 16960;
constexpr int ad_pinch_tail9 = 16961;
constexpr int ad_pinch_tail10 = 16962;
constexpr int ad_pinch_tail11 = 16963;
constexpr int ad_pinch_jumptouch = 16964;
constexpr int ad_pinch_leap1 = 16965;
constexpr int ad_pinch_leap2 = 16966;
constexpr int ad_pinch_leap3 = 16967;
constexpr int ad_pinch_leap4 = 16968;
constexpr int ad_pinch_leap5 = 16969;
constexpr int ad_pinch_leap6 = 16970;
constexpr int ad_pinch_leap8 = 16971;
constexpr int ad_pinch_leap9 = 16972;
constexpr int ad_pinch_leap10 = 16973;
constexpr int ad_pinch_leap11 = 16974;
constexpr int ad_pinch_leap12 = 16975;
constexpr int ad_pinch_leap13 = 16976;
constexpr int ad_pinch_leap14 = 16977;
constexpr int ad_pinch_growangle = 16978;
constexpr int ad_pinch_grow1 = 16979;
constexpr int ad_pinch_grow2 = 16980;
constexpr int ad_pinch_grow3 = 16981;
constexpr int ad_pinch_grow4 = 16982;
constexpr int ad_pinch_grow5 = 16983;
constexpr int ad_pinch_grow6 = 16984;
constexpr int ad_pinch_grow7 = 16985;
constexpr int ad_pinch_grow8 = 16986;
constexpr int ad_pinch_grow9 = 16987;
constexpr int ad_pinch_grow10 = 16988;
constexpr int ad_pinch_grow = 16989;
constexpr int ad_pinch_painA1 = 16990;
constexpr int ad_pinch_painA2 = 16991;
constexpr int ad_pinch_painA3 = 16992;
constexpr int ad_pinch_painA4 = 16993;
constexpr int ad_pinch_painA5 = 16994;
constexpr int ad_pinch_painB1 = 16995;
constexpr int ad_pinch_painB2 = 16996;
constexpr int ad_pinch_painB3 = 16997;
constexpr int ad_pinch_painB4 = 16998;
constexpr int ad_pinch_painB5 = 16999;
constexpr int ad_pinch_pain = 17000;
constexpr int ad_pinch_die1 = 17001;
constexpr int ad_pinch_die2 = 17002;
constexpr int ad_pinch_die3 = 17003;
constexpr int ad_pinch_die4 = 17004;
constexpr int ad_pinch_die5 = 17005;
constexpr int ad_pinch_die6 = 17006;
constexpr int ad_pinch_die7 = 17007;
constexpr int ad_pinch_die8 = 17008;
constexpr int ad_pinch_die9 = 17009;
constexpr int ad_pinch_die10 = 17010;
constexpr int ad_pinch_die11 = 17011;
constexpr int ad_pinch_die = 17012;
constexpr int ad_monster_scorpion = 17013;
constexpr int ad_monster_wraithminion2 = 17014;
constexpr int ad_setup_scorpion = 17015;
constexpr int ad_minion_scorpion = 17016;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm monster_scorpion {57083}; // "monster_scorpion"
constexpr game::StrImm progs_gib_scorpclaw_mdl {69403}; // "progs/gib_scorpclaw.mdl"
constexpr game::StrImm progs_gib_scorpleg_mdl {69401}; // "progs/gib_scorpleg.mdl"
constexpr game::StrImm progs_gib_scorptail_mdl {69402}; // "progs/gib_scorptail.mdl"
constexpr game::StrImm progs_h_scorpion_mdl {69400}; // "progs/h_scorpion.mdl"
constexpr game::StrImm progs_mon_scorpion_mdl {69399}; // "progs/mon_scorpion.mdl"
constexpr game::StrImm scorpion_clawattack1_wav {69387}; // "scorpion/clawattack1.wav"
constexpr game::StrImm scorpion_clawattack2_wav {69388}; // "scorpion/clawattack2.wav"
constexpr game::StrImm scorpion_death1_wav {69412}; // "scorpion/death1.wav"
constexpr game::StrImm scorpion_hiss_wav {69409}; // "scorpion/hiss.wav"
constexpr game::StrImm scorpion_idle1_wav {69404}; // "scorpion/idle1.wav"
constexpr game::StrImm scorpion_idle2_wav {69405}; // "scorpion/idle2.wav"
constexpr game::StrImm scorpion_jumpattack1_wav {69397}; // "scorpion/jumpattack1.wav"
constexpr game::StrImm scorpion_jumpattack2_wav {69398}; // "scorpion/jumpattack2.wav"
constexpr game::StrImm scorpion_jumphit_wav {69396}; // "scorpion/jumphit.wav"
constexpr game::StrImm scorpion_pain1_wav {69410}; // "scorpion/pain1.wav"
constexpr game::StrImm scorpion_pain2_wav {69411}; // "scorpion/pain2.wav"
constexpr game::StrImm scorpion_sight1_wav {69406}; // "scorpion/sight1.wav"
constexpr game::StrImm scorpion_tailattack1_wav {69391}; // "scorpion/tailattack1.wav"
constexpr game::StrImm scorpion_tailattack2_wav {69392}; // "scorpion/tailattack2.wav"
constexpr game::StrImm scorpion_tailfire1_wav {69389}; // "scorpion/tailfire1.wav"
constexpr game::StrImm scorpion_tailfire2_wav {69390}; // "scorpion/tailfire2.wav"
constexpr game::StrImm scorpion_warning1_wav {69407}; // "scorpion/warning1.wav"
constexpr game::StrImm scorpion_warning2_wav {69408}; // "scorpion/warning2.wav"
constexpr game::StrImm spider_pain1_wav {69417}; // "spider/pain1.wav"
constexpr game::StrImm spider_pain2_wav {69418}; // "spider/pain2.wav"
constexpr game::StrImm was_stung_by_a_scorpion_nl {69413}; // " was stung by a Scorpion\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_scorpion.qc:83
void ad_pinch_melee (float ad_side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_melee);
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
	// ad_ai_charge(10);       // Get closer for extra bite
	qc::ad_ai_charge (game::self (), 10.0f);
	// ad_ai_damagebreakable(10);     // Damage any breakables
	qc::ad_ai_damagebreakable (10.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEESCORPION,ad_FALSE), ad_FALSE, ad_FALSE)) return; // Too far away // AD support: reach and melee arc (fight.qc V
	F (OFS_PARM0) = qc::ad_ai_checkmelee (game::self (), G->VR_TD_FROM_, G->cVR_OffHand);
	F (OFS_PARM1) = G->cVR_OffHand;
	F (OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL (579104, 3, qct::VR_MeleeBlow);
	if (!QI (F (OFS_RETURN)))
	{
		return;
	}
	// if (!self.enemy.takedamage) return;
	if (!QI (E (E (G->self)->enemy)->takedamage))
	{
		return;
	}
	// if (self.ad_meleeattack < 1) sound(self, ad_CHAN_WEAPON, "scorpion/clawattack1.wav", ad_TRUE, ad_TRUE);
	if (E (G->self)->ad_meleeattack < 1.0f)
	{
		qc::sound (G->self, G->TRUE_, qstr::scorpion_clawattack1_wav, G->TRUE_, G->TRUE_);
		// else sound(self, ad_CHAN_WEAPON, "scorpion/clawattack2.wav", ad_TRUE, ad_TRUE);
	}
	else
	{
		qc::sound (G->self, G->TRUE_, qstr::scorpion_clawattack2_wav, G->TRUE_, G->TRUE_);
		// self.ad_meleeattack = 1 - self.ad_meleeattack;
	}
	game::self ().set (&qfields::ad_meleeattack, 1.0f - E (G->self)->ad_meleeattack);
	// ad_ldmg = (random() + random() + random()) * 4;
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	ad_ldmg = QF (t0) * 4.0f;
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_ldmg, G->TRUE_);
	// ad_SpawnMeatSpray (self, self.enemy, ad_side);
	qc::ad_SpawnMeatSpray (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_side);
	// };
}

// ad/ad_mon_scorpion.qc:126
void ad_pinch_tailsound (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_tailsound);
	// if (self.ad_meleeattack < 1) sound(self, ad_CHAN_WEAPON, "scorpion/tailfire1.wav", ad_TRUE, ad_TRUE);
	if (self->ad_meleeattack < 1.0f)
	{
		qc::sound (self, G->TRUE_, qstr::scorpion_tailfire1_wav, G->TRUE_, G->TRUE_);
		// else sound(self, ad_CHAN_WEAPON, "scorpion/tailfire2.wav", ad_TRUE, ad_TRUE);
	}
	else
	{
		qc::sound (self, G->TRUE_, qstr::scorpion_tailfire2_wav, G->TRUE_, G->TRUE_);
		// self.ad_meleeattack = 1 - self.ad_meleeattack;
	}
	self.set (&qfields::ad_meleeattack, 1.0f - self->ad_meleeattack);
	// };
}

// ad/ad_mon_scorpion.qc:134
void ad_pinch_tailspike (Ent self, glm::vec3 ad_tailofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_tailspike);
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
	// ad_ai_face();
	qc::ad_ai_face (self);
	// ad_pinch_tailsound();
	qc::ad_pinch_tailsound (self);
	// self.ad_attack_speed = ad_SPEED_SCORPTAIL + (ad_skill * ad_SPEED_SCORPSKILL);
	self.set (&qfields::ad_attack_speed, G->GH_HOLD_SPEED_ + (G->ad_skill * G->VR_SHOVE_MINSPEED_));
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_tailofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (ad_tailofs);
	// ad_dir = self.enemy.origin + v_right*(ad_TAILOFFSET*3);
	ad_dir = E (self->enemy)->origin + (G->v_right * 24.0f);
	// ad_dir = normalize(ad_dir - ad_org);
	ad_dir = qbi::normalize (ad_dir - ad_org);
	// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_SCORP, self.ad_attack_speed+random()*25);
	t0 = QI (self->ad_attack_speed);
	t1 = QI (qbi::random () * 25.0f);
	qc::ad_launch_projectile (self, ad_org, ad_dir, G->ad_CT_PROJ_SCORP, QF (t0) + QF (t1));
	// ad_dir = self.enemy.origin;
	ad_dir = E (self->enemy)->origin;
	// ad_dir = normalize(ad_dir - ad_org);
	ad_dir = qbi::normalize (ad_dir - ad_org);
	// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_SCORP, self.ad_attack_speed+random()*25);
	t0 = QI (self->ad_attack_speed);
	t1 = QI (qbi::random () * 25.0f);
	qc::ad_launch_projectile (self, ad_org, ad_dir, G->ad_CT_PROJ_SCORP, QF (t0) + QF (t1));
	// ad_dir = self.enemy.origin - v_right*(ad_TAILOFFSET*3);
	ad_dir = E (self->enemy)->origin - (G->v_right * 24.0f);
	// ad_dir = normalize(ad_dir - ad_org);
	ad_dir = qbi::normalize (ad_dir - ad_org);
	// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_SCORP, self.ad_attack_speed+random()*25);
	t0 = QI (self->ad_attack_speed);
	t1 = QI (qbi::random () * 25.0f);
	qc::ad_launch_projectile (self, ad_org, ad_dir, G->ad_CT_PROJ_SCORP, QF (t0) + QF (t1));
	// }
}

// ad/ad_mon_scorpion.qc:161
static void ad_pinch_tail1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_pinch_tail1 =[ $attackA2,  ad_pinch_tail2 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// if (self.lefty < 1) sound (self, ad_CHAN_VOICE, "scorpion/tailattack1.wav", 1, ad_ATTN_NORM);
	if (self->lefty < 1.0f)
	{
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::scorpion_tailattack1_wav, 1.0f, G->TRUE_);
		// else sound (self, ad_CHAN_VOICE, "scorpion/tailattack2.wav", 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::scorpion_tailattack2_wav, 1.0f, G->TRUE_);
		// self.lefty = 1 - self.lefty;
	}
	self.set (&qfields::lefty, 1.0f - self->lefty);
	// };
}

// ad/ad_mon_scorpion.qc:171
static void ad_pinch_tail7_act (Ent self)
{
	QCPP_VM ();
	// void() ad_pinch_tail7 =[ $attackA14,  ad_pinch_tail8 ] {
	bool t0;
	// if (VR_AimCone_Wait(ad_pinch_tail7, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_pinch_tail7, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ad_pinch_tailspike('32 8 14');};
	qc::ad_pinch_tailspike (self, glm::vec3 (32.0f, 8.0f, 14.0f));
}

// ad/ad_mon_scorpion.qc:183
void ad_pinch_jumptouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_jumptouch);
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
	// self.count = self.count + 1; //Total amount of touch jumps
	game::self ().set (&qfields::count, E (G->self)->count + 1.0f);
	// self.think = self.ad_th_jumpexit; // Exit frame
	game::self ().set (&qfields::think, E (G->self)->ad_th_jumpexit);
	// self.ad_jumptouch = other;   // Keep track of touch target
	game::self ().set (&qfields::ad_jumptouch, G->other);
	// if (self.ad_classgroup != other.ad_classgroup && other.takedamage) {
	t0 = E (G->self)->ad_classgroup != E (G->other)->ad_classgroup;
	if (t0 && E (G->other)->takedamage)
	{
		// sound (self, ad_CHAN_VOICE, "scorpion/jumphit.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::scorpion_jumphit_wav, 1.0f, G->TRUE_);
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

// ad/ad_mon_scorpion.qc:213
static void ad_pinch_leap1_act (Ent self)
{
	QCPP_VM ();
	// void() ad_pinch_leap1 =[ $attackC1, ad_pinch_leap2 ] {ad_ai_face();
	qc::ad_ai_face (self);
	// self.jump_flag = time + ad_MONAI_JUMPSCORPTIME;
	self.set (&qfields::jump_flag, G->time + G->TRUE_);
	// if (self.lefty < 1) sound (self, ad_CHAN_VOICE, "scorpion/jumpattack1.wav", 1, ad_ATTN_NORM);
	if (self->lefty < 1.0f)
	{
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::scorpion_jumpattack1_wav, 1.0f, G->TRUE_);
		// else sound (self, ad_CHAN_VOICE, "scorpion/jumpattack2.wav", 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::scorpion_jumpattack2_wav, 1.0f, G->TRUE_);
		// self.lefty = 1 - self.lefty;
	}
	self.set (&qfields::lefty, 1.0f - self->lefty);
	// };
}

// ad/ad_mon_scorpion.qc:220
static void ad_pinch_leap3_act (Ent self)
{
	QCPP_VM ();
	// void() ad_pinch_leap3 =[ $attackC5, ad_pinch_leap4 ] {ad_ai_face();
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
	QSETF (self, fld::pos1, 579440, 0.0f - self->ad_attack_elev);
	// makevectors (self.pos1);
	bi::makevectors (self->pos1);
	// self.velocity = v_forward * self.ad_attack_speed;
	v0 = G->v_forward * self->ad_attack_speed;
	self.set (&qfields::velocity, v0);
	// self.jump_flag = time + ad_MONAI_JUMPSCORPTIME;
	self.set (&qfields::jump_flag, G->time + G->TRUE_);
	// self.touch = ad_pinch_jumptouch;
	self.set (&qfields::touch, G->ad_pinch_jumptouch);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_);
	self.set (&qfields::flags, t0);
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_scorpion.qc:241
static void ad_pinch_leap6_act (Ent self)
{
	QCPP_VM ();
	// void() ad_pinch_leap6 =[ $attackC9, ad_pinch_leap8 ] {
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
		// self.think = ad_pinch_leap3;
		self.set (&qfields::think, G->ad_pinch_leap3);
	}
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_scorpion.qc:256
static void ad_pinch_leap13_act (Ent self)
{
	QCPP_VM ();
	// void() ad_pinch_leap13 =[ $attackC18, ad_pinch_leap14] {
	float t0, t1;
	// if (ad_ai_checkmelee(ad_MONAI_MELEESCORPION,ad_FALSE) && self.enemy.health > 0)
	t0 = qc::ad_ai_checkmelee (self, G->VR_TD_FROM_, G->cVR_OffHand);
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = E (self->enemy)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// self.think = ad_pinch_claw2;
		self.set (&qfields::think, G->ad_pinch_claw2);
	}
	// };
}

// ad/ad_mon_scorpion.qc:265
void ad_pinch_growangle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_growangle);
	float t0;
	// void() ad_pinch_growangle = {self.angles_y = self.angles_y + self.lefty;};
	t0 = self->angles.y + self->lefty;
	QSETF (self, fld::angles_y, 579530, t0);
}

// ad/ad_mon_scorpion.qc:275
static void ad_pinch_grow10_act (Ent self)
{
	QCPP_VM ();
	// void() ad_pinch_grow10= [ $grow10, ad_pinch_run1 ] {
	float t0;
	// if (pointcontents(self.origin) == ad_CONTENT_SOLID) {
	if (bi::pointcontents (self->origin) == G->CONTENT_SOLID_)
	{
		// self.health = self.ad_gibhealth;
		self.set (&qfields::health, self->ad_gibhealth);
		// ad_Killed(self, self);
		qc::ad_Killed (G->self, G->self);
		// };
		return;
	}
	// self.angles_y = self.angles_y + self.lefty;
	t0 = self->angles.y + self->lefty;
	QSETF (G->self, fld::angles_y, 579574, t0);
	// ad_FoundHuntTarget(ad_TRUE);
	qc::ad_FoundHuntTarget (self, G->TRUE_);
	// self.ad_th_stand = ad_pinch_idle1;
	self.set (&qfields::ad_th_stand, G->ad_pinch_idle1);
	// self.ad_th_walk = ad_pinch_walk1;
	self.set (&qfields::ad_th_walk, G->ad_pinch_walk1);
	// self.ad_th_run = ad_pinch_run1;
	self.set (&qfields::ad_th_run, G->ad_pinch_run1);
	// self.ad_th_melee = ad_pinch_claw1;
	self.set (&qfields::ad_th_melee, G->ad_pinch_claw1);
	// self.ad_th_missile = ad_pinch_tail1;
	self.set (&qfields::ad_th_missile, G->ad_pinch_tail1);
	// };
}

// ad/ad_mon_scorpion.qc:299
void ad_pinch_grow (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_grow);
	int t0;
	// self.ad_th_stand = self.ad_th_walk = self.ad_th_run  = ad_SUB_Null;
	self.set (&qfields::ad_th_run, G->ad_SUB_Null);
	self.set (&qfields::ad_th_walk, G->ad_SUB_Null);
	self.set (&qfields::ad_th_stand, G->ad_SUB_Null);
	// if (random() < 0.5) self.lefty = 36;
	t0 = QI (qbi::random () < 0.5f);
	if (t0)
	{
		self.set (&qfields::lefty, 36.0f);
		// else self.lefty = -36;
	}
	else
	{
		self.set (&qfields::lefty, -36.0f);
		// ad_monster_sightsound();
	}
	qc::ad_monster_sightsound (self);
	// ad_pinch_grow1();
	game::playFrame (G->ad_pinch_grow1);
	// };
}

// ad/ad_mon_scorpion.qc:323
void ad_pinch_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_pain);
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
		t1 = QCPP_ADDRESS (self, fld::ad_pain_finished, 579649);
		QCPP_STOREP (t1, QI (G->time + 1.0f));
		// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) {
		t0 = self->ad_pain_check == 1.0f;
		if (!QI (t0))
		{
			t1 = QI (self->ad_pain_check == 2.0f);
		}
		if (t0 || QF (t1))
		{
			// if (random() < 0.5) ad_pinch_painA1();
			t0 = qbi::random () < 0.5f;
			if (QI (t0))
			{
				game::playFrame (G->ad_pinch_painA1);
				// };
				return;
			}
			// else ad_pinch_painB1();
			game::playFrame (G->ad_pinch_painB1);
		}
		// };
	}
}

// ad/ad_mon_scorpion.qc:357
void ad_pinch_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_die);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, Str (QI (E (G->self)->ad_death_sound.bits ())), 1.0f, G->TRUE_);
		// ad_pinch_die1();
		game::playFrame (G->ad_pinch_die1);
	}
	// };
}

// ad/ad_mon_scorpion.qc:373
void ad_monster_scorpion ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_scorpion);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (self);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_scorpion.mdl";
	self.set (&qfields::mdl, qstr::progs_mon_scorpion_mdl);
	// self.ad_headmdl = "progs/h_scorpion.mdl";  // Front Jaws
	self.set (&qfields::ad_headmdl, qstr::progs_h_scorpion_mdl);
	// self.ad_gib1mdl = "progs/gib_scorpleg.mdl"; // Single Leg
	self.set (&qfields::ad_gib1mdl, qstr::progs_gib_scorpleg_mdl);
	// self.ad_gib2mdl = "progs/gib_scorptail.mdl"; // Tail + Sting
	self.set (&qfields::ad_gib2mdl, qstr::progs_gib_scorptail_mdl);
	// self.ad_gib3mdl = "progs/gib_scorpclaw.mdl"; // Claw
	self.set (&qfields::ad_gib3mdl, qstr::progs_gib_scorpclaw_mdl);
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
	// if (random() < 0.5) self.ad_gib2mdl = self.ad_gib3mdl;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		self.set (&qfields::ad_gib2mdl, self->ad_gib3mdl);
		// else if (random() < 0.5) self.ad_gib2mdl = self.ad_gib1mdl;
	}
	else
	{
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			self.set (&qfields::ad_gib2mdl, self->ad_gib1mdl);
		}
		// if (self.spawnflags & ad_MON_SCORPION_STINGER) {
	}
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_idle_sound = "scorpion/idle1.wav";
		self.set (&qfields::ad_idle_sound, qstr::scorpion_idle1_wav);
		// self.ad_idle_sound2 = "scorpion/idle2.wav";
		self.set (&qfields::ad_idle_sound2, qstr::scorpion_idle2_wav);
		// self.ad_sight_sound = "scorpion/sight1.wav";
		self.set (&qfields::ad_sight_sound, qstr::scorpion_sight1_wav);
		// precache_sound("scorpion/jumpattack1.wav");
		bi::precache_sound (qstr::scorpion_jumpattack1_wav);
		// precache_sound("scorpion/jumpattack2.wav");
		bi::precache_sound (qstr::scorpion_jumpattack2_wav);
		// precache_sound("scorpion/jumphit.wav");
		bi::precache_sound (qstr::scorpion_jumphit_wav);
		// if (self.health < 1) self.health = 120;
		if (self->health < 1.0f)
		{
			self.set (&qfields::health, 120.0f);
		}
		// self.ad_gibhealth = -25;
		self.set (&qfields::ad_gibhealth, -25.0f);
		// self.ad_idlemoreoften = ad_TRUE;  // More creepy idle sounds
		self.set (&qfields::ad_idlemoreoften, G->TRUE_);
		// self.ad_exactskin = 3;    // Black skin
		self.set (&qfields::ad_exactskin, 3.0f);
		// else {
		// precache_model (ad_MODEL_PROJ_SCORP);  // Large green spike
	}
	else
	{
		bi::precache_model (Str (G->ad_MODEL_PROJ_SCORP));
		// self.ad_idle_sound = "scorpion/warning1.wav";
		self.set (&qfields::ad_idle_sound, qstr::scorpion_warning1_wav);
		// self.ad_idle_sound2 = "scorpion/warning2.wav";
		self.set (&qfields::ad_idle_sound2, qstr::scorpion_warning2_wav);
		// self.ad_sight_sound = "scorpion/hiss.wav";
		self.set (&qfields::ad_sight_sound, qstr::scorpion_hiss_wav);
		// precache_sound("scorpion/tailfire1.wav");
		bi::precache_sound (qstr::scorpion_tailfire1_wav);
		// precache_sound("scorpion/tailfire2.wav");
		bi::precache_sound (qstr::scorpion_tailfire2_wav);
		// precache_sound("scorpion/tailattack1.wav");
		bi::precache_sound (qstr::scorpion_tailattack1_wav);
		// precache_sound("scorpion/tailattack2.wav");
		bi::precache_sound (qstr::scorpion_tailattack2_wav);
		// if (self.health < 1) self.health = 80;
		if (self->health < 1.0f)
		{
			self.set (&qfields::health, 80.0f);
		}
		// self.ad_gibhealth = -20;
		self.set (&qfields::ad_gibhealth, -20.0f);
		// if (!self.ad_exactskin) self.ad_exactskin = rint((random()*3)-0.5);
		if (!QI (self->ad_exactskin))
		{
			t0 = qbi::random () * 3.0f;
			self.set (&qfields::ad_exactskin, qbi::rint (t0 + -0.5f));
		}
		// precache_sound (self.ad_idle_sound);
	}
	bi::precache_sound (self->ad_idle_sound);
	// precache_sound (self.ad_idle_sound2);
	bi::precache_sound (self->ad_idle_sound2);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (self->ad_sight_sound);
	// self.ad_pain_sound = "scorpion/pain1.wav";
	self.set (&qfields::ad_pain_sound, qstr::scorpion_pain1_wav);
	// self.ad_pain_sound2 = "scorpion/pain2.wav";
	self.set (&qfields::ad_pain_sound2, qstr::scorpion_pain2_wav);
	// precache_sound(self.ad_pain_sound);
	bi::precache_sound (self->ad_pain_sound);
	// precache_sound(self.ad_pain_sound2);
	bi::precache_sound (self->ad_pain_sound2);
	// self.ad_death_sound = "scorpion/death1.wav";
	self.set (&qfields::ad_death_sound, qstr::scorpion_death1_wav);
	// precache_sound(self.ad_death_sound);
	bi::precache_sound (self->ad_death_sound);
	// precache_sound("scorpion/clawattack1.wav");
	bi::precache_sound (qstr::scorpion_clawattack1_wav);
	// precache_sound("scorpion/clawattack2.wav");
	bi::precache_sound (qstr::scorpion_clawattack2_wav);
	// if (self.ad_classtype != ad_CT_CACHESCORPION) ad_setup_scorpion();
	if (self->ad_classtype != G->ad_CT_CACHESCORPION)
	{
		qc::ad_setup_scorpion ();
	}
	// };
}

// ad/ad_mon_scorpion.qc:441
void ad_monster_wraithminion2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_wraithminion2);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_CACHESCORPION;
	self.set (&qfields::ad_classtype, G->ad_CT_CACHESCORPION);
	// ad_monster_scorpion();
	qc::ad_monster_scorpion ();
	// };
}

// ad/ad_mon_scorpion.qc:448
void ad_setup_scorpion ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_scorpion);
	const Ent self = game::self ();
	int t0;
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TINY;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->TRUE_);
	}
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 10;    // Always flinch
	self.set (&qfields::ad_pain_flinch, 10.0f);
	// self.yaw_speed = 30;    // Very fast turning (def=20)
	self.set (&qfields::yaw_speed, 30.0f);
	// self.ad_steptype = ad_FS_TYPELIGHT;
	self.set (&qfields::ad_steptype, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.ad_pain_longanim = ad_FALSE;   // No long pain animation
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_blockudeath = ad_TRUE;   // No humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_meleeoffset = '32 0 10';  // Claw attack offset
	self.set (&qfields::ad_meleeoffset, glm::vec3 (32.0f, 0.0f, 10.0f));
	// self.ad_attack_offset = '32 8 14';  // Nail attack offset
	self.set (&qfields::ad_attack_offset, glm::vec3 (32.0f, 8.0f, 14.0f));
	// self.ad_poisonous = ad_FALSE;    // Scorpions have bleeding debuff
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_deathstring = " was stung by a Scorpion\n";
	self.set (&qfields::ad_deathstring, qstr::was_stung_by_a_scorpion_nl);
	// if (ad_CheckZeroVector(self.ad_jumpdist)) self.ad_jumpdist = '575 0 50';
	t0 = QI (qc::ad_CheckZeroVector (self->ad_jumpdist) != 0.0f);
	if (t0)
	{
		self.set (&qfields::ad_jumpdist, glm::vec3 (575.0f, 0.0f, 50.0f));
	}
	// if (self.ad_jumprange_x <= 0) self.ad_jumprange_x = ad_MONAI_JUMPSCORPNEAR;
	if (self->ad_jumprange.x <= 0.0f)
	{
		QSETF (G->self, fld::ad_jumprange_x, 579869, G->MIN_CHARMER_DISTANCE_);
	}
	// if (self.ad_jumprange_y <= self.ad_jumprange_x) self.ad_jumprange_y = ad_MONAI_JUMPSCORPFAR;
	if (self->ad_jumprange.y <= self->ad_jumprange.x)
	{
		QSETF (G->self, fld::ad_jumprange_y, 579875, G->VR_GRENSHOT_KNOCK_MIN_);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_ScorpionCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_ScorpionCheckAttack);
	// self.ad_th_pain = ad_pinch_pain;
	self.set (&qfields::ad_th_pain, G->ad_pinch_pain);
	// self.ad_th_die = ad_pinch_die;
	self.set (&qfields::ad_th_die, G->ad_pinch_die);
	// if (self.ad_classtype == ad_CT_MINIONSCORPION) {
	if (self->ad_classtype == G->ad_CT_MINIONSCORPION)
	{
		// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_pinch_grow;
		self.set (&qfields::ad_th_run, G->ad_pinch_grow);
		self.set (&qfields::ad_th_walk, G->ad_pinch_grow);
		self.set (&qfields::ad_th_stand, G->ad_pinch_grow);
		// self.ad_th_melee = self.ad_th_missile = ad_SUB_Null;
		self.set (&qfields::ad_th_missile, G->ad_SUB_Null);
		self.set (&qfields::ad_th_melee, G->ad_SUB_Null);
		// else {
		// self.ad_th_stand = ad_pinch_idle1;
	}
	else
	{
		self.set (&qfields::ad_th_stand, G->ad_pinch_idle1);
		// self.ad_th_walk = ad_pinch_walk1;
		self.set (&qfields::ad_th_walk, G->ad_pinch_walk1);
		// self.ad_th_run = ad_pinch_run1;
		self.set (&qfields::ad_th_run, G->ad_pinch_run1);
		// self.ad_th_melee = ad_pinch_claw1;
		self.set (&qfields::ad_th_melee, G->ad_pinch_claw1);
		// if (self.spawnflags & ad_MON_SCORPION_STINGER) {
		if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// self.ad_th_jump = ad_pinch_leap1;
			self.set (&qfields::ad_th_jump, G->ad_pinch_leap1);
			// self.ad_th_jumpexit = ad_pinch_leap8;
			self.set (&qfields::ad_th_jumpexit, G->ad_pinch_leap8);
			// else self.ad_th_missile = ad_pinch_tail1;
		}
		else
		{
			self.set (&qfields::ad_th_missile, G->ad_pinch_tail1);
			// self.ad_gib1skin = self.ad_gib2skin = self.ad_gib3skin = self.ad_exactskin;
		}
	}
	t0 = QI (self->ad_exactskin);
	self.set (&qfields::ad_gib3skin, QF (t0));
	self.set (&qfields::ad_gib2skin, QF (t0));
	self.set (&qfields::ad_gib1skin, QF (t0));
	// if(!self.ad_classtype) self.ad_classtype = ad_CT_MONSCORPION;
	if (!QI (self->ad_classtype))
	{
		self.set (&qfields::ad_classtype, G->ad_CT_MONSCORPION);
	}
	// self.ad_classgroup = ad_CG_SPIDER;
	self.set (&qfields::ad_classgroup, G->ad_CG_SPIDER);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// ad/ad_mon_scorpion.qc:507
void ad_minion_scorpion (glm::vec3 ad_minion_org, Ent ad_minion_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_minion_scorpion);
	const Ent self = game::self ();
	float t0;
	int ad_minion;
	// if (ad_entity_pcontent(ad_minion_org)) return;
	t0 = qc::ad_entity_pcontent (self, ad_minion_org) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// ad_update_minioncount(self.owner, 1);  // Update spawn counters
	qc::ad_update_minioncount (self->owner, 1.0f);
	// ad_minion = spawn();
	ad_minion = bi::spawn ().ofs ();
	// ad_minion.classname = "monster_scorpion"; // For function searching
	Ent (ad_minion).set (&qfields::classname, qstr::monster_scorpion);
	// setorigin(ad_minion, ad_minion_org);   // Move to new location
	bi::setorigin (Ent (ad_minion), ad_minion_org);
	// ad_minion.owner = self.owner;    // Spawner Parent Link
	Ent (ad_minion).set (&qfields::owner, self->owner);
	// self.owner = ad_minion;     // Stop gibs interacting with minion
	self.set (&qfields::owner, Ent (ad_minion));
	// ad_minion.effects = ad_minion.flags = 0;  // make sure are blank
	Ent (ad_minion).set (&qfields::flags, 0.0f);
	Ent (ad_minion).set (&qfields::effects, 0.0f);
	// ad_minion.ad_gibondeath = 1;     // Always gib on death
	Ent (ad_minion).set (&qfields::ad_gibondeath, 1.0f);
	// ad_minion.ad_classtype = ad_CT_MINIONSCORPION; // Special minion class
	Ent (ad_minion).set (&qfields::ad_classtype, G->ad_CT_MINIONSCORPION);
	// ad_minion.enemy = ad_minion_targ;    // Target to attack
	Ent (ad_minion).set (&qfields::enemy, ad_minion_targ);
	// ad_minion.ad_minion_active = ad_TRUE;   // Minion flag
	Ent (ad_minion).set (&qfields::ad_minion_active, G->TRUE_);
	// ad_minion.ad_bodyfadeaway = ad_TRUE;    // Get rid of body
	Ent (ad_minion).set (&qfields::ad_bodyfadeaway, G->TRUE_);
	// ad_minion.spawnflags = 0;
	Ent (ad_minion).set (&qfields::spawnflags, 0.0f);
	// ad_minion.mdl = "progs/mon_scorpion.mdl";
	Ent (ad_minion).set (&qfields::mdl, qstr::progs_mon_scorpion_mdl);
	// ad_minion.ad_headmdl = "progs/h_scorpion.mdl"; // Front Jaws
	Ent (ad_minion).set (&qfields::ad_headmdl, qstr::progs_h_scorpion_mdl);
	// ad_minion.ad_gib1mdl = "progs/gib_scorpleg.mdl"; // Single Leg
	Ent (ad_minion).set (&qfields::ad_gib1mdl, qstr::progs_gib_scorpleg_mdl);
	// ad_minion.ad_gib2mdl = "progs/gib_scorptail.mdl"; // Tail + Sting
	Ent (ad_minion).set (&qfields::ad_gib2mdl, qstr::progs_gib_scorptail_mdl);
	// ad_minion.ad_gib3mdl = "progs/gib_scorpclaw.mdl"; // Claw
	Ent (ad_minion).set (&qfields::ad_gib3mdl, qstr::progs_gib_scorpclaw_mdl);
	// ad_minion.ad_exactskin = rint((random()*3)-0.5);
	t0 = qbi::random () * 3.0f;
	Ent (ad_minion).set (&qfields::ad_exactskin, qbi::rint (t0 + -0.5f));
	// ad_minion.ad_gibhealth = -20;
	Ent (ad_minion).set (&qfields::ad_gibhealth, -20.0f);
	// ad_minion.health = 80;
	Ent (ad_minion).set (&qfields::health, 80.0f);
	// ad_minion.ad_idle_sound = "scorpion/warning1.wav";
	Ent (ad_minion).set (&qfields::ad_idle_sound, qstr::scorpion_warning1_wav);
	// ad_minion.ad_idle_sound2 = "scorpion/warning2.wav";
	Ent (ad_minion).set (&qfields::ad_idle_sound2, qstr::scorpion_warning2_wav);
	// ad_minion.ad_sight_sound = "scorpion/hiss.wav";
	Ent (ad_minion).set (&qfields::ad_sight_sound, qstr::scorpion_hiss_wav);
	// ad_minion.ad_pain_sound = "spider/pain1.wav";
	Ent (ad_minion).set (&qfields::ad_pain_sound, qstr::spider_pain1_wav);
	// ad_minion.ad_pain_sound2 = "spider/pain2.wav";
	Ent (ad_minion).set (&qfields::ad_pain_sound2, qstr::spider_pain2_wav);
	// ad_minion.nextthink = time + 0.01;
	Ent (ad_minion).set (&qfields::nextthink, G->time + 0.00999999978f);
	// ad_minion.think = ad_setup_scorpion;
	Ent (ad_minion).set (&qfields::think, G->ad_setup_scorpion);
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_scorpion[] = {
	// ad/ad_mon_scorpion.qc:48
	{fnum::ad_pinch_idle1, 120, fnum::ad_pinch_idle2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_stand (); }}, // $ready6
	{fnum::ad_pinch_idle2, 121, fnum::ad_pinch_idle3, [] (Ent) { qc::ad_ai_stand (); }}, // $ready7
	{fnum::ad_pinch_idle3, 122, fnum::ad_pinch_idle4, [] (Ent) { qc::ad_ai_stand (); }}, // $ready8
	{fnum::ad_pinch_idle4, 123, fnum::ad_pinch_idle5, [] (Ent) { qc::ad_ai_stand (); }}, // $ready9
	{fnum::ad_pinch_idle5, 124, fnum::ad_pinch_idle6, [] (Ent) { qc::ad_ai_stand (); }}, // $ready10
	{fnum::ad_pinch_idle6, 125, fnum::ad_pinch_idle7, [] (Ent) { qc::ad_ai_stand (); }}, // $ready11
	{fnum::ad_pinch_idle7, 124, fnum::ad_pinch_idle8, [] (Ent) { qc::ad_ai_stand (); }}, // $ready10
	{fnum::ad_pinch_idle8, 123, fnum::ad_pinch_idle9, [] (Ent) { qc::ad_ai_stand (); }}, // $ready9
	{fnum::ad_pinch_idle9, 122, fnum::ad_pinch_idle10, [] (Ent) { qc::ad_ai_stand (); }}, // $ready8
	{fnum::ad_pinch_idle10, 121, fnum::ad_pinch_idle1, [] (Ent) { qc::ad_ai_stand (); }}, // $ready7

	// ad/ad_mon_scorpion.qc:60
	{fnum::ad_pinch_walk1, 170, fnum::ad_pinch_walk2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_walk (3.0f); }}, // $walk2
	{fnum::ad_pinch_walk2, 172, fnum::ad_pinch_walk3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (2.0f); }}, // $walk4
	{fnum::ad_pinch_walk3, 174, fnum::ad_pinch_walk4, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk6
	{fnum::ad_pinch_walk4, 176, fnum::ad_pinch_walk5, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk8
	{fnum::ad_pinch_walk5, 178, fnum::ad_pinch_walk6, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk10
	{fnum::ad_pinch_walk6, 180, fnum::ad_pinch_walk7, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (2.0f); }}, // $walk12
	{fnum::ad_pinch_walk7, 182, fnum::ad_pinch_walk8, [] (Ent) { qc::ad_ai_walk (3.0f); }}, // $walk14
	{fnum::ad_pinch_walk8, 184, fnum::ad_pinch_walk1, [] (Ent) { qc::ad_ai_walk (4.0f); }}, // $walk16

	// ad/ad_mon_scorpion.qc:70
	{fnum::ad_pinch_run1, 169, fnum::ad_pinch_run2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_run (5.0f); }}, // $walk1
	{fnum::ad_pinch_run2, 171, fnum::ad_pinch_run3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (4.0f); }}, // $walk3
	{fnum::ad_pinch_run3, 173, fnum::ad_pinch_run4, [] (Ent) { qc::ad_ai_run (5.0f); }}, // $walk5
	{fnum::ad_pinch_run4, 175, fnum::ad_pinch_run5, [] (Ent) { qc::ad_ai_run (6.0f); }}, // $walk7
	{fnum::ad_pinch_run5, 177, fnum::ad_pinch_run6, [] (Ent) { qc::ad_ai_run (5.0f); }}, // $walk9
	{fnum::ad_pinch_run6, 179, fnum::ad_pinch_run7, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (4.0f); }}, // $walk11
	{fnum::ad_pinch_run7, 181, fnum::ad_pinch_run8, [] (Ent) { qc::ad_ai_run (5.0f); }}, // $walk13
	{fnum::ad_pinch_run8, 183, fnum::ad_pinch_run1, [] (Ent) { qc::ad_ai_run (6.0f); }}, // $walk15

	// ad/ad_mon_scorpion.qc:108
	{fnum::ad_pinch_claw1, 26, fnum::ad_pinch_claw2, [] (Ent self) { qc::ad_ai_face (self); }}, // $attackB2
	{fnum::ad_pinch_claw2, 28, fnum::ad_pinch_claw3, [] (Ent self) { qc::ad_ai_face (self); }}, // $attackB4
	{fnum::ad_pinch_claw3, 30, fnum::ad_pinch_claw4, [] (Ent self) { qc::ad_ai_face (self); }}, // $attackB6
	{fnum::ad_pinch_claw4, 32, fnum::ad_pinch_claw5, [] (Ent) { qc::ad_pinch_melee (-100.0f); }}, // $attackB8
	{fnum::ad_pinch_claw5, 34, fnum::ad_pinch_claw6, [] (Ent self) { qc::ad_ai_face (self); }}, // $attackB10
	{fnum::ad_pinch_claw6, 36, fnum::ad_pinch_claw7, [] (Ent self) { qc::ad_ai_face (self); }}, // $attackB12
	{fnum::ad_pinch_claw7, 38, fnum::ad_pinch_claw8, [] (Ent) { qc::ad_pinch_melee (100.0f); }}, // $attackB14
	{fnum::ad_pinch_claw8, 40, fnum::ad_pinch_claw9}, // $attackB16
	{fnum::ad_pinch_claw9, 42, fnum::ad_pinch_claw10}, // $attackB18
	{fnum::ad_pinch_claw10, 44, fnum::ad_pinch_run1}, // $attackB20

	// ad/ad_mon_scorpion.qc:161
	{fnum::ad_pinch_tail1, 1, fnum::ad_pinch_tail2, ad_pinch_tail1_act}, // $attackA2
	{fnum::ad_pinch_tail2, 3, fnum::ad_pinch_tail3, [] (Ent self) { qc::ad_ai_face (self); }}, // $attackA4
	{fnum::ad_pinch_tail3, 5, fnum::ad_pinch_tail4, [] (Ent self) { qc::ad_ai_face (self); }}, // $attackA6
	{fnum::ad_pinch_tail4, 7, fnum::ad_pinch_tail5, [] (Ent self) { qc::ad_ai_face (self); }}, // $attackA8
	{fnum::ad_pinch_tail5, 9, fnum::ad_pinch_tail6, [] (Ent self) { qc::ad_ai_face (self); }}, // $attackA10
	{fnum::ad_pinch_tail6, 11, fnum::ad_pinch_tail7, [] (Ent self) { qc::ad_ai_face (self); qc::ad_pinch_tailsound (self); }}, // $attackA12
	{fnum::ad_pinch_tail7, 13, fnum::ad_pinch_tail8, ad_pinch_tail7_act}, // $attackA14
	{fnum::ad_pinch_tail8, 15, fnum::ad_pinch_tail9, [] (Ent self) { qc::ad_pinch_tailsound (self); }}, // $attackA16
	{fnum::ad_pinch_tail9, 17, fnum::ad_pinch_tail10, [] (Ent self) { qc::ad_ai_face (self); }}, // $attackA18
	{fnum::ad_pinch_tail10, 19, fnum::ad_pinch_tail11}, // $attackA20
	{fnum::ad_pinch_tail11, 21, fnum::ad_pinch_run1, [] (Ent self) { qc::ad_ai_face (self); }}, // $attackA22

	// ad/ad_mon_scorpion.qc:213
	{fnum::ad_pinch_leap1, 52, fnum::ad_pinch_leap2, ad_pinch_leap1_act}, // $attackC1
	{fnum::ad_pinch_leap2, 54, fnum::ad_pinch_leap3, [] (Ent self) { qc::ad_ai_face (self); }}, // $attackC3
	{fnum::ad_pinch_leap3, 56, fnum::ad_pinch_leap4, ad_pinch_leap3_act}, // $attackC5
	{fnum::ad_pinch_leap4, 58, fnum::ad_pinch_leap5, [] (Ent self) { qc::ad_ai_face (self); }}, // $attackC7
	{fnum::ad_pinch_leap5, 59, fnum::ad_pinch_leap6, [] (Ent self) { qc::ad_ai_face (self); }}, // $attackC8
	{fnum::ad_pinch_leap6, 60, fnum::ad_pinch_leap8, ad_pinch_leap6_act}, // $attackC9
	{fnum::ad_pinch_leap8, 61, fnum::ad_pinch_leap9, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); }}, // $attackC10
	{fnum::ad_pinch_leap9, 62, fnum::ad_pinch_leap10, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); }}, // $attackC11
	{fnum::ad_pinch_leap10, 63, fnum::ad_pinch_leap11, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); }}, // $attackC12
	{fnum::ad_pinch_leap11, 65, fnum::ad_pinch_leap12, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); }}, // $attackC14
	{fnum::ad_pinch_leap12, 67, fnum::ad_pinch_leap13, [] (Ent self) { qc::ad_ai_charge (self, 4.0f); }}, // $attackC16
	{fnum::ad_pinch_leap13, 69, fnum::ad_pinch_leap14, ad_pinch_leap13_act}, // $attackC18
	{fnum::ad_pinch_leap14, 71, fnum::ad_pinch_run1}, // $attackC20

	// ad/ad_mon_scorpion.qc:266
	{fnum::ad_pinch_grow1, 105, fnum::ad_pinch_grow2}, // $grow1
	{fnum::ad_pinch_grow2, 106, fnum::ad_pinch_grow3, [] (Ent self) { qc::ad_pinch_growangle (self); }}, // $grow2
	{fnum::ad_pinch_grow3, 107, fnum::ad_pinch_grow4, [] (Ent self) { qc::ad_pinch_growangle (self); }}, // $grow3
	{fnum::ad_pinch_grow4, 108, fnum::ad_pinch_grow5, [] (Ent self) { qc::ad_pinch_growangle (self); }}, // $grow4
	{fnum::ad_pinch_grow5, 109, fnum::ad_pinch_grow6, [] (Ent self) { qc::ad_pinch_growangle (self); }}, // $grow5
	{fnum::ad_pinch_grow6, 110, fnum::ad_pinch_grow7, [] (Ent self) { qc::ad_pinch_growangle (self); }}, // $grow6
	{fnum::ad_pinch_grow7, 111, fnum::ad_pinch_grow8, [] (Ent self) { qc::ad_pinch_growangle (self); }}, // $grow7
	{fnum::ad_pinch_grow8, 112, fnum::ad_pinch_grow9, [] (Ent self) { qc::ad_pinch_growangle (self); }}, // $grow8
	{fnum::ad_pinch_grow9, 113, fnum::ad_pinch_grow10, [] (Ent self) { qc::ad_pinch_growangle (self); }}, // $grow9
	{fnum::ad_pinch_grow10, 114, fnum::ad_pinch_run1, ad_pinch_grow10_act}, // $grow10

	// ad/ad_mon_scorpion.qc:309
	{fnum::ad_pinch_painA1, 95, fnum::ad_pinch_painA2}, // $pain1
	{fnum::ad_pinch_painA2, 97, fnum::ad_pinch_painA3}, // $pain3
	{fnum::ad_pinch_painA3, 99, fnum::ad_pinch_painA4}, // $pain5
	{fnum::ad_pinch_painA4, 101, fnum::ad_pinch_painA5}, // $pain7
	{fnum::ad_pinch_painA5, 103, fnum::ad_pinch_run1}, // $pain9

	// ad/ad_mon_scorpion.qc:315
	{fnum::ad_pinch_painB1, 96, fnum::ad_pinch_painB2}, // $pain2
	{fnum::ad_pinch_painB2, 98, fnum::ad_pinch_painB3}, // $pain4
	{fnum::ad_pinch_painB3, 100, fnum::ad_pinch_painB4}, // $pain6
	{fnum::ad_pinch_painB4, 102, fnum::ad_pinch_painB5}, // $pain8
	{fnum::ad_pinch_painB5, 104, fnum::ad_pinch_run1}, // $pain10

	// ad/ad_mon_scorpion.qc:342
	{fnum::ad_pinch_die1, 74, fnum::ad_pinch_die2}, // $death1
	{fnum::ad_pinch_die2, 76, fnum::ad_pinch_die3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $death3
	{fnum::ad_pinch_die3, 78, fnum::ad_pinch_die4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $death5
	{fnum::ad_pinch_die4, 80, fnum::ad_pinch_die5}, // $death7
	{fnum::ad_pinch_die5, 82, fnum::ad_pinch_die6}, // $death9
	{fnum::ad_pinch_die6, 84, fnum::ad_pinch_die7}, // $death11
	{fnum::ad_pinch_die7, 86, fnum::ad_pinch_die8}, // $death13
	{fnum::ad_pinch_die8, 88, fnum::ad_pinch_die9}, // $death15
	{fnum::ad_pinch_die9, 90, fnum::ad_pinch_die10}, // $death17
	{fnum::ad_pinch_die10, 92, fnum::ad_pinch_die11, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $death19
	{fnum::ad_pinch_die11, 94, fnum::ad_pinch_die11, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death21
};
// clang-format on
extern const game::FrameTable ad_mon_scorpion_frames {frames_ad_mon_scorpion, (int)Q_COUNTOF (frames_ad_mon_scorpion)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_pinch_melee ()
{
	float* const qg = qcvm->globals;
	qc::ad_pinch_melee (F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_pinch_tailsound ()
{
	float* const qg = qcvm->globals;
	qc::ad_pinch_tailsound (game::self ());
	QCPP_DONEG ();
}
void ad_pinch_tailspike ()
{
	float* const qg = qcvm->globals;
	qc::ad_pinch_tailspike (game::self (), QV (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_pinch_jumptouch ()
{
	float* const qg = qcvm->globals;
	qc::ad_pinch_jumptouch ();
	QCPP_DONEG ();
}
void ad_pinch_growangle ()
{
	float* const qg = qcvm->globals;
	qc::ad_pinch_growangle (game::self ());
	QCPP_DONEG ();
}
void ad_pinch_grow ()
{
	float* const qg = qcvm->globals;
	qc::ad_pinch_grow (game::self ());
	QCPP_DONEG ();
}
void ad_pinch_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_pinch_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_pinch_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_pinch_die ();
	QCPP_DONEG ();
}
void ad_monster_scorpion ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_scorpion ();
	QCPP_DONEG ();
}
void ad_monster_wraithminion2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_wraithminion2 ();
	QCPP_DONEG ();
}
void ad_setup_scorpion ()
{
	float* const qg = qcvm->globals;
	qc::ad_setup_scorpion ();
	QCPP_DONEG ();
}
void ad_minion_scorpion ()
{
	float* const qg = qcvm->globals;
	qc::ad_minion_scorpion (QV (OFS_PARM0), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
} // namespace qct
