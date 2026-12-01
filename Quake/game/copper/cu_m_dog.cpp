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
		qc::cu_dog_leap1 (game::self ());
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
		qc::cu_dog_run1 ();
		// return;
		return;
	}
	// self.oldorigin = self.origin;
	game::self ().set (&qfields::oldorigin, E (G->self)->origin);
	// }
}

// copper/cu_m_dog.qc:125
void cu_dog_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_stand1);
	// void() cu_dog_stand1 =[ $stand1, cu_dog_stand2 ] {cu_ai_stand();}
	game::self ().state (69.0f, G->cu_dog_stand2);
	qc::cu_ai_stand ();
}

// copper/cu_m_dog.qc:126
void cu_dog_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_stand2);
	// void() cu_dog_stand2 =[ $stand2, cu_dog_stand3 ] {cu_ai_stand();}
	game::self ().state (70.0f, G->cu_dog_stand3);
	qc::cu_ai_stand ();
}

// copper/cu_m_dog.qc:127
void cu_dog_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_stand3);
	// void() cu_dog_stand3 =[ $stand3, cu_dog_stand4 ] {cu_ai_stand();}
	game::self ().state (71.0f, G->cu_dog_stand4);
	qc::cu_ai_stand ();
}

// copper/cu_m_dog.qc:128
void cu_dog_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_stand4);
	// void() cu_dog_stand4 =[ $stand4, cu_dog_stand5 ] {cu_ai_stand();}
	game::self ().state (72.0f, G->cu_dog_stand5);
	qc::cu_ai_stand ();
}

// copper/cu_m_dog.qc:129
void cu_dog_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_stand5);
	// void() cu_dog_stand5 =[ $stand5, cu_dog_stand6 ] {cu_ai_stand();}
	game::self ().state (73.0f, G->cu_dog_stand6);
	qc::cu_ai_stand ();
}

// copper/cu_m_dog.qc:130
void cu_dog_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_stand6);
	// void() cu_dog_stand6 =[ $stand6, cu_dog_stand7 ] {cu_ai_stand();}
	game::self ().state (74.0f, G->cu_dog_stand7);
	qc::cu_ai_stand ();
}

// copper/cu_m_dog.qc:131
void cu_dog_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_stand7);
	// void() cu_dog_stand7 =[ $stand7, cu_dog_stand8 ] {cu_ai_stand();}
	game::self ().state (75.0f, G->cu_dog_stand8);
	qc::cu_ai_stand ();
}

// copper/cu_m_dog.qc:132
void cu_dog_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_stand8);
	// void() cu_dog_stand8 =[ $stand8, cu_dog_stand9 ] {cu_ai_stand();}
	game::self ().state (76.0f, G->cu_dog_stand9);
	qc::cu_ai_stand ();
}

// copper/cu_m_dog.qc:133
void cu_dog_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_stand9);
	// void() cu_dog_stand9 =[ $stand9, cu_dog_stand1 ] {cu_ai_stand();}
	game::self ().state (77.0f, G->cu_dog_stand1);
	qc::cu_ai_stand ();
}

// copper/cu_m_dog.qc:135
void cu_dog_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_walk1);
	bool t0;
	// void() cu_dog_walk1 =[ $walk1 , cu_dog_walk2 ] {
	game::self ().state (78.0f, G->cu_dog_walk2);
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

// copper/cu_m_dog.qc:139
void cu_dog_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_walk2);
	// void() cu_dog_walk2 =[ $walk2 , cu_dog_walk3 ] {cu_ai_walk(8);}
	game::self ().state (79.0f, G->cu_dog_walk3);
	qc::cu_ai_walk (8.0f);
}

// copper/cu_m_dog.qc:140
void cu_dog_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_walk3);
	// void() cu_dog_walk3 =[ $walk3 , cu_dog_walk4 ] {cu_ai_walk(8);}
	game::self ().state (80.0f, G->cu_dog_walk4);
	qc::cu_ai_walk (8.0f);
}

