// orig_mon_dog.cpp -- the game code of QuakeC's orig_mon_dog.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/orig_mon_dog.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_mg3.h"
#include "gview/orig_mon_dog.h"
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
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int dog_bite = 5016;
constexpr int Dog_JumpTouch = 5017;
constexpr int dog_stand1 = 5018;
constexpr int dog_stand2 = 5019;
constexpr int dog_stand3 = 5020;
constexpr int dog_stand4 = 5021;
constexpr int dog_stand5 = 5022;
constexpr int dog_stand6 = 5023;
constexpr int dog_stand7 = 5024;
constexpr int dog_stand8 = 5025;
constexpr int dog_stand9 = 5026;
constexpr int dog_walk1 = 5027;
constexpr int dog_walk2 = 5028;
constexpr int dog_walk3 = 5029;
constexpr int dog_walk4 = 5030;
constexpr int dog_walk5 = 5031;
constexpr int dog_walk6 = 5032;
constexpr int dog_walk7 = 5033;
constexpr int dog_walk8 = 5034;
constexpr int dog_run1 = 5035;
constexpr int dog_run2 = 5036;
constexpr int dog_run3 = 5037;
constexpr int dog_run4 = 5038;
constexpr int dog_run5 = 5039;
constexpr int dog_run6 = 5040;
constexpr int dog_run7 = 5041;
constexpr int dog_run8 = 5042;
constexpr int dog_run9 = 5043;
constexpr int dog_run10 = 5044;
constexpr int dog_run11 = 5045;
constexpr int dog_run12 = 5046;
constexpr int dog_atta1 = 5047;
constexpr int dog_atta2 = 5048;
constexpr int dog_atta3 = 5049;
constexpr int dog_atta4 = 5050;
constexpr int dog_atta5 = 5051;
constexpr int dog_atta6 = 5052;
constexpr int dog_atta7 = 5053;
constexpr int dog_atta8 = 5054;
constexpr int dog_leap1 = 5055;
constexpr int dog_leap2 = 5056;
constexpr int dog_leap3 = 5057;
constexpr int dog_leap4 = 5058;
constexpr int dog_leap5 = 5059;
constexpr int dog_leap6 = 5060;
constexpr int dog_leap7 = 5061;
constexpr int dog_leap8 = 5062;
constexpr int dog_leap9 = 5063;
constexpr int dog_pain1 = 5064;
constexpr int dog_pain2 = 5065;
constexpr int dog_pain3 = 5066;
constexpr int dog_pain4 = 5067;
constexpr int dog_pain5 = 5068;
constexpr int dog_pain6 = 5069;
constexpr int dog_painb1 = 5070;
constexpr int dog_painb2 = 5071;
constexpr int dog_painb3 = 5072;
constexpr int dog_painb4 = 5073;
constexpr int dog_painb5 = 5074;
constexpr int dog_painb6 = 5075;
constexpr int dog_painb7 = 5076;
constexpr int dog_painb8 = 5077;
constexpr int dog_painb9 = 5078;
constexpr int dog_painb10 = 5079;
constexpr int dog_painb11 = 5080;
constexpr int dog_painb12 = 5081;
constexpr int dog_painb13 = 5082;
constexpr int dog_painb14 = 5083;
constexpr int dog_painb15 = 5084;
constexpr int dog_painb16 = 5085;
constexpr int dog_pain = 5086;
constexpr int dog_die1 = 5087;
constexpr int dog_die2 = 5088;
constexpr int dog_die3 = 5089;
constexpr int dog_die4 = 5090;
constexpr int dog_die5 = 5091;
constexpr int dog_die6 = 5092;
constexpr int dog_die7 = 5093;
constexpr int dog_die8 = 5094;
constexpr int dog_die9 = 5095;
constexpr int dog_dieb1 = 5096;
constexpr int dog_dieb2 = 5097;
constexpr int dog_dieb3 = 5098;
constexpr int dog_dieb4 = 5099;
constexpr int dog_dieb5 = 5100;
constexpr int dog_dieb6 = 5101;
constexpr int dog_dieb7 = 5102;
constexpr int dog_dieb8 = 5103;
constexpr int dog_dieb9 = 5104;
constexpr int dog_die = 5105;
constexpr int CheckDogMelee = 5106;
constexpr int CheckDogJump = 5107;
constexpr int DogCheckAttack = 5108;
constexpr int monster_dog = 5109;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dog_dattack1_wav {55568}; // "dog/dattack1.wav"
constexpr game::StrImm dog_ddeath_wav {55569}; // "dog/ddeath.wav"
constexpr game::StrImm dog_dpain1_wav {55570}; // "dog/dpain1.wav"
constexpr game::StrImm dog_dsight_wav {53637}; // "dog/dsight.wav"
constexpr game::StrImm dog_idle_wav {55571}; // "dog/idle.wav"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_dog_mdl {55469}; // "progs/dog.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_h_dog_mdl {53707}; // "progs/h_dog.mdl"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// orig_mon_dog.qc:40
void dog_bite ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_bite);
	float ldmg;
	int t0;
	[[maybe_unused]] glm::vec3 delta;
	// if(!self.enemy)
	if (!E (G->self)->enemy)
	{
		// return;
		return;
	}
	// ai_charge(10);
	qc::ai_charge (game::self (), 10.0f);
	// if(!CanDamage(self.enemy, self))
	t0 = QI (qc::CanDamage (game::self (), Ent (QI (E (G->self)->enemy.bits ())), G->self));
	if (!t0)
	{
		// return;
		return;
	}
	// delta = self.enemy.origin - self.origin;
	delta = E (E (G->self)->enemy)->origin - E (G->self)->origin;
	// if(!VR_MeleeBlow_Near(100, FALSE, FALSE))
	t0 = QI (qc::VR_MeleeBlow_Near (game::self (), 100.0f, G->cVR_OffHand, G->cVR_OffHand));
	if (!t0)
	{
		// return; // QVR: (reach, melee arc: fight.qc VR_MeleeBlow)
		return;
	}
	// ldmg = (random() + random() + random()) * 8;
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	ldmg = QF (t0) * 8.0f;
	// T_Damage(self.enemy, self, self, ldmg);
	qc::T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ldmg);
	// };
}

