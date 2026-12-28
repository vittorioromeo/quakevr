// cu_m_dog.cpp -- the game code of QuakeC's copper/cu_m_dog.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu_m_dog.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_m_dog.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int nextthink = 46;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_dog_bite = 23431;
constexpr int cu_Dog_JumpTouchGround = 23432;
constexpr int cu_Dog_JumpTouch = 23433;
constexpr int cu_dog_airthink = 23434;
constexpr int cu_dog_stand1 = 23435;
constexpr int cu_dog_stand2 = 23436;
constexpr int cu_dog_stand3 = 23437;
constexpr int cu_dog_stand4 = 23438;
constexpr int cu_dog_stand5 = 23439;
constexpr int cu_dog_stand6 = 23440;
constexpr int cu_dog_stand7 = 23441;
constexpr int cu_dog_stand8 = 23442;
constexpr int cu_dog_stand9 = 23443;
constexpr int cu_dog_walk1 = 23444;
constexpr int cu_dog_walk2 = 23445;
constexpr int cu_dog_walk3 = 23446;
constexpr int cu_dog_walk4 = 23447;
constexpr int cu_dog_walk5 = 23448;
constexpr int cu_dog_walk6 = 23449;
constexpr int cu_dog_walk7 = 23450;
constexpr int cu_dog_walk8 = 23451;
constexpr int cu_dog_run1 = 23452;
constexpr int cu_dog_run2 = 23453;
constexpr int cu_dog_run3 = 23454;
constexpr int cu_dog_run4 = 23455;
constexpr int cu_dog_run5 = 23456;
constexpr int cu_dog_run6 = 23457;
constexpr int cu_dog_run7 = 23458;
constexpr int cu_dog_run8 = 23459;
constexpr int cu_dog_run9 = 23460;
constexpr int cu_dog_run10 = 23461;
constexpr int cu_dog_run11 = 23462;
constexpr int cu_dog_run12 = 23463;
constexpr int cu_dog_atta1 = 23464;
constexpr int cu_dog_atta2 = 23465;
constexpr int cu_dog_atta3 = 23466;
constexpr int cu_dog_atta4 = 23467;
constexpr int cu_dog_atta5 = 23468;
constexpr int cu_dog_atta6 = 23469;
constexpr int cu_dog_atta7 = 23470;
constexpr int cu_dog_atta8 = 23471;
constexpr int cu_dog_leap1 = 23472;
constexpr int cu_dog_leap2 = 23473;
constexpr int cu_dog_leap3 = 23474;
constexpr int cu_dog_leap4 = 23475;
constexpr int cu_dog_leap5 = 23476;
constexpr int cu_dog_leap6 = 23477;
constexpr int cu_dog_leap7 = 23478;
constexpr int cu_dog_leap8 = 23479;
constexpr int cu_dog_leap9 = 23480;
constexpr int cu_dog_pain1 = 23481;
constexpr int cu_dog_pain2 = 23482;
constexpr int cu_dog_pain3 = 23483;
constexpr int cu_dog_pain4 = 23484;
constexpr int cu_dog_pain5 = 23485;
constexpr int cu_dog_pain6 = 23486;
constexpr int cu_dog_painb1 = 23487;
constexpr int cu_dog_painb2 = 23488;
constexpr int cu_dog_painb3 = 23489;
constexpr int cu_dog_painb4 = 23490;
constexpr int cu_dog_painb5 = 23491;
constexpr int cu_dog_painb6 = 23492;
constexpr int cu_dog_painb7 = 23493;
constexpr int cu_dog_painb8 = 23494;
constexpr int cu_dog_painb9 = 23495;
constexpr int cu_dog_painb10 = 23496;
constexpr int cu_dog_painb11 = 23497;
constexpr int cu_dog_painb12 = 23498;
constexpr int cu_dog_painb13 = 23499;
constexpr int cu_dog_painb14 = 23500;
constexpr int cu_dog_painb15 = 23501;
constexpr int cu_dog_painb16 = 23502;
constexpr int cu_dog_pain = 23503;
constexpr int cu_dog_die1 = 23504;
constexpr int cu_dog_die2 = 23505;
constexpr int cu_dog_die3 = 23506;
constexpr int cu_dog_die4 = 23507;
constexpr int cu_dog_die5 = 23508;
constexpr int cu_dog_die6 = 23509;
constexpr int cu_dog_die7 = 23510;
constexpr int cu_dog_die8 = 23511;
constexpr int cu_dog_die9 = 23512;
constexpr int cu_dog_dieb1 = 23513;
constexpr int cu_dog_dieb2 = 23514;
constexpr int cu_dog_dieb3 = 23515;
constexpr int cu_dog_dieb4 = 23516;
constexpr int cu_dog_dieb5 = 23517;
constexpr int cu_dog_dieb6 = 23518;
constexpr int cu_dog_dieb7 = 23519;
constexpr int cu_dog_dieb8 = 23520;
constexpr int cu_dog_dieb9 = 23521;
constexpr int cu_dog_die = 23522;
constexpr int cu_CheckDogMelee = 23523;
constexpr int cu_CheckDogJump = 23524;
constexpr int cu_DogCheckAttack = 23525;
constexpr int cu_monster_dog_spawn = 23526;
constexpr int cu_monster_dog_spawner = 23527;
constexpr int cu_monster_dog = 23528;
constexpr int cu_SUB_Null = 21828;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dog_dattack1_wav {55568}; // "dog/dattack1.wav"
constexpr game::StrImm dog_ddeath_wav {55569}; // "dog/ddeath.wav"
constexpr game::StrImm dog_dpain1_wav {55570}; // "dog/dpain1.wav"
constexpr game::StrImm dog_dsight_wav {53637}; // "dog/dsight.wav"
constexpr game::StrImm dog_idle_wav {55571}; // "dog/idle.wav"
constexpr game::StrImm monster_dog {53519}; // "monster_dog"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_dog_mdl {55469}; // "progs/dog.mdl"
constexpr game::StrImm progs_h_dog_mdl {53707}; // "progs/h_dog.mdl"
constexpr game::StrImm was_mauled_by_a_rottweiler {76060}; // "was mauled by a Rottweiler"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_m_dog.qc:44
void cu_dog_bite ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_bite);
	int t0;
	glm::vec3 cu_delta;
	// if (!self.enemy)
	if (!E (G->self)->enemy)
	{
		// return;
		return;
	}
	// cu_ai_charge(10);
	qc::cu_ai_charge (10.0f);
	// if (self.deadflag) return;
	if (E (G->self)->deadflag != 0.0f)
	{
		return;
	}
	// if (!cu_CanDamage (self.enemy, self.origin))
	t0 = QI (qc::cu_CanDamage (game::self (), Ent (QI (E (G->self)->enemy.bits ())), E (G->self)->origin));
	if (!t0)
	{
		// return;
		return;
	}
	// cu_delta = self.enemy.origin - self.origin;
	cu_delta = E (E (G->self)->enemy)->origin - E (G->self)->origin;
	// if (vlen(cu_delta) > 100)
	t0 = QI (qbi::vlen (cu_delta) > 100.0f);
	if (t0)
	{
		// return;
		return;
	}
	// cu_T_Damage(self.enemy, self, self, 8 + random() * 8, cu_DMGTYPE_MELEE);
	t0 = QI (qbi::random () * 8.0f);
	qc::cu_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, 8.0f + QF (t0), G->FL_CLIENT_);
	// }
}

