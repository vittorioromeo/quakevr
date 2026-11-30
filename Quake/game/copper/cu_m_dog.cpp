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
constexpr int checkbottom = 35;
constexpr int makevectors = 2;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// copper/cu_m_dog.qc:44
void cu_dog_bite ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_bite, 2);
	int t0;
	glm::vec3 cu_delta;
	// if (!self.enemy)
	if (!E(G->self)->enemy)
	{
		// return;
		return;
	}
	// cu_ai_charge(10);
	qc::cu_ai_charge(10.0f);
	// if (self.deadflag) return;
	if (E(G->self)->deadflag != 0.0f)
	{
		return;
	}
	// if (!cu_CanDamage (self.enemy, self.origin))
	t0 = QI(qc::cu_CanDamage(QI(E(G->self)->enemy.bits ()), E(G->self)->origin));
	if (!t0)
	{
		// return;
		return;
	}
	// cu_delta = self.enemy.origin - self.origin;
	cu_delta = E(E(G->self)->enemy)->origin - E(G->self)->origin;
	// if (vlen(cu_delta) > 100)
	t0 = QI(qbi::vlen(cu_delta) > 100.0f);
	if (t0)
	{
		// return;
		return;
	}
	// cu_T_Damage(self.enemy, self, self, 8 + random() * 8, cu_DMGTYPE_MELEE);
	t0 = QI(qbi::random() * 8.0f);
	qc::cu_T_Damage(QI(E(G->self)->enemy.bits ()), G->self.ofs (), G->self.ofs (), 8.0f + QF(t0), G->FL_CLIENT_);
	// }
}

// copper/cu_m_dog.qc:65
void cu_Dog_JumpTouchGround ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Dog_JumpTouchGround, 2);
	const Ent self = game::self ();
	float t0;
	// if (!checkbottom(self))
	t0 = QBUILTINF(qb::checkbottom, G->self);
	if (!QI(t0))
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
	const FnFrame frame (fnum::cu_Dog_JumpTouch, 3);
	float t0, t1;
	// if (self.health <= 0)
	if (E(G->self)->health <= 0.0f)
	{
		// return;
		return;
	}
	// if (other.classname != "monster_dog" && // pack dogs whose bboxes brush each other during leaps wind up killing each other
	// other.takedamage)
	t1 = E(G->other)->takedamage;
	if (QCPP_SNE(E(G->other)->classname, QSTR(53519, "monster_dog")) && t1)
	{
		// if ( vlen(self.velocity) > 300 )
		t0 = qbi::vlen(E(G->self)->velocity) > 300.0f;
		if (QI(t0))
		{
			// if (other.classname != "player" || time > self.cu_touch_time) // fix for landing on the player's head
			t0 = QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"));
			if (!QI(t0))
			{
				t1 = G->time > E(G->self)->cu_touch_time;
			}
			if (t0 || t1)
			{
				// if (other.classname == "player")
				if (QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player")))
				{
					// self.cu_touch_time = time + 0.2;
					game::self ().set (&qfields::cu_touch_time, G->time + 0.200000003f);
				}
				// cu_T_Damage(other, self, self, 10 + 10*random(), cu_DMGTYPE_MELEE);
				t0 = 10.0f * qbi::random();
				qc::cu_T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), 10.0f + t0, G->FL_CLIENT_);
			}
			// cu_Dog_JumpTouchGround();
		}
	}
	qc::cu_Dog_JumpTouchGround();
	// }
}

// copper/cu_m_dog.qc:106
void cu_dog_airthink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_airthink, 8);
	int t0, t1;
	// self.think = cu_dog_airthink;
	game::self ().set (&qfields::think, G->cu_dog_airthink);
	// self.nextthink = time + 0.1;
	t1 = QCPP_ADDRESS(G->self, fld::nextthink, 819882);
	QCPP_STOREP(t1, QI(G->time + 0.100000001f));
	// if (time >= self.cu_lifetime_finished)
	if (G->time >= E(G->self)->cu_lifetime_finished)
	{
		// cu_dog_leap1();
		qc::cu_dog_leap1();
		// return;
		return;
	}
	// if (self.origin == self.oldorigin && self.flags & cu_FL_ONGROUND)
	t0 = QI(qveq(E(G->self)->origin, E(G->self)->oldorigin));
	if (t0)
	{
		t1 = QI((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_));
	}
	if (QF(t0) && QF(t1))
	{
		// cu_dog_run1();
		qc::cu_dog_run1();
		// return;
		return;
	}
	// self.oldorigin = self.origin;
	game::self ().set (&qfields::oldorigin, E(G->self)->origin);
	// }
}

// copper/cu_m_dog.qc:125
void cu_dog_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_stand1, 2);
	// void() cu_dog_stand1 =[ $stand1, cu_dog_stand2 ] {cu_ai_stand();}
	QCPP_STATE(69.0f, G->cu_dog_stand2);
	QCPP_CALL(819904, 0, qct::cu_ai_stand);
}

// copper/cu_m_dog.qc:126
void cu_dog_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_stand2, 2);
	// void() cu_dog_stand2 =[ $stand2, cu_dog_stand3 ] {cu_ai_stand();}
	QCPP_STATE(70.0f, G->cu_dog_stand3);
	QCPP_CALL(819907, 0, qct::cu_ai_stand);
}

// copper/cu_m_dog.qc:127
void cu_dog_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_stand3, 2);
	// void() cu_dog_stand3 =[ $stand3, cu_dog_stand4 ] {cu_ai_stand();}
	QCPP_STATE(71.0f, G->cu_dog_stand4);
	QCPP_CALL(819910, 0, qct::cu_ai_stand);
}

// copper/cu_m_dog.qc:128
void cu_dog_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_stand4, 2);
	// void() cu_dog_stand4 =[ $stand4, cu_dog_stand5 ] {cu_ai_stand();}
	QCPP_STATE(72.0f, G->cu_dog_stand5);
	QCPP_CALL(819913, 0, qct::cu_ai_stand);
}

// copper/cu_m_dog.qc:129
void cu_dog_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_stand5, 2);
	// void() cu_dog_stand5 =[ $stand5, cu_dog_stand6 ] {cu_ai_stand();}
	QCPP_STATE(73.0f, G->cu_dog_stand6);
	QCPP_CALL(819916, 0, qct::cu_ai_stand);
}