// copper/cu_m_dog.qc:141
void cu_dog_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_walk4);
	// void() cu_dog_walk4 =[ $walk4 , cu_dog_walk5 ] {cu_ai_walk(8);}
	game::self ().state (81.0f, G->cu_dog_walk5);
	qc::cu_ai_walk (8.0f);
}

// copper/cu_m_dog.qc:142
void cu_dog_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_walk5);
	// void() cu_dog_walk5 =[ $walk5 , cu_dog_walk6 ] {cu_ai_walk(8);}
	game::self ().state (82.0f, G->cu_dog_walk6);
	qc::cu_ai_walk (8.0f);
}

// copper/cu_m_dog.qc:143
void cu_dog_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_walk6);
	// void() cu_dog_walk6 =[ $walk6 , cu_dog_walk7 ] {cu_ai_walk(8);}
	game::self ().state (83.0f, G->cu_dog_walk7);
	qc::cu_ai_walk (8.0f);
}

// copper/cu_m_dog.qc:144
void cu_dog_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_walk7);
	// void() cu_dog_walk7 =[ $walk7 , cu_dog_walk8 ] {cu_ai_walk(8);}
	game::self ().state (84.0f, G->cu_dog_walk8);
	qc::cu_ai_walk (8.0f);
}

// copper/cu_m_dog.qc:145
void cu_dog_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_walk8);
	// void() cu_dog_walk8 =[ $walk8 , cu_dog_walk1 ] {cu_ai_walk(8);}
	game::self ().state (85.0f, G->cu_dog_walk1);
	qc::cu_ai_walk (8.0f);
}

// copper/cu_m_dog.qc:147
void cu_dog_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_run1);
	// void() cu_dog_run1  =[ $run1  , cu_dog_run2 ] {cu_nmfast();cu_ai_run(16);
	game::self ().state (48.0f, G->cu_dog_run2);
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

// copper/cu_m_dog.qc:151
void cu_dog_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_run2);
	// void() cu_dog_run2  =[ $run2  , cu_dog_run3 ] {cu_nmfast();cu_ai_run(32);}
	game::self ().state (49.0f, G->cu_dog_run3);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_run (32.0f);
}

// copper/cu_m_dog.qc:152
void cu_dog_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_run3);
	// void() cu_dog_run3  =[ $run3  , cu_dog_run4 ] {cu_nmfast();cu_ai_run(32);}
	game::self ().state (50.0f, G->cu_dog_run4);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_run (32.0f);
}

// copper/cu_m_dog.qc:153
void cu_dog_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_run4);
	// void() cu_dog_run4  =[ $run4  , cu_dog_run5 ] {cu_nmfast();cu_ai_run(20);}
	game::self ().state (51.0f, G->cu_dog_run5);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_run (20.0f);
}

// copper/cu_m_dog.qc:154
void cu_dog_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_run5);
	// void() cu_dog_run5  =[ $run5  , cu_dog_run6 ] {cu_nmfast();cu_ai_run(64);}
	game::self ().state (52.0f, G->cu_dog_run6);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_run (64.0f);
}

// copper/cu_m_dog.qc:155
void cu_dog_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_run6);
	// void() cu_dog_run6  =[ $run6  , cu_dog_run7 ] {cu_nmfast();cu_ai_run(32);}
	game::self ().state (53.0f, G->cu_dog_run7);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_run (32.0f);
}

// copper/cu_m_dog.qc:156
void cu_dog_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_run7);
	// void() cu_dog_run7  =[ $run7  , cu_dog_run8 ] {cu_nmfast();cu_ai_run(16);}
	game::self ().state (54.0f, G->cu_dog_run8);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_run (16.0f);
}

// copper/cu_m_dog.qc:157
void cu_dog_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_run8);
	// void() cu_dog_run8  =[ $run8  , cu_dog_run9 ] {cu_nmfast();cu_ai_run(32);}
	game::self ().state (55.0f, G->cu_dog_run9);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_run (32.0f);
}

