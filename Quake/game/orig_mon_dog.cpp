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

// orig_mon_dog.qc:109
void dog_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_stand1);
	// void() dog_stand1    =[    $stand1,    dog_stand2    ] {ai_stand();};
	game::self ().state (69.0f, G->dog_stand2);
	qc::ai_stand ();
}

// orig_mon_dog.qc:110
void dog_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_stand2);
	// void() dog_stand2    =[    $stand2,    dog_stand3    ] {ai_stand();};
	game::self ().state (70.0f, G->dog_stand3);
	qc::ai_stand ();
}

// orig_mon_dog.qc:111
void dog_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_stand3);
	// void() dog_stand3    =[    $stand3,    dog_stand4    ] {ai_stand();};
	game::self ().state (71.0f, G->dog_stand4);
	qc::ai_stand ();
}

// orig_mon_dog.qc:112
void dog_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_stand4);
	// void() dog_stand4    =[    $stand4,    dog_stand5    ] {ai_stand();};
	game::self ().state (72.0f, G->dog_stand5);
	qc::ai_stand ();
}

// orig_mon_dog.qc:113
void dog_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_stand5);
	// void() dog_stand5    =[    $stand5,    dog_stand6    ] {ai_stand();};
	game::self ().state (73.0f, G->dog_stand6);
	qc::ai_stand ();
}

// orig_mon_dog.qc:114
void dog_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_stand6);
	// void() dog_stand6    =[    $stand6,    dog_stand7    ] {ai_stand();};
	game::self ().state (74.0f, G->dog_stand7);
	qc::ai_stand ();
}

// orig_mon_dog.qc:115
void dog_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_stand7);
	// void() dog_stand7    =[    $stand7,    dog_stand8    ] {ai_stand();};
	game::self ().state (75.0f, G->dog_stand8);
	qc::ai_stand ();
}

// orig_mon_dog.qc:116
void dog_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_stand8);
	// void() dog_stand8    =[    $stand8,    dog_stand9    ] {ai_stand();};
	game::self ().state (76.0f, G->dog_stand9);
	qc::ai_stand ();
}

// orig_mon_dog.qc:117
void dog_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_stand9);
	// void() dog_stand9    =[    $stand9,    dog_stand1    ] {ai_stand();};
	game::self ().state (77.0f, G->dog_stand1);
	qc::ai_stand ();
}

// orig_mon_dog.qc:119
void dog_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_walk1);
	bool t0;
	// void() dog_walk1    =[    $walk1 ,    dog_walk2    ] {
	game::self ().state (78.0f, G->dog_walk2);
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

// orig_mon_dog.qc:123
void dog_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_walk2);
	// void() dog_walk2    =[    $walk2 ,    dog_walk3    ] {ai_walk(8);};
	game::self ().state (79.0f, G->dog_walk3);
	qc::ai_walk (8.0f);
}

// orig_mon_dog.qc:124
void dog_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_walk3);
	// void() dog_walk3    =[    $walk3 ,    dog_walk4    ] {ai_walk(8);};
	game::self ().state (80.0f, G->dog_walk4);
	qc::ai_walk (8.0f);
}

// orig_mon_dog.qc:125
void dog_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_walk4);
	// void() dog_walk4    =[    $walk4 ,    dog_walk5    ] {ai_walk(8);};
	game::self ().state (81.0f, G->dog_walk5);
	qc::ai_walk (8.0f);
}

// orig_mon_dog.qc:126
void dog_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_walk5);
	// void() dog_walk5    =[    $walk5 ,    dog_walk6    ] {ai_walk(8);};
	game::self ().state (82.0f, G->dog_walk6);
	qc::ai_walk (8.0f);
}

// orig_mon_dog.qc:127
void dog_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_walk6);
	// void() dog_walk6    =[    $walk6 ,    dog_walk7    ] {ai_walk(8);};
	game::self ().state (83.0f, G->dog_walk7);
	qc::ai_walk (8.0f);
}

// orig_mon_dog.qc:128
void dog_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_walk7);
	// void() dog_walk7    =[    $walk7 ,    dog_walk8    ] {ai_walk(8);};
	game::self ().state (84.0f, G->dog_walk8);
	qc::ai_walk (8.0f);
}

