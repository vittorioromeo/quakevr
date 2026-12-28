// ad_mon_dog.cpp -- the game code of QuakeC's ad/ad_mon_dog.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_dog.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_dog.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int origin_z = 12;
constexpr int ad_jumprange_x = 3540;
constexpr int ad_jumprange_y = 3541;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_dog_idlea1 = 11534;
constexpr int ad_dog_idlea2 = 11535;
constexpr int ad_dog_idlea3 = 11536;
constexpr int ad_dog_idlea4 = 11537;
constexpr int ad_dog_idlea5 = 11538;
constexpr int ad_dog_idlea6 = 11539;
constexpr int ad_dog_idlea7 = 11540;
constexpr int ad_dog_idlea8 = 11541;
constexpr int ad_dog_idlea9 = 11542;
constexpr int ad_dog_idlea10 = 11543;
constexpr int ad_dog_idlea11 = 11544;
constexpr int ad_dog_idlea12 = 11545;
constexpr int ad_dog_idlea13 = 11546;
constexpr int ad_dog_idlea14 = 11547;
constexpr int ad_dog_idlea15 = 11548;
constexpr int ad_dog_idlea16 = 11549;
constexpr int ad_dog_idlea17 = 11550;
constexpr int ad_dog_idlea18 = 11551;
constexpr int ad_dog_idleb1 = 11552;
constexpr int ad_dog_idleb2 = 11553;
constexpr int ad_dog_idleb3 = 11554;
constexpr int ad_dog_idleb4 = 11555;
constexpr int ad_dog_idleb5 = 11556;
constexpr int ad_dog_idleb6 = 11557;
constexpr int ad_dog_idleb7 = 11558;
constexpr int ad_dog_idleb8 = 11559;
constexpr int ad_dog_idleb9 = 11560;
constexpr int ad_dog_idleb10 = 11561;
constexpr int ad_dog_idleb11 = 11562;
constexpr int ad_dog_idleb12 = 11563;
constexpr int ad_dog_idleb13 = 11564;
constexpr int ad_dog_idleb14 = 11565;
constexpr int ad_dog_idlec1 = 11566;
constexpr int ad_dog_idlec2 = 11567;
constexpr int ad_dog_idlec3 = 11568;
constexpr int ad_dog_idlec4 = 11569;
constexpr int ad_dog_idlec5 = 11570;
constexpr int ad_dog_idlec6 = 11571;
constexpr int ad_dog_idlec7 = 11572;
constexpr int ad_dog_idlec8 = 11573;
constexpr int ad_dog_idlec9 = 11574;
constexpr int ad_dog_idlec10 = 11575;
constexpr int ad_dog_idlec11 = 11576;
constexpr int ad_dog_idlec12 = 11577;
constexpr int ad_dog_idlec13 = 11578;
constexpr int ad_dog_idlec14 = 11579;
constexpr int ad_dog_stand1 = 11580;
constexpr int ad_dog_stand2 = 11581;
constexpr int ad_dog_stand3 = 11582;
constexpr int ad_dog_stand4 = 11583;
constexpr int ad_dog_stand5 = 11584;
constexpr int ad_dog_stand6 = 11585;
constexpr int ad_dog_stand7 = 11586;
constexpr int ad_dog_stand8 = 11587;
constexpr int ad_dog_stand9 = 11588;
constexpr int ad_dog_walk1 = 11589;
constexpr int ad_dog_walk2 = 11590;
constexpr int ad_dog_walk3 = 11591;
constexpr int ad_dog_walk4 = 11592;
constexpr int ad_dog_walk5 = 11593;
constexpr int ad_dog_walk6 = 11594;
constexpr int ad_dog_walk7 = 11595;
constexpr int ad_dog_walk8 = 11596;
constexpr int ad_dog_walkb1 = 11597;
constexpr int ad_dog_walkb2 = 11598;
constexpr int ad_dog_walkb3 = 11599;
constexpr int ad_dog_walkb4 = 11600;
constexpr int ad_dog_walkb5 = 11601;
constexpr int ad_dog_walkb6 = 11602;
constexpr int ad_dog_walkb7 = 11603;
constexpr int ad_dog_walkb8 = 11604;
constexpr int ad_dog_run1 = 11605;
constexpr int ad_dog_run2 = 11606;
constexpr int ad_dog_run3 = 11607;
constexpr int ad_dog_run4 = 11608;
constexpr int ad_dog_run5 = 11609;
constexpr int ad_dog_run6 = 11610;
constexpr int ad_dog_run7 = 11611;
constexpr int ad_dog_run8 = 11612;
constexpr int ad_dog_run9 = 11613;
constexpr int ad_dog_run10 = 11614;
constexpr int ad_dog_run11 = 11615;
constexpr int ad_dog_run12 = 11616;
constexpr int ad_dog_bite = 11617;
constexpr int ad_dog_atta1 = 11618;
constexpr int ad_dog_atta2 = 11619;
constexpr int ad_dog_atta3 = 11620;
constexpr int ad_dog_atta4 = 11621;
constexpr int ad_dog_atta5 = 11622;
constexpr int ad_dog_atta6 = 11623;
constexpr int ad_dog_atta7 = 11624;
constexpr int ad_dog_atta8 = 11625;
constexpr int ad_Dog_JumpTouch = 11626;
constexpr int ad_dog_leap1 = 11627;
constexpr int ad_dog_leap2 = 11628;
constexpr int ad_dog_leap3 = 11629;
constexpr int ad_dog_leap4 = 11630;
constexpr int ad_dog_leap5 = 11631;
constexpr int ad_dog_leap6 = 11632;
constexpr int ad_dog_leap7 = 11633;
constexpr int ad_dog_leap8 = 11634;
constexpr int ad_dog_leap9 = 11635;
constexpr int ad_dog_pain1 = 11636;
constexpr int ad_dog_pain2 = 11637;
constexpr int ad_dog_pain3 = 11638;
constexpr int ad_dog_pain4 = 11639;
constexpr int ad_dog_pain5 = 11640;
constexpr int ad_dog_pain6 = 11641;
constexpr int ad_dog_painb1 = 11642;
constexpr int ad_dog_painb2 = 11643;
constexpr int ad_dog_painb3 = 11644;
constexpr int ad_dog_painb4 = 11645;
constexpr int ad_dog_painb5 = 11646;
constexpr int ad_dog_painb6 = 11647;
constexpr int ad_dog_painb7 = 11648;
constexpr int ad_dog_painb8 = 11649;
constexpr int ad_dog_painb9 = 11650;
constexpr int ad_dog_painb10 = 11651;
constexpr int ad_dog_painb11 = 11652;
constexpr int ad_dog_painb12 = 11653;
constexpr int ad_dog_painb13 = 11654;
constexpr int ad_dog_painb14 = 11655;
constexpr int ad_dog_painb15 = 11656;
constexpr int ad_dog_painb16 = 11657;
constexpr int ad_dog_pain = 11658;
constexpr int ad_dog_die1 = 11659;
constexpr int ad_dog_die2 = 11660;
constexpr int ad_dog_die3 = 11661;
constexpr int ad_dog_die4 = 11662;
constexpr int ad_dog_die5 = 11663;
constexpr int ad_dog_die6 = 11664;
constexpr int ad_dog_die7 = 11665;
constexpr int ad_dog_die8 = 11666;
constexpr int ad_dog_die9 = 11667;
constexpr int ad_dog_dieb1 = 11668;
constexpr int ad_dog_dieb2 = 11669;
constexpr int ad_dog_dieb3 = 11670;
constexpr int ad_dog_dieb4 = 11671;
constexpr int ad_dog_dieb5 = 11672;
constexpr int ad_dog_dieb6 = 11673;
constexpr int ad_dog_dieb7 = 11674;
constexpr int ad_dog_dieb8 = 11675;
constexpr int ad_dog_dieb9 = 11676;
constexpr int ad_dog_die = 11677;
constexpr int ad_monster_dog = 11678;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dog_dattack1_wav {55568}; // "dog/dattack1.wav"
constexpr game::StrImm dog_ddeath_wav {55569}; // "dog/ddeath.wav"
constexpr game::StrImm dog_dpain1_wav {55570}; // "dog/dpain1.wav"
constexpr game::StrImm dog_dsight_wav {53637}; // "dog/dsight.wav"
constexpr game::StrImm dog_idle_wav {55571}; // "dog/idle.wav"
constexpr game::StrImm progs_h_dog_mdl {53707}; // "progs/h_dog.mdl"
constexpr game::StrImm progs_mon_dog_mdl {68701}; // "progs/mon_dog.mdl"
constexpr game::StrImm was_mauled_by_a_rottweiler_nl {56658}; // " was mauled by a Rottweiler\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_mon_dog.qc:49
static void ad_dog_idlea1_act (Ent)
{
	QCPP_VM ();
	// void() ad_dog_idlea1 =[ $idlea1, ad_dog_idlea2 ] {self.ad_idlebusy = ad_TRUE;
	game::self ().set (&qfields::ad_idlebusy, G->TRUE_);
	// ad_monster_idle_sound(); ad_ai_stand();};
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:70
static void ad_dog_idleb1_act (Ent)
{
	QCPP_VM ();
	// void() ad_dog_idleb1 =[ $idleb1, ad_dog_idleb2 ] {self.ad_idlebusy = ad_TRUE;
	game::self ().set (&qfields::ad_idlebusy, G->TRUE_);
	// ad_monster_idle_sound(); ad_ai_stand();};
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:87
static void ad_dog_idlec1_act (Ent)
{
	QCPP_VM ();
	// void() ad_dog_idlec1 =[ $idlec1, ad_dog_idlec2 ] {self.ad_idlebusy = ad_TRUE;
	game::self ().set (&qfields::ad_idlebusy, G->TRUE_);
	// ad_monster_idle_sound(); ad_ai_stand();};
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:112
static void ad_dog_stand9_act (Ent)
{
	QCPP_VM ();
	// void() ad_dog_stand9 =[ $stand9, ad_dog_stand1 ] {
	// if (random() < ad_MON_IDLE_ANIMATION) {
	F (OFS_RETURN) = qbi::random ();
	if (F (OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_)
	{
		// self.lip = random();
		F (OFS_RETURN) = qbi::random ();
		game::self ().set (&qfields::lip, F (OFS_RETURN));
		// if (self.lip < 0.2) self.think = ad_dog_idlec1;   // Howling at moon
		if (E (G->self)->lip < 0.200000003f)
		{
			game::self ().set (&qfields::think, G->ad_dog_idlec1);
			// else if (self.lip < 0.4) self.think = ad_dog_idleb1; // sniff ground
		}
		else if (E (G->self)->lip < 0.400000006f)
		{
			game::self ().set (&qfields::think, G->ad_dog_idleb1);
			// else self.think = ad_dog_idlea1;           // Growling
		}
		else
		{
			game::self ().set (&qfields::think, G->ad_dog_idlea1);
			// ad_ai_stand();
		}
	}
	qc::ad_ai_stand ();
	// };
}

// ad/ad_mon_dog.qc:130
static void ad_dog_walk8_act (Ent)
{
	QCPP_VM ();
	// void() ad_dog_walk8 =[ $walk8 , ad_dog_walk1 ] {
	// if (random() < ad_MON_IDLE_ANIMATION) self.think = ad_dog_walkb1;
	F (OFS_RETURN) = qbi::random ();
	if (F (OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_)
	{
		game::self ().set (&qfields::think, G->ad_dog_walkb1);
	}
	// ad_monster_footstep(ad_FALSE); ad_ai_walk(8);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (8.0f);
	// };
}

// ad/ad_mon_dog.qc:137
static void ad_dog_walkb1_act (Ent)
{
	QCPP_VM ();
	// void() ad_dog_walkb1 =[ $walkb1 , ad_dog_walkb2 ] {self.ad_idlebusy = ad_TRUE; ad_monster_idle_sound();ad_ai_walk(8);};
	game::self ().set (&qfields::ad_idlebusy, G->TRUE_);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (8.0f);
}

// ad/ad_mon_dog.qc:168
void ad_dog_bite ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_bite);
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
	// ad_ai_charge(10);        // Get closer for extra bite
	qc::ad_ai_charge (game::self (), 10.0f);
	// ad_ai_damagebreakable(10);      // Damage any breakables
	qc::ad_ai_damagebreakable (10.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEEDOG,ad_FALSE), ad_FALSE, ad_FALSE)) return; // Too far away // AD support: reach and melee arc (fight.qc VR_Mel
	F (OFS_PARM0) = qc::ad_ai_checkmelee (game::self (), G->VR_TD_FROM_, G->cVR_OffHand);
	F (OFS_PARM1) = G->cVR_OffHand;
	F (OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL (538496, 3, qct::VR_MeleeBlow);
	if (!QI (F (OFS_RETURN)))
	{
		return;
	}
	// if (!self.enemy.takedamage) return;
	if (!QI (E (E (G->self)->enemy)->takedamage))
	{
		return;
	}
	// ad_ldmg = (random() + random() + random()) * 8;
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	ad_ldmg = QF (t0) * 8.0f;
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_ldmg, G->TRUE_);
	// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff (Ent (QI (E (G->self)->enemy.bits ())));
	}
	// ad_spawn_touchblood (self, self.enemy, ad_ldmg*3);
	qc::ad_spawn_touchblood (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_ldmg * 3.0f);
	// };
}