// copper/cu_m_dog.qc:158
void cu_dog_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_run9);
	// void() cu_dog_run9  =[ $run9  , cu_dog_run10 ] {cu_nmfast();cu_ai_run(32);}
	game::self ().state (56.0f, G->cu_dog_run10);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_run (32.0f);
}

// copper/cu_m_dog.qc:159
void cu_dog_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_run10);
	// void() cu_dog_run10 =[ $run10  , cu_dog_run11 ] {cu_nmfast();cu_ai_run(20);}
	game::self ().state (57.0f, G->cu_dog_run11);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_run (20.0f);
}

// copper/cu_m_dog.qc:160
void cu_dog_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_run11);
	// void() cu_dog_run11 =[ $run11  , cu_dog_run12 ] {cu_nmfast();cu_ai_run(64);}
	game::self ().state (58.0f, G->cu_dog_run12);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_run (64.0f);
}

// copper/cu_m_dog.qc:161
void cu_dog_run12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_run12);
	// void() cu_dog_run12 =[ $run12  , cu_dog_run1 ] {cu_nmfast();cu_ai_run(32);}
	game::self ().state (59.0f, G->cu_dog_run1);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_run (32.0f);
}

// copper/cu_m_dog.qc:163
void cu_dog_atta1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_atta1);
	// void() cu_dog_atta1 =[ $attack1, cu_dog_atta2 ] {cu_nmfast();cu_ai_charge(10);}
	game::self ().state (0.0f, G->cu_dog_atta2);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_charge (10.0f);
}

// copper/cu_m_dog.qc:164
void cu_dog_atta2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_atta2);
	// void() cu_dog_atta2 =[ $attack2, cu_dog_atta3 ] {cu_nmfast();cu_ai_charge(10);}
	game::self ().state (1.0f, G->cu_dog_atta3);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_charge (10.0f);
}

// copper/cu_m_dog.qc:165
void cu_dog_atta3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_atta3);
	// void() cu_dog_atta3 =[ $attack3, cu_dog_atta4 ] {cu_nmfast();cu_ai_charge(10);}
	game::self ().state (2.0f, G->cu_dog_atta4);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_charge (10.0f);
}

// copper/cu_m_dog.qc:166
void cu_dog_atta4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_atta4);
	// void() cu_dog_atta4 =[ $attack4, cu_dog_atta5 ] {cu_nmfast();
	game::self ().state (3.0f, G->cu_dog_atta5);
	qc::cu_nmfast (game::self ());
	// sound (self, cu_CHAN_VOICE, "dog/dattack1.wav", 1, cu_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::dog_dattack1_wav, 1.0f, G->TRUE_);
	// cu_dog_bite();}
	qc::cu_dog_bite ();
}

// copper/cu_m_dog.qc:169
void cu_dog_atta5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_atta5);
	// void() cu_dog_atta5 =[ $attack5, cu_dog_atta6 ] {cu_nmfast();cu_ai_charge(10);}
	game::self ().state (4.0f, G->cu_dog_atta6);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_charge (10.0f);
}

// copper/cu_m_dog.qc:170
void cu_dog_atta6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_atta6);
	// void() cu_dog_atta6 =[ $attack6, cu_dog_atta7 ] {cu_nmfast();cu_ai_charge(10);}
	game::self ().state (5.0f, G->cu_dog_atta7);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_charge (10.0f);
}

// copper/cu_m_dog.qc:171
void cu_dog_atta7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_atta7);
	// void() cu_dog_atta7 =[ $attack7, cu_dog_atta8 ] {cu_nmfast();cu_ai_charge(10);}
	game::self ().state (6.0f, G->cu_dog_atta8);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_charge (10.0f);
}

// copper/cu_m_dog.qc:172
void cu_dog_atta8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_atta8);
	// void() cu_dog_atta8 =[ $attack8, cu_dog_run1 ] {cu_nmfast();cu_ai_charge(10);}
	game::self ().state (7.0f, G->cu_dog_run1);
	qc::cu_nmfast (game::self ());
	qc::cu_ai_charge (10.0f);
}