// orig_mon_dog.qc:129
void dog_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_walk8);
	// void() dog_walk8    =[    $walk8 ,    dog_walk1    ] {ai_walk(8);};
	game::self ().state (85.0f, G->dog_walk1);
	qc::ai_walk (8.0f);
}

// orig_mon_dog.qc:131
void dog_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_run1);
	bool t0;
	// void() dog_run1        =[    $run1  ,    dog_run2    ] {
	game::self ().state (48.0f, G->dog_run2);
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

// orig_mon_dog.qc:135
void dog_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_run2);
	// void() dog_run2        =[    $run2  ,    dog_run3    ] {ai_run(32);};
	game::self ().state (49.0f, G->dog_run3);
	qc::ai_run (32.0f);
}

// orig_mon_dog.qc:136
void dog_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_run3);
	// void() dog_run3        =[    $run3  ,    dog_run4    ] {ai_run(32);};
	game::self ().state (50.0f, G->dog_run4);
	qc::ai_run (32.0f);
}

// orig_mon_dog.qc:137
void dog_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_run4);
	// void() dog_run4        =[    $run4  ,    dog_run5    ] {ai_run(20);};
	game::self ().state (51.0f, G->dog_run5);
	qc::ai_run (20.0f);
}

// orig_mon_dog.qc:138
void dog_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_run5);
	// void() dog_run5        =[    $run5  ,    dog_run6    ] {ai_run(64);};
	game::self ().state (52.0f, G->dog_run6);
	qc::ai_run (64.0f);
}

// orig_mon_dog.qc:139
void dog_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_run6);
	// void() dog_run6        =[    $run6  ,    dog_run7    ] {ai_run(32);};
	game::self ().state (53.0f, G->dog_run7);
	qc::ai_run (32.0f);
}

// orig_mon_dog.qc:140
void dog_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_run7);
	// void() dog_run7        =[    $run7  ,    dog_run8    ] {ai_run(16);};
	game::self ().state (54.0f, G->dog_run8);
	qc::ai_run (16.0f);
}

// orig_mon_dog.qc:141
void dog_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_run8);
	// void() dog_run8        =[    $run8  ,    dog_run9    ] {ai_run(32);};
	game::self ().state (55.0f, G->dog_run9);
	qc::ai_run (32.0f);
}

// orig_mon_dog.qc:142
void dog_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_run9);
	// void() dog_run9        =[    $run9  ,    dog_run10    ] {ai_run(32);};
	game::self ().state (56.0f, G->dog_run10);
	qc::ai_run (32.0f);
}

// orig_mon_dog.qc:143
void dog_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_run10);
	// void() dog_run10    =[    $run10  ,    dog_run11    ] {ai_run(20);};
	game::self ().state (57.0f, G->dog_run11);
	qc::ai_run (20.0f);
}

// orig_mon_dog.qc:144
void dog_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_run11);
	// void() dog_run11    =[    $run11  ,    dog_run12    ] {ai_run(64);};
	game::self ().state (58.0f, G->dog_run12);
	qc::ai_run (64.0f);
}

// orig_mon_dog.qc:145
void dog_run12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_run12);
	// void() dog_run12    =[    $run12  ,    dog_run1    ] {ai_run(32);};
	game::self ().state (59.0f, G->dog_run1);
	qc::ai_run (32.0f);
}

// orig_mon_dog.qc:147
void dog_atta1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_atta1);
	// void() dog_atta1    =[    $attack1,    dog_atta2    ] {ai_charge(10);};
	self.state (0.0f, G->dog_atta2);
	qc::ai_charge (self, 10.0f);
}

// orig_mon_dog.qc:148
void dog_atta2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_atta2);
	// void() dog_atta2    =[    $attack2,    dog_atta3    ] {ai_charge(10);};
	self.state (1.0f, G->dog_atta3);
	qc::ai_charge (self, 10.0f);
}