// copper/cu_m_dog.qc:65
void cu_Dog_JumpTouchGround (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Dog_JumpTouchGround);
	float t0;
	// if (!checkbottom(self))
	t0 = bi::checkbottom (self);
	if (!QI (t0))
	{
		// if (self.flags & cu_FL_ONGROUND)
		if ((float)((int)self->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// self.touch = cu_SUB_Null;
			self.set (&qfields::touch, G->cu_SUB_Null);
			// self.think = cu_dog_leap1;
			self.set (&qfields::think, G->cu_dog_leap1);
			// self.nextthink = time + 0.1;
			self.set (&qfields::nextthink, G->time + 0.100000001f);
		}
		// return; // not on ground yet
		return;
	}
	// self.touch = cu_SUB_Null;
	self.set (&qfields::touch, G->cu_SUB_Null);
	// self.think = cu_dog_run1;
	self.set (&qfields::think, G->cu_dog_run1);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// }
}

// copper/cu_m_dog.qc:83
void cu_Dog_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Dog_JumpTouch);
	float t0, t1;
	// if (self.health <= 0)
	if (E (G->self)->health <= 0.0f)
	{
		// return;
		return;
	}
	// if (other.classname != "monster_dog" && // pack dogs whose bboxes brush each other during leaps wind up killing each other
	// other.takedamage)
	t1 = E (G->other)->takedamage;
	if (QCPP_SNE (E (G->other)->classname, qstr::monster_dog) && t1)
	{
		// if ( vlen(self.velocity) > 300 )
		t0 = qbi::vlen (E (G->self)->velocity) > 300.0f;
		if (QI (t0))
		{
			// if (other.classname != "player" || time > self.cu_touch_time) // fix for landing on the player's head
			t0 = QCPP_SNE (E (G->other)->classname, qstr::player);
			if (!QI (t0))
			{
				t1 = G->time > E (G->self)->cu_touch_time;
			}
			if (t0 || t1)
			{
				// if (other.classname == "player")
				if (QCPP_SEQ (E (G->other)->classname, qstr::player))
				{
					// self.cu_touch_time = time + 0.2;
					game::self ().set (&qfields::cu_touch_time, G->time + 0.200000003f);
				}
				// cu_T_Damage(other, self, self, 10 + 10*random(), cu_DMGTYPE_MELEE);
				t0 = 10.0f * qbi::random ();
				qc::cu_T_Damage (G->other, G->self, G->self, 10.0f + t0, G->FL_CLIENT_);
			}
			// cu_Dog_JumpTouchGround();
		}
	}
	qc::cu_Dog_JumpTouchGround (game::self ());
	// }
}