// copper/cu_m_dog.qc:174
void cu_dog_leap1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_leap1);
	// void() cu_dog_leap1 =[ $leap1,  cu_dog_leap2 ] {cu_nmfast();cu_ai_face();}
	self.state (60.0f, G->cu_dog_leap2);
	qc::cu_nmfast (self);
	qc::cu_ai_face (self);
}

// copper/cu_m_dog.qc:175
void cu_dog_leap2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_leap2);
	float t0, t1;
	// void() cu_dog_leap2 =[ $leap2,  cu_dog_leap3 ]
	self.state (61.0f, G->cu_dog_leap3);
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

// copper/cu_m_dog.qc:188
void cu_dog_leap3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_leap3);
	// void() cu_dog_leap3 =[ $leap3,  cu_dog_leap4 ] {cu_nmfast();}
	self.state (62.0f, G->cu_dog_leap4);
	qc::cu_nmfast (self);
}

// copper/cu_m_dog.qc:189
void cu_dog_leap4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_leap4);
	// void() cu_dog_leap4 =[ $leap4,  cu_dog_leap5 ] {cu_nmfast();}
	self.state (63.0f, G->cu_dog_leap5);
	qc::cu_nmfast (self);
}

// copper/cu_m_dog.qc:190
void cu_dog_leap5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_leap5);
	// void() cu_dog_leap5 =[ $leap5,  cu_dog_leap6 ] {cu_nmfast();}
	self.state (64.0f, G->cu_dog_leap6);
	qc::cu_nmfast (self);
}

// copper/cu_m_dog.qc:191
void cu_dog_leap6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_leap6);
	// void() cu_dog_leap6 =[ $leap6,  cu_dog_leap7 ] {cu_nmfast();}
	self.state (65.0f, G->cu_dog_leap7);
	qc::cu_nmfast (self);
}

// copper/cu_m_dog.qc:192
void cu_dog_leap7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_leap7);
	// void() cu_dog_leap7 =[ $leap7,  cu_dog_leap8 ] {cu_nmfast();}
	self.state (66.0f, G->cu_dog_leap8);
	qc::cu_nmfast (self);
}

// copper/cu_m_dog.qc:193
void cu_dog_leap8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_leap8);
	// void() cu_dog_leap8 =[ $leap8,  cu_dog_leap9 ] {cu_nmfast();}
	self.state (67.0f, G->cu_dog_leap9);
	qc::cu_nmfast (self);
}

// copper/cu_m_dog.qc:194
void cu_dog_leap9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_leap9);
	// void() cu_dog_leap9 =[ $leap9,  cu_dog_airthink] {
	self.state (68.0f, G->cu_dog_airthink);
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// self.cu_lifetime_finished = time + 1;
	self.set (&qfields::cu_lifetime_finished, G->time + 1.0f);
	// }
}

// copper/cu_m_dog.qc:199
void cu_dog_pain1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_pain1);
	// void() cu_dog_pain1 =[ $pain1 , cu_dog_pain2 ] {cu_nmfast();}
	self.state (26.0f, G->cu_dog_pain2);
	qc::cu_nmfast (self);
}

// copper/cu_m_dog.qc:200
void cu_dog_pain2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_pain2);
	// void() cu_dog_pain2 =[ $pain2 , cu_dog_pain3 ] {cu_nmfast();}
	self.state (27.0f, G->cu_dog_pain3);
	qc::cu_nmfast (self);
}

// copper/cu_m_dog.qc:201
void cu_dog_pain3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_pain3);
	// void() cu_dog_pain3 =[ $pain3 , cu_dog_pain4 ] {cu_nmfast();}
	self.state (28.0f, G->cu_dog_pain4);
	qc::cu_nmfast (self);
}

// copper/cu_m_dog.qc:202
void cu_dog_pain4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_pain4);
	// void() cu_dog_pain4 =[ $pain4 , cu_dog_pain5 ] {cu_nmfast();}
	self.state (29.0f, G->cu_dog_pain5);
	qc::cu_nmfast (self);
}