// ad/ad_mon_dog.qc:209
void ad_Dog_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Dog_JumpTouch);
	float ad_ldmg, t0;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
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
			// ad_ldmg = 10 + 10*random();
			t0 = 10.0f * qbi::random ();
			ad_ldmg = 10.0f + t0;
			// ad_T_Damage (other, self, self, ad_ldmg, ad_DAMARMOR);
			qc::ad_T_Damage (G->other, G->self, G->self, ad_ldmg, G->TRUE_);
			// ad_spawn_touchblood (self.enemy, self.enemy, ad_ldmg*3);
			qc::ad_spawn_touchblood (Ent (QI (E (G->self)->enemy.bits ())),
			                         Ent (QI (E (G->self)->enemy.bits ())),
			                         ad_ldmg * 3.0f);
			// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
			if (E (G->self)->ad_poisonous != 0.0f)
			{
				qc::ad_PoisonDeBuff (Ent (QI (E (G->self)->enemy.bits ())));
			}
			// if (self.health < 1) return; // QVR: dead of its own blow (a barrel's blast): its death's frames stand (VR_Leap_BlowEnded)
		}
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

// ad/ad_mon_dog.qc:252
static void ad_dog_leap2_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dog_leap2 =[ $leap2,  ad_dog_leap3 ] {
	int t0;
	glm::vec3 v0;
	// ad_ai_face();
	qc::ad_ai_face (self);
	// self.jump_flag = time; // No jump time limits
	self.set (&qfields::jump_flag, G->time);
	// self.touch = ad_Dog_JumpTouch;
	self.set (&qfields::touch, G->ad_Dog_JumpTouch);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// self.velocity = (v_forward*self.ad_jumpdist_x) + ('0 0 1'*self.ad_jumpdist_z);
	v0 = G->v_forward * self->ad_jumpdist.x;
	v0 = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * self->ad_jumpdist.z);
	self.set (&qfields::velocity, v0);
	// self.origin_z = self.origin_z + 4;
	QSETF (self, fld::origin_z, 538664, self->origin.z + 4.0f);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = QI (self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_));
	self.set (&qfields::flags, QF (t0));
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_dog.qc:267
static void ad_dog_leap6_act (Ent self)
{
	QCPP_VM ();
	// void() ad_dog_leap6 =[ $leap6,  ad_dog_leap6 ] {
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
		// self.think = ad_dog_leap2;
		self.set (&qfields::think, G->ad_dog_leap2);
	}
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_dog.qc:309
void ad_dog_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_pain);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) {
		t0 = self->ad_pain_check == 1.0f;
		if (!QI (t0))
		{
			t1 = self->ad_pain_check == 2.0f;
		}
		if (t0 || t1)
		{
			// if (random() > 0.5) ad_dog_pain1 ();
			t0 = qbi::random () > 0.5f;
			if (QI (t0))
			{
				game::playFrame (G->ad_dog_pain1);
				// };
				return;
			}
			// ad_dog_painb1 ();      // roll over
			game::playFrame (G->ad_dog_painb1);
			// self.ad_pain_finished = time + 2;  // long animation
			self.set (&qfields::ad_pain_finished, G->time + 2.0f);
		}
		// };
	}
}