// orig_mon_dog.qc:149
void dog_atta3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_atta3);
	// void() dog_atta3    =[    $attack3,    dog_atta4    ] {ai_charge(10);};
	self.state (2.0f, G->dog_atta4);
	qc::ai_charge (self, 10.0f);
}

// orig_mon_dog.qc:150
void dog_atta4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_atta4);
	// void() dog_atta4    =[    $attack4,    dog_atta5    ] {
	game::self ().state (3.0f, G->dog_atta5);
	// sound(self, CHAN_VOICE, "dog/dattack1.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::dog_dattack1_wav, 1.0f, G->TRUE_);
	// dog_bite();};
	qc::dog_bite ();
}

// orig_mon_dog.qc:153
void dog_atta5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_atta5);
	// void() dog_atta5    =[    $attack5,    dog_atta6    ] {ai_charge(10);};
	self.state (4.0f, G->dog_atta6);
	qc::ai_charge (self, 10.0f);
}

// orig_mon_dog.qc:154
void dog_atta6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_atta6);
	// void() dog_atta6    =[    $attack6,    dog_atta7    ] {ai_charge(10);};
	self.state (5.0f, G->dog_atta7);
	qc::ai_charge (self, 10.0f);
}

// orig_mon_dog.qc:155
void dog_atta7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_atta7);
	// void() dog_atta7    =[    $attack7,    dog_atta8    ] {ai_charge(10);};
	self.state (6.0f, G->dog_atta8);
	qc::ai_charge (self, 10.0f);
}

// orig_mon_dog.qc:156
void dog_atta8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_atta8);
	// void() dog_atta8    =[    $attack8,    dog_run1    ] {ai_charge(10);};
	self.state (7.0f, G->dog_run1);
	qc::ai_charge (self, 10.0f);
}

// orig_mon_dog.qc:158
void dog_leap1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_leap1);
	// void() dog_leap1    =[    $leap1,        dog_leap2    ] {ai_face();};
	self.state (60.0f, G->dog_leap2);
	qc::ai_face (self);
}

// orig_mon_dog.qc:159
void dog_leap2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_leap2);
	// void() dog_leap2    =[    $leap2,        dog_leap3    ]
	self.state (61.0f, G->dog_leap3);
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

// orig_mon_dog.qc:171
void dog_leap3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_leap3);
	// void() dog_leap3    =[    $leap3,        dog_leap4    ] {};
	game::self ().state (62.0f, G->dog_leap4);
}

// orig_mon_dog.qc:172
void dog_leap4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_leap4);
	// void() dog_leap4    =[    $leap4,        dog_leap5    ] {};
	game::self ().state (63.0f, G->dog_leap5);
}

// orig_mon_dog.qc:173
void dog_leap5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_leap5);
	// void() dog_leap5    =[    $leap5,        dog_leap6    ] {};
	game::self ().state (64.0f, G->dog_leap6);
}

// orig_mon_dog.qc:174
void dog_leap6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_leap6);
	// void() dog_leap6    =[    $leap6,        dog_leap7    ] {};
	game::self ().state (65.0f, G->dog_leap7);
}

// orig_mon_dog.qc:175
void dog_leap7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_leap7);
	// void() dog_leap7    =[    $leap7,        dog_leap8    ] {};
	game::self ().state (66.0f, G->dog_leap8);
}

// orig_mon_dog.qc:176
void dog_leap8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_leap8);
	// void() dog_leap8    =[    $leap8,        dog_leap9    ] {};
	game::self ().state (67.0f, G->dog_leap9);
}

// orig_mon_dog.qc:177
void dog_leap9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_leap9);
	// void() dog_leap9    =[    $leap9,        dog_leap9    ] {};
	game::self ().state (68.0f, G->dog_leap9);
}

// orig_mon_dog.qc:179
void dog_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_pain1);
	// void() dog_pain1    =[    $pain1 ,    dog_pain2    ] {};
	game::self ().state (26.0f, G->dog_pain2);
}

// orig_mon_dog.qc:180
void dog_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_pain2);
	// void() dog_pain2    =[    $pain2 ,    dog_pain3    ] {};
	game::self ().state (27.0f, G->dog_pain3);
}