// copper/cu_m_dog.qc:203
void cu_dog_pain5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_pain5);
	// void() cu_dog_pain5 =[ $pain5 , cu_dog_pain6 ] {cu_nmfast();}
	self.state (30.0f, G->cu_dog_pain6);
	qc::cu_nmfast (self);
}

// copper/cu_m_dog.qc:204
void cu_dog_pain6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_pain6);
	// void() cu_dog_pain6 =[ $pain6 , cu_dog_run1 ] {cu_nmfast();}
	self.state (31.0f, G->cu_dog_run1);
	qc::cu_nmfast (self);
}

// copper/cu_m_dog.qc:206
void cu_dog_painb1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb1);
	// void() cu_dog_painb1 =[ $painb1 , cu_dog_painb2 ] {cu_nmfast();}
	self.state (32.0f, G->cu_dog_painb2);
	qc::cu_nmfast (self);
}

// copper/cu_m_dog.qc:207
void cu_dog_painb2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb2);
	// void() cu_dog_painb2 =[ $painb2 , cu_dog_painb3 ] {cu_nmfast();}
	self.state (33.0f, G->cu_dog_painb3);
	qc::cu_nmfast (self);
}

// copper/cu_m_dog.qc:208
void cu_dog_painb3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb3);
	// void() cu_dog_painb3 =[ $painb3 , cu_dog_painb4 ] {cu_nmfast();cu_ai_pain(4);}
	self.state (34.0f, G->cu_dog_painb4);
	qc::cu_nmfast (self);
	qc::cu_ai_pain (self, 4.0f);
}

// copper/cu_m_dog.qc:209
void cu_dog_painb4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb4);
	// void() cu_dog_painb4 =[ $painb4 , cu_dog_painb5 ] {cu_nmfast();cu_ai_pain(12);}
	self.state (35.0f, G->cu_dog_painb5);
	qc::cu_nmfast (self);
	qc::cu_ai_pain (self, 12.0f);
}

// copper/cu_m_dog.qc:210
void cu_dog_painb5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb5);
	// void() cu_dog_painb5 =[ $painb5 , cu_dog_painb6 ] {cu_nmfast();cu_ai_pain(12);}
	self.state (36.0f, G->cu_dog_painb6);
	qc::cu_nmfast (self);
	qc::cu_ai_pain (self, 12.0f);
}

// copper/cu_m_dog.qc:211
void cu_dog_painb6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb6);
	// void() cu_dog_painb6 =[ $painb6 , cu_dog_painb7 ] {cu_nmfast();cu_ai_pain(2);}
	self.state (37.0f, G->cu_dog_painb7);
	qc::cu_nmfast (self);
	qc::cu_ai_pain (self, 2.0f);
}

// copper/cu_m_dog.qc:212
void cu_dog_painb7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb7);
	// void() cu_dog_painb7 =[ $painb7 , cu_dog_painb8 ] {cu_nmfast();}
	self.state (38.0f, G->cu_dog_painb8);
	qc::cu_nmfast (self);
}

// copper/cu_m_dog.qc:213
void cu_dog_painb8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb8);
	// void() cu_dog_painb8 =[ $painb8 , cu_dog_painb9 ] {cu_nmfast();cu_ai_pain(4);}
	self.state (39.0f, G->cu_dog_painb9);
	qc::cu_nmfast (self);
	qc::cu_ai_pain (self, 4.0f);
}

// copper/cu_m_dog.qc:214
void cu_dog_painb9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb9);
	// void() cu_dog_painb9 =[ $painb9 , cu_dog_painb10 ] {cu_nmfast();}
	self.state (40.0f, G->cu_dog_painb10);
	qc::cu_nmfast (self);
}

// copper/cu_m_dog.qc:215
void cu_dog_painb10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb10);
	// void() cu_dog_painb10 =[ $painb10 , cu_dog_painb11 ] {cu_nmfast();cu_ai_pain(10);}
	self.state (41.0f, G->cu_dog_painb11);
	qc::cu_nmfast (self);
	qc::cu_ai_pain (self, 10.0f);
}

