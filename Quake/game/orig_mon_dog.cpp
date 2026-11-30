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
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int touch = 42;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int origin_z = 12;
constexpr int velocity = 16;
constexpr int flags = 76;
constexpr int solid = 9;
constexpr int attack_state = 473;
constexpr int cnt = 519;
constexpr int health = 48;
constexpr int th_stand = 462;
constexpr int th_walk = 463;
constexpr int th_run = 464;
constexpr int th_pain = 467;
constexpr int th_die = 468;
constexpr int th_melee = 466;
constexpr int th_missile = 465;
constexpr int use = 43;
constexpr int movetype = 8;
} // namespace fld
namespace qb
{
constexpr int checkbottom = 35;
constexpr int makevectors = 2;
constexpr int tracebox = 208;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int setmodel = 4;
constexpr int setsize = 5;
} // namespace qb
} // namespace

namespace qc
{

// orig_mon_dog.qc:40
void dog_bite ()
{
	QCPP_ENTERF(5016, 2);
	float ldmg;
	int t0;
	[[maybe_unused]] glm::vec3 delta;
	// if(!self.enemy)
	if (!E(G->self)->enemy)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// ai_charge(10);
	qc::ai_charge(10.0f);
	// if(!CanDamage(self.enemy, self))
	t0 = QI(qc::CanDamage(QI(QF(E(G->self)->enemy)), G->self));
	if (!t0)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// delta = self.enemy.origin - self.origin;
	delta = E(E(G->self)->enemy)->origin - E(G->self)->origin;
	// if(!VR_MeleeBlow_Near(100, FALSE, FALSE))
	t0 = QI(qc::VR_MeleeBlow_Near(100.0f, G->cVR_OffHand, G->cVR_OffHand));
	if (!t0)
	{
		// return; // QVR: (reach, melee arc: fight.qc VR_MeleeBlow)
		QCPP_LEAVE(); return;
	}
	// ldmg = (random() + random() + random()) * 8;
	t0 = QI(qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	ldmg = QF(t0) * 8.0f;
	// T_Damage(self.enemy, self, self, ldmg);
	qc::T_Damage(QI(QF(E(G->self)->enemy)), G->self, G->self, ldmg);
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:62
void Dog_JumpTouch ()
{
	QCPP_ENTERF(5017, 3);
	float ldmg, t0;
	// if(self.health <= 0)
	if (E(G->self)->health <= 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.takedamage)
	if (E(G->other)->takedamage != 0.0f)
	{
		// if(vlen(self.velocity) > 300)
		t0 = qbi::vlen(E(G->self)->velocity) > 300.0f;
		if (QI(t0))
		{
			// ldmg = 10 + 10*random();
			t0 = 10.0f * qbi::random();
			ldmg = 10.0f + t0;
			// VR_MeleeBlow_Leap(); // QVR: (printed: vr_enemy_melee_arc_debug)
			qc::VR_MeleeBlow_Leap();
			// T_Damage(other, self, self, ldmg);
			qc::T_Damage(G->other, G->self, G->self, ldmg);
			// if(VR_Leap_BlowEnded())
			t0 = qc::VR_Leap_BlowEnded() != 0.0f;
			if (QI(t0))
			{
				// return; // a parry owns the recovery think, its death its dying (VR_Leap_BlowEnded)
				QCPP_LEAVE(); return;
			}
			// if(MG3_DemoDog_LeapHit())
			t0 = qc::MG3_DemoDog_LeapHit() != 0.0f;
			if (QI(t0))
			{
				// return; // QVR: MG3's demo dog dies on whom it lands (vr_mg3_demodog.qc)
				QCPP_LEAVE(); return;
			}
			// if(!checkbottom(self))
		}
	}
	t0 = QBUILTINF(qb::checkbottom, G->self);
	if (!QI(t0))
	{
		// if(self.flags & FL_ONGROUND)
		if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// self.touch = SUB_Null;
			QSETI(G->self, fld::touch, 355387, G->SUB_Null);
			// self.think = dog_leap1;
			QSETI(G->self, fld::think, 355389, G->dog_leap1);
			// self.nextthink = time + 0.1;
			QSETF(G->self, fld::nextthink, 355392, G->time + 0.100000001f);
		}
		// return;    // not on ground yet
		QCPP_LEAVE(); return;
	}
	// self.touch = SUB_Null;
	QSETI(G->self, fld::touch, 355395, G->SUB_Null);
	// self.think = dog_run1;
	QSETI(G->self, fld::think, 355397, G->dog_run1);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 355400, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:109
void dog_stand1 ()
{
	QCPP_ENTERF(5018, 2);
	// void() dog_stand1    =[    $stand1,    dog_stand2    ] {ai_stand();};
	QCPP_STATE(69.0f, G->dog_stand2);
	QCPP_CALL(355404, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:110
void dog_stand2 ()
{
	QCPP_ENTERF(5019, 2);
	// void() dog_stand2    =[    $stand2,    dog_stand3    ] {ai_stand();};
	QCPP_STATE(70.0f, G->dog_stand3);
	QCPP_CALL(355407, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:111
void dog_stand3 ()
{
	QCPP_ENTERF(5020, 2);
	// void() dog_stand3    =[    $stand3,    dog_stand4    ] {ai_stand();};
	QCPP_STATE(71.0f, G->dog_stand4);
	QCPP_CALL(355410, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:112
void dog_stand4 ()
{
	QCPP_ENTERF(5021, 2);
	// void() dog_stand4    =[    $stand4,    dog_stand5    ] {ai_stand();};
	QCPP_STATE(72.0f, G->dog_stand5);
	QCPP_CALL(355413, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:113
void dog_stand5 ()
{
	QCPP_ENTERF(5022, 2);
	// void() dog_stand5    =[    $stand5,    dog_stand6    ] {ai_stand();};
	QCPP_STATE(73.0f, G->dog_stand6);
	QCPP_CALL(355416, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:114
void dog_stand6 ()
{
	QCPP_ENTERF(5023, 2);
	// void() dog_stand6    =[    $stand6,    dog_stand7    ] {ai_stand();};
	QCPP_STATE(74.0f, G->dog_stand7);
	QCPP_CALL(355419, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:115
void dog_stand7 ()
{
	QCPP_ENTERF(5024, 2);
	// void() dog_stand7    =[    $stand7,    dog_stand8    ] {ai_stand();};
	QCPP_STATE(75.0f, G->dog_stand8);
	QCPP_CALL(355422, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:116
void dog_stand8 ()
{
	QCPP_ENTERF(5025, 2);
	// void() dog_stand8    =[    $stand8,    dog_stand9    ] {ai_stand();};
	QCPP_STATE(76.0f, G->dog_stand9);
	QCPP_CALL(355425, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:117
void dog_stand9 ()
{
	QCPP_ENTERF(5026, 2);
	// void() dog_stand9    =[    $stand9,    dog_stand1    ] {ai_stand();};
	QCPP_STATE(77.0f, G->dog_stand1);
	QCPP_CALL(355428, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:119
void dog_walk1 ()
{
	QCPP_ENTERF(5027, 2);
	bool t0;
	// void() dog_walk1    =[    $walk1 ,    dog_walk2    ] {
	QCPP_STATE(78.0f, G->dog_walk2);
	// if(random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "dog/idle.wav", 1, ATTN_IDLE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55571, "dog/idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// ai_walk(8);};
	qc::ai_walk(8.0f);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:123
void dog_walk2 ()
{
	QCPP_ENTERF(5028, 3);
	// void() dog_walk2    =[    $walk2 ,    dog_walk3    ] {ai_walk(8);};
	QCPP_STATE(79.0f, G->dog_walk3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(355445, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:124
void dog_walk3 ()
{
	QCPP_ENTERF(5029, 3);
	// void() dog_walk3    =[    $walk3 ,    dog_walk4    ] {ai_walk(8);};
	QCPP_STATE(80.0f, G->dog_walk4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(355449, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:125
void dog_walk4 ()
{
	QCPP_ENTERF(5030, 3);
	// void() dog_walk4    =[    $walk4 ,    dog_walk5    ] {ai_walk(8);};
	QCPP_STATE(81.0f, G->dog_walk5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(355453, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:126
void dog_walk5 ()
{
	QCPP_ENTERF(5031, 3);
	// void() dog_walk5    =[    $walk5 ,    dog_walk6    ] {ai_walk(8);};
	QCPP_STATE(82.0f, G->dog_walk6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(355457, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:127
void dog_walk6 ()
{
	QCPP_ENTERF(5032, 3);
	// void() dog_walk6    =[    $walk6 ,    dog_walk7    ] {ai_walk(8);};
	QCPP_STATE(83.0f, G->dog_walk7);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(355461, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:128
void dog_walk7 ()
{
	QCPP_ENTERF(5033, 3);
	// void() dog_walk7    =[    $walk7 ,    dog_walk8    ] {ai_walk(8);};
	QCPP_STATE(84.0f, G->dog_walk8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(355465, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:129
void dog_walk8 ()
{
	QCPP_ENTERF(5034, 3);
	// void() dog_walk8    =[    $walk8 ,    dog_walk1    ] {ai_walk(8);};
	QCPP_STATE(85.0f, G->dog_walk1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(355469, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:131
void dog_run1 ()
{
	QCPP_ENTERF(5035, 2);
	bool t0;
	// void() dog_run1        =[    $run1  ,    dog_run2    ] {
	QCPP_STATE(48.0f, G->dog_run2);
	// if(random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "dog/idle.wav", 1, ATTN_IDLE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55571, "dog/idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// ai_run(16);};
	qc::ai_run(16.0f);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:135
void dog_run2 ()
{
	QCPP_ENTERF(5036, 3);
	// void() dog_run2        =[    $run2  ,    dog_run3    ] {ai_run(32);};
	QCPP_STATE(49.0f, G->dog_run3);
	F(OFS_PARM0) = 32.0f;
	QCPP_CALL(355486, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:136
void dog_run3 ()
{
	QCPP_ENTERF(5037, 3);
	// void() dog_run3        =[    $run3  ,    dog_run4    ] {ai_run(32);};
	QCPP_STATE(50.0f, G->dog_run4);
	F(OFS_PARM0) = 32.0f;
	QCPP_CALL(355490, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:137
void dog_run4 ()
{
	QCPP_ENTERF(5038, 3);
	// void() dog_run4        =[    $run4  ,    dog_run5    ] {ai_run(20);};
	QCPP_STATE(51.0f, G->dog_run5);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(355494, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:138
void dog_run5 ()
{
	QCPP_ENTERF(5039, 3);
	// void() dog_run5        =[    $run5  ,    dog_run6    ] {ai_run(64);};
	QCPP_STATE(52.0f, G->dog_run6);
	F(OFS_PARM0) = 64.0f;
	QCPP_CALL(355498, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:139
void dog_run6 ()
{
	QCPP_ENTERF(5040, 3);
	// void() dog_run6        =[    $run6  ,    dog_run7    ] {ai_run(32);};
	QCPP_STATE(53.0f, G->dog_run7);
	F(OFS_PARM0) = 32.0f;
	QCPP_CALL(355502, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:140
void dog_run7 ()
{
	QCPP_ENTERF(5041, 3);
	// void() dog_run7        =[    $run7  ,    dog_run8    ] {ai_run(16);};
	QCPP_STATE(54.0f, G->dog_run8);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(355506, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:141
void dog_run8 ()
{
	QCPP_ENTERF(5042, 3);
	// void() dog_run8        =[    $run8  ,    dog_run9    ] {ai_run(32);};
	QCPP_STATE(55.0f, G->dog_run9);
	F(OFS_PARM0) = 32.0f;
	QCPP_CALL(355510, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:142
void dog_run9 ()
{
	QCPP_ENTERF(5043, 3);
	// void() dog_run9        =[    $run9  ,    dog_run10    ] {ai_run(32);};
	QCPP_STATE(56.0f, G->dog_run10);
	F(OFS_PARM0) = 32.0f;
	QCPP_CALL(355514, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:143
void dog_run10 ()
{
	QCPP_ENTERF(5044, 3);
	// void() dog_run10    =[    $run10  ,    dog_run11    ] {ai_run(20);};
	QCPP_STATE(57.0f, G->dog_run11);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(355518, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:144
void dog_run11 ()
{
	QCPP_ENTERF(5045, 3);
	// void() dog_run11    =[    $run11  ,    dog_run12    ] {ai_run(64);};
	QCPP_STATE(58.0f, G->dog_run12);
	F(OFS_PARM0) = 64.0f;
	QCPP_CALL(355522, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:145
void dog_run12 ()
{
	QCPP_ENTERF(5046, 3);
	// void() dog_run12    =[    $run12  ,    dog_run1    ] {ai_run(32);};
	QCPP_STATE(59.0f, G->dog_run1);
	F(OFS_PARM0) = 32.0f;
	QCPP_CALL(355526, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:147
void dog_atta1 ()
{
	QCPP_ENTERF(5047, 3);
	// void() dog_atta1    =[    $attack1,    dog_atta2    ] {ai_charge(10);};
	QCPP_STATE(0.0f, G->dog_atta2);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(355530, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:148
void dog_atta2 ()
{
	QCPP_ENTERF(5048, 3);
	// void() dog_atta2    =[    $attack2,    dog_atta3    ] {ai_charge(10);};
	QCPP_STATE(1.0f, G->dog_atta3);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(355534, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:149
void dog_atta3 ()
{
	QCPP_ENTERF(5049, 3);
	// void() dog_atta3    =[    $attack3,    dog_atta4    ] {ai_charge(10);};
	QCPP_STATE(2.0f, G->dog_atta4);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(355538, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:150
void dog_atta4 ()
{
	QCPP_ENTERF(5050, 7);
	// void() dog_atta4    =[    $attack4,    dog_atta5    ] {
	QCPP_STATE(3.0f, G->dog_atta5);
	// sound(self, CHAN_VOICE, "dog/dattack1.wav", 1, ATTN_NORM);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55568, "dog/dattack1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(355546, 5, qct::sound);
	// dog_bite();};
	QCPP_CALL(355547, 0, qct::dog_bite);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:153
void dog_atta5 ()
{
	QCPP_ENTERF(5051, 3);
	// void() dog_atta5    =[    $attack5,    dog_atta6    ] {ai_charge(10);};
	QCPP_STATE(4.0f, G->dog_atta6);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(355551, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:154
void dog_atta6 ()
{
	QCPP_ENTERF(5052, 3);
	// void() dog_atta6    =[    $attack6,    dog_atta7    ] {ai_charge(10);};
	QCPP_STATE(5.0f, G->dog_atta7);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(355555, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:155
void dog_atta7 ()
{
	QCPP_ENTERF(5053, 3);
	// void() dog_atta7    =[    $attack7,    dog_atta8    ] {ai_charge(10);};
	QCPP_STATE(6.0f, G->dog_atta8);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(355559, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:156
void dog_atta8 ()
{
	QCPP_ENTERF(5054, 3);
	// void() dog_atta8    =[    $attack8,    dog_run1    ] {ai_charge(10);};
	QCPP_STATE(7.0f, G->dog_run1);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(355563, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:158
void dog_leap1 ()
{
	QCPP_ENTERF(5055, 2);
	// void() dog_leap1    =[    $leap1,        dog_leap2    ] {ai_face();};
	QCPP_STATE(60.0f, G->dog_leap2);
	QCPP_CALL(355566, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:159
void dog_leap2 ()
{
	QCPP_ENTERF(5056, 2);
	// void() dog_leap2    =[    $leap2,        dog_leap3    ]
	QCPP_STATE(61.0f, G->dog_leap3);
	// ai_face();
	qc::ai_face();
	// self.touch = Dog_JumpTouch;
	QSETI(G->self, fld::touch, 355570, G->Dog_JumpTouch);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.origin_z = self.origin_z + 1;
	QSETF(G->self, fld::origin_z, 355576, E(G->self)->origin.z + 1.0f);
	// self.velocity = v_forward * 300 + '0 0 200';
	QSETV3(G->self, fld::velocity, 355580, (G->v_forward * 300.0f) + glm::vec3(0.0f, 0.0f, 200.0f));
	// if(self.flags & FL_ONGROUND)
	if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// self.flags = self.flags - FL_ONGROUND;
		QSETF(G->self, fld::flags, 355588, E(G->self)->flags - G->FL_ONGROUND_);
	}
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:171
void dog_leap3 ()
{
	QCPP_ENTERF(5057, 2);
	// void() dog_leap3    =[    $leap3,        dog_leap4    ] {};
	QCPP_STATE(62.0f, G->dog_leap4);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:172
void dog_leap4 ()
{
	QCPP_ENTERF(5058, 2);
	// void() dog_leap4    =[    $leap4,        dog_leap5    ] {};
	QCPP_STATE(63.0f, G->dog_leap5);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:173
void dog_leap5 ()
{
	QCPP_ENTERF(5059, 2);
	// void() dog_leap5    =[    $leap5,        dog_leap6    ] {};
	QCPP_STATE(64.0f, G->dog_leap6);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:174
void dog_leap6 ()
{
	QCPP_ENTERF(5060, 2);
	// void() dog_leap6    =[    $leap6,        dog_leap7    ] {};
	QCPP_STATE(65.0f, G->dog_leap7);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:175
void dog_leap7 ()
{
	QCPP_ENTERF(5061, 2);
	// void() dog_leap7    =[    $leap7,        dog_leap8    ] {};
	QCPP_STATE(66.0f, G->dog_leap8);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:176
void dog_leap8 ()
{
	QCPP_ENTERF(5062, 2);
	// void() dog_leap8    =[    $leap8,        dog_leap9    ] {};
	QCPP_STATE(67.0f, G->dog_leap9);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:177
void dog_leap9 ()
{
	QCPP_ENTERF(5063, 2);
	// void() dog_leap9    =[    $leap9,        dog_leap9    ] {};
	QCPP_STATE(68.0f, G->dog_leap9);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:179
void dog_pain1 ()
{
	QCPP_ENTERF(5064, 2);
	// void() dog_pain1    =[    $pain1 ,    dog_pain2    ] {};
	QCPP_STATE(26.0f, G->dog_pain2);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:180
void dog_pain2 ()
{
	QCPP_ENTERF(5065, 2);
	// void() dog_pain2    =[    $pain2 ,    dog_pain3    ] {};
	QCPP_STATE(27.0f, G->dog_pain3);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:181
void dog_pain3 ()
{
	QCPP_ENTERF(5066, 2);
	// void() dog_pain3    =[    $pain3 ,    dog_pain4    ] {};
	QCPP_STATE(28.0f, G->dog_pain4);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:182
void dog_pain4 ()
{
	QCPP_ENTERF(5067, 2);
	// void() dog_pain4    =[    $pain4 ,    dog_pain5    ] {};
	QCPP_STATE(29.0f, G->dog_pain5);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:183
void dog_pain5 ()
{
	QCPP_ENTERF(5068, 2);
	// void() dog_pain5    =[    $pain5 ,    dog_pain6    ] {};
	QCPP_STATE(30.0f, G->dog_pain6);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:184
void dog_pain6 ()
{
	QCPP_ENTERF(5069, 2);
	// void() dog_pain6    =[    $pain6 ,    dog_run1    ] {};
	QCPP_STATE(31.0f, G->dog_run1);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:186
void dog_painb1 ()
{
	QCPP_ENTERF(5070, 2);
	// void() dog_painb1    =[    $painb1 ,    dog_painb2    ] {};
	QCPP_STATE(32.0f, G->dog_painb2);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:187
void dog_painb2 ()
{
	QCPP_ENTERF(5071, 2);
	// void() dog_painb2    =[    $painb2 ,    dog_painb3    ] {};
	QCPP_STATE(33.0f, G->dog_painb3);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:188
void dog_painb3 ()
{
	QCPP_ENTERF(5072, 3);
	// void() dog_painb3    =[    $painb3 ,    dog_painb4    ] {ai_pain(4);};
	QCPP_STATE(34.0f, G->dog_painb4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(355623, 1, qct::ai_pain);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:189
void dog_painb4 ()
{
	QCPP_ENTERF(5073, 3);
	// void() dog_painb4    =[    $painb4 ,    dog_painb5    ] {ai_pain(12);};
	QCPP_STATE(35.0f, G->dog_painb5);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(355627, 1, qct::ai_pain);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:190
void dog_painb5 ()
{
	QCPP_ENTERF(5074, 3);
	// void() dog_painb5    =[    $painb5 ,    dog_painb6    ] {ai_pain(12);};
	QCPP_STATE(36.0f, G->dog_painb6);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(355631, 1, qct::ai_pain);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:191
void dog_painb6 ()
{
	QCPP_ENTERF(5075, 3);
	// void() dog_painb6    =[    $painb6 ,    dog_painb7    ] {ai_pain(2);};
	QCPP_STATE(37.0f, G->dog_painb7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(355635, 1, qct::ai_pain);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:192
void dog_painb7 ()
{
	QCPP_ENTERF(5076, 2);
	// void() dog_painb7    =[    $painb7 ,    dog_painb8    ] {};
	QCPP_STATE(38.0f, G->dog_painb8);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:193
void dog_painb8 ()
{
	QCPP_ENTERF(5077, 3);
	// void() dog_painb8    =[    $painb8 ,    dog_painb9    ] {ai_pain(4);};
	QCPP_STATE(39.0f, G->dog_painb9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(355641, 1, qct::ai_pain);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:194
void dog_painb9 ()
{
	QCPP_ENTERF(5078, 2);
	// void() dog_painb9    =[    $painb9 ,    dog_painb10    ] {};
	QCPP_STATE(40.0f, G->dog_painb10);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:195
void dog_painb10 ()
{
	QCPP_ENTERF(5079, 3);
	// void() dog_painb10    =[    $painb10 ,    dog_painb11    ] {ai_pain(10);};
	QCPP_STATE(41.0f, G->dog_painb11);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(355647, 1, qct::ai_pain);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:196
void dog_painb11 ()
{
	QCPP_ENTERF(5080, 2);
	// void() dog_painb11    =[    $painb11 ,    dog_painb12    ] {};
	QCPP_STATE(42.0f, G->dog_painb12);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:197
void dog_painb12 ()
{
	QCPP_ENTERF(5081, 2);
	// void() dog_painb12    =[    $painb12 ,    dog_painb13    ] {};
	QCPP_STATE(43.0f, G->dog_painb13);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:198
void dog_painb13 ()
{
	QCPP_ENTERF(5082, 2);
	// void() dog_painb13    =[    $painb13 ,    dog_painb14    ] {};
	QCPP_STATE(44.0f, G->dog_painb14);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:199
void dog_painb14 ()
{
	QCPP_ENTERF(5083, 2);
	// void() dog_painb14    =[    $painb14 ,    dog_painb15    ] {};
	QCPP_STATE(45.0f, G->dog_painb15);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:200
void dog_painb15 ()
{
	QCPP_ENTERF(5084, 2);
	// void() dog_painb15    =[    $painb15 ,    dog_painb16    ] {};
	QCPP_STATE(46.0f, G->dog_painb16);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:201
void dog_painb16 ()
{
	QCPP_ENTERF(5085, 2);
	// void() dog_painb16    =[    $painb16 ,    dog_run1    ] {};
	QCPP_STATE(47.0f, G->dog_run1);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:204
void dog_pain (int, float)
{
	QCPP_ENTERF(5086, 6);
	bool t0;
	// sound(self, CHAN_VOICE, "dog/dpain1.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55570, "dog/dpain1.wav"), 1.0f, G->TRUE_);
	// if(random() > 0.5)
	t0 = qbi::random() > 0.5f;
	if (t0)
	{
		// dog_pain1();
		qc::dog_pain1();
		// };
		QCPP_LEAVE(); return;
	}
	// dog_painb1();
	qc::dog_painb1();
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:213
void dog_die1 ()
{
	QCPP_ENTERF(5087, 2);
	// void() dog_die1        =[    $death1,    dog_die2    ] {};
	QCPP_STATE(8.0f, G->dog_die2);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:214
void dog_die2 ()
{
	QCPP_ENTERF(5088, 2);
	// void() dog_die2        =[    $death2,    dog_die3    ] {};
	QCPP_STATE(9.0f, G->dog_die3);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:215
void dog_die3 ()
{
	QCPP_ENTERF(5089, 2);
	// void() dog_die3        =[    $death3,    dog_die4    ] {};
	QCPP_STATE(10.0f, G->dog_die4);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:216
void dog_die4 ()
{
	QCPP_ENTERF(5090, 2);
	// void() dog_die4        =[    $death4,    dog_die5    ] {};
	QCPP_STATE(11.0f, G->dog_die5);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:217
void dog_die5 ()
{
	QCPP_ENTERF(5091, 2);
	// void() dog_die5        =[    $death5,    dog_die6    ] {};
	QCPP_STATE(12.0f, G->dog_die6);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:218
void dog_die6 ()
{
	QCPP_ENTERF(5092, 2);
	// void() dog_die6        =[    $death6,    dog_die7    ] {};
	QCPP_STATE(13.0f, G->dog_die7);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:219
void dog_die7 ()
{
	QCPP_ENTERF(5093, 2);
	// void() dog_die7        =[    $death7,    dog_die8    ] {};
	QCPP_STATE(14.0f, G->dog_die8);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:220
void dog_die8 ()
{
	QCPP_ENTERF(5094, 2);
	// void() dog_die8        =[    $death8,    dog_die9    ] {};
	QCPP_STATE(15.0f, G->dog_die9);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:221
void dog_die9 ()
{
	QCPP_ENTERF(5095, 2);
	// void() dog_die9        =[    $death9,    dog_die9    ] { monster_check_remove_corpse(); };
	QCPP_STATE(16.0f, G->dog_die9);
	QCPP_CALL(355691, 0, qct::monster_check_remove_corpse);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:223
void dog_dieb1 ()
{
	QCPP_ENTERF(5096, 2);
	// void() dog_dieb1        =[    $deathb1,    dog_dieb2    ] {};
	QCPP_STATE(17.0f, G->dog_dieb2);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:224
void dog_dieb2 ()
{
	QCPP_ENTERF(5097, 2);
	// void() dog_dieb2        =[    $deathb2,    dog_dieb3    ] {};
	QCPP_STATE(18.0f, G->dog_dieb3);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:225
void dog_dieb3 ()
{
	QCPP_ENTERF(5098, 2);
	// void() dog_dieb3        =[    $deathb3,    dog_dieb4    ] {};
	QCPP_STATE(19.0f, G->dog_dieb4);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:226
void dog_dieb4 ()
{
	QCPP_ENTERF(5099, 2);
	// void() dog_dieb4        =[    $deathb4,    dog_dieb5    ] {};
	QCPP_STATE(20.0f, G->dog_dieb5);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:227
void dog_dieb5 ()
{
	QCPP_ENTERF(5100, 2);
	// void() dog_dieb5        =[    $deathb5,    dog_dieb6    ] {};
	QCPP_STATE(21.0f, G->dog_dieb6);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:228
void dog_dieb6 ()
{
	QCPP_ENTERF(5101, 2);
	// void() dog_dieb6        =[    $deathb6,    dog_dieb7    ] {};
	QCPP_STATE(22.0f, G->dog_dieb7);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:229
void dog_dieb7 ()
{
	QCPP_ENTERF(5102, 2);
	// void() dog_dieb7        =[    $deathb7,    dog_dieb8    ] {};
	QCPP_STATE(23.0f, G->dog_dieb8);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:230
void dog_dieb8 ()
{
	QCPP_ENTERF(5103, 2);
	// void() dog_dieb8        =[    $deathb8,    dog_dieb9    ] {};
	QCPP_STATE(24.0f, G->dog_dieb9);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:231
void dog_dieb9 ()
{
	QCPP_ENTERF(5104, 2);
	// void() dog_dieb9        =[    $deathb9,    dog_dieb9    ] { monster_check_remove_corpse(); };
	QCPP_STATE(25.0f, G->dog_dieb9);
	QCPP_CALL(355710, 0, qct::monster_check_remove_corpse);
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:235
void dog_die ()
{
	QCPP_ENTERF(5105, 3);
	float t0;
	// if(self.vr_mg3_mon)
	if (E(G->self)->vr_mg3_mon != 0.0f)
	{
		// MG3_DemoDog_Die(); // QVR: MG3's demo dog: its bomb pack spills, it bursts (vr_mg3_demodog.qc)
		qc::MG3_DemoDog_Die();
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.health < -35)
	if (E(G->self)->health < -35.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53745, "player/udeath.wav"), 1.0f, G->TRUE_);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib(QSTR(53704, "progs/gib3.mdl"), E(G->self)->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib(QSTR(53704, "progs/gib3.mdl"), E(G->self)->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib(QSTR(53704, "progs/gib3.mdl"), E(G->self)->health);
		// ThrowHead ("progs/h_dog.mdl", self.health);
		qc::ThrowHead(QSTR(53707, "progs/h_dog.mdl"), E(G->self)->health);
		// return;
		QCPP_LEAVE(); return;
	}
	// sound(self, CHAN_VOICE, "dog/ddeath.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55569, "dog/ddeath.wav"), 1.0f, G->TRUE_);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 355745, 0.0f);
	// if(random() > 0.5)
	t0 = qbi::random() > 0.5f;
	if (QI(t0))
	{
		// dog_die1();
		qc::dog_die1();
		// };
		QCPP_LEAVE(); return;
	}
	// dog_dieb1();
	qc::dog_dieb1();
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_dog.qc:272
float CheckDogMelee ()
{
	QCPP_ENTERF(5106, 2);
	// if(enemy_range == RANGE_MELEE && !VR_NAV_MeleeOff()) // QVR: not at a foe on another level it can walk to
	if (G->enemy_range == G->cVR_OffHand && !qc::VR_NAV_MeleeOff())
	{
		// self.attack_state = AS_MELEE;
		QSETF(G->self, fld::attack_state, 355760, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// return FALSE;
	return QRET(0.0f);
}

// orig_mon_dog.qc:288
float CheckDogJump ()
{
	QCPP_ENTERF(5107, 14);
	float d, t1, t2;
	glm::vec3 dist;
	// if(self.origin_z + self.mins_z > self.enemy.origin_z + self.enemy.mins_z
	t1 = E(G->self)->origin.z + E(G->self)->mins.z;
	t2 = E(E(G->self)->enemy)->origin.z + E(E(G->self)->enemy)->mins.z;
	// + 0.75 * self.enemy.size_z)
	if (t1 > (t2 + (0.75f * E(E(G->self)->enemy)->size.z)))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(self.origin_z + self.maxs_z < self.enemy.origin_z + self.enemy.mins_z
	t1 = E(G->self)->origin.z + E(G->self)->maxs.z;
	t2 = E(E(G->self)->enemy)->origin.z + E(E(G->self)->enemy)->mins.z;
	// + 0.25 * self.enemy.size_z)
	if (t1 < (t2 + (0.25f * E(E(G->self)->enemy)->size.z)))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// dist = self.enemy.origin - self.origin;
	dist = E(E(G->self)->enemy)->origin - E(G->self)->origin;
	// dist_z = 0;
	dist.z = 0.0f;
	// d = vlen(dist);
	d = qbi::vlen(dist);
	// if(d < 80)
	if (d < 80.0f)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(d > 150)
	if (d > 150.0f)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(cvar_hget(cvarh_vr_nav))
	t1 = qbi::cvar_hget(G->cvarh_vr_nav) != 0.0f;
	if (QI(t1))
	{
		// tracebox(self.origin, self.mins, self.maxs, self.enemy.origin, TRUE, self); // (nomonsters)
		QBUILTIN(qb::tracebox, E(G->self)->origin, E(G->self)->mins, E(G->self)->maxs, E(E(G->self)->enemy)->origin, G->TRUE_, G->self);
		// if(trace_fraction < 1 || trace_startsolid)
		if ((G->trace_fraction < 1.0f) || G->trace_startsolid)
		{
			// return FALSE;
			return QRET(0.0f);
		}
		// return TRUE;
	}
	return QRET(G->TRUE_);
}

// orig_mon_dog.qc:324
float DogCheckAttack ()
{
	QCPP_ENTERF(5108, 1);
	float t0;
	// if(CheckDogMelee ())
	t0 = qc::CheckDogMelee() != 0.0f;
	if (QI(t0))
	{
		// self.attack_state = AS_MELEE;
		QSETF(G->self, fld::attack_state, 355828, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// if(CheckDogJump ())
	t0 = qc::CheckDogJump() != 0.0f;
	if (QI(t0))
	{
		// self.attack_state = AS_MISSILE;
		QSETF(G->self, fld::attack_state, 355834, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// return FALSE;
	return QRET(0.0f);
}

/*QUAKED monster_dog (1 0 0) (-32 -32 -24) (32 32 40) Ambush

*/
// orig_mon_dog.qc:348
void monster_dog ()
{
	QCPP_ENTERF(5109, 1);
	float t1 = F(86274); // (read before written on a path: the VM's slot)
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// precache_model("progs/h_dog.mdl");
	QBUILTIN(qb::precache_model, QSTR(53707, "progs/h_dog.mdl"));
	// precache_model("progs/dog.mdl");
	QBUILTIN(qb::precache_model, QSTR(55469, "progs/dog.mdl"));
	// precache_sound("dog/dattack1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55568, "dog/dattack1.wav"));
	// precache_sound("dog/ddeath.wav");
	QBUILTIN(qb::precache_sound, QSTR(55569, "dog/ddeath.wav"));
	// precache_sound("dog/dpain1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55570, "dog/dpain1.wav"));
	// precache_sound("dog/dsight.wav");
	QBUILTIN(qb::precache_sound, QSTR(53637, "dog/dsight.wav"));
	// precache_sound("dog/idle.wav");
	QBUILTIN(qb::precache_sound, QSTR(55571, "dog/idle.wav"));
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)) && !self.cnt) {
	t0 = !qc::VR_OtherFlags();
	if (QI(t0))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->FL_FORCEGRABBABLE_);
	}
	if ((t0 && t1) && !E(G->self)->cnt)
	{
		// self.cnt = -1;
		QSETF(G->self, fld::cnt, 355872, -1.0f);
	}
	// self.health = 25;
	QSETF(G->self, fld::health, 355874, 25.0f);
	// self.th_stand = dog_stand1;
	QSETI(G->self, fld::th_stand, 355876, G->dog_stand1);
	// self.th_walk = dog_walk1;
	QSETI(G->self, fld::th_walk, 355878, G->dog_walk1);
	// self.th_run = dog_run1;
	QSETI(G->self, fld::th_run, 355880, G->dog_run1);
	// self.th_pain = dog_pain;
	QSETI(G->self, fld::th_pain, 355882, G->dog_pain);
	// self.th_die = dog_die;
	QSETI(G->self, fld::th_die, 355884, G->dog_die);
	// self.th_melee = dog_atta1;
	QSETI(G->self, fld::th_melee, 355886, G->dog_atta1);
	// self.th_missile = dog_leap1;
	QSETI(G->self, fld::th_missile, 355888, G->dog_leap1);
	// monster_add_to_counter();
	qc::monster_add_to_counter();
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)))
	if (!qc::VR_OtherFlags() && (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_))
	{
		// self.use = dog_start;
		QSETI(G->self, fld::use, 355898, G->dog_start);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.solid = SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 355901, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 355903, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/dog.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55469, "progs/dog.mdl"));
	// setsize(self, '-12 -12 -24', '12 12 16');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-12.0f, -12.0f, -24.0f), glm::vec3(12.0f, 12.0f, 16.0f));
	// VR_Knockdown_SetupOwn(cvarh_vr_knockdown_chance_dog, $painb9, dog_painb9); // VR: knocked down (vr_knockdown.qc): rolled over: painb9 on rises
	qc::VR_Knockdown_SetupOwn(G->cvarh_vr_knockdown_chance_dog, 40.0f, G->dog_painb9);
	// walkmonster_start();
	qc::walkmonster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void dog_bite ()
{
	float *const qg = qcvm->globals;
	qc::dog_bite ();
	QCPP_DONEG();
}
void Dog_JumpTouch ()
{
	float *const qg = qcvm->globals;
	qc::Dog_JumpTouch ();
	QCPP_DONEG();
}
void dog_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::dog_stand1 ();
	QCPP_DONEG();
}
void dog_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::dog_stand2 ();
	QCPP_DONEG();
}
void dog_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::dog_stand3 ();
	QCPP_DONEG();
}
void dog_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::dog_stand4 ();
	QCPP_DONEG();
}
void dog_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::dog_stand5 ();
	QCPP_DONEG();
}
void dog_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::dog_stand6 ();
	QCPP_DONEG();
}
void dog_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::dog_stand7 ();
	QCPP_DONEG();
}
void dog_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::dog_stand8 ();
	QCPP_DONEG();
}
void dog_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::dog_stand9 ();
	QCPP_DONEG();
}
void dog_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::dog_walk1 ();
	QCPP_DONEG();
}
void dog_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::dog_walk2 ();
	QCPP_DONEG();
}
void dog_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::dog_walk3 ();
	QCPP_DONEG();
}
void dog_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::dog_walk4 ();
	QCPP_DONEG();
}
void dog_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::dog_walk5 ();
	QCPP_DONEG();
}
void dog_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::dog_walk6 ();
	QCPP_DONEG();
}
void dog_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::dog_walk7 ();
	QCPP_DONEG();
}
void dog_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::dog_walk8 ();
	QCPP_DONEG();
}
void dog_run1 ()
{
	float *const qg = qcvm->globals;
	qc::dog_run1 ();
	QCPP_DONEG();
}
void dog_run2 ()
{
	float *const qg = qcvm->globals;
	qc::dog_run2 ();
	QCPP_DONEG();
}
void dog_run3 ()
{
	float *const qg = qcvm->globals;
	qc::dog_run3 ();
	QCPP_DONEG();
}
void dog_run4 ()
{
	float *const qg = qcvm->globals;
	qc::dog_run4 ();
	QCPP_DONEG();
}
void dog_run5 ()
{
	float *const qg = qcvm->globals;
	qc::dog_run5 ();
	QCPP_DONEG();
}
void dog_run6 ()
{
	float *const qg = qcvm->globals;
	qc::dog_run6 ();
	QCPP_DONEG();
}
void dog_run7 ()
{
	float *const qg = qcvm->globals;
	qc::dog_run7 ();
	QCPP_DONEG();
}
void dog_run8 ()
{
	float *const qg = qcvm->globals;
	qc::dog_run8 ();
	QCPP_DONEG();
}
void dog_run9 ()
{
	float *const qg = qcvm->globals;
	qc::dog_run9 ();
	QCPP_DONEG();
}
void dog_run10 ()
{
	float *const qg = qcvm->globals;
	qc::dog_run10 ();
	QCPP_DONEG();
}
void dog_run11 ()
{
	float *const qg = qcvm->globals;
	qc::dog_run11 ();
	QCPP_DONEG();
}
void dog_run12 ()
{
	float *const qg = qcvm->globals;
	qc::dog_run12 ();
	QCPP_DONEG();
}
void dog_atta1 ()
{
	float *const qg = qcvm->globals;
	qc::dog_atta1 ();
	QCPP_DONEG();
}
void dog_atta2 ()
{
	float *const qg = qcvm->globals;
	qc::dog_atta2 ();
	QCPP_DONEG();
}
void dog_atta3 ()
{
	float *const qg = qcvm->globals;
	qc::dog_atta3 ();
	QCPP_DONEG();
}
void dog_atta4 ()
{
	float *const qg = qcvm->globals;
	qc::dog_atta4 ();
	QCPP_DONEG();
}
void dog_atta5 ()
{
	float *const qg = qcvm->globals;
	qc::dog_atta5 ();
	QCPP_DONEG();
}
void dog_atta6 ()
{
	float *const qg = qcvm->globals;
	qc::dog_atta6 ();
	QCPP_DONEG();
}
void dog_atta7 ()
{
	float *const qg = qcvm->globals;
	qc::dog_atta7 ();
	QCPP_DONEG();
}
void dog_atta8 ()
{
	float *const qg = qcvm->globals;
	qc::dog_atta8 ();
	QCPP_DONEG();
}
void dog_leap1 ()
{
	float *const qg = qcvm->globals;
	qc::dog_leap1 ();
	QCPP_DONEG();
}
void dog_leap2 ()
{
	float *const qg = qcvm->globals;
	qc::dog_leap2 ();
	QCPP_DONEG();
}
void dog_leap3 ()
{
	float *const qg = qcvm->globals;
	qc::dog_leap3 ();
	QCPP_DONEG();
}
void dog_leap4 ()
{
	float *const qg = qcvm->globals;
	qc::dog_leap4 ();
	QCPP_DONEG();
}
void dog_leap5 ()
{
	float *const qg = qcvm->globals;
	qc::dog_leap5 ();
	QCPP_DONEG();
}
void dog_leap6 ()
{
	float *const qg = qcvm->globals;
	qc::dog_leap6 ();
	QCPP_DONEG();
}
void dog_leap7 ()
{
	float *const qg = qcvm->globals;
	qc::dog_leap7 ();
	QCPP_DONEG();
}
void dog_leap8 ()
{
	float *const qg = qcvm->globals;
	qc::dog_leap8 ();
	QCPP_DONEG();
}
void dog_leap9 ()
{
	float *const qg = qcvm->globals;
	qc::dog_leap9 ();
	QCPP_DONEG();
}
void dog_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::dog_pain1 ();
	QCPP_DONEG();
}
void dog_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::dog_pain2 ();
	QCPP_DONEG();
}
void dog_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::dog_pain3 ();
	QCPP_DONEG();
}
void dog_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::dog_pain4 ();
	QCPP_DONEG();
}
void dog_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::dog_pain5 ();
	QCPP_DONEG();
}
void dog_pain6 ()
{
	float *const qg = qcvm->globals;
	qc::dog_pain6 ();
	QCPP_DONEG();
}
void dog_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::dog_painb1 ();
	QCPP_DONEG();
}
void dog_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::dog_painb2 ();
	QCPP_DONEG();
}
void dog_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::dog_painb3 ();
	QCPP_DONEG();
}
void dog_painb4 ()
{
	float *const qg = qcvm->globals;
	qc::dog_painb4 ();
	QCPP_DONEG();
}
void dog_painb5 ()
{
	float *const qg = qcvm->globals;
	qc::dog_painb5 ();
	QCPP_DONEG();
}
void dog_painb6 ()
{
	float *const qg = qcvm->globals;
	qc::dog_painb6 ();
	QCPP_DONEG();
}
void dog_painb7 ()
{
	float *const qg = qcvm->globals;
	qc::dog_painb7 ();
	QCPP_DONEG();
}
void dog_painb8 ()
{
	float *const qg = qcvm->globals;
	qc::dog_painb8 ();
	QCPP_DONEG();
}
void dog_painb9 ()
{
	float *const qg = qcvm->globals;
	qc::dog_painb9 ();
	QCPP_DONEG();
}
void dog_painb10 ()
{
	float *const qg = qcvm->globals;
	qc::dog_painb10 ();
	QCPP_DONEG();
}
void dog_painb11 ()
{
	float *const qg = qcvm->globals;
	qc::dog_painb11 ();
	QCPP_DONEG();
}
void dog_painb12 ()
{
	float *const qg = qcvm->globals;
	qc::dog_painb12 ();
	QCPP_DONEG();
}
void dog_painb13 ()
{
	float *const qg = qcvm->globals;
	qc::dog_painb13 ();
	QCPP_DONEG();
}
void dog_painb14 ()
{
	float *const qg = qcvm->globals;
	qc::dog_painb14 ();
	QCPP_DONEG();
}
void dog_painb15 ()
{
	float *const qg = qcvm->globals;
	qc::dog_painb15 ();
	QCPP_DONEG();
}
void dog_painb16 ()
{
	float *const qg = qcvm->globals;
	qc::dog_painb16 ();
	QCPP_DONEG();
}
void dog_pain ()
{
	float *const qg = qcvm->globals;
	qc::dog_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void dog_die1 ()
{
	float *const qg = qcvm->globals;
	qc::dog_die1 ();
	QCPP_DONEG();
}
void dog_die2 ()
{
	float *const qg = qcvm->globals;
	qc::dog_die2 ();
	QCPP_DONEG();
}
void dog_die3 ()
{
	float *const qg = qcvm->globals;
	qc::dog_die3 ();
	QCPP_DONEG();
}
void dog_die4 ()
{
	float *const qg = qcvm->globals;
	qc::dog_die4 ();
	QCPP_DONEG();
}
void dog_die5 ()
{
	float *const qg = qcvm->globals;
	qc::dog_die5 ();
	QCPP_DONEG();
}
void dog_die6 ()
{
	float *const qg = qcvm->globals;
	qc::dog_die6 ();
	QCPP_DONEG();
}
void dog_die7 ()
{
	float *const qg = qcvm->globals;
	qc::dog_die7 ();
	QCPP_DONEG();
}
void dog_die8 ()
{
	float *const qg = qcvm->globals;
	qc::dog_die8 ();
	QCPP_DONEG();
}
void dog_die9 ()
{
	float *const qg = qcvm->globals;
	qc::dog_die9 ();
	QCPP_DONEG();
}
void dog_dieb1 ()
{
	float *const qg = qcvm->globals;
	qc::dog_dieb1 ();
	QCPP_DONEG();
}
void dog_dieb2 ()
{
	float *const qg = qcvm->globals;
	qc::dog_dieb2 ();
	QCPP_DONEG();
}
void dog_dieb3 ()
{
	float *const qg = qcvm->globals;
	qc::dog_dieb3 ();
	QCPP_DONEG();
}
void dog_dieb4 ()
{
	float *const qg = qcvm->globals;
	qc::dog_dieb4 ();
	QCPP_DONEG();
}
void dog_dieb5 ()
{
	float *const qg = qcvm->globals;
	qc::dog_dieb5 ();
	QCPP_DONEG();
}
void dog_dieb6 ()
{
	float *const qg = qcvm->globals;
	qc::dog_dieb6 ();
	QCPP_DONEG();
}
void dog_dieb7 ()
{
	float *const qg = qcvm->globals;
	qc::dog_dieb7 ();
	QCPP_DONEG();
}
void dog_dieb8 ()
{
	float *const qg = qcvm->globals;
	qc::dog_dieb8 ();
	QCPP_DONEG();
}
void dog_dieb9 ()
{
	float *const qg = qcvm->globals;
	qc::dog_dieb9 ();
	QCPP_DONEG();
}
void dog_die ()
{
	float *const qg = qcvm->globals;
	qc::dog_die ();
	QCPP_DONEG();
}
void CheckDogMelee ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::CheckDogMelee ();
}
void CheckDogJump ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::CheckDogJump ();
}
void DogCheckAttack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::DogCheckAttack ();
}
void monster_dog ()
{
	float *const qg = qcvm->globals;
	qc::monster_dog ();
	QCPP_DONEG();
}
} // namespace qct