// copper/cu_m_dog.qc:130
void cu_dog_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_stand6, 2);
	// void() cu_dog_stand6 =[ $stand6, cu_dog_stand7 ] {cu_ai_stand();}
	QCPP_STATE(74.0f, G->cu_dog_stand7);
	QCPP_CALL(819919, 0, qct::cu_ai_stand);
}

// copper/cu_m_dog.qc:131
void cu_dog_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_stand7, 2);
	// void() cu_dog_stand7 =[ $stand7, cu_dog_stand8 ] {cu_ai_stand();}
	QCPP_STATE(75.0f, G->cu_dog_stand8);
	QCPP_CALL(819922, 0, qct::cu_ai_stand);
}

// copper/cu_m_dog.qc:132
void cu_dog_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_stand8, 2);
	// void() cu_dog_stand8 =[ $stand8, cu_dog_stand9 ] {cu_ai_stand();}
	QCPP_STATE(76.0f, G->cu_dog_stand9);
	QCPP_CALL(819925, 0, qct::cu_ai_stand);
}

// copper/cu_m_dog.qc:133
void cu_dog_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_stand9, 2);
	// void() cu_dog_stand9 =[ $stand9, cu_dog_stand1 ] {cu_ai_stand();}
	QCPP_STATE(77.0f, G->cu_dog_stand1);
	QCPP_CALL(819928, 0, qct::cu_ai_stand);
}

// copper/cu_m_dog.qc:135
void cu_dog_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_walk1, 2);
	bool t0;
	// void() cu_dog_walk1 =[ $walk1 , cu_dog_walk2 ] {
	QCPP_STATE(78.0f, G->cu_dog_walk2);
	// if (random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// sound (self, cu_CHAN_VOICE, "dog/idle.wav", 1, cu_ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55571, "dog/idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// cu_ai_walk(8);}
	qc::cu_ai_walk(8.0f);
}

// copper/cu_m_dog.qc:139
void cu_dog_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_walk2, 3);
	// void() cu_dog_walk2 =[ $walk2 , cu_dog_walk3 ] {cu_ai_walk(8);}
	QCPP_STATE(79.0f, G->cu_dog_walk3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819945, 1, qct::cu_ai_walk);
}

// copper/cu_m_dog.qc:140
void cu_dog_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_walk3, 3);
	// void() cu_dog_walk3 =[ $walk3 , cu_dog_walk4 ] {cu_ai_walk(8);}
	QCPP_STATE(80.0f, G->cu_dog_walk4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819949, 1, qct::cu_ai_walk);
}

// copper/cu_m_dog.qc:141
void cu_dog_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_walk4, 3);
	// void() cu_dog_walk4 =[ $walk4 , cu_dog_walk5 ] {cu_ai_walk(8);}
	QCPP_STATE(81.0f, G->cu_dog_walk5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819953, 1, qct::cu_ai_walk);
}

// copper/cu_m_dog.qc:142
void cu_dog_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_walk5, 3);
	// void() cu_dog_walk5 =[ $walk5 , cu_dog_walk6 ] {cu_ai_walk(8);}
	QCPP_STATE(82.0f, G->cu_dog_walk6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819957, 1, qct::cu_ai_walk);
}

// copper/cu_m_dog.qc:143
void cu_dog_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_walk6, 3);
	// void() cu_dog_walk6 =[ $walk6 , cu_dog_walk7 ] {cu_ai_walk(8);}
	QCPP_STATE(83.0f, G->cu_dog_walk7);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819961, 1, qct::cu_ai_walk);
}

// copper/cu_m_dog.qc:144
void cu_dog_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_walk7, 3);
	// void() cu_dog_walk7 =[ $walk7 , cu_dog_walk8 ] {cu_ai_walk(8);}
	QCPP_STATE(84.0f, G->cu_dog_walk8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819965, 1, qct::cu_ai_walk);
}

// copper/cu_m_dog.qc:145
void cu_dog_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_walk8, 3);
	// void() cu_dog_walk8 =[ $walk8 , cu_dog_walk1 ] {cu_ai_walk(8);}
	QCPP_STATE(85.0f, G->cu_dog_walk1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(819969, 1, qct::cu_ai_walk);
}

// copper/cu_m_dog.qc:147
void cu_dog_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_run1, 2);
	// void() cu_dog_run1  =[ $run1  , cu_dog_run2 ] {cu_nmfast();cu_ai_run(16);
	QCPP_STATE(48.0f, G->cu_dog_run2);
	qc::cu_nmfast();
	qc::cu_ai_run(16.0f);
	// if (random() < 0.2 && time > self.cu_show_hostile)
	if (qbi::random() < 0.200000003f && G->time > E(G->self)->cu_show_hostile)
	{
		// sound (self, cu_CHAN_VOICE, "dog/idle.wav", 1, cu_ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55571, "dog/idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// }
}

// copper/cu_m_dog.qc:151
void cu_dog_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_run2, 2);
	// void() cu_dog_run2  =[ $run2  , cu_dog_run3 ] {cu_nmfast();cu_ai_run(32);}
	QCPP_STATE(49.0f, G->cu_dog_run3);
	QCPP_CALL(819990, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 32.0f;
	QCPP_CALL(819992, 1, qct::cu_ai_run);
}

// copper/cu_m_dog.qc:152
void cu_dog_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_run3, 2);
	// void() cu_dog_run3  =[ $run3  , cu_dog_run4 ] {cu_nmfast();cu_ai_run(32);}
	QCPP_STATE(50.0f, G->cu_dog_run4);
	QCPP_CALL(819995, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 32.0f;
	QCPP_CALL(819997, 1, qct::cu_ai_run);
}

// copper/cu_m_dog.qc:153
void cu_dog_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_run4, 2);
	// void() cu_dog_run4  =[ $run4  , cu_dog_run5 ] {cu_nmfast();cu_ai_run(20);}
	QCPP_STATE(51.0f, G->cu_dog_run5);
	QCPP_CALL(820000, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(820002, 1, qct::cu_ai_run);
}

// copper/cu_m_dog.qc:154
void cu_dog_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_run5, 2);
	// void() cu_dog_run5  =[ $run5  , cu_dog_run6 ] {cu_nmfast();cu_ai_run(64);}
	QCPP_STATE(52.0f, G->cu_dog_run6);
	QCPP_CALL(820005, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 64.0f;
	QCPP_CALL(820007, 1, qct::cu_ai_run);
}