// copper/cu_m_dog.qc:216
void cu_dog_painb11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb11);
	// void() cu_dog_painb11 =[ $painb11 , cu_dog_painb12 ] {cu_nmfast();}
	self.state (42.0f, G->cu_dog_painb12);
	qc::cu_nmfast (self);
}

// copper/cu_m_dog.qc:217
void cu_dog_painb12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb12);
	// void() cu_dog_painb12 =[ $painb12 , cu_dog_painb13 ] {cu_nmfast();}
	self.state (43.0f, G->cu_dog_painb13);
	qc::cu_nmfast (self);
}

// copper/cu_m_dog.qc:218
void cu_dog_painb13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb13);
	// void() cu_dog_painb13 =[ $painb13 , cu_dog_painb14 ] {cu_nmfast();}
	self.state (44.0f, G->cu_dog_painb14);
	qc::cu_nmfast (self);
}

// copper/cu_m_dog.qc:219
void cu_dog_painb14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb14);
	// void() cu_dog_painb14 =[ $painb14 , cu_dog_painb15 ] {cu_nmfast();}
	self.state (45.0f, G->cu_dog_painb15);
	qc::cu_nmfast (self);
}

// copper/cu_m_dog.qc:220
void cu_dog_painb15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb15);
	// void() cu_dog_painb15 =[ $painb15 , cu_dog_painb16 ] {cu_nmfast();}
	self.state (46.0f, G->cu_dog_painb16);
	qc::cu_nmfast (self);
}

// copper/cu_m_dog.qc:221
void cu_dog_painb16 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb16);
	// void() cu_dog_painb16 =[ $painb16 , cu_dog_run1 ] {cu_nmfast();}
	self.state (47.0f, G->cu_dog_run1);
	qc::cu_nmfast (self);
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
		qc::cu_dog_pain1 (self);
		// cu_PainFinished(0.5);
		qc::cu_PainFinished (self, 0.5f);
		// }
		return;
	}
	// cu_dog_painb1 ();
	qc::cu_dog_painb1 (self);
	// cu_PainFinished(1.5);
	qc::cu_PainFinished (self, 1.5f);
	// }
}

// copper/cu_m_dog.qc:240
void cu_dog_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_die1);
	// void() cu_dog_die1  =[ $death1, cu_dog_die2 ] {}
	game::self ().state (8.0f, G->cu_dog_die2);
}

// copper/cu_m_dog.qc:241
void cu_dog_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_die2);
	// void() cu_dog_die2  =[ $death2, cu_dog_die3 ] {}
	game::self ().state (9.0f, G->cu_dog_die3);
}

// copper/cu_m_dog.qc:242
void cu_dog_die3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_die3);
	// void() cu_dog_die3  =[ $death3, cu_dog_die4 ] {self.solid = cu_SOLID_NOT; }
	self.state (10.0f, G->cu_dog_die4);
	self.set (&qfields::solid, 0.0f);
}

// copper/cu_m_dog.qc:243
void cu_dog_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_die4);
	// void() cu_dog_die4  =[ $death4, cu_dog_die5 ] {}
	game::self ().state (11.0f, G->cu_dog_die5);
}

// copper/cu_m_dog.qc:244
void cu_dog_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_die5);
	// void() cu_dog_die5  =[ $death5, cu_dog_die6 ] {}
	game::self ().state (12.0f, G->cu_dog_die6);
}

// copper/cu_m_dog.qc:245
void cu_dog_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_die6);
	// void() cu_dog_die6  =[ $death6, cu_dog_die7 ] {}
	game::self ().state (13.0f, G->cu_dog_die7);
}

// copper/cu_m_dog.qc:246
void cu_dog_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_die7);
	// void() cu_dog_die7  =[ $death7, cu_dog_die8 ] {}
	game::self ().state (14.0f, G->cu_dog_die8);
}

// copper/cu_m_dog.qc:247
void cu_dog_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_die8);
	// void() cu_dog_die8  =[ $death8, cu_dog_die9 ] {}
	game::self ().state (15.0f, G->cu_dog_die9);
}