// orig_mon_dog.qc:181
void dog_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_pain3);
	// void() dog_pain3    =[    $pain3 ,    dog_pain4    ] {};
	game::self ().state (28.0f, G->dog_pain4);
}

// orig_mon_dog.qc:182
void dog_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_pain4);
	// void() dog_pain4    =[    $pain4 ,    dog_pain5    ] {};
	game::self ().state (29.0f, G->dog_pain5);
}

// orig_mon_dog.qc:183
void dog_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_pain5);
	// void() dog_pain5    =[    $pain5 ,    dog_pain6    ] {};
	game::self ().state (30.0f, G->dog_pain6);
}

// orig_mon_dog.qc:184
void dog_pain6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_pain6);
	// void() dog_pain6    =[    $pain6 ,    dog_run1    ] {};
	game::self ().state (31.0f, G->dog_run1);
}

// orig_mon_dog.qc:186
void dog_painb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_painb1);
	// void() dog_painb1    =[    $painb1 ,    dog_painb2    ] {};
	game::self ().state (32.0f, G->dog_painb2);
}

// orig_mon_dog.qc:187
void dog_painb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_painb2);
	// void() dog_painb2    =[    $painb2 ,    dog_painb3    ] {};
	game::self ().state (33.0f, G->dog_painb3);
}

// orig_mon_dog.qc:188
void dog_painb3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_painb3);
	// void() dog_painb3    =[    $painb3 ,    dog_painb4    ] {ai_pain(4);};
	self.state (34.0f, G->dog_painb4);
	qc::ai_pain (self, 4.0f);
}

// orig_mon_dog.qc:189
void dog_painb4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_painb4);
	// void() dog_painb4    =[    $painb4 ,    dog_painb5    ] {ai_pain(12);};
	self.state (35.0f, G->dog_painb5);
	qc::ai_pain (self, 12.0f);
}

// orig_mon_dog.qc:190
void dog_painb5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_painb5);
	// void() dog_painb5    =[    $painb5 ,    dog_painb6    ] {ai_pain(12);};
	self.state (36.0f, G->dog_painb6);
	qc::ai_pain (self, 12.0f);
}

// orig_mon_dog.qc:191
void dog_painb6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_painb6);
	// void() dog_painb6    =[    $painb6 ,    dog_painb7    ] {ai_pain(2);};
	self.state (37.0f, G->dog_painb7);
	qc::ai_pain (self, 2.0f);
}

// orig_mon_dog.qc:192
void dog_painb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_painb7);
	// void() dog_painb7    =[    $painb7 ,    dog_painb8    ] {};
	game::self ().state (38.0f, G->dog_painb8);
}

// orig_mon_dog.qc:193
void dog_painb8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_painb8);
	// void() dog_painb8    =[    $painb8 ,    dog_painb9    ] {ai_pain(4);};
	self.state (39.0f, G->dog_painb9);
	qc::ai_pain (self, 4.0f);
}

// orig_mon_dog.qc:194
void dog_painb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_painb9);
	// void() dog_painb9    =[    $painb9 ,    dog_painb10    ] {};
	game::self ().state (40.0f, G->dog_painb10);
}

// orig_mon_dog.qc:195
void dog_painb10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_painb10);
	// void() dog_painb10    =[    $painb10 ,    dog_painb11    ] {ai_pain(10);};
	self.state (41.0f, G->dog_painb11);
	qc::ai_pain (self, 10.0f);
}

// orig_mon_dog.qc:196
void dog_painb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_painb11);
	// void() dog_painb11    =[    $painb11 ,    dog_painb12    ] {};
	game::self ().state (42.0f, G->dog_painb12);
}

// orig_mon_dog.qc:197
void dog_painb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_painb12);
	// void() dog_painb12    =[    $painb12 ,    dog_painb13    ] {};
	game::self ().state (43.0f, G->dog_painb13);
}

// orig_mon_dog.qc:198
void dog_painb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_painb13);
	// void() dog_painb13    =[    $painb13 ,    dog_painb14    ] {};
	game::self ().state (44.0f, G->dog_painb14);
}