// copper/cu_m_dog.qc:106
void cu_dog_airthink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_airthink);
	int t0, t1;
	// self.think = cu_dog_airthink;
	game::self ().set (&qfields::think, G->cu_dog_airthink);
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS (G->self, fld::nextthink, 819882);
	QCPP_STOREP (t1, QI (G->time + 0.100000001f));
	// if (time >= self.cu_lifetime_finished)
	if (G->time >= E (G->self)->cu_lifetime_finished)
	{
		// cu_dog_leap1();
		game::playFrame (G->cu_dog_leap1);
		// return;
		return;
	}
	// if (self.origin == self.oldorigin && self.flags & cu_FL_ONGROUND)
	t0 = QI (qveq (E (G->self)->origin, E (G->self)->oldorigin));
	if (t0)
	{
		t1 = QI ((float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_));
	}
	if (QF (t0) && QF (t1))
	{
		// cu_dog_run1();
		game::playFrame (G->cu_dog_run1);
		// return;
		return;
	}
	// self.oldorigin = self.origin;
	game::self ().set (&qfields::oldorigin, E (G->self)->origin);
	// }
}

// copper/cu_m_dog.qc:135
static void cu_dog_walk1_act (Ent)
{
	QCPP_VM ();
	// void() cu_dog_walk1 =[ $walk1 , cu_dog_walk2 ] {
	bool t0;
	// if (random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound (self, cu_CHAN_VOICE, "dog/idle.wav", 1, cu_ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::dog_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// cu_ai_walk(8);}
	qc::cu_ai_walk (8.0f);
}

// copper/cu_m_dog.qc:147
static void cu_dog_run1_act (Ent)
{
	QCPP_VM ();
	// void() cu_dog_run1  =[ $run1  , cu_dog_run2 ] {cu_nmfast();cu_ai_run(16);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_run (16.0f);
	// if (random() < 0.2 && time > self.cu_show_hostile)
	if (qbi::random () < 0.200000003f && G->time > E (G->self)->cu_show_hostile)
	{
		// sound (self, cu_CHAN_VOICE, "dog/idle.wav", 1, cu_ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::dog_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// }
}

// copper/cu_m_dog.qc:166
static void cu_dog_atta4_act (Ent)
{
	QCPP_VM ();
	// void() cu_dog_atta4 =[ $attack4, cu_dog_atta5 ] {cu_nmfast();
	qc::cu_nmfast (game::self ());
	// sound (self, cu_CHAN_VOICE, "dog/dattack1.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::dog_dattack1_wav, 1.0f, G->TRUE_);
	// cu_dog_bite();}
	qc::cu_dog_bite ();
}

// copper/cu_m_dog.qc:175
static void cu_dog_leap2_act (Ent self)
{
	QCPP_VM ();
	// void() cu_dog_leap2 =[ $leap2,  cu_dog_leap3 ]
	float t0, t1;
	// cu_nmfast();
	qc::cu_nmfast (self);
	// cu_ai_face();
	qc::cu_ai_face (self);
	// cu_ai_attack_finished(0.2);
	qc::cu_ai_attack_finished (self, 0.200000003f);
	// if (self.flags & cu_FL_ONGROUND || self.velocity_z == 0)
	t0 = (float)((int)self->flags & (int)G->FL_ONGROUND_);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = self->velocity.z == 0.0f;
	}
	if (t0 || t1)
	{
		// makevectors (self.angles);
		bi::makevectors (self->angles);
		// self.flags = cu_not(self.flags, cu_FL_ONGROUND);
		self.set (&qfields::flags, qc::cu_not (self->flags, G->FL_ONGROUND_));
		// self.velocity = v_forward * 300 + '0 0 200';
		self.set (&qfields::velocity, (G->v_forward * 300.0f) + glm::vec3 (0.0f, 0.0f, 200.0f));
		// self.touch = cu_Dog_JumpTouch;
		self.set (&qfields::touch, G->cu_Dog_JumpTouch);
	}
	// }
}