// orig_mon_dog.qc:62
void Dog_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::Dog_JumpTouch);
	float ldmg, t0;
	// if(self.health <= 0)
	if (E (G->self)->health <= 0.0f)
	{
		// return;
		return;
	}
	// if(other.takedamage)
	if (E (G->other)->takedamage != 0.0f)
	{
		// if(vlen(self.velocity) > 300)
		t0 = qbi::vlen (E (G->self)->velocity) > 300.0f;
		if (QI (t0))
		{
			// ldmg = 10 + 10*random();
			t0 = 10.0f * qbi::random ();
			ldmg = 10.0f + t0;
			// VR_MeleeBlow_Leap(); // QVR: (printed: vr_enemy_melee_arc_debug)
			qc::VR_MeleeBlow_Leap (game::self ());
			// T_Damage(other, self, self, ldmg);
			qc::T_Damage (G->other, G->self, G->self, ldmg);
			// if(VR_Leap_BlowEnded())
			t0 = qc::VR_Leap_BlowEnded (game::self ()) != 0.0f;
			if (QI (t0))
			{
				// return; // a parry owns the recovery think, its death its dying (VR_Leap_BlowEnded)
				return;
			}
			// if(MG3_DemoDog_LeapHit())
			t0 = qc::MG3_DemoDog_LeapHit () != 0.0f;
			if (QI (t0))
			{
				// return; // QVR: MG3's demo dog dies on whom it lands (vr_mg3_demodog.qc)
				return;
			}
			// if(!checkbottom(self))
		}
	}
	t0 = bi::checkbottom (G->self);
	if (!QI (t0))
	{
		// if(self.flags & FL_ONGROUND)
		if ((float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// self.touch = SUB_Null;
			game::self ().set (&qfields::touch, G->SUB_Null);
			// self.think = dog_leap1;
			game::self ().set (&qfields::think, G->dog_leap1);
			// self.nextthink = time + 0.1;
			game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		}
		// return;    // not on ground yet
		return;
	}
	// self.touch = SUB_Null;
	game::self ().set (&qfields::touch, G->SUB_Null);
	// self.think = dog_run1;
	game::self ().set (&qfields::think, G->dog_run1);
	// self.nextthink = time + 0.1;
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// orig_mon_dog.qc:119
static void dog_walk1_act (Ent)
{
	QCPP_VM ();
	// void() dog_walk1    =[    $walk1 ,    dog_walk2    ] {
	bool t0;
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "dog/idle.wav", 1, ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::dog_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// ai_walk(8);};
	qc::ai_walk (8.0f);
}

// orig_mon_dog.qc:131
static void dog_run1_act (Ent)
{
	QCPP_VM ();
	// void() dog_run1        =[    $run1  ,    dog_run2    ] {
	bool t0;
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "dog/idle.wav", 1, ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::dog_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// ai_run(16);};
	qc::ai_run (16.0f);
}

// orig_mon_dog.qc:159
static void dog_leap2_act (Ent self)
{
	QCPP_VM ();
	// void() dog_leap2    =[    $leap2,        dog_leap3    ]
	// ai_face();
	qc::ai_face (self);
	// self.touch = Dog_JumpTouch;
	self.set (&qfields::touch, G->Dog_JumpTouch);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// self.origin_z = self.origin_z + 1;
	QSETF (self, fld::origin_z, 355576, self->origin.z + 1.0f);
	// self.velocity = v_forward * 300 + '0 0 200';
	self.set (&qfields::velocity, (G->v_forward * 300.0f) + glm::vec3 (0.0f, 0.0f, 200.0f));
	// if(self.flags & FL_ONGROUND)
	if ((float)((int)self->flags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// self.flags = self.flags - FL_ONGROUND;
		self.set (&qfields::flags, self->flags - G->FL_ONGROUND_);
	}
	// };
}

// orig_mon_dog.qc:204
void dog_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_pain);
	bool t0;
	// sound(self, CHAN_VOICE, "dog/dpain1.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::dog_dpain1_wav, 1.0f, G->TRUE_);
	// if(random() > 0.5)
	t0 = qbi::random () > 0.5f;
	if (t0)
	{
		// dog_pain1();
		game::playFrame (G->dog_pain1);
		// };
		return;
	}
	// dog_painb1();
	game::playFrame (G->dog_painb1);
	// };
}