// ad/ad_mon_dog.qc:353
void ad_dog_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_die);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "dog/ddeath.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::dog_ddeath_wav, 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_dog_die1 ();
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			game::playFrame (G->ad_dog_die1);
			// };
			return;
		}
		// else ad_dog_dieb1 ();
		game::playFrame (G->ad_dog_dieb1);
	}
	// };
}

// ad/ad_mon_dog.qc:370
void ad_monster_dog ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_dog);
	float t0;
	// if (ad_monster_checkrandomizer() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkrandomizer ();
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (game::self ());
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_dog.mdl";
	game::self ().set (&qfields::mdl, qstr::progs_mon_dog_mdl);
	// self.ad_headmdl = "progs/h_dog.mdl";
	game::self ().set (&qfields::ad_headmdl, qstr::progs_h_dog_mdl);
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (E (G->self)->ad_headmdl);
	// self.ad_idle_sound = "dog/idle.wav";
	game::self ().set (&qfields::ad_idle_sound, qstr::dog_idle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (E (G->self)->ad_idle_sound);
	// precache_sound ("dog/dattack1.wav");
	bi::precache_sound (qstr::dog_dattack1_wav);
	// precache_sound ("dog/ddeath.wav");
	bi::precache_sound (qstr::dog_ddeath_wav);
	// self.ad_pain_sound = "dog/dpain1.wav";
	game::self ().set (&qfields::ad_pain_sound, qstr::dog_dpain1_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (E (G->self)->ad_pain_sound);
	// self.ad_sight_sound = "dog/dsight.wav";
	game::self ().set (&qfields::ad_sight_sound, qstr::dog_dsight_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (E (G->self)->ad_sight_sound);
	// if (self.ad_poisonous) {
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	game::self ().set (&qfields::movetype, 0.0f);
	// self.ad_idmins = '-32 -32 -24';  // Original mega large bbox
	game::self ().set (&qfields::ad_idmins, glm::vec3 (-32.0f, -32.0f, -24.0f));
	// self.ad_idmaxs = '32 32 40';
	game::self ().set (&qfields::ad_idmaxs, glm::vec3 (32.0f, 32.0f, 40.0f));
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_DOG;
	if (E (G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, G->VR_MELEE_JUMP_);
	}
	// if (self.health < 1) self.health = ad_HP_MONDOG;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, G->IID_ROCKETS_);
	}
	// self.ad_gibhealth = -35;
	game::self ().set (&qfields::ad_gibhealth, -35.0f);
	// self.ad_gibbed = ad_FALSE;
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 10;    // Easy response to pain
	game::self ().set (&qfields::ad_pain_flinch, 10.0f);
	// self.ad_steptype = ad_FS_TYPESLOW;  // Tiny feet
	game::self ().set (&qfields::ad_steptype, G->TRUE_);
	// self.ad_blockudeath = ad_TRUE;   // No humanoid death sound
	game::self ().set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_meleeoffset = '24 0 10';  // Bite attack offset
	game::self ().set (&qfields::ad_meleeoffset, glm::vec3 (24.0f, 0.0f, 10.0f));
	// self.ad_deathstring = " was mauled by a Rottweiler\n";
	game::self ().set (&qfields::ad_deathstring, qstr::was_mauled_by_a_rottweiler_nl);
	// if (ad_CheckZeroVector(self.ad_jumpdist)) self.ad_jumpdist = '300 0 200';
	t0 = qc::ad_CheckZeroVector (E (G->self)->ad_jumpdist) != 0.0f;
	if (QI (t0))
	{
		game::self ().set (&qfields::ad_jumpdist, glm::vec3 (300.0f, 0.0f, 200.0f));
	}
	// if (self.ad_jumprange_x <= 0) self.ad_jumprange_x = ad_MONAI_JUMPDOGNEAR;
	if (E (G->self)->ad_jumprange.x <= 0.0f)
	{
		QSETF (G->self, fld::ad_jumprange_x, 538948, G->VR_TD_FROM_);
	}
	// if (self.ad_jumprange_y <= self.ad_jumprange_x) self.ad_jumprange_y = ad_MONAI_JUMPDOGFAR;
	if (E (G->self)->ad_jumprange.y <= E (G->self)->ad_jumprange.x)
	{
		QSETF (G->self, fld::ad_jumprange_y, 538954, G->MIN_CHARMER_DISTANCE_);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	game::self ().set (&qfields::ad_resist_nails, 0.0f);
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	game::self ().set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_DogCheckAttack;
	game::self ().set (&qfields::ad_th_checkattack, G->ad_DogCheckAttack);
	// self.ad_th_stand = ad_dog_stand1;
	game::self ().set (&qfields::ad_th_stand, G->ad_dog_stand1);
	// self.ad_th_walk = ad_dog_walk1;
	game::self ().set (&qfields::ad_th_walk, G->ad_dog_walk1);
	// self.ad_th_run = ad_dog_run1;
	game::self ().set (&qfields::ad_th_run, G->ad_dog_run1);
	// self.ad_th_pain = ad_dog_pain;
	game::self ().set (&qfields::ad_th_pain, G->ad_dog_pain);
	// self.ad_th_die = ad_dog_die;
	game::self ().set (&qfields::ad_th_die, G->ad_dog_die);
	// self.ad_th_melee = ad_dog_atta1;
	game::self ().set (&qfields::ad_th_melee, G->ad_dog_atta1);
	// self.ad_th_jump = ad_dog_leap1;
	game::self ().set (&qfields::ad_th_jump, G->ad_dog_leap1);
	// self.ad_th_jumpexit = ad_dog_leap8;
	game::self ().set (&qfields::ad_th_jumpexit, G->ad_dog_leap8);
	// self.ad_classtype = ad_CT_MONDOG;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONDOG);
	// self.ad_classgroup = ad_CG_DOG;
	game::self ().set (&qfields::ad_classgroup, G->ad_CT_STORYBOOK);
	// self.ad_classmove = ad_MON_MOVEWALK;
	game::self ().set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_ad_mon_dog[] = {
	// ad/ad_mon_dog.qc:49
	{fnum::ad_dog_idlea1, 86, fnum::ad_dog_idlea2, ad_dog_idlea1_act}, // $idlea1
	{fnum::ad_dog_idlea2, 87, fnum::ad_dog_idlea3, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea2
	{fnum::ad_dog_idlea3, 88, fnum::ad_dog_idlea4, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea3
	{fnum::ad_dog_idlea4, 89, fnum::ad_dog_idlea5, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea4
	{fnum::ad_dog_idlea5, 90, fnum::ad_dog_idlea6, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea5
	{fnum::ad_dog_idlea6, 91, fnum::ad_dog_idlea7, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea6
	{fnum::ad_dog_idlea7, 92, fnum::ad_dog_idlea8, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea7
	{fnum::ad_dog_idlea8, 93, fnum::ad_dog_idlea9, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea8
	{fnum::ad_dog_idlea9, 94, fnum::ad_dog_idlea10, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea9
	{fnum::ad_dog_idlea10, 95, fnum::ad_dog_idlea11, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea10
	{fnum::ad_dog_idlea11, 96, fnum::ad_dog_idlea12, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea11
	{fnum::ad_dog_idlea12, 97, fnum::ad_dog_idlea13, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea12
	{fnum::ad_dog_idlea13, 98, fnum::ad_dog_idlea14, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea13
	{fnum::ad_dog_idlea14, 99, fnum::ad_dog_idlea15, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea14
	{fnum::ad_dog_idlea15, 100, fnum::ad_dog_idlea16, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea15
	{fnum::ad_dog_idlea16, 101, fnum::ad_dog_idlea17, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea16
	{fnum::ad_dog_idlea17, 102, fnum::ad_dog_idlea18, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea17
	{fnum::ad_dog_idlea18, 103, fnum::ad_dog_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $idlea18

	// ad/ad_mon_dog.qc:70
	{fnum::ad_dog_idleb1, 104, fnum::ad_dog_idleb2, ad_dog_idleb1_act}, // $idleb1
	{fnum::ad_dog_idleb2, 105, fnum::ad_dog_idleb3, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb2
	{fnum::ad_dog_idleb3, 106, fnum::ad_dog_idleb4, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb3
	{fnum::ad_dog_idleb4, 107, fnum::ad_dog_idleb5, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb4
	{fnum::ad_dog_idleb5, 108, fnum::ad_dog_idleb6, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb5
	{fnum::ad_dog_idleb6, 109, fnum::ad_dog_idleb7, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb6
	{fnum::ad_dog_idleb7, 110, fnum::ad_dog_idleb8, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb7
	{fnum::ad_dog_idleb8, 111, fnum::ad_dog_idleb9, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb8
	{fnum::ad_dog_idleb9, 112, fnum::ad_dog_idleb10, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb9
	{fnum::ad_dog_idleb10, 113, fnum::ad_dog_idleb11, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb10
	{fnum::ad_dog_idleb11, 114, fnum::ad_dog_idleb12, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb11
	{fnum::ad_dog_idleb12, 115, fnum::ad_dog_idleb13, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb12
	{fnum::ad_dog_idleb13, 116, fnum::ad_dog_idleb14, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb13
	{fnum::ad_dog_idleb14, 117, fnum::ad_dog_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $idleb14

	// ad/ad_mon_dog.qc:87
	{fnum::ad_dog_idlec1, 126, fnum::ad_dog_idlec2, ad_dog_idlec1_act}, // $idlec1
	{fnum::ad_dog_idlec2, 127, fnum::ad_dog_idlec3, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec2
	{fnum::ad_dog_idlec3, 128, fnum::ad_dog_idlec4, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec3
	{fnum::ad_dog_idlec4, 129, fnum::ad_dog_idlec5, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec4
	{fnum::ad_dog_idlec5, 130, fnum::ad_dog_idlec6, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec5
	{fnum::ad_dog_idlec6, 131, fnum::ad_dog_idlec7, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec6
	{fnum::ad_dog_idlec7, 132, fnum::ad_dog_idlec8, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec7
	{fnum::ad_dog_idlec8, 133, fnum::ad_dog_idlec9, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec8
	{fnum::ad_dog_idlec9, 134, fnum::ad_dog_idlec10, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec9
	{fnum::ad_dog_idlec10, 135, fnum::ad_dog_idlec11, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec10
	{fnum::ad_dog_idlec11, 136, fnum::ad_dog_idlec12, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec11
	{fnum::ad_dog_idlec12, 137, fnum::ad_dog_idlec13, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec12
	{fnum::ad_dog_idlec13, 138, fnum::ad_dog_idlec14, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec13
	{fnum::ad_dog_idlec14, 139, fnum::ad_dog_stand1, [] (Ent) { qc::ad_ai_stand (); }}, // $idlec14

	// ad/ad_mon_dog.qc:104
	{fnum::ad_dog_stand1, 69, fnum::ad_dog_stand2, [] (Ent self) { self.set (&qfields::ad_idlebusy, 0.0f); qc::ad_ai_stand (); }}, // $stand1
	{fnum::ad_dog_stand2, 70, fnum::ad_dog_stand3, [] (Ent) { qc::ad_ai_stand (); }}, // $stand2
	{fnum::ad_dog_stand3, 71, fnum::ad_dog_stand4, [] (Ent) { qc::ad_ai_stand (); }}, // $stand3
	{fnum::ad_dog_stand4, 72, fnum::ad_dog_stand5, [] (Ent) { qc::ad_ai_stand (); }}, // $stand4
	{fnum::ad_dog_stand5, 73, fnum::ad_dog_stand6, [] (Ent) { qc::ad_ai_stand (); }}, // $stand5
	{fnum::ad_dog_stand6, 74, fnum::ad_dog_stand7, [] (Ent) { qc::ad_ai_stand (); }}, // $stand6
	{fnum::ad_dog_stand7, 75, fnum::ad_dog_stand8, [] (Ent) { qc::ad_ai_stand (); }}, // $stand7
	{fnum::ad_dog_stand8, 76, fnum::ad_dog_stand9, [] (Ent) { qc::ad_ai_stand (); }}, // $stand8
	{fnum::ad_dog_stand9, 77, fnum::ad_dog_stand1, ad_dog_stand9_act}, // $stand9

	// ad/ad_mon_dog.qc:123
	{fnum::ad_dog_walk1, 78, fnum::ad_dog_walk2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_walk (8.0f); }}, // $walk1
	{fnum::ad_dog_walk2, 79, fnum::ad_dog_walk3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (8.0f); }}, // $walk2
	{fnum::ad_dog_walk3, 80, fnum::ad_dog_walk4, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $walk3
	{fnum::ad_dog_walk4, 81, fnum::ad_dog_walk5, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (8.0f); }}, // $walk4
	{fnum::ad_dog_walk5, 82, fnum::ad_dog_walk6, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $walk5
	{fnum::ad_dog_walk6, 83, fnum::ad_dog_walk7, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (8.0f); }}, // $walk6
	{fnum::ad_dog_walk7, 84, fnum::ad_dog_walk8, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $walk7
	{fnum::ad_dog_walk8, 85, fnum::ad_dog_walk1, ad_dog_walk8_act}, // $walk8

	// ad/ad_mon_dog.qc:137
	{fnum::ad_dog_walkb1, 118, fnum::ad_dog_walkb2, ad_dog_walkb1_act}, // $walkb1
	{fnum::ad_dog_walkb2, 119, fnum::ad_dog_walkb3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (8.0f); }}, // $walkb2
	{fnum::ad_dog_walkb3, 120, fnum::ad_dog_walkb4, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $walkb3
	{fnum::ad_dog_walkb4, 121, fnum::ad_dog_walkb5, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (8.0f); }}, // $walkb4
	{fnum::ad_dog_walkb5, 122, fnum::ad_dog_walkb6, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $walkb5
	{fnum::ad_dog_walkb6, 123, fnum::ad_dog_walkb7, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (8.0f); }}, // $walkb6
	{fnum::ad_dog_walkb7, 124, fnum::ad_dog_walkb8, [] (Ent) { qc::ad_ai_walk (8.0f); }}, // $walkb7
	{fnum::ad_dog_walkb8, 125, fnum::ad_dog_walk1, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_walk (8.0f); }}, // $walkb8

	// ad/ad_mon_dog.qc:147
	{fnum::ad_dog_run1, 48, fnum::ad_dog_run2, [] (Ent self) { qc::ad_monster_idle_sound (self); qc::ad_ai_run (16.0f); }}, // $run1
	{fnum::ad_dog_run2, 49, fnum::ad_dog_run3, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (32.0f); }}, // $run2
	{fnum::ad_dog_run3, 50, fnum::ad_dog_run4, [] (Ent) { qc::ad_ai_run (32.0f); }}, // $run3
	{fnum::ad_dog_run4, 51, fnum::ad_dog_run5, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (20.0f); }}, // $run4
	{fnum::ad_dog_run5, 52, fnum::ad_dog_run6, [] (Ent) { qc::ad_ai_run (64.0f); }}, // $run5
	{fnum::ad_dog_run6, 53, fnum::ad_dog_run7, [] (Ent) { qc::ad_ai_run (32.0f); }}, // $run6
	{fnum::ad_dog_run7, 54, fnum::ad_dog_run8, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (16.0f); }}, // $run7
	{fnum::ad_dog_run8, 55, fnum::ad_dog_run9, [] (Ent) { qc::ad_ai_run (32.0f); }}, // $run8
	{fnum::ad_dog_run9, 56, fnum::ad_dog_run10, [] (Ent) { qc::ad_ai_run (32.0f); }}, // $run9
	{fnum::ad_dog_run10, 57, fnum::ad_dog_run11, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_run (20.0f); }}, // $run10
	{fnum::ad_dog_run11, 58, fnum::ad_dog_run12, [] (Ent) { qc::ad_ai_run (64.0f); }}, // $run11
	{fnum::ad_dog_run12, 59, fnum::ad_dog_run1, [] (Ent) { qc::ad_ai_run (32.0f); }}, // $run12

	// ad/ad_mon_dog.qc:194
	{fnum::ad_dog_atta1, 0, fnum::ad_dog_atta2, [] (Ent self) { qc::ad_ai_charge (self, 10.0f); }}, // $attack1
	{fnum::ad_dog_atta2, 1, fnum::ad_dog_atta3, [] (Ent self) { qc::ad_ai_charge (self, 10.0f); }}, // $attack2
	{fnum::ad_dog_atta3, 2, fnum::ad_dog_atta4, [] (Ent self) { qc::ad_ai_charge (self, 10.0f); }}, // $attack3
	{fnum::ad_dog_atta4, 3, fnum::ad_dog_atta5, [] (Ent) { QCPP_VM (); qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::dog_dattack1_wav, 1.0f, G->TRUE_); qc::ad_dog_bite (); }}, // $attack4
	{fnum::ad_dog_atta5, 4, fnum::ad_dog_atta6, [] (Ent self) { qc::ad_ai_charge (self, 10.0f); }}, // $attack5
	{fnum::ad_dog_atta6, 5, fnum::ad_dog_atta7, [] (Ent self) { qc::ad_ai_charge (self, 10.0f); }}, // $attack6
	{fnum::ad_dog_atta7, 6, fnum::ad_dog_atta8, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); qc::ad_ai_charge (self, 10.0f); }}, // $attack7
	{fnum::ad_dog_atta8, 7, fnum::ad_dog_run1, [] (Ent self) { qc::ad_ai_charge (self, 10.0f); }}, // $attack8

	// ad/ad_mon_dog.qc:251
	{fnum::ad_dog_leap1, 60, fnum::ad_dog_leap2, [] (Ent self) { qc::ad_ai_face (self); }}, // $leap1
	{fnum::ad_dog_leap2, 61, fnum::ad_dog_leap3, ad_dog_leap2_act}, // $leap2
	{fnum::ad_dog_leap3, 62, fnum::ad_dog_leap4}, // $leap3
	{fnum::ad_dog_leap4, 63, fnum::ad_dog_leap5}, // $leap4
	{fnum::ad_dog_leap5, 64, fnum::ad_dog_leap6}, // $leap5
	{fnum::ad_dog_leap6, 65, fnum::ad_dog_leap6, ad_dog_leap6_act}, // $leap6
	{fnum::ad_dog_leap7, 66, fnum::ad_dog_leap8, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $leap7
	{fnum::ad_dog_leap8, 67, fnum::ad_dog_leap9, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $leap8
	{fnum::ad_dog_leap9, 68, fnum::ad_dog_run1, [] (Ent self) { qc::ad_ai_resetangles (self); }}, // $leap9

	// ad/ad_mon_dog.qc:282
	{fnum::ad_dog_pain1, 26, fnum::ad_dog_pain2}, // $pain1
	{fnum::ad_dog_pain2, 27, fnum::ad_dog_pain3}, // $pain2
	{fnum::ad_dog_pain3, 28, fnum::ad_dog_pain4}, // $pain3
	{fnum::ad_dog_pain4, 29, fnum::ad_dog_pain5}, // $pain4
	{fnum::ad_dog_pain5, 30, fnum::ad_dog_pain6}, // $pain5
	{fnum::ad_dog_pain6, 31, fnum::ad_dog_run1, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $pain6

	// ad/ad_mon_dog.qc:290
	{fnum::ad_dog_painb1, 32, fnum::ad_dog_painb2}, // $painb1
	{fnum::ad_dog_painb2, 33, fnum::ad_dog_painb3}, // $painb2
	{fnum::ad_dog_painb3, 34, fnum::ad_dog_painb4, [] (Ent self) { qc::ad_ai_pain (self, 4.0f); }}, // $painb3
	{fnum::ad_dog_painb4, 35, fnum::ad_dog_painb5, [] (Ent self) { qc::ad_ai_pain (self, 12.0f); }}, // $painb4
	{fnum::ad_dog_painb5, 36, fnum::ad_dog_painb6, [] (Ent self) { qc::ad_ai_pain (self, 12.0f); }}, // $painb5
	{fnum::ad_dog_painb6, 37, fnum::ad_dog_painb7, [] (Ent self) { qc::ad_ai_pain (self, 2.0f); }}, // $painb6
	{fnum::ad_dog_painb7, 38, fnum::ad_dog_painb8}, // $painb7
	{fnum::ad_dog_painb8, 39, fnum::ad_dog_painb9, [] (Ent self) { qc::ad_ai_pain (self, 4.0f); }}, // $painb8
	{fnum::ad_dog_painb9, 40, fnum::ad_dog_painb10}, // $painb9
	{fnum::ad_dog_painb10, 41, fnum::ad_dog_painb11, [] (Ent self) { qc::ad_ai_pain (self, 10.0f); }}, // $painb10
	{fnum::ad_dog_painb11, 42, fnum::ad_dog_painb12, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $painb11
	{fnum::ad_dog_painb12, 43, fnum::ad_dog_painb13, [] (Ent self) { QCPP_VM (); qc::ad_monster_footstep (self, G->cVR_OffHand); }}, // $painb12
	{fnum::ad_dog_painb13, 44, fnum::ad_dog_painb14}, // $painb13
	{fnum::ad_dog_painb14, 45, fnum::ad_dog_painb15}, // $painb14
	{fnum::ad_dog_painb15, 46, fnum::ad_dog_painb16}, // $painb15
	{fnum::ad_dog_painb16, 47, fnum::ad_dog_run1}, // $painb16

	// ad/ad_mon_dog.qc:328
	{fnum::ad_dog_die1, 8, fnum::ad_dog_die2}, // $death1
	{fnum::ad_dog_die2, 9, fnum::ad_dog_die3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $death2
	{fnum::ad_dog_die3, 10, fnum::ad_dog_die4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $death3
	{fnum::ad_dog_die4, 11, fnum::ad_dog_die5}, // $death4
	{fnum::ad_dog_die5, 12, fnum::ad_dog_die6}, // $death5
	{fnum::ad_dog_die6, 13, fnum::ad_dog_die7}, // $death6
	{fnum::ad_dog_die7, 14, fnum::ad_dog_die8}, // $death7
	{fnum::ad_dog_die8, 15, fnum::ad_dog_die9, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $death8
	{fnum::ad_dog_die9, 16, fnum::ad_dog_die9, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $death9

	// ad/ad_mon_dog.qc:340
	{fnum::ad_dog_dieb1, 17, fnum::ad_dog_dieb2}, // $deathb1
	{fnum::ad_dog_dieb2, 18, fnum::ad_dog_dieb3, [] (Ent) { qc::ad_monster_check_gib (); }}, // $deathb2
	{fnum::ad_dog_dieb3, 19, fnum::ad_dog_dieb4, [] (Ent) { qc::ad_monster_check_gib (); game::self ().set (&qfields::solid, 0.0f); }}, // $deathb3
	{fnum::ad_dog_dieb4, 20, fnum::ad_dog_dieb5}, // $deathb4
	{fnum::ad_dog_dieb5, 21, fnum::ad_dog_dieb6}, // $deathb5
	{fnum::ad_dog_dieb6, 22, fnum::ad_dog_dieb7}, // $deathb6
	{fnum::ad_dog_dieb7, 23, fnum::ad_dog_dieb8}, // $deathb7
	{fnum::ad_dog_dieb8, 24, fnum::ad_dog_dieb9, [] (Ent self) { qc::ad_monster_death_postcheck (self); }}, // $deathb8
	{fnum::ad_dog_dieb9, 25, fnum::ad_dog_dieb9, [] (Ent self) { qc::ad_monster_deadbody_check (self); }}, // $deathb9
};
// clang-format on
extern const game::FrameTable ad_mon_dog_frames {frames_ad_mon_dog, (int)Q_COUNTOF (frames_ad_mon_dog)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_dog_bite ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_bite ();
	QCPP_DONEG ();
}
void ad_Dog_JumpTouch ()
{
	float* const qg = qcvm->globals;
	qc::ad_Dog_JumpTouch ();
	QCPP_DONEG ();
}
void ad_dog_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_dog_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_die ();
	QCPP_DONEG ();
}
void ad_monster_dog ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_dog ();
	QCPP_DONEG ();
}
} // namespace qct