// copper/cu_m_dog.qc:248
void cu_dog_die9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_die9);
	// void() cu_dog_die9  =[ $death9, cu_SUB_Null ] {}
	game::self ().state (16.0f, G->cu_SUB_Null);
}

// copper/cu_m_dog.qc:250
void cu_dog_dieb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_dieb1);
	// void() cu_dog_dieb1 =[ $deathb1, cu_dog_dieb2 ] {}
	game::self ().state (17.0f, G->cu_dog_dieb2);
}

// copper/cu_m_dog.qc:251
void cu_dog_dieb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_dieb2);
	// void() cu_dog_dieb2 =[ $deathb2, cu_dog_dieb3 ] {}
	game::self ().state (18.0f, G->cu_dog_dieb3);
}

// copper/cu_m_dog.qc:252
void cu_dog_dieb3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_dieb3);
	// void() cu_dog_dieb3 =[ $deathb3, cu_dog_dieb4 ] {self.solid = cu_SOLID_NOT;}
	self.state (19.0f, G->cu_dog_dieb4);
	self.set (&qfields::solid, 0.0f);
}

// copper/cu_m_dog.qc:253
void cu_dog_dieb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_dieb4);
	// void() cu_dog_dieb4 =[ $deathb4, cu_dog_dieb5 ] {}
	game::self ().state (20.0f, G->cu_dog_dieb5);
}

// copper/cu_m_dog.qc:254
void cu_dog_dieb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_dieb5);
	// void() cu_dog_dieb5 =[ $deathb5, cu_dog_dieb6 ] {}
	game::self ().state (21.0f, G->cu_dog_dieb6);
}

// copper/cu_m_dog.qc:255
void cu_dog_dieb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_dieb6);
	// void() cu_dog_dieb6 =[ $deathb6, cu_dog_dieb7 ] {}
	game::self ().state (22.0f, G->cu_dog_dieb7);
}

// copper/cu_m_dog.qc:256
void cu_dog_dieb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_dieb7);
	// void() cu_dog_dieb7 =[ $deathb7, cu_dog_dieb8 ] {}
	game::self ().state (23.0f, G->cu_dog_dieb8);
}

// copper/cu_m_dog.qc:257
void cu_dog_dieb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_dieb8);
	// void() cu_dog_dieb8 =[ $deathb8, cu_dog_dieb9 ] {}
	game::self ().state (24.0f, G->cu_dog_dieb9);
}