// copper/cu_m_dog.qc:155
void cu_dog_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_run6, 2);
	// void() cu_dog_run6  =[ $run6  , cu_dog_run7 ] {cu_nmfast();cu_ai_run(32);}
	QCPP_STATE(53.0f, G->cu_dog_run7);
	QCPP_CALL(820010, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 32.0f;
	QCPP_CALL(820012, 1, qct::cu_ai_run);
}

// copper/cu_m_dog.qc:156
void cu_dog_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_run7, 2);
	// void() cu_dog_run7  =[ $run7  , cu_dog_run8 ] {cu_nmfast();cu_ai_run(16);}
	QCPP_STATE(54.0f, G->cu_dog_run8);
	QCPP_CALL(820015, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(820017, 1, qct::cu_ai_run);
}

// copper/cu_m_dog.qc:157
void cu_dog_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_run8, 2);
	// void() cu_dog_run8  =[ $run8  , cu_dog_run9 ] {cu_nmfast();cu_ai_run(32);}
	QCPP_STATE(55.0f, G->cu_dog_run9);
	QCPP_CALL(820020, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 32.0f;
	QCPP_CALL(820022, 1, qct::cu_ai_run);
}

// copper/cu_m_dog.qc:158
void cu_dog_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_run9, 2);
	// void() cu_dog_run9  =[ $run9  , cu_dog_run10 ] {cu_nmfast();cu_ai_run(32);}
	QCPP_STATE(56.0f, G->cu_dog_run10);
	QCPP_CALL(820025, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 32.0f;
	QCPP_CALL(820027, 1, qct::cu_ai_run);
}

// copper/cu_m_dog.qc:159
void cu_dog_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_run10, 2);
	// void() cu_dog_run10 =[ $run10  , cu_dog_run11 ] {cu_nmfast();cu_ai_run(20);}
	QCPP_STATE(57.0f, G->cu_dog_run11);
	QCPP_CALL(820030, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(820032, 1, qct::cu_ai_run);
}

// copper/cu_m_dog.qc:160
void cu_dog_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_run11, 2);
	// void() cu_dog_run11 =[ $run11  , cu_dog_run12 ] {cu_nmfast();cu_ai_run(64);}
	QCPP_STATE(58.0f, G->cu_dog_run12);
	QCPP_CALL(820035, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 64.0f;
	QCPP_CALL(820037, 1, qct::cu_ai_run);
}

// copper/cu_m_dog.qc:161
void cu_dog_run12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_run12, 2);
	// void() cu_dog_run12 =[ $run12  , cu_dog_run1 ] {cu_nmfast();cu_ai_run(32);}
	QCPP_STATE(59.0f, G->cu_dog_run1);
	QCPP_CALL(820040, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 32.0f;
	QCPP_CALL(820042, 1, qct::cu_ai_run);
}

// copper/cu_m_dog.qc:163
void cu_dog_atta1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_atta1, 2);
	// void() cu_dog_atta1 =[ $attack1, cu_dog_atta2 ] {cu_nmfast();cu_ai_charge(10);}
	QCPP_STATE(0.0f, G->cu_dog_atta2);
	QCPP_CALL(820045, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(820047, 1, qct::cu_ai_charge);
}

// copper/cu_m_dog.qc:164
void cu_dog_atta2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_atta2, 2);
	// void() cu_dog_atta2 =[ $attack2, cu_dog_atta3 ] {cu_nmfast();cu_ai_charge(10);}
	QCPP_STATE(1.0f, G->cu_dog_atta3);
	QCPP_CALL(820050, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(820052, 1, qct::cu_ai_charge);
}

// copper/cu_m_dog.qc:165
void cu_dog_atta3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_atta3, 2);
	// void() cu_dog_atta3 =[ $attack3, cu_dog_atta4 ] {cu_nmfast();cu_ai_charge(10);}
	QCPP_STATE(2.0f, G->cu_dog_atta4);
	QCPP_CALL(820055, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(820057, 1, qct::cu_ai_charge);
}

// copper/cu_m_dog.qc:166
void cu_dog_atta4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_atta4, 2);
	// void() cu_dog_atta4 =[ $attack4, cu_dog_atta5 ] {cu_nmfast();
	QCPP_STATE(3.0f, G->cu_dog_atta5);
	QCPP_CALL(820060, 0, qct::cu_nmfast);
	// sound (self, cu_CHAN_VOICE, "dog/dattack1.wav", 1, cu_ATTN_NORM);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55568, "dog/dattack1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(820066, 5, qct::sound);
	// cu_dog_bite();}
	QCPP_CALL(820067, 0, qct::cu_dog_bite);
}

// copper/cu_m_dog.qc:169
void cu_dog_atta5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_atta5, 2);
	// void() cu_dog_atta5 =[ $attack5, cu_dog_atta6 ] {cu_nmfast();cu_ai_charge(10);}
	QCPP_STATE(4.0f, G->cu_dog_atta6);
	QCPP_CALL(820070, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(820072, 1, qct::cu_ai_charge);
}

// copper/cu_m_dog.qc:170
void cu_dog_atta6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_atta6, 2);
	// void() cu_dog_atta6 =[ $attack6, cu_dog_atta7 ] {cu_nmfast();cu_ai_charge(10);}
	QCPP_STATE(5.0f, G->cu_dog_atta7);
	QCPP_CALL(820075, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(820077, 1, qct::cu_ai_charge);
}

// copper/cu_m_dog.qc:171
void cu_dog_atta7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_atta7, 2);
	// void() cu_dog_atta7 =[ $attack7, cu_dog_atta8 ] {cu_nmfast();cu_ai_charge(10);}
	QCPP_STATE(6.0f, G->cu_dog_atta8);
	QCPP_CALL(820080, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(820082, 1, qct::cu_ai_charge);
}

// copper/cu_m_dog.qc:172
void cu_dog_atta8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_atta8, 2);
	// void() cu_dog_atta8 =[ $attack8, cu_dog_run1 ] {cu_nmfast();cu_ai_charge(10);}
	QCPP_STATE(7.0f, G->cu_dog_run1);
	QCPP_CALL(820085, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(820087, 1, qct::cu_ai_charge);
}

// copper/cu_m_dog.qc:174
void cu_dog_leap1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_leap1, 2);
	// void() cu_dog_leap1 =[ $leap1,  cu_dog_leap2 ] {cu_nmfast();cu_ai_face();}
	QCPP_STATE(60.0f, G->cu_dog_leap2);
	QCPP_CALL(820090, 0, qct::cu_nmfast);
	QCPP_CALL(820091, 0, qct::cu_ai_face);
}