// orig_mon_dog.qc:235
void dog_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_die);
	float t0;
	// if(self.vr_mg3_mon)
	if (self->vr_mg3_mon != 0.0f)
	{
		// MG3_DemoDog_Die(); // QVR: MG3's demo dog: its bomb pack spills, it bursts (vr_mg3_demodog.qc)
		qc::MG3_DemoDog_Die (self);
		// return;
		return;
	}
	// if(self.health < -35)
	if (self->health < -35.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_udeath_wav, 1.0f, G->TRUE_);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib3_mdl, self->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib3_mdl, self->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib3_mdl, self->health);
		// ThrowHead ("progs/h_dog.mdl", self.health);
		qc::ThrowHead (self, qstr::progs_h_dog_mdl, self->health);
		// return;
		return;
	}
	// sound(self, CHAN_VOICE, "dog/ddeath.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::dog_ddeath_wav, 1.0f, G->TRUE_);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// if(random() > 0.5)
	t0 = qbi::random () > 0.5f;
	if (QI (t0))
	{
		// dog_die1();
		game::playFrame (G->dog_die1);
		// };
		return;
	}
	// dog_dieb1();
	game::playFrame (G->dog_dieb1);
	// };
}

// orig_mon_dog.qc:272
float CheckDogMelee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CheckDogMelee);
	// if(enemy_range == RANGE_MELEE && !VR_NAV_MeleeOff()) // QVR: not at a foe on another level it can walk to
	if (G->enemy_range == G->cVR_OffHand && !qc::VR_NAV_MeleeOff (self))
	{
		// self.attack_state = AS_MELEE;
		self.set (&qfields::attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// orig_mon_dog.qc:288
float CheckDogJump (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CheckDogJump);
	float d, t1, t2;
	glm::vec3 dist;
	// if(self.origin_z + self.mins_z > self.enemy.origin_z + self.enemy.mins_z
	t1 = self->origin.z + self->mins.z;
	t2 = E (self->enemy)->origin.z + E (self->enemy)->mins.z;
	// + 0.75 * self.enemy.size_z)
	if (t1 > (t2 + (0.75f * E (self->enemy)->size.z)))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(self.origin_z + self.maxs_z < self.enemy.origin_z + self.enemy.mins_z
	t1 = self->origin.z + self->maxs.z;
	t2 = E (self->enemy)->origin.z + E (self->enemy)->mins.z;
	// + 0.25 * self.enemy.size_z)
	if (t1 < (t2 + (0.25f * E (self->enemy)->size.z)))
	{
		// return FALSE;
		return 0.0f;
	}
	// dist = self.enemy.origin - self.origin;
	dist = E (self->enemy)->origin - self->origin;
	// dist_z = 0;
	dist.z = 0.0f;
	// d = vlen(dist);
	d = qbi::vlen (dist);
	// if(d < 80)
	if (d < 80.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(d > 150)
	if (d > 150.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(cvar_hget(cvarh_vr_nav))
	t1 = qbi::cvar_hget (G->cvarh_vr_nav) != 0.0f;
	if (QI (t1))
	{
		// tracebox(self.origin, self.mins, self.maxs, self.enemy.origin, TRUE, self); // (nomonsters)
		bi::tracebox (self->origin, self->mins, self->maxs, E (self->enemy)->origin, G->TRUE_, self);
		// if(trace_fraction < 1 || trace_startsolid)
		if ((G->trace_fraction < 1.0f) || G->trace_startsolid)
		{
			// return FALSE;
			return 0.0f;
		}
		// return TRUE;
	}
	return G->TRUE_;
}

// orig_mon_dog.qc:324
float DogCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DogCheckAttack);
	float t0;
	// if(CheckDogMelee ())
	t0 = qc::CheckDogMelee (self) != 0.0f;
	if (QI (t0))
	{
		// self.attack_state = AS_MELEE;
		self.set (&qfields::attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return TRUE;
		return G->TRUE_;
	}
	// if(CheckDogJump ())
	t0 = qc::CheckDogJump (self) != 0.0f;
	if (QI (t0))
	{
		// self.attack_state = AS_MISSILE;
		self.set (&qfields::attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

/*QUAKED monster_dog (1 0 0) (-32 -32 -24) (32 32 40) Ambush

*/
// orig_mon_dog.qc:348
void monster_dog (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_dog);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// precache_model("progs/h_dog.mdl");
	bi::precache_model (qstr::progs_h_dog_mdl);
	// precache_model("progs/dog.mdl");
	bi::precache_model (qstr::progs_dog_mdl);
	// precache_sound("dog/dattack1.wav");
	bi::precache_sound (qstr::dog_dattack1_wav);
	// precache_sound("dog/ddeath.wav");
	bi::precache_sound (qstr::dog_ddeath_wav);
	// precache_sound("dog/dpain1.wav");
	bi::precache_sound (qstr::dog_dpain1_wav);
	// precache_sound("dog/dsight.wav");
	bi::precache_sound (qstr::dog_dsight_wav);
	// precache_sound("dog/idle.wav");
	bi::precache_sound (qstr::dog_idle_wav);
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)) && !self.cnt) {
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = (float)((int)self->spawnflags & (int)G->FL_FORCEGRABBABLE_);
	}
	if ((t0 && t1) && !self->cnt)
	{
		// self.cnt = -1;
		self.set (&qfields::cnt, -1.0f);
	}
	// self.health = 25;
	self.set (&qfields::health, 25.0f);
	// self.th_stand = dog_stand1;
	self.set (&qfields::th_stand, G->dog_stand1);
	// self.th_walk = dog_walk1;
	self.set (&qfields::th_walk, G->dog_walk1);
	// self.th_run = dog_run1;
	self.set (&qfields::th_run, G->dog_run1);
	// self.th_pain = dog_pain;
	self.set (&qfields::th_pain, G->dog_pain);
	// self.th_die = dog_die;
	self.set (&qfields::th_die, G->dog_die);
	// self.th_melee = dog_atta1;
	self.set (&qfields::th_melee, G->dog_atta1);
	// self.th_missile = dog_leap1;
	self.set (&qfields::th_missile, G->dog_leap1);
	// monster_add_to_counter();
	qc::monster_add_to_counter (self);
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)))
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_))
	{
		// self.use = dog_start;
		self.set (&qfields::use, G->dog_start);
		// return;
		return;
	}
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/dog.mdl");
	bi::setmodel (self, qstr::progs_dog_mdl);
	// setsize(self, '-12 -12 -24', '12 12 16');
	bi::setsize (self, glm::vec3 (-12.0f, -12.0f, -24.0f), glm::vec3 (12.0f, 12.0f, 16.0f));
	// VR_Knockdown_SetupOwn(cvarh_vr_knockdown_chance_dog, $painb9, dog_painb9); // VR: knocked down (vr_knockdown.qc): rolled over: painb9 on rises
	qc::VR_Knockdown_SetupOwn (self, G->cvarh_vr_knockdown_chance_dog, 40.0f, G->dog_painb9);
	// walkmonster_start();
	qc::walkmonster_start (self);
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_orig_mon_dog[] = {
	// orig_mon_dog.qc:109
	{fnum::dog_stand1, 69, fnum::dog_stand2, [] (Ent) { qc::ai_stand (); }}, // $stand1
	{fnum::dog_stand2, 70, fnum::dog_stand3, [] (Ent) { qc::ai_stand (); }}, // $stand2
	{fnum::dog_stand3, 71, fnum::dog_stand4, [] (Ent) { qc::ai_stand (); }}, // $stand3
	{fnum::dog_stand4, 72, fnum::dog_stand5, [] (Ent) { qc::ai_stand (); }}, // $stand4
	{fnum::dog_stand5, 73, fnum::dog_stand6, [] (Ent) { qc::ai_stand (); }}, // $stand5
	{fnum::dog_stand6, 74, fnum::dog_stand7, [] (Ent) { qc::ai_stand (); }}, // $stand6
	{fnum::dog_stand7, 75, fnum::dog_stand8, [] (Ent) { qc::ai_stand (); }}, // $stand7
	{fnum::dog_stand8, 76, fnum::dog_stand9, [] (Ent) { qc::ai_stand (); }}, // $stand8
	{fnum::dog_stand9, 77, fnum::dog_stand1, [] (Ent) { qc::ai_stand (); }}, // $stand9

	// orig_mon_dog.qc:119
	{fnum::dog_walk1, 78, fnum::dog_walk2, dog_walk1_act}, // $walk1
	{fnum::dog_walk2, 79, fnum::dog_walk3, [] (Ent) { qc::ai_walk (8.0f); }}, // $walk2
	{fnum::dog_walk3, 80, fnum::dog_walk4, [] (Ent) { qc::ai_walk (8.0f); }}, // $walk3
	{fnum::dog_walk4, 81, fnum::dog_walk5, [] (Ent) { qc::ai_walk (8.0f); }}, // $walk4
	{fnum::dog_walk5, 82, fnum::dog_walk6, [] (Ent) { qc::ai_walk (8.0f); }}, // $walk5
	{fnum::dog_walk6, 83, fnum::dog_walk7, [] (Ent) { qc::ai_walk (8.0f); }}, // $walk6
	{fnum::dog_walk7, 84, fnum::dog_walk8, [] (Ent) { qc::ai_walk (8.0f); }}, // $walk7
	{fnum::dog_walk8, 85, fnum::dog_walk1, [] (Ent) { qc::ai_walk (8.0f); }}, // $walk8

	// orig_mon_dog.qc:131
	{fnum::dog_run1, 48, fnum::dog_run2, dog_run1_act}, // $run1
	{fnum::dog_run2, 49, fnum::dog_run3, [] (Ent) { qc::ai_run (32.0f); }}, // $run2
	{fnum::dog_run3, 50, fnum::dog_run4, [] (Ent) { qc::ai_run (32.0f); }}, // $run3
	{fnum::dog_run4, 51, fnum::dog_run5, [] (Ent) { qc::ai_run (20.0f); }}, // $run4
	{fnum::dog_run5, 52, fnum::dog_run6, [] (Ent) { qc::ai_run (64.0f); }}, // $run5
	{fnum::dog_run6, 53, fnum::dog_run7, [] (Ent) { qc::ai_run (32.0f); }}, // $run6
	{fnum::dog_run7, 54, fnum::dog_run8, [] (Ent) { qc::ai_run (16.0f); }}, // $run7
	{fnum::dog_run8, 55, fnum::dog_run9, [] (Ent) { qc::ai_run (32.0f); }}, // $run8
	{fnum::dog_run9, 56, fnum::dog_run10, [] (Ent) { qc::ai_run (32.0f); }}, // $run9
	{fnum::dog_run10, 57, fnum::dog_run11, [] (Ent) { qc::ai_run (20.0f); }}, // $run10
	{fnum::dog_run11, 58, fnum::dog_run12, [] (Ent) { qc::ai_run (64.0f); }}, // $run11
	{fnum::dog_run12, 59, fnum::dog_run1, [] (Ent) { qc::ai_run (32.0f); }}, // $run12

	// orig_mon_dog.qc:147
	{fnum::dog_atta1, 0, fnum::dog_atta2, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack1
	{fnum::dog_atta2, 1, fnum::dog_atta3, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack2
	{fnum::dog_atta3, 2, fnum::dog_atta4, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack3
	{fnum::dog_atta4, 3, fnum::dog_atta5, [] (Ent) { QCPP_VM (); qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::dog_dattack1_wav, 1.0f, G->TRUE_); qc::dog_bite (); }}, // $attack4
	{fnum::dog_atta5, 4, fnum::dog_atta6, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack5
	{fnum::dog_atta6, 5, fnum::dog_atta7, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack6
	{fnum::dog_atta7, 6, fnum::dog_atta8, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack7
	{fnum::dog_atta8, 7, fnum::dog_run1, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack8

	// orig_mon_dog.qc:158
	{fnum::dog_leap1, 60, fnum::dog_leap2, [] (Ent self) { qc::ai_face (self); }}, // $leap1
	{fnum::dog_leap2, 61, fnum::dog_leap3, dog_leap2_act}, // $leap2
	{fnum::dog_leap3, 62, fnum::dog_leap4}, // $leap3
	{fnum::dog_leap4, 63, fnum::dog_leap5}, // $leap4
	{fnum::dog_leap5, 64, fnum::dog_leap6}, // $leap5
	{fnum::dog_leap6, 65, fnum::dog_leap7}, // $leap6
	{fnum::dog_leap7, 66, fnum::dog_leap8}, // $leap7
	{fnum::dog_leap8, 67, fnum::dog_leap9}, // $leap8
	{fnum::dog_leap9, 68, fnum::dog_leap9}, // $leap9

	// orig_mon_dog.qc:179
	{fnum::dog_pain1, 26, fnum::dog_pain2}, // $pain1
	{fnum::dog_pain2, 27, fnum::dog_pain3}, // $pain2
	{fnum::dog_pain3, 28, fnum::dog_pain4}, // $pain3
	{fnum::dog_pain4, 29, fnum::dog_pain5}, // $pain4
	{fnum::dog_pain5, 30, fnum::dog_pain6}, // $pain5
	{fnum::dog_pain6, 31, fnum::dog_run1}, // $pain6

	// orig_mon_dog.qc:186
	{fnum::dog_painb1, 32, fnum::dog_painb2}, // $painb1
	{fnum::dog_painb2, 33, fnum::dog_painb3}, // $painb2
	{fnum::dog_painb3, 34, fnum::dog_painb4, [] (Ent self) { qc::ai_pain (self, 4.0f); }}, // $painb3
	{fnum::dog_painb4, 35, fnum::dog_painb5, [] (Ent self) { qc::ai_pain (self, 12.0f); }}, // $painb4
	{fnum::dog_painb5, 36, fnum::dog_painb6, [] (Ent self) { qc::ai_pain (self, 12.0f); }}, // $painb5
	{fnum::dog_painb6, 37, fnum::dog_painb7, [] (Ent self) { qc::ai_pain (self, 2.0f); }}, // $painb6
	{fnum::dog_painb7, 38, fnum::dog_painb8}, // $painb7
	{fnum::dog_painb8, 39, fnum::dog_painb9, [] (Ent self) { qc::ai_pain (self, 4.0f); }}, // $painb8
	{fnum::dog_painb9, 40, fnum::dog_painb10}, // $painb9
	{fnum::dog_painb10, 41, fnum::dog_painb11, [] (Ent self) { qc::ai_pain (self, 10.0f); }}, // $painb10
	{fnum::dog_painb11, 42, fnum::dog_painb12}, // $painb11
	{fnum::dog_painb12, 43, fnum::dog_painb13}, // $painb12
	{fnum::dog_painb13, 44, fnum::dog_painb14}, // $painb13
	{fnum::dog_painb14, 45, fnum::dog_painb15}, // $painb14
	{fnum::dog_painb15, 46, fnum::dog_painb16}, // $painb15
	{fnum::dog_painb16, 47, fnum::dog_run1}, // $painb16

	// orig_mon_dog.qc:213
	{fnum::dog_die1, 8, fnum::dog_die2}, // $death1
	{fnum::dog_die2, 9, fnum::dog_die3}, // $death2
	{fnum::dog_die3, 10, fnum::dog_die4}, // $death3
	{fnum::dog_die4, 11, fnum::dog_die5}, // $death4
	{fnum::dog_die5, 12, fnum::dog_die6}, // $death5
	{fnum::dog_die6, 13, fnum::dog_die7}, // $death6
	{fnum::dog_die7, 14, fnum::dog_die8}, // $death7
	{fnum::dog_die8, 15, fnum::dog_die9}, // $death8
	{fnum::dog_die9, 16, fnum::dog_die9, [] (Ent) { qc::monster_check_remove_corpse (); }}, // $death9

	// orig_mon_dog.qc:223
	{fnum::dog_dieb1, 17, fnum::dog_dieb2}, // $deathb1
	{fnum::dog_dieb2, 18, fnum::dog_dieb3}, // $deathb2
	{fnum::dog_dieb3, 19, fnum::dog_dieb4}, // $deathb3
	{fnum::dog_dieb4, 20, fnum::dog_dieb5}, // $deathb4
	{fnum::dog_dieb5, 21, fnum::dog_dieb6}, // $deathb5
	{fnum::dog_dieb6, 22, fnum::dog_dieb7}, // $deathb6
	{fnum::dog_dieb7, 23, fnum::dog_dieb8}, // $deathb7
	{fnum::dog_dieb8, 24, fnum::dog_dieb9}, // $deathb8
	{fnum::dog_dieb9, 25, fnum::dog_dieb9, [] (Ent) { qc::monster_check_remove_corpse (); }}, // $deathb9
};
// clang-format on
extern const game::FrameTable orig_mon_dog_frames {frames_orig_mon_dog, (int)Q_COUNTOF (frames_orig_mon_dog)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void dog_bite ()
{
	float* const qg = qcvm->globals;
	qc::dog_bite ();
	QCPP_DONEG ();
}
void Dog_JumpTouch ()
{
	float* const qg = qcvm->globals;
	qc::Dog_JumpTouch ();
	QCPP_DONEG ();
}
void dog_pain ()
{
	float* const qg = qcvm->globals;
	qc::dog_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void dog_die ()
{
	float* const qg = qcvm->globals;
	qc::dog_die (game::self ());
	QCPP_DONEG ();
}
void CheckDogMelee ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::CheckDogMelee (game::self ());
}
void CheckDogJump ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::CheckDogJump (game::self ());
}
void DogCheckAttack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::DogCheckAttack (game::self ());
}
void monster_dog ()
{
	float* const qg = qcvm->globals;
	qc::monster_dog (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