// copper/cu_m_dog.qc:258
void cu_dog_dieb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_dieb9);
	// void() cu_dog_dieb9 =[ $deathb9, cu_SUB_Null ] {}
	game::self ().state (25.0f, G->cu_SUB_Null);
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
		qc::cu_dog_die1 ();
		// }
		return;
	}
	// cu_dog_dieb1 ();
	qc::cu_dog_dieb1 ();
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
void cu_dog_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_stand1 ();
	QCPP_DONEG ();
}
void cu_dog_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_stand2 ();
	QCPP_DONEG ();
}
void cu_dog_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_stand3 ();
	QCPP_DONEG ();
}
void cu_dog_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_stand4 ();
	QCPP_DONEG ();
}
void cu_dog_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_stand5 ();
	QCPP_DONEG ();
}
void cu_dog_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_stand6 ();
	QCPP_DONEG ();
}
void cu_dog_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_stand7 ();
	QCPP_DONEG ();
}
void cu_dog_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_stand8 ();
	QCPP_DONEG ();
}
void cu_dog_stand9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_stand9 ();
	QCPP_DONEG ();
}
void cu_dog_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_walk1 ();
	QCPP_DONEG ();
}
void cu_dog_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_walk2 ();
	QCPP_DONEG ();
}
void cu_dog_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_walk3 ();
	QCPP_DONEG ();
}
void cu_dog_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_walk4 ();
	QCPP_DONEG ();
}
void cu_dog_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_walk5 ();
	QCPP_DONEG ();
}
void cu_dog_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_walk6 ();
	QCPP_DONEG ();
}
void cu_dog_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_walk7 ();
	QCPP_DONEG ();
}
void cu_dog_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_walk8 ();
	QCPP_DONEG ();
}
void cu_dog_run1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_run1 ();
	QCPP_DONEG ();
}
void cu_dog_run2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_run2 ();
	QCPP_DONEG ();
}
void cu_dog_run3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_run3 ();
	QCPP_DONEG ();
}
void cu_dog_run4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_run4 ();
	QCPP_DONEG ();
}
void cu_dog_run5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_run5 ();
	QCPP_DONEG ();
}
void cu_dog_run6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_run6 ();
	QCPP_DONEG ();
}
void cu_dog_run7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_run7 ();
	QCPP_DONEG ();
}
void cu_dog_run8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_run8 ();
	QCPP_DONEG ();
}
void cu_dog_run9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_run9 ();
	QCPP_DONEG ();
}
void cu_dog_run10 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_run10 ();
	QCPP_DONEG ();
}
void cu_dog_run11 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_run11 ();
	QCPP_DONEG ();
}
void cu_dog_run12 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_run12 ();
	QCPP_DONEG ();
}
void cu_dog_atta1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_atta1 ();
	QCPP_DONEG ();
}
void cu_dog_atta2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_atta2 ();
	QCPP_DONEG ();
}
void cu_dog_atta3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_atta3 ();
	QCPP_DONEG ();
}
void cu_dog_atta4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_atta4 ();
	QCPP_DONEG ();
}
void cu_dog_atta5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_atta5 ();
	QCPP_DONEG ();
}
void cu_dog_atta6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_atta6 ();
	QCPP_DONEG ();
}
void cu_dog_atta7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_atta7 ();
	QCPP_DONEG ();
}
void cu_dog_atta8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_atta8 ();
	QCPP_DONEG ();
}
void cu_dog_leap1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_leap1 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_leap2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_leap2 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_leap3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_leap3 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_leap4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_leap4 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_leap5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_leap5 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_leap6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_leap6 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_leap7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_leap7 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_leap8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_leap8 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_leap9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_leap9 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_pain1 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_pain2 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_pain3 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_pain4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_pain4 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_pain5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_pain5 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_pain6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_pain6 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_painb1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_painb1 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_painb2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_painb2 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_painb3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_painb3 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_painb4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_painb4 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_painb5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_painb5 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_painb6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_painb6 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_painb7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_painb7 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_painb8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_painb8 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_painb9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_painb9 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_painb10 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_painb10 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_painb11 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_painb11 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_painb12 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_painb12 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_painb13 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_painb13 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_painb14 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_painb14 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_painb15 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_painb15 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_painb16 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_painb16 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_pain ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_dog_die1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_die1 ();
	QCPP_DONEG ();
}
void cu_dog_die2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_die2 ();
	QCPP_DONEG ();
}
void cu_dog_die3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_die3 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_die4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_die4 ();
	QCPP_DONEG ();
}
void cu_dog_die5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_die5 ();
	QCPP_DONEG ();
}
void cu_dog_die6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_die6 ();
	QCPP_DONEG ();
}
void cu_dog_die7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_die7 ();
	QCPP_DONEG ();
}
void cu_dog_die8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_die8 ();
	QCPP_DONEG ();
}
void cu_dog_die9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_die9 ();
	QCPP_DONEG ();
}
void cu_dog_dieb1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_dieb1 ();
	QCPP_DONEG ();
}
void cu_dog_dieb2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_dieb2 ();
	QCPP_DONEG ();
}
void cu_dog_dieb3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_dieb3 (game::self ());
	QCPP_DONEG ();
}
void cu_dog_dieb4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_dieb4 ();
	QCPP_DONEG ();
}
void cu_dog_dieb5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_dieb5 ();
	QCPP_DONEG ();
}
void cu_dog_dieb6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_dieb6 ();
	QCPP_DONEG ();
}
void cu_dog_dieb7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_dieb7 ();
	QCPP_DONEG ();
}
void cu_dog_dieb8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_dieb8 ();
	QCPP_DONEG ();
}
void cu_dog_dieb9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_dog_dieb9 ();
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