// copper/cu_m_dog.qc:175
void cu_dog_leap2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_leap2, 2);
	const Ent self = game::self ();
	float t0, t1;
	// void() cu_dog_leap2 =[ $leap2,  cu_dog_leap3 ]
	QCPP_STATE(61.0f, G->cu_dog_leap3);
	// cu_nmfast();
	qc::cu_nmfast();
	// cu_ai_face();
	qc::cu_ai_face();
	// cu_ai_attack_finished(0.2);
	qc::cu_ai_attack_finished(0.200000003f);
	// if (self.flags & cu_FL_ONGROUND || self.velocity_z == 0)
	t0 = (float)((int)self->flags & (int)G->FL_ONGROUND_);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = self->velocity.z == 0.0f;
	}
	if (t0 || t1)
	{
		// makevectors (self.angles);
		QBUILTIN(qb::makevectors, self->angles);
		// self.flags = cu_not(self.flags, cu_FL_ONGROUND);
		F(OFS_RETURN) = qc::cu_not(self->flags, G->FL_ONGROUND_);
		self.set (&qfields::flags, F(OFS_RETURN));
		// self.velocity = v_forward * 300 + '0 0 200';
		self.set (&qfields::velocity, (G->v_forward * 300.0f) + glm::vec3(0.0f, 0.0f, 200.0f));
		// self.touch = cu_Dog_JumpTouch;
		self.set (&qfields::touch, G->cu_Dog_JumpTouch);
	}
	// }
}

// copper/cu_m_dog.qc:188
void cu_dog_leap3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_leap3, 2);
	// void() cu_dog_leap3 =[ $leap3,  cu_dog_leap4 ] {cu_nmfast();}
	QCPP_STATE(62.0f, G->cu_dog_leap4);
	QCPP_CALL(820121, 0, qct::cu_nmfast);
}

// copper/cu_m_dog.qc:189
void cu_dog_leap4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_leap4, 2);
	// void() cu_dog_leap4 =[ $leap4,  cu_dog_leap5 ] {cu_nmfast();}
	QCPP_STATE(63.0f, G->cu_dog_leap5);
	QCPP_CALL(820124, 0, qct::cu_nmfast);
}

// copper/cu_m_dog.qc:190
void cu_dog_leap5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_leap5, 2);
	// void() cu_dog_leap5 =[ $leap5,  cu_dog_leap6 ] {cu_nmfast();}
	QCPP_STATE(64.0f, G->cu_dog_leap6);
	QCPP_CALL(820127, 0, qct::cu_nmfast);
}

// copper/cu_m_dog.qc:191
void cu_dog_leap6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_leap6, 2);
	// void() cu_dog_leap6 =[ $leap6,  cu_dog_leap7 ] {cu_nmfast();}
	QCPP_STATE(65.0f, G->cu_dog_leap7);
	QCPP_CALL(820130, 0, qct::cu_nmfast);
}

// copper/cu_m_dog.qc:192
void cu_dog_leap7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_leap7, 2);
	// void() cu_dog_leap7 =[ $leap7,  cu_dog_leap8 ] {cu_nmfast();}
	QCPP_STATE(66.0f, G->cu_dog_leap8);
	QCPP_CALL(820133, 0, qct::cu_nmfast);
}

// copper/cu_m_dog.qc:193
void cu_dog_leap8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_leap8, 2);
	// void() cu_dog_leap8 =[ $leap8,  cu_dog_leap9 ] {cu_nmfast();}
	QCPP_STATE(67.0f, G->cu_dog_leap9);
	QCPP_CALL(820136, 0, qct::cu_nmfast);
}

// copper/cu_m_dog.qc:194
void cu_dog_leap9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_leap9, 8);
	const Ent self = game::self ();
	// void() cu_dog_leap9 =[ $leap9,  cu_dog_airthink] {
	QCPP_STATE(68.0f, G->cu_dog_airthink);
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// self.cu_lifetime_finished = time + 1;
	self.set (&qfields::cu_lifetime_finished, G->time + 1.0f);
	// }
}

// copper/cu_m_dog.qc:199
void cu_dog_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_pain1, 2);
	// void() cu_dog_pain1 =[ $pain1 , cu_dog_pain2 ] {cu_nmfast();}
	QCPP_STATE(26.0f, G->cu_dog_pain2);
	QCPP_CALL(820147, 0, qct::cu_nmfast);
}

// copper/cu_m_dog.qc:200
void cu_dog_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_pain2, 2);
	// void() cu_dog_pain2 =[ $pain2 , cu_dog_pain3 ] {cu_nmfast();}
	QCPP_STATE(27.0f, G->cu_dog_pain3);
	QCPP_CALL(820150, 0, qct::cu_nmfast);
}

// copper/cu_m_dog.qc:201
void cu_dog_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_pain3, 2);
	// void() cu_dog_pain3 =[ $pain3 , cu_dog_pain4 ] {cu_nmfast();}
	QCPP_STATE(28.0f, G->cu_dog_pain4);
	QCPP_CALL(820153, 0, qct::cu_nmfast);
}

// copper/cu_m_dog.qc:202
void cu_dog_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_pain4, 2);
	// void() cu_dog_pain4 =[ $pain4 , cu_dog_pain5 ] {cu_nmfast();}
	QCPP_STATE(29.0f, G->cu_dog_pain5);
	QCPP_CALL(820156, 0, qct::cu_nmfast);
}

// copper/cu_m_dog.qc:203
void cu_dog_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_pain5, 2);
	// void() cu_dog_pain5 =[ $pain5 , cu_dog_pain6 ] {cu_nmfast();}
	QCPP_STATE(30.0f, G->cu_dog_pain6);
	QCPP_CALL(820159, 0, qct::cu_nmfast);
}

// copper/cu_m_dog.qc:204
void cu_dog_pain6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_pain6, 2);
	// void() cu_dog_pain6 =[ $pain6 , cu_dog_run1 ] {cu_nmfast();}
	QCPP_STATE(31.0f, G->cu_dog_run1);
	QCPP_CALL(820162, 0, qct::cu_nmfast);
}