// copper/cu_m_dog.qc:194
static void cu_dog_leap9_act (Ent self)
{
	QCPP_VM ();
	// void() cu_dog_leap9 =[ $leap9,  cu_dog_airthink] {
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// self.cu_lifetime_finished = time + 1;
	self.set (&qfields::cu_lifetime_finished, G->time + 1.0f);
	// }
}

// copper/cu_m_dog.qc:224
void cu_dog_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_pain);
	float t0;
	// if (time < self.cu_pain_finished) return;
	if (G->time < self->cu_pain_finished)
	{
		return;
	}
	// sound (self, cu_CHAN_VOICE, "dog/dpain1.wav", 1, cu_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::dog_dpain1_wav, 1.0f, G->TRUE_);
	// if (random() > 0.5)
	t0 = qbi::random () > 0.5f;
	if (QI (t0))
	{
		// cu_dog_pain1 ();
		game::playFrame (G->cu_dog_pain1, self);
		// cu_PainFinished(0.5);
		qc::cu_PainFinished (self, 0.5f);
		// }
		return;
	}
	// cu_dog_painb1 ();
	game::playFrame (G->cu_dog_painb1, self);
	// cu_PainFinished(1.5);
	qc::cu_PainFinished (self, 1.5f);
	// }
}

// copper/cu_m_dog.qc:262
void cu_dog_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_die);
	float t0;
	// if (self.health < -35)
	if (self->health < -35.0f)
	{
		// cu_Gib ("progs/h_dog.mdl", self.health);
		qc::cu_Gib (self, qstr::progs_h_dog_mdl, self->health);
		// return;
		return;
	}
	// sound (self, cu_CHAN_VOICE, "dog/ddeath.wav", 1, cu_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::dog_ddeath_wav, 1.0f, G->TRUE_);
	// if (random() > 0.5)
	t0 = qbi::random () > 0.5f;
	if (QI (t0))
	{
		// cu_dog_die1 ();
		game::playFrame (G->cu_dog_die1);
		// }
		return;
	}
	// cu_dog_dieb1 ();
	game::playFrame (G->cu_dog_dieb1);
	// }
}

// copper/cu_m_dog.qc:289
float cu_CheckDogMelee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_CheckDogMelee);
	// if (cu_enemy_range == cu_RANGE_MELEE && cu_z_overlap(self.enemy))
	if (G->cu_enemy_range == G->cVR_OffHand && qc::cu_z_overlap (self, self->enemy))
	{
		// self.cu_attack_state = cu_AS_MELEE;
		self.set (&qfields::cu_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return cu_TRUE;
		return G->TRUE_;
	}
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_m_dog.qc:304
float cu_CheckDogJump (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_CheckDogJump);
	float cu_d, t1, t2;
	glm::vec3 cu_dist;
	// if (self.origin_z + self.mins_z > self.enemy.origin_z + self.enemy.mins_z
	t1 = self->origin.z + self->mins.z;
	t2 = E (self->enemy)->origin.z + E (self->enemy)->mins.z;
	// + 0.75 * self.enemy.size_z)
	if (t1 > (t2 + (0.75f * E (self->enemy)->size.z)))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (self.origin_z + self.maxs_z < self.enemy.origin_z + self.enemy.mins_z
	t1 = self->origin.z + self->maxs.z;
	t2 = E (self->enemy)->origin.z + E (self->enemy)->mins.z;
	// + 0.25 * self.enemy.size_z)
	if (t1 < (t2 + (0.25f * E (self->enemy)->size.z)))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// cu_dist = self.enemy.origin - self.origin;
	cu_dist = E (self->enemy)->origin - self->origin;
	// cu_dist_z = 0;
	cu_dist.z = 0.0f;
	// cu_d = vlen(cu_dist);
	cu_d = qbi::vlen (cu_dist);
	// if (cu_d < 80)
	if (cu_d < 80.0f)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (cu_d > 150)
	if (cu_d > 150.0f)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// return cu_TRUE;
	return G->TRUE_;
}

// copper/cu_m_dog.qc:331
float cu_DogCheckAttack (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_DogCheckAttack);
	float t0;
	// if (cu_CheckDogMelee ())
	t0 = qc::cu_CheckDogMelee (self) != 0.0f;
	if (QI (t0))
	{
		// self.cu_attack_state = cu_AS_MELEE;
		self.set (&qfields::cu_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return cu_TRUE;
		return G->TRUE_;
	}
	// if (cu_CheckDogJump ())
	t0 = qc::cu_CheckDogJump (self) != 0.0f;
	if (QI (t0))
	{
		// self.cu_attack_state = cu_AS_MISSILE;
		self.set (&qfields::cu_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return cu_TRUE;
		return G->TRUE_;
	}
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_m_dog.qc:353
void cu_monster_dog_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_dog_spawn);
	// self.classname = "monster_dog";
	game::self ().set (&qfields::classname, qstr::monster_dog);
	// self.solid = cu_SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel (self, "progs/dog.mdl");
	bi::setmodel (G->self, qstr::progs_dog_mdl);
	// setsize (self, '-32 -32 -24', '32 32 40');
	bi::setsize (G->self, glm::vec3 (-32.0f, -32.0f, -24.0f), glm::vec3 (32.0f, 32.0f, 40.0f));
	// self.health = 35;
	game::self ().set (&qfields::health, 35.0f);
	// self.cu_customflags |= cu_CFL_MELEEONLY;
	game::self ().set (&qfields::cu_customflags,
	                   (float)((int)E (G->self)->cu_customflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
	// self.cu_th_stand = cu_dog_stand1;
	game::self ().set (&qfields::cu_th_stand, G->cu_dog_stand1);
	// self.cu_th_walk = cu_dog_walk1;
	game::self ().set (&qfields::cu_th_walk, G->cu_dog_walk1);
	// self.cu_th_run = cu_dog_run1;
	game::self ().set (&qfields::cu_th_run, G->cu_dog_run1);
	// self.cu_th_pain = cu_dog_pain;
	game::self ().set (&qfields::cu_th_pain, G->cu_dog_pain);
	// self.cu_th_die = cu_dog_die;
	game::self ().set (&qfields::cu_th_die, G->cu_dog_die);
	// self.cu_th_melee = cu_dog_atta1;
	game::self ().set (&qfields::cu_th_melee, G->cu_dog_atta1);
	// self.cu_th_missile = cu_dog_leap1;
	game::self ().set (&qfields::cu_th_missile, G->cu_dog_leap1);
	// self.cu_th_checkattack = cu_DogCheckAttack;
	game::self ().set (&qfields::cu_th_checkattack, G->cu_DogCheckAttack);
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ (E (G->self)->deathtype, G->cu_string_null))
	{
		// self.deathtype = "was mauled by a Rottweiler";
		game::self ().set (&qfields::deathtype, qstr::was_mauled_by_a_rottweiler);
	}
	// cu_nmspeed(0.07);
	qc::cu_nmspeed (game::self (), 0.0700000003f);
	// cu_walkmonster_start();
	qc::cu_walkmonster_start ();
	// }
}

// copper/cu_m_dog.qc:382
void cu_monster_dog_spawner ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_dog_spawner);
	// void() cu_monster_dog_spawner = {cu_mon_spawner_use(cu_monster_dog_spawn);}
	qc::cu_mon_spawner_use (G->cu_monster_dog_spawn);
}