// orig_mon_dog.qc:199
void dog_painb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_painb14);
	// void() dog_painb14    =[    $painb14 ,    dog_painb15    ] {};
	game::self ().state (45.0f, G->dog_painb15);
}

// orig_mon_dog.qc:200
void dog_painb15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_painb15);
	// void() dog_painb15    =[    $painb15 ,    dog_painb16    ] {};
	game::self ().state (46.0f, G->dog_painb16);
}

// orig_mon_dog.qc:201
void dog_painb16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_painb16);
	// void() dog_painb16    =[    $painb16 ,    dog_run1    ] {};
	game::self ().state (47.0f, G->dog_run1);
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
		qc::dog_pain1 ();
		// };
		return;
	}
	// dog_painb1();
	qc::dog_painb1 ();
	// };
}

// orig_mon_dog.qc:213
void dog_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_die1);
	// void() dog_die1        =[    $death1,    dog_die2    ] {};
	game::self ().state (8.0f, G->dog_die2);
}

// orig_mon_dog.qc:214
void dog_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_die2);
	// void() dog_die2        =[    $death2,    dog_die3    ] {};
	game::self ().state (9.0f, G->dog_die3);
}

// orig_mon_dog.qc:215
void dog_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_die3);
	// void() dog_die3        =[    $death3,    dog_die4    ] {};
	game::self ().state (10.0f, G->dog_die4);
}

// orig_mon_dog.qc:216
void dog_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_die4);
	// void() dog_die4        =[    $death4,    dog_die5    ] {};
	game::self ().state (11.0f, G->dog_die5);
}

// orig_mon_dog.qc:217
void dog_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_die5);
	// void() dog_die5        =[    $death5,    dog_die6    ] {};
	game::self ().state (12.0f, G->dog_die6);
}

// orig_mon_dog.qc:218
void dog_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_die6);
	// void() dog_die6        =[    $death6,    dog_die7    ] {};
	game::self ().state (13.0f, G->dog_die7);
}

// orig_mon_dog.qc:219
void dog_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_die7);
	// void() dog_die7        =[    $death7,    dog_die8    ] {};
	game::self ().state (14.0f, G->dog_die8);
}

// orig_mon_dog.qc:220
void dog_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_die8);
	// void() dog_die8        =[    $death8,    dog_die9    ] {};
	game::self ().state (15.0f, G->dog_die9);
}

// orig_mon_dog.qc:221
void dog_die9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_die9);
	// void() dog_die9        =[    $death9,    dog_die9    ] { monster_check_remove_corpse(); };
	game::self ().state (16.0f, G->dog_die9);
	qc::monster_check_remove_corpse ();
}

// orig_mon_dog.qc:223
void dog_dieb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_dieb1);
	// void() dog_dieb1        =[    $deathb1,    dog_dieb2    ] {};
	game::self ().state (17.0f, G->dog_dieb2);
}

// orig_mon_dog.qc:224
void dog_dieb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_dieb2);
	// void() dog_dieb2        =[    $deathb2,    dog_dieb3    ] {};
	game::self ().state (18.0f, G->dog_dieb3);
}

// orig_mon_dog.qc:225
void dog_dieb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_dieb3);
	// void() dog_dieb3        =[    $deathb3,    dog_dieb4    ] {};
	game::self ().state (19.0f, G->dog_dieb4);
}

// orig_mon_dog.qc:226
void dog_dieb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_dieb4);
	// void() dog_dieb4        =[    $deathb4,    dog_dieb5    ] {};
	game::self ().state (20.0f, G->dog_dieb5);
}

// orig_mon_dog.qc:227
void dog_dieb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_dieb5);
	// void() dog_dieb5        =[    $deathb5,    dog_dieb6    ] {};
	game::self ().state (21.0f, G->dog_dieb6);
}

// orig_mon_dog.qc:228
void dog_dieb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_dieb6);
	// void() dog_dieb6        =[    $deathb6,    dog_dieb7    ] {};
	game::self ().state (22.0f, G->dog_dieb7);
}