// copper/cu_m_dog.qc:206
void cu_dog_painb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb1, 2);
	// void() cu_dog_painb1 =[ $painb1 , cu_dog_painb2 ] {cu_nmfast();}
	QCPP_STATE(32.0f, G->cu_dog_painb2);
	QCPP_CALL(820165, 0, qct::cu_nmfast);
}

// copper/cu_m_dog.qc:207
void cu_dog_painb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb2, 2);
	// void() cu_dog_painb2 =[ $painb2 , cu_dog_painb3 ] {cu_nmfast();}
	QCPP_STATE(33.0f, G->cu_dog_painb3);
	QCPP_CALL(820168, 0, qct::cu_nmfast);
}

// copper/cu_m_dog.qc:208
void cu_dog_painb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb3, 2);
	// void() cu_dog_painb3 =[ $painb3 , cu_dog_painb4 ] {cu_nmfast();cu_ai_pain(4);}
	QCPP_STATE(34.0f, G->cu_dog_painb4);
	QCPP_CALL(820171, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(820173, 1, qct::cu_ai_pain);
}

// copper/cu_m_dog.qc:209
void cu_dog_painb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb4, 2);
	// void() cu_dog_painb4 =[ $painb4 , cu_dog_painb5 ] {cu_nmfast();cu_ai_pain(12);}
	QCPP_STATE(35.0f, G->cu_dog_painb5);
	QCPP_CALL(820176, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(820178, 1, qct::cu_ai_pain);
}

// copper/cu_m_dog.qc:210
void cu_dog_painb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb5, 2);
	// void() cu_dog_painb5 =[ $painb5 , cu_dog_painb6 ] {cu_nmfast();cu_ai_pain(12);}
	QCPP_STATE(36.0f, G->cu_dog_painb6);
	QCPP_CALL(820181, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(820183, 1, qct::cu_ai_pain);
}

// copper/cu_m_dog.qc:211
void cu_dog_painb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb6, 2);
	// void() cu_dog_painb6 =[ $painb6 , cu_dog_painb7 ] {cu_nmfast();cu_ai_pain(2);}
	QCPP_STATE(37.0f, G->cu_dog_painb7);
	QCPP_CALL(820186, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(820188, 1, qct::cu_ai_pain);
}

// copper/cu_m_dog.qc:212
void cu_dog_painb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb7, 2);
	// void() cu_dog_painb7 =[ $painb7 , cu_dog_painb8 ] {cu_nmfast();}
	QCPP_STATE(38.0f, G->cu_dog_painb8);
	QCPP_CALL(820191, 0, qct::cu_nmfast);
}

// copper/cu_m_dog.qc:213
void cu_dog_painb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb8, 2);
	// void() cu_dog_painb8 =[ $painb8 , cu_dog_painb9 ] {cu_nmfast();cu_ai_pain(4);}
	QCPP_STATE(39.0f, G->cu_dog_painb9);
	QCPP_CALL(820194, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(820196, 1, qct::cu_ai_pain);
}

// copper/cu_m_dog.qc:214
void cu_dog_painb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb9, 2);
	// void() cu_dog_painb9 =[ $painb9 , cu_dog_painb10 ] {cu_nmfast();}
	QCPP_STATE(40.0f, G->cu_dog_painb10);
	QCPP_CALL(820199, 0, qct::cu_nmfast);
}

// copper/cu_m_dog.qc:215
void cu_dog_painb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb10, 2);
	// void() cu_dog_painb10 =[ $painb10 , cu_dog_painb11 ] {cu_nmfast();cu_ai_pain(10);}
	QCPP_STATE(41.0f, G->cu_dog_painb11);
	QCPP_CALL(820202, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(820204, 1, qct::cu_ai_pain);
}

// copper/cu_m_dog.qc:216
void cu_dog_painb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb11, 2);
	// void() cu_dog_painb11 =[ $painb11 , cu_dog_painb12 ] {cu_nmfast();}
	QCPP_STATE(42.0f, G->cu_dog_painb12);
	QCPP_CALL(820207, 0, qct::cu_nmfast);
}

// copper/cu_m_dog.qc:217
void cu_dog_painb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb12, 2);
	// void() cu_dog_painb12 =[ $painb12 , cu_dog_painb13 ] {cu_nmfast();}
	QCPP_STATE(43.0f, G->cu_dog_painb13);
	QCPP_CALL(820210, 0, qct::cu_nmfast);
}

// copper/cu_m_dog.qc:218
void cu_dog_painb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb13, 2);
	// void() cu_dog_painb13 =[ $painb13 , cu_dog_painb14 ] {cu_nmfast();}
	QCPP_STATE(44.0f, G->cu_dog_painb14);
	QCPP_CALL(820213, 0, qct::cu_nmfast);
}

// copper/cu_m_dog.qc:219
void cu_dog_painb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb14, 2);
	// void() cu_dog_painb14 =[ $painb14 , cu_dog_painb15 ] {cu_nmfast();}
	QCPP_STATE(45.0f, G->cu_dog_painb15);
	QCPP_CALL(820216, 0, qct::cu_nmfast);
}

// copper/cu_m_dog.qc:220
void cu_dog_painb15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb15, 2);
	// void() cu_dog_painb15 =[ $painb15 , cu_dog_painb16 ] {cu_nmfast();}
	QCPP_STATE(46.0f, G->cu_dog_painb16);
	QCPP_CALL(820219, 0, qct::cu_nmfast);
}

// copper/cu_m_dog.qc:221
void cu_dog_painb16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_painb16, 2);
	// void() cu_dog_painb16 =[ $painb16 , cu_dog_run1 ] {cu_nmfast();}
	QCPP_STATE(47.0f, G->cu_dog_run1);
	QCPP_CALL(820222, 0, qct::cu_nmfast);
}

// copper/cu_m_dog.qc:224
void cu_dog_pain (int, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_pain, 3);
	const Ent self = game::self ();
	float t0;
	// if (time < self.cu_pain_finished) return;
	if (G->time < self->cu_pain_finished)
	{
		return;
	}
	// sound (self, cu_CHAN_VOICE, "dog/dpain1.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55570, "dog/dpain1.wav"), 1.0f, G->TRUE_);
	// if (random() > 0.5)
	t0 = qbi::random() > 0.5f;
	if (QI(t0))
	{
		// cu_dog_pain1 ();
		qc::cu_dog_pain1();
		// cu_PainFinished(0.5);
		qc::cu_PainFinished(0.5f);
		// }
		return;
	}
	// cu_dog_painb1 ();
	qc::cu_dog_painb1();
	// cu_PainFinished(1.5);
	qc::cu_PainFinished(1.5f);
	// }
}