/*cu:QUAKED monster_dog (1 0 0) (-32 -32 -24) (32 32 40) AMBUSH ? ? ? TRIGGERED NOTFOG NOTELEFRAG INSTAWAKE
Dog (Rottweiler), 25 health points.

Flags:
"ambush" only wake up on seeing the player, not another monster getting angry
"Triggered"	will not spawn until triggered - triggering again will wake him up. Set 'count' to make this a multi-use spawner.
"NoTfog" 	supress teleport glitter when spawned with 'triggered'
"NoTelefrag" will silently fail to spawn if doing so would telefrag an existing monster. will try again automatically 2x/second until it succeeds.
"Instawake" spawn angry at activator

Keys:
"target" entity to trigger when killed
"targetname" entity name
"movedir" set to a velocity to make the monster jump on awakening
*/
// copper/cu_m_dog.qc:403
void cu_monster_dog ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_dog);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (game::self ());
	if (!QI (t0))
	{
		return;
	}
	// if (cu_nomonster()) return;
	t0 = qc::cu_nomonster (game::self ()) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// precache_model ("progs/h_dog.mdl");
	bi::precache_model (qstr::progs_h_dog_mdl);
	// precache_model ("progs/dog.mdl");
	bi::precache_model (qstr::progs_dog_mdl);
	// precache_sound ("dog/dattack1.wav");
	bi::precache_sound (qstr::dog_dattack1_wav);
	// precache_sound ("dog/ddeath.wav");
	bi::precache_sound (qstr::dog_ddeath_wav);
	// precache_sound ("dog/dpain1.wav");
	bi::precache_sound (qstr::dog_dpain1_wav);
	// precache_sound ("dog/dsight.wav");
	bi::precache_sound (qstr::dog_dsight_wav);
	// precache_sound ("dog/idle.wav");
	bi::precache_sound (qstr::dog_idle_wav);
	// self.health = 35;
	game::self ().set (&qfields::health, 35.0f);
	// setsize (self, '-32 -32 -24', '32 32 40');
	bi::setsize (G->self, glm::vec3 (-32.0f, -32.0f, -24.0f), glm::vec3 (32.0f, 32.0f, 40.0f));
	// if ( cu_monster_spawnsetup( cu_monster_dog_spawner ) ) return;
	t0 = qc::cu_monster_spawnsetup (game::self (), G->cu_monster_dog_spawner) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// cu_addmonster(1);
	qc::cu_addmonster (game::self (), 1.0f);
	// cu_monster_dog_spawn();
	qc::cu_monster_dog_spawn ();
	// }
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_cu_m_dog[] = {
	// copper/cu_m_dog.qc:125
	{fnum::cu_dog_stand1, 69, fnum::cu_dog_stand2, [] (Ent) { qc::cu_ai_stand (); }}, // $stand1
	{fnum::cu_dog_stand2, 70, fnum::cu_dog_stand3, [] (Ent) { qc::cu_ai_stand (); }}, // $stand2
	{fnum::cu_dog_stand3, 71, fnum::cu_dog_stand4, [] (Ent) { qc::cu_ai_stand (); }}, // $stand3
	{fnum::cu_dog_stand4, 72, fnum::cu_dog_stand5, [] (Ent) { qc::cu_ai_stand (); }}, // $stand4
	{fnum::cu_dog_stand5, 73, fnum::cu_dog_stand6, [] (Ent) { qc::cu_ai_stand (); }}, // $stand5
	{fnum::cu_dog_stand6, 74, fnum::cu_dog_stand7, [] (Ent) { qc::cu_ai_stand (); }}, // $stand6
	{fnum::cu_dog_stand7, 75, fnum::cu_dog_stand8, [] (Ent) { qc::cu_ai_stand (); }}, // $stand7
	{fnum::cu_dog_stand8, 76, fnum::cu_dog_stand9, [] (Ent) { qc::cu_ai_stand (); }}, // $stand8
	{fnum::cu_dog_stand9, 77, fnum::cu_dog_stand1, [] (Ent) { qc::cu_ai_stand (); }}, // $stand9

	// copper/cu_m_dog.qc:135
	{fnum::cu_dog_walk1, 78, fnum::cu_dog_walk2, cu_dog_walk1_act}, // $walk1
	{fnum::cu_dog_walk2, 79, fnum::cu_dog_walk3, [] (Ent) { qc::cu_ai_walk (8.0f); }}, // $walk2
	{fnum::cu_dog_walk3, 80, fnum::cu_dog_walk4, [] (Ent) { qc::cu_ai_walk (8.0f); }}, // $walk3
	{fnum::cu_dog_walk4, 81, fnum::cu_dog_walk5, [] (Ent) { qc::cu_ai_walk (8.0f); }}, // $walk4
	{fnum::cu_dog_walk5, 82, fnum::cu_dog_walk6, [] (Ent) { qc::cu_ai_walk (8.0f); }}, // $walk5
	{fnum::cu_dog_walk6, 83, fnum::cu_dog_walk7, [] (Ent) { qc::cu_ai_walk (8.0f); }}, // $walk6
	{fnum::cu_dog_walk7, 84, fnum::cu_dog_walk8, [] (Ent) { qc::cu_ai_walk (8.0f); }}, // $walk7
	{fnum::cu_dog_walk8, 85, fnum::cu_dog_walk1, [] (Ent) { qc::cu_ai_walk (8.0f); }}, // $walk8

	// copper/cu_m_dog.qc:147
	{fnum::cu_dog_run1, 48, fnum::cu_dog_run2, cu_dog_run1_act}, // $run1
	{fnum::cu_dog_run2, 49, fnum::cu_dog_run3, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (32.0f); }}, // $run2
	{fnum::cu_dog_run3, 50, fnum::cu_dog_run4, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (32.0f); }}, // $run3
	{fnum::cu_dog_run4, 51, fnum::cu_dog_run5, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (20.0f); }}, // $run4
	{fnum::cu_dog_run5, 52, fnum::cu_dog_run6, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (64.0f); }}, // $run5
	{fnum::cu_dog_run6, 53, fnum::cu_dog_run7, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (32.0f); }}, // $run6
	{fnum::cu_dog_run7, 54, fnum::cu_dog_run8, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (16.0f); }}, // $run7
	{fnum::cu_dog_run8, 55, fnum::cu_dog_run9, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (32.0f); }}, // $run8
	{fnum::cu_dog_run9, 56, fnum::cu_dog_run10, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (32.0f); }}, // $run9
	{fnum::cu_dog_run10, 57, fnum::cu_dog_run11, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (20.0f); }}, // $run10
	{fnum::cu_dog_run11, 58, fnum::cu_dog_run12, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (64.0f); }}, // $run11
	{fnum::cu_dog_run12, 59, fnum::cu_dog_run1, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_run (32.0f); }}, // $run12

	// copper/cu_m_dog.qc:163
	{fnum::cu_dog_atta1, 0, fnum::cu_dog_atta2, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (10.0f); }}, // $attack1
	{fnum::cu_dog_atta2, 1, fnum::cu_dog_atta3, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (10.0f); }}, // $attack2
	{fnum::cu_dog_atta3, 2, fnum::cu_dog_atta4, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (10.0f); }}, // $attack3
	{fnum::cu_dog_atta4, 3, fnum::cu_dog_atta5, cu_dog_atta4_act}, // $attack4
	{fnum::cu_dog_atta5, 4, fnum::cu_dog_atta6, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (10.0f); }}, // $attack5
	{fnum::cu_dog_atta6, 5, fnum::cu_dog_atta7, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (10.0f); }}, // $attack6
	{fnum::cu_dog_atta7, 6, fnum::cu_dog_atta8, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (10.0f); }}, // $attack7
	{fnum::cu_dog_atta8, 7, fnum::cu_dog_run1, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_charge (10.0f); }}, // $attack8

	// copper/cu_m_dog.qc:174
	{fnum::cu_dog_leap1, 60, fnum::cu_dog_leap2, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_face (self); }}, // $leap1
	{fnum::cu_dog_leap2, 61, fnum::cu_dog_leap3, cu_dog_leap2_act}, // $leap2
	{fnum::cu_dog_leap3, 62, fnum::cu_dog_leap4, [] (Ent self) { qc::cu_nmfast (self); }}, // $leap3
	{fnum::cu_dog_leap4, 63, fnum::cu_dog_leap5, [] (Ent self) { qc::cu_nmfast (self); }}, // $leap4
	{fnum::cu_dog_leap5, 64, fnum::cu_dog_leap6, [] (Ent self) { qc::cu_nmfast (self); }}, // $leap5
	{fnum::cu_dog_leap6, 65, fnum::cu_dog_leap7, [] (Ent self) { qc::cu_nmfast (self); }}, // $leap6
	{fnum::cu_dog_leap7, 66, fnum::cu_dog_leap8, [] (Ent self) { qc::cu_nmfast (self); }}, // $leap7
	{fnum::cu_dog_leap8, 67, fnum::cu_dog_leap9, [] (Ent self) { qc::cu_nmfast (self); }}, // $leap8
	{fnum::cu_dog_leap9, 68, fnum::cu_dog_airthink, cu_dog_leap9_act}, // $leap9

	// copper/cu_m_dog.qc:199
	{fnum::cu_dog_pain1, 26, fnum::cu_dog_pain2, [] (Ent self) { qc::cu_nmfast (self); }}, // $pain1
	{fnum::cu_dog_pain2, 27, fnum::cu_dog_pain3, [] (Ent self) { qc::cu_nmfast (self); }}, // $pain2
	{fnum::cu_dog_pain3, 28, fnum::cu_dog_pain4, [] (Ent self) { qc::cu_nmfast (self); }}, // $pain3
	{fnum::cu_dog_pain4, 29, fnum::cu_dog_pain5, [] (Ent self) { qc::cu_nmfast (self); }}, // $pain4
	{fnum::cu_dog_pain5, 30, fnum::cu_dog_pain6, [] (Ent self) { qc::cu_nmfast (self); }}, // $pain5
	{fnum::cu_dog_pain6, 31, fnum::cu_dog_run1, [] (Ent self) { qc::cu_nmfast (self); }}, // $pain6

	// copper/cu_m_dog.qc:206
	{fnum::cu_dog_painb1, 32, fnum::cu_dog_painb2, [] (Ent self) { qc::cu_nmfast (self); }}, // $painb1
	{fnum::cu_dog_painb2, 33, fnum::cu_dog_painb3, [] (Ent self) { qc::cu_nmfast (self); }}, // $painb2
	{fnum::cu_dog_painb3, 34, fnum::cu_dog_painb4, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_pain (self, 4.0f); }}, // $painb3
	{fnum::cu_dog_painb4, 35, fnum::cu_dog_painb5, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_pain (self, 12.0f); }}, // $painb4
	{fnum::cu_dog_painb5, 36, fnum::cu_dog_painb6, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_pain (self, 12.0f); }}, // $painb5
	{fnum::cu_dog_painb6, 37, fnum::cu_dog_painb7, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_pain (self, 2.0f); }}, // $painb6
	{fnum::cu_dog_painb7, 38, fnum::cu_dog_painb8, [] (Ent self) { qc::cu_nmfast (self); }}, // $painb7
	{fnum::cu_dog_painb8, 39, fnum::cu_dog_painb9, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_pain (self, 4.0f); }}, // $painb8
	{fnum::cu_dog_painb9, 40, fnum::cu_dog_painb10, [] (Ent self) { qc::cu_nmfast (self); }}, // $painb9
	{fnum::cu_dog_painb10, 41, fnum::cu_dog_painb11, [] (Ent self) { qc::cu_nmfast (self); qc::cu_ai_pain (self, 10.0f); }}, // $painb10
	{fnum::cu_dog_painb11, 42, fnum::cu_dog_painb12, [] (Ent self) { qc::cu_nmfast (self); }}, // $painb11
	{fnum::cu_dog_painb12, 43, fnum::cu_dog_painb13, [] (Ent self) { qc::cu_nmfast (self); }}, // $painb12
	{fnum::cu_dog_painb13, 44, fnum::cu_dog_painb14, [] (Ent self) { qc::cu_nmfast (self); }}, // $painb13
	{fnum::cu_dog_painb14, 45, fnum::cu_dog_painb15, [] (Ent self) { qc::cu_nmfast (self); }}, // $painb14
	{fnum::cu_dog_painb15, 46, fnum::cu_dog_painb16, [] (Ent self) { qc::cu_nmfast (self); }}, // $painb15
	{fnum::cu_dog_painb16, 47, fnum::cu_dog_run1, [] (Ent self) { qc::cu_nmfast (self); }}, // $painb16

	// copper/cu_m_dog.qc:240
	{fnum::cu_dog_die1, 8, fnum::cu_dog_die2}, // $death1
	{fnum::cu_dog_die2, 9, fnum::cu_dog_die3}, // $death2
	{fnum::cu_dog_die3, 10, fnum::cu_dog_die4, [] (Ent self) { self.set (&qfields::solid, 0.0f); }}, // $death3
	{fnum::cu_dog_die4, 11, fnum::cu_dog_die5}, // $death4
	{fnum::cu_dog_die5, 12, fnum::cu_dog_die6}, // $death5
	{fnum::cu_dog_die6, 13, fnum::cu_dog_die7}, // $death6
	{fnum::cu_dog_die7, 14, fnum::cu_dog_die8}, // $death7
	{fnum::cu_dog_die8, 15, fnum::cu_dog_die9}, // $death8
	{fnum::cu_dog_die9, 16, fnum::cu_SUB_Null}, // $death9

	// copper/cu_m_dog.qc:250
	{fnum::cu_dog_dieb1, 17, fnum::cu_dog_dieb2}, // $deathb1
	{fnum::cu_dog_dieb2, 18, fnum::cu_dog_dieb3}, // $deathb2
	{fnum::cu_dog_dieb3, 19, fnum::cu_dog_dieb4, [] (Ent self) { self.set (&qfields::solid, 0.0f); }}, // $deathb3
	{fnum::cu_dog_dieb4, 20, fnum::cu_dog_dieb5}, // $deathb4
	{fnum::cu_dog_dieb5, 21, fnum::cu_dog_dieb6}, // $deathb5
	{fnum::cu_dog_dieb6, 22, fnum::cu_dog_dieb7}, // $deathb6
	{fnum::cu_dog_dieb7, 23, fnum::cu_dog_dieb8}, // $deathb7
	{fnum::cu_dog_dieb8, 24, fnum::cu_dog_dieb9}, // $deathb8
	{fnum::cu_dog_dieb9, 25, fnum::cu_SUB_Null}, // $deathb9
};
// clang-format on
extern const game::FrameTable cu_m_dog_frames {frames_cu_m_dog, (int)Q_COUNTOF (frames_cu_m_dog)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_dog_bite ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_bite ();
	QCPP_DONEG ();
}
void cu_Dog_JumpTouchGround ()
{
	float* const qg = qcvm->globals;
	qc::cu_Dog_JumpTouchGround (game::self ());
	QCPP_DONEG ();
}
void cu_Dog_JumpTouch ()
{
	float* const qg = qcvm->globals;
	qc::cu_Dog_JumpTouch ();
	QCPP_DONEG ();
}
void cu_dog_airthink ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_airthink ();
	QCPP_DONEG ();
}
void cu_dog_pain ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_dog_die ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_die (game::self ());
	QCPP_DONEG ();
}
void cu_CheckDogMelee ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_CheckDogMelee (game::self ());
}
void cu_CheckDogJump ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_CheckDogJump (game::self ());
}
void cu_DogCheckAttack ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::cu_DogCheckAttack (game::self ());
}
void cu_monster_dog_spawn ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_dog_spawn ();
	QCPP_DONEG ();
}
void cu_monster_dog_spawner ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_dog_spawner ();
	QCPP_DONEG ();
}
void cu_monster_dog ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_dog ();
	QCPP_DONEG ();
}
} // namespace qct