// orig_mon_dog.qc:229
void dog_dieb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_dieb7);
	// void() dog_dieb7        =[    $deathb7,    dog_dieb8    ] {};
	game::self ().state (23.0f, G->dog_dieb8);
}

// orig_mon_dog.qc:230
void dog_dieb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_dieb8);
	// void() dog_dieb8        =[    $deathb8,    dog_dieb9    ] {};
	game::self ().state (24.0f, G->dog_dieb9);
}

// orig_mon_dog.qc:231
void dog_dieb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::dog_dieb9);
	// void() dog_dieb9        =[    $deathb9,    dog_dieb9    ] { monster_check_remove_corpse(); };
	game::self ().state (25.0f, G->dog_dieb9);
	qc::monster_check_remove_corpse ();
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
		qc::dog_die1 ();
		// };
		return;
	}
	// dog_dieb1();
	qc::dog_dieb1 ();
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
void dog_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::dog_stand1 ();
	QCPP_DONEG ();
}
void dog_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::dog_stand2 ();
	QCPP_DONEG ();
}
void dog_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::dog_stand3 ();
	QCPP_DONEG ();
}
void dog_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::dog_stand4 ();
	QCPP_DONEG ();
}
void dog_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::dog_stand5 ();
	QCPP_DONEG ();
}
void dog_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::dog_stand6 ();
	QCPP_DONEG ();
}
void dog_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::dog_stand7 ();
	QCPP_DONEG ();
}
void dog_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::dog_stand8 ();
	QCPP_DONEG ();
}
void dog_stand9 ()
{
	float* const qg = qcvm->globals;
	qc::dog_stand9 ();
	QCPP_DONEG ();
}
void dog_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::dog_walk1 ();
	QCPP_DONEG ();
}
void dog_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::dog_walk2 ();
	QCPP_DONEG ();
}
void dog_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::dog_walk3 ();
	QCPP_DONEG ();
}
void dog_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::dog_walk4 ();
	QCPP_DONEG ();
}
void dog_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::dog_walk5 ();
	QCPP_DONEG ();
}
void dog_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::dog_walk6 ();
	QCPP_DONEG ();
}
void dog_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::dog_walk7 ();
	QCPP_DONEG ();
}
void dog_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::dog_walk8 ();
	QCPP_DONEG ();
}
void dog_run1 ()
{
	float* const qg = qcvm->globals;
	qc::dog_run1 ();
	QCPP_DONEG ();
}
void dog_run2 ()
{
	float* const qg = qcvm->globals;
	qc::dog_run2 ();
	QCPP_DONEG ();
}
void dog_run3 ()
{
	float* const qg = qcvm->globals;
	qc::dog_run3 ();
	QCPP_DONEG ();
}
void dog_run4 ()
{
	float* const qg = qcvm->globals;
	qc::dog_run4 ();
	QCPP_DONEG ();
}
void dog_run5 ()
{
	float* const qg = qcvm->globals;
	qc::dog_run5 ();
	QCPP_DONEG ();
}
void dog_run6 ()
{
	float* const qg = qcvm->globals;
	qc::dog_run6 ();
	QCPP_DONEG ();
}
void dog_run7 ()
{
	float* const qg = qcvm->globals;
	qc::dog_run7 ();
	QCPP_DONEG ();
}
void dog_run8 ()
{
	float* const qg = qcvm->globals;
	qc::dog_run8 ();
	QCPP_DONEG ();
}
void dog_run9 ()
{
	float* const qg = qcvm->globals;
	qc::dog_run9 ();
	QCPP_DONEG ();
}
void dog_run10 ()
{
	float* const qg = qcvm->globals;
	qc::dog_run10 ();
	QCPP_DONEG ();
}
void dog_run11 ()
{
	float* const qg = qcvm->globals;
	qc::dog_run11 ();
	QCPP_DONEG ();
}
void dog_run12 ()
{
	float* const qg = qcvm->globals;
	qc::dog_run12 ();
	QCPP_DONEG ();
}
void dog_atta1 ()
{
	float* const qg = qcvm->globals;
	qc::dog_atta1 (game::self ());
	QCPP_DONEG ();
}
void dog_atta2 ()
{
	float* const qg = qcvm->globals;
	qc::dog_atta2 (game::self ());
	QCPP_DONEG ();
}
void dog_atta3 ()
{
	float* const qg = qcvm->globals;
	qc::dog_atta3 (game::self ());
	QCPP_DONEG ();
}
void dog_atta4 ()
{
	float* const qg = qcvm->globals;
	qc::dog_atta4 ();
	QCPP_DONEG ();
}
void dog_atta5 ()
{
	float* const qg = qcvm->globals;
	qc::dog_atta5 (game::self ());
	QCPP_DONEG ();
}
void dog_atta6 ()
{
	float* const qg = qcvm->globals;
	qc::dog_atta6 (game::self ());
	QCPP_DONEG ();
}
void dog_atta7 ()
{
	float* const qg = qcvm->globals;
	qc::dog_atta7 (game::self ());
	QCPP_DONEG ();
}
void dog_atta8 ()
{
	float* const qg = qcvm->globals;
	qc::dog_atta8 (game::self ());
	QCPP_DONEG ();
}
void dog_leap1 ()
{
	float* const qg = qcvm->globals;
	qc::dog_leap1 (game::self ());
	QCPP_DONEG ();
}
void dog_leap2 ()
{
	float* const qg = qcvm->globals;
	qc::dog_leap2 (game::self ());
	QCPP_DONEG ();
}
void dog_leap3 ()
{
	float* const qg = qcvm->globals;
	qc::dog_leap3 ();
	QCPP_DONEG ();
}
void dog_leap4 ()
{
	float* const qg = qcvm->globals;
	qc::dog_leap4 ();
	QCPP_DONEG ();
}
void dog_leap5 ()
{
	float* const qg = qcvm->globals;
	qc::dog_leap5 ();
	QCPP_DONEG ();
}
void dog_leap6 ()
{
	float* const qg = qcvm->globals;
	qc::dog_leap6 ();
	QCPP_DONEG ();
}
void dog_leap7 ()
{
	float* const qg = qcvm->globals;
	qc::dog_leap7 ();
	QCPP_DONEG ();
}
void dog_leap8 ()
{
	float* const qg = qcvm->globals;
	qc::dog_leap8 ();
	QCPP_DONEG ();
}
void dog_leap9 ()
{
	float* const qg = qcvm->globals;
	qc::dog_leap9 ();
	QCPP_DONEG ();
}
void dog_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::dog_pain1 ();
	QCPP_DONEG ();
}
void dog_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::dog_pain2 ();
	QCPP_DONEG ();
}
void dog_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::dog_pain3 ();
	QCPP_DONEG ();
}
void dog_pain4 ()
{
	float* const qg = qcvm->globals;
	qc::dog_pain4 ();
	QCPP_DONEG ();
}
void dog_pain5 ()
{
	float* const qg = qcvm->globals;
	qc::dog_pain5 ();
	QCPP_DONEG ();
}
void dog_pain6 ()
{
	float* const qg = qcvm->globals;
	qc::dog_pain6 ();
	QCPP_DONEG ();
}
void dog_painb1 ()
{
	float* const qg = qcvm->globals;
	qc::dog_painb1 ();
	QCPP_DONEG ();
}
void dog_painb2 ()
{
	float* const qg = qcvm->globals;
	qc::dog_painb2 ();
	QCPP_DONEG ();
}
void dog_painb3 ()
{
	float* const qg = qcvm->globals;
	qc::dog_painb3 (game::self ());
	QCPP_DONEG ();
}
void dog_painb4 ()
{
	float* const qg = qcvm->globals;
	qc::dog_painb4 (game::self ());
	QCPP_DONEG ();
}
void dog_painb5 ()
{
	float* const qg = qcvm->globals;
	qc::dog_painb5 (game::self ());
	QCPP_DONEG ();
}
void dog_painb6 ()
{
	float* const qg = qcvm->globals;
	qc::dog_painb6 (game::self ());
	QCPP_DONEG ();
}
void dog_painb7 ()
{
	float* const qg = qcvm->globals;
	qc::dog_painb7 ();
	QCPP_DONEG ();
}
void dog_painb8 ()
{
	float* const qg = qcvm->globals;
	qc::dog_painb8 (game::self ());
	QCPP_DONEG ();
}
void dog_painb9 ()
{
	float* const qg = qcvm->globals;
	qc::dog_painb9 ();
	QCPP_DONEG ();
}
void dog_painb10 ()
{
	float* const qg = qcvm->globals;
	qc::dog_painb10 (game::self ());
	QCPP_DONEG ();
}
void dog_painb11 ()
{
	float* const qg = qcvm->globals;
	qc::dog_painb11 ();
	QCPP_DONEG ();
}
void dog_painb12 ()
{
	float* const qg = qcvm->globals;
	qc::dog_painb12 ();
	QCPP_DONEG ();
}
void dog_painb13 ()
{
	float* const qg = qcvm->globals;
	qc::dog_painb13 ();
	QCPP_DONEG ();
}
void dog_painb14 ()
{
	float* const qg = qcvm->globals;
	qc::dog_painb14 ();
	QCPP_DONEG ();
}
void dog_painb15 ()
{
	float* const qg = qcvm->globals;
	qc::dog_painb15 ();
	QCPP_DONEG ();
}
void dog_painb16 ()
{
	float* const qg = qcvm->globals;
	qc::dog_painb16 ();
	QCPP_DONEG ();
}
void dog_pain ()
{
	float* const qg = qcvm->globals;
	qc::dog_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void dog_die1 ()
{
	float* const qg = qcvm->globals;
	qc::dog_die1 ();
	QCPP_DONEG ();
}
void dog_die2 ()
{
	float* const qg = qcvm->globals;
	qc::dog_die2 ();
	QCPP_DONEG ();
}
void dog_die3 ()
{
	float* const qg = qcvm->globals;
	qc::dog_die3 ();
	QCPP_DONEG ();
}
void dog_die4 ()
{
	float* const qg = qcvm->globals;
	qc::dog_die4 ();
	QCPP_DONEG ();
}
void dog_die5 ()
{
	float* const qg = qcvm->globals;
	qc::dog_die5 ();
	QCPP_DONEG ();
}
void dog_die6 ()
{
	float* const qg = qcvm->globals;
	qc::dog_die6 ();
	QCPP_DONEG ();
}
void dog_die7 ()
{
	float* const qg = qcvm->globals;
	qc::dog_die7 ();
	QCPP_DONEG ();
}
void dog_die8 ()
{
	float* const qg = qcvm->globals;
	qc::dog_die8 ();
	QCPP_DONEG ();
}
void dog_die9 ()
{
	float* const qg = qcvm->globals;
	qc::dog_die9 ();
	QCPP_DONEG ();
}
void dog_dieb1 ()
{
	float* const qg = qcvm->globals;
	qc::dog_dieb1 ();
	QCPP_DONEG ();
}
void dog_dieb2 ()
{
	float* const qg = qcvm->globals;
	qc::dog_dieb2 ();
	QCPP_DONEG ();
}
void dog_dieb3 ()
{
	float* const qg = qcvm->globals;
	qc::dog_dieb3 ();
	QCPP_DONEG ();
}
void dog_dieb4 ()
{
	float* const qg = qcvm->globals;
	qc::dog_dieb4 ();
	QCPP_DONEG ();
}
void dog_dieb5 ()
{
	float* const qg = qcvm->globals;
	qc::dog_dieb5 ();
	QCPP_DONEG ();
}
void dog_dieb6 ()
{
	float* const qg = qcvm->globals;
	qc::dog_dieb6 ();
	QCPP_DONEG ();
}
void dog_dieb7 ()
{
	float* const qg = qcvm->globals;
	qc::dog_dieb7 ();
	QCPP_DONEG ();
}
void dog_dieb8 ()
{
	float* const qg = qcvm->globals;
	qc::dog_dieb8 ();
	QCPP_DONEG ();
}
void dog_dieb9 ()
{
	float* const qg = qcvm->globals;
	qc::dog_dieb9 ();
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