// copper/cu_m_dog.qc:240
void cu_dog_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_die1, 2);
	// void() cu_dog_die1  =[ $death1, cu_dog_die2 ] {}
	QCPP_STATE(8.0f, G->cu_dog_die2);
}

// copper/cu_m_dog.qc:241
void cu_dog_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_die2, 2);
	// void() cu_dog_die2  =[ $death2, cu_dog_die3 ] {}
	QCPP_STATE(9.0f, G->cu_dog_die3);
}

// copper/cu_m_dog.qc:242
void cu_dog_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_die3, 4);
	const Ent self = game::self ();
	// void() cu_dog_die3  =[ $death3, cu_dog_die4 ] {self.solid = cu_SOLID_NOT; }
	QCPP_STATE(10.0f, G->cu_dog_die4);
	self.set (&qfields::solid, 0.0f);
}

// copper/cu_m_dog.qc:243
void cu_dog_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_die4, 2);
	// void() cu_dog_die4  =[ $death4, cu_dog_die5 ] {}
	QCPP_STATE(11.0f, G->cu_dog_die5);
}

// copper/cu_m_dog.qc:244
void cu_dog_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_die5, 2);
	// void() cu_dog_die5  =[ $death5, cu_dog_die6 ] {}
	QCPP_STATE(12.0f, G->cu_dog_die6);
}

// copper/cu_m_dog.qc:245
void cu_dog_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_die6, 2);
	// void() cu_dog_die6  =[ $death6, cu_dog_die7 ] {}
	QCPP_STATE(13.0f, G->cu_dog_die7);
}

// copper/cu_m_dog.qc:246
void cu_dog_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_die7, 2);
	// void() cu_dog_die7  =[ $death7, cu_dog_die8 ] {}
	QCPP_STATE(14.0f, G->cu_dog_die8);
}

// copper/cu_m_dog.qc:247
void cu_dog_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_die8, 2);
	// void() cu_dog_die8  =[ $death8, cu_dog_die9 ] {}
	QCPP_STATE(15.0f, G->cu_dog_die9);
}

// copper/cu_m_dog.qc:248
void cu_dog_die9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_die9, 2);
	// void() cu_dog_die9  =[ $death9, cu_SUB_Null ] {}
	QCPP_STATE(16.0f, G->cu_SUB_Null);
}

// copper/cu_m_dog.qc:250
void cu_dog_dieb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_dieb1, 2);
	// void() cu_dog_dieb1 =[ $deathb1, cu_dog_dieb2 ] {}
	QCPP_STATE(17.0f, G->cu_dog_dieb2);
}

// copper/cu_m_dog.qc:251
void cu_dog_dieb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_dieb2, 2);
	// void() cu_dog_dieb2 =[ $deathb2, cu_dog_dieb3 ] {}
	QCPP_STATE(18.0f, G->cu_dog_dieb3);
}

// copper/cu_m_dog.qc:252
void cu_dog_dieb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_dieb3, 4);
	const Ent self = game::self ();
	// void() cu_dog_dieb3 =[ $deathb3, cu_dog_dieb4 ] {self.solid = cu_SOLID_NOT;}
	QCPP_STATE(19.0f, G->cu_dog_dieb4);
	self.set (&qfields::solid, 0.0f);
}

// copper/cu_m_dog.qc:253
void cu_dog_dieb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_dieb4, 2);
	// void() cu_dog_dieb4 =[ $deathb4, cu_dog_dieb5 ] {}
	QCPP_STATE(20.0f, G->cu_dog_dieb5);
}

// copper/cu_m_dog.qc:254
void cu_dog_dieb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_dieb5, 2);
	// void() cu_dog_dieb5 =[ $deathb5, cu_dog_dieb6 ] {}
	QCPP_STATE(21.0f, G->cu_dog_dieb6);
}

// copper/cu_m_dog.qc:255
void cu_dog_dieb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_dieb6, 2);
	// void() cu_dog_dieb6 =[ $deathb6, cu_dog_dieb7 ] {}
	QCPP_STATE(22.0f, G->cu_dog_dieb7);
}

// copper/cu_m_dog.qc:256
void cu_dog_dieb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_dieb7, 2);
	// void() cu_dog_dieb7 =[ $deathb7, cu_dog_dieb8 ] {}
	QCPP_STATE(23.0f, G->cu_dog_dieb8);
}

// copper/cu_m_dog.qc:257
void cu_dog_dieb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_dieb8, 2);
	// void() cu_dog_dieb8 =[ $deathb8, cu_dog_dieb9 ] {}
	QCPP_STATE(24.0f, G->cu_dog_dieb9);
}

// copper/cu_m_dog.qc:258
void cu_dog_dieb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_dieb9, 2);
	// void() cu_dog_dieb9 =[ $deathb9, cu_SUB_Null ] {}
	QCPP_STATE(25.0f, G->cu_SUB_Null);
}

// copper/cu_m_dog.qc:262
void cu_dog_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_dog_die, 3);
	const Ent self = game::self ();
	float t0;
	// if (self.health < -35)
	if (self->health < -35.0f)
	{
		// cu_Gib ("progs/h_dog.mdl", self.health);
		qc::cu_Gib(QSTR(53707, "progs/h_dog.mdl"), self->health);
		// return;
		return;
	}
	// sound (self, cu_CHAN_VOICE, "dog/ddeath.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55569, "dog/ddeath.wav"), 1.0f, G->TRUE_);
	// if (random() > 0.5)
	t0 = qbi::random() > 0.5f;
	if (QI(t0))
	{
		// cu_dog_die1 ();
		qc::cu_dog_die1();
		// }
		return;
	}
	// cu_dog_dieb1 ();
	qc::cu_dog_dieb1();
	// }
}

// copper/cu_m_dog.qc:289
float cu_CheckDogMelee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_CheckDogMelee, 2);
	const Ent self = game::self ();
	// if (cu_enemy_range == cu_RANGE_MELEE && cu_z_overlap(self.enemy))
	if (G->cu_enemy_range == G->cVR_OffHand && qc::cu_z_overlap(QI(self->enemy.bits ())))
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
float cu_CheckDogJump ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_CheckDogJump, 14);
	const Ent self = game::self ();
	float cu_d, t1, t2;
	glm::vec3 cu_dist;
	// if (self.origin_z + self.mins_z > self.enemy.origin_z + self.enemy.mins_z
	t1 = self->origin.z + self->mins.z;
	t2 = E(self->enemy)->origin.z + E(self->enemy)->mins.z;
	// + 0.75 * self.enemy.size_z)
	if (t1 > (t2 + (0.75f * E(self->enemy)->size.z)))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (self.origin_z + self.maxs_z < self.enemy.origin_z + self.enemy.mins_z
	t1 = self->origin.z + self->maxs.z;
	t2 = E(self->enemy)->origin.z + E(self->enemy)->mins.z;
	// + 0.25 * self.enemy.size_z)
	if (t1 < (t2 + (0.25f * E(self->enemy)->size.z)))
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// cu_dist = self.enemy.origin - self.origin;
	cu_dist = E(self->enemy)->origin - self->origin;
	// cu_dist_z = 0;
	cu_dist.z = 0.0f;
	// cu_d = vlen(cu_dist);
	cu_d = qbi::vlen(cu_dist);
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
float cu_DogCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_DogCheckAttack, 1);
	const Ent self = game::self ();
	float t0;
	// if (cu_CheckDogMelee ())
	t0 = qc::cu_CheckDogMelee() != 0.0f;
	if (QI(t0))
	{
		// self.cu_attack_state = cu_AS_MELEE;
		self.set (&qfields::cu_attack_state, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return cu_TRUE;
		return G->TRUE_;
	}
	// if (cu_CheckDogJump ())
	t0 = qc::cu_CheckDogJump() != 0.0f;
	if (QI(t0))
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
	const FnFrame frame (fnum::cu_monster_dog_spawn, 7);
	// self.classname = "monster_dog";
	game::self ().set (&qfields::classname, game::Str (QSTR(53519, "monster_dog")));
	// self.solid = cu_SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel (self, "progs/dog.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55469, "progs/dog.mdl"));
	// setsize (self, '-32 -32 -24', '32 32 40');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-32.0f, -32.0f, -24.0f), glm::vec3(32.0f, 32.0f, 40.0f));
	// self.health = 35;
	game::self ().set (&qfields::health, 35.0f);
	// self.cu_customflags |= cu_CFL_MELEEONLY;
	game::self ().set (&qfields::cu_customflags, (float)((int)E(G->self)->cu_customflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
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
	if (QCPP_SEQ(E(G->self)->deathtype, G->cu_string_null))
	{
		// self.deathtype = "was mauled by a Rottweiler";
		game::self ().set (&qfields::deathtype, game::Str (QSTR(76060, "was mauled by a Rottweiler")));
	}
	// cu_nmspeed(0.07);
	qc::cu_nmspeed(0.0700000003f);
	// cu_walkmonster_start();
	qc::cu_walkmonster_start();
	// }
}

// copper/cu_m_dog.qc:382
void cu_monster_dog_spawner ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_dog_spawner, 2);
	// void() cu_monster_dog_spawner = {cu_mon_spawner_use(cu_monster_dog_spawn);}
	I(OFS_PARM0) = G->cu_monster_dog_spawn.num ();
	QCPP_CALL(820416, 1, qct::cu_mon_spawner_use);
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
	const FnFrame frame (fnum::cu_monster_dog, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// if (cu_nomonster()) return;
	t0 = qc::cu_nomonster() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// precache_model ("progs/h_dog.mdl");
	QBUILTIN(qb::precache_model, QSTR(53707, "progs/h_dog.mdl"));
	// precache_model ("progs/dog.mdl");
	QBUILTIN(qb::precache_model, QSTR(55469, "progs/dog.mdl"));
	// precache_sound ("dog/dattack1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55568, "dog/dattack1.wav"));
	// precache_sound ("dog/ddeath.wav");
	QBUILTIN(qb::precache_sound, QSTR(55569, "dog/ddeath.wav"));
	// precache_sound ("dog/dpain1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55570, "dog/dpain1.wav"));
	// precache_sound ("dog/dsight.wav");
	QBUILTIN(qb::precache_sound, QSTR(53637, "dog/dsight.wav"));
	// precache_sound ("dog/idle.wav");
	QBUILTIN(qb::precache_sound, QSTR(55571, "dog/idle.wav"));
	// self.health = 35;
	game::self ().set (&qfields::health, 35.0f);
	// setsize (self, '-32 -32 -24', '32 32 40');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-32.0f, -32.0f, -24.0f), glm::vec3(32.0f, 32.0f, 40.0f));
	// if ( cu_monster_spawnsetup( cu_monster_dog_spawner ) ) return;
	t0 = qc::cu_monster_spawnsetup(G->cu_monster_dog_spawner.num ()) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// cu_addmonster(1);
	qc::cu_addmonster(1.0f);
	// cu_monster_dog_spawn();
	qc::cu_monster_dog_spawn();
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_dog_bite ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_bite ();
	QCPP_DONEG();
}
void cu_Dog_JumpTouchGround ()
{
	float *const qg = qcvm->globals;
	qc::cu_Dog_JumpTouchGround ();
	QCPP_DONEG();
}
void cu_Dog_JumpTouch ()
{
	float *const qg = qcvm->globals;
	qc::cu_Dog_JumpTouch ();
	QCPP_DONEG();
}
void cu_dog_airthink ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_airthink ();
	QCPP_DONEG();
}
void cu_dog_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_stand1 ();
	QCPP_DONEG();
}
void cu_dog_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_stand2 ();
	QCPP_DONEG();
}
void cu_dog_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_stand3 ();
	QCPP_DONEG();
}
void cu_dog_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_stand4 ();
	QCPP_DONEG();
}
void cu_dog_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_stand5 ();
	QCPP_DONEG();
}
void cu_dog_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_stand6 ();
	QCPP_DONEG();
}
void cu_dog_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_stand7 ();
	QCPP_DONEG();
}
void cu_dog_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_stand8 ();
	QCPP_DONEG();
}
void cu_dog_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_stand9 ();
	QCPP_DONEG();
}
void cu_dog_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_walk1 ();
	QCPP_DONEG();
}
void cu_dog_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_walk2 ();
	QCPP_DONEG();
}
void cu_dog_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_walk3 ();
	QCPP_DONEG();
}
void cu_dog_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_walk4 ();
	QCPP_DONEG();
}
void cu_dog_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_walk5 ();
	QCPP_DONEG();
}
void cu_dog_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_walk6 ();
	QCPP_DONEG();
}
void cu_dog_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_walk7 ();
	QCPP_DONEG();
}
void cu_dog_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_walk8 ();
	QCPP_DONEG();
}
void cu_dog_run1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_run1 ();
	QCPP_DONEG();
}
void cu_dog_run2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_run2 ();
	QCPP_DONEG();
}
void cu_dog_run3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_run3 ();
	QCPP_DONEG();
}
void cu_dog_run4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_run4 ();
	QCPP_DONEG();
}
void cu_dog_run5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_run5 ();
	QCPP_DONEG();
}
void cu_dog_run6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_run6 ();
	QCPP_DONEG();
}
void cu_dog_run7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_run7 ();
	QCPP_DONEG();
}
void cu_dog_run8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_run8 ();
	QCPP_DONEG();
}
void cu_dog_run9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_run9 ();
	QCPP_DONEG();
}
void cu_dog_run10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_run10 ();
	QCPP_DONEG();
}
void cu_dog_run11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_run11 ();
	QCPP_DONEG();
}
void cu_dog_run12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_run12 ();
	QCPP_DONEG();
}
void cu_dog_atta1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_atta1 ();
	QCPP_DONEG();
}
void cu_dog_atta2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_atta2 ();
	QCPP_DONEG();
}
void cu_dog_atta3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_atta3 ();
	QCPP_DONEG();
}
void cu_dog_atta4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_atta4 ();
	QCPP_DONEG();
}
void cu_dog_atta5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_atta5 ();
	QCPP_DONEG();
}
void cu_dog_atta6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_atta6 ();
	QCPP_DONEG();
}
void cu_dog_atta7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_atta7 ();
	QCPP_DONEG();
}
void cu_dog_atta8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_atta8 ();
	QCPP_DONEG();
}
void cu_dog_leap1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_leap1 ();
	QCPP_DONEG();
}
void cu_dog_leap2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_leap2 ();
	QCPP_DONEG();
}
void cu_dog_leap3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_leap3 ();
	QCPP_DONEG();
}
void cu_dog_leap4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_leap4 ();
	QCPP_DONEG();
}
void cu_dog_leap5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_leap5 ();
	QCPP_DONEG();
}
void cu_dog_leap6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_leap6 ();
	QCPP_DONEG();
}
void cu_dog_leap7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_leap7 ();
	QCPP_DONEG();
}
void cu_dog_leap8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_leap8 ();
	QCPP_DONEG();
}
void cu_dog_leap9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_leap9 ();
	QCPP_DONEG();
}
void cu_dog_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_pain1 ();
	QCPP_DONEG();
}
void cu_dog_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_pain2 ();
	QCPP_DONEG();
}
void cu_dog_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_pain3 ();
	QCPP_DONEG();
}
void cu_dog_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_pain4 ();
	QCPP_DONEG();
}
void cu_dog_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_pain5 ();
	QCPP_DONEG();
}
void cu_dog_pain6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_pain6 ();
	QCPP_DONEG();
}
void cu_dog_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_painb1 ();
	QCPP_DONEG();
}
void cu_dog_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_painb2 ();
	QCPP_DONEG();
}
void cu_dog_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_painb3 ();
	QCPP_DONEG();
}
void cu_dog_painb4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_painb4 ();
	QCPP_DONEG();
}
void cu_dog_painb5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_painb5 ();
	QCPP_DONEG();
}
void cu_dog_painb6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_painb6 ();
	QCPP_DONEG();
}
void cu_dog_painb7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_painb7 ();
	QCPP_DONEG();
}
void cu_dog_painb8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_painb8 ();
	QCPP_DONEG();
}
void cu_dog_painb9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_painb9 ();
	QCPP_DONEG();
}
void cu_dog_painb10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_painb10 ();
	QCPP_DONEG();
}
void cu_dog_painb11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_painb11 ();
	QCPP_DONEG();
}
void cu_dog_painb12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_painb12 ();
	QCPP_DONEG();
}
void cu_dog_painb13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_painb13 ();
	QCPP_DONEG();
}
void cu_dog_painb14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_painb14 ();
	QCPP_DONEG();
}
void cu_dog_painb15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_painb15 ();
	QCPP_DONEG();
}
void cu_dog_painb16 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_painb16 ();
	QCPP_DONEG();
}
void cu_dog_pain ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_dog_die1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_die1 ();
	QCPP_DONEG();
}
void cu_dog_die2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_die2 ();
	QCPP_DONEG();
}
void cu_dog_die3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_die3 ();
	QCPP_DONEG();
}
void cu_dog_die4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_die4 ();
	QCPP_DONEG();
}
void cu_dog_die5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_die5 ();
	QCPP_DONEG();
}
void cu_dog_die6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_die6 ();
	QCPP_DONEG();
}
void cu_dog_die7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_die7 ();
	QCPP_DONEG();
}
void cu_dog_die8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_die8 ();
	QCPP_DONEG();
}
void cu_dog_die9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_die9 ();
	QCPP_DONEG();
}
void cu_dog_dieb1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_dieb1 ();
	QCPP_DONEG();
}
void cu_dog_dieb2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_dieb2 ();
	QCPP_DONEG();
}
void cu_dog_dieb3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_dieb3 ();
	QCPP_DONEG();
}
void cu_dog_dieb4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_dieb4 ();
	QCPP_DONEG();
}
void cu_dog_dieb5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_dieb5 ();
	QCPP_DONEG();
}
void cu_dog_dieb6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_dieb6 ();
	QCPP_DONEG();
}
void cu_dog_dieb7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_dieb7 ();
	QCPP_DONEG();
}
void cu_dog_dieb8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_dieb8 ();
	QCPP_DONEG();
}
void cu_dog_dieb9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_dieb9 ();
	QCPP_DONEG();
}
void cu_dog_die ()
{
	float *const qg = qcvm->globals;
	qc::cu_dog_die ();
	QCPP_DONEG();
}
void cu_CheckDogMelee ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_CheckDogMelee ();
}
void cu_CheckDogJump ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_CheckDogJump ();
}
void cu_DogCheckAttack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_DogCheckAttack ();
}
void cu_monster_dog_spawn ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_dog_spawn ();
	QCPP_DONEG();
}
void cu_monster_dog_spawner ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_dog_spawner ();
	QCPP_DONEG();
}
void cu_monster_dog ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_dog ();
	QCPP_DONEG();
}
} // namespace qct
