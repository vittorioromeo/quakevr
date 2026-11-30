// cu_m_hknight.cpp -- the game code of QuakeC's copper/cu_m_hknight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu_m_hknight.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int solid = 9;
constexpr int dmg = 518;
constexpr int touch = 42;
constexpr int think = 44;
constexpr int classname = 28;
constexpr int cu_th_stand = 4281;
constexpr int cu_th_walk = 4282;
constexpr int cu_th_run = 4283;
constexpr int cu_th_melee = 4285;
constexpr int cu_th_missile = 4284;
constexpr int cu_th_pain = 4286;
constexpr int cu_th_die = 4287;
constexpr int cu_th_checkattack = 4288;
constexpr int cu_type = 4339;
constexpr int deathtype = 495;
constexpr int health = 48;
} // namespace fld
namespace qb
{
constexpr int vectoangles = 44;
constexpr int vectoyaw = 12;
constexpr int makevectors = 2;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int remove = 14;
constexpr int precache_model2 = 51;
constexpr int precache_sound2 = 52;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_m_hknight.qc:53
float cu_hkCheckCharge ()
{
	QCPP_ENTERF(23939, 1);
	float t2 = F(87873); // (read before written on a path: the VM's slot)
	float cu_dist, t0;
	int t1;
	// if (!cu_enemy_vis)
	if (!QI(G->cu_enemy_vis))
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// if (time < self.cu_attack_finished)
	if (G->time < E(G->self)->cu_attack_finished)
	{
		// return cu_FALSE;
		return QRET(0.0f);
	}
	// if ( fabs(self.origin_z - self.enemy.origin_z) > 32)
	t1 = QI(E(E(G->self)->enemy)->origin.z);
	t0 = qbi::fabs(E(G->self)->origin.z - QF(t1)) > 32.0f;
	if (QI(t0))
	{
		// return cu_FALSE;  // too much height change
		return QRET(0.0f);
	}
	// cu_dist = vlen (self.origin - self.enemy.origin);
	cu_dist = qbi::vlen(E(G->self)->origin - E(E(G->self)->enemy)->origin);
	// if ( cu_dist < 80 || (cu_dist > 320 && random() < 0.5))
	t0 = cu_dist < 80.0f;
	if (!QI(t0))
	{
		t1 = QI(cu_dist > 320.0f);
		if (t1)
		{
			t2 = qbi::random() < 0.5f;
		}
		t1 = QI(QF(t1) && t2);
	}
	if (t0 || QF(t1))
	{
		// return cu_FALSE;  // use regular attack
		return QRET(0.0f);
	}
	// cu_ai_attack_finished (2);
	qc::cu_ai_attack_finished(2.0f);
	// cu_hknight_char_a1 ();
	qc::cu_hknight_char_a1();
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_m_hknight.qc:74
float cu_hkCheckContinueCharge ()
{
	QCPP_ENTERF(23940, 3);
	float t0;
	// if (time > self.cu_attack_finished)
	if (G->time > E(G->self)->cu_attack_finished)
	{
		// cu_ai_attack_finished (3);
		qc::cu_ai_attack_finished(3.0f);
		// cu_hknight_run1 ();
		qc::cu_hknight_run1();
		// return cu_FALSE;  // done charging
		return QRET(0.0f);
	}
	// if (random() > 0.5)
	t0 = qbi::random() > 0.5f;
	if (QI(t0))
	{
		// sound (self, cu_CHAN_WEAPON, "knight/sword2.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(54237, "knight/sword2.wav"), 1.0f, G->TRUE_);
		// return cu_TRUE;
		return QRET(G->TRUE_);
	}
	// sound (self, cu_CHAN_WEAPON, "knight/sword1.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(54513, "knight/sword1.wav"), 1.0f, G->TRUE_);
	// return cu_TRUE;
	return QRET(G->TRUE_);
}

// copper/cu_m_hknight.qc:92
void cu_hknight_stand1 ()
{
	QCPP_ENTERF(23941, 2);
	// void() cu_hknight_stand1 =[ $stand1, cu_hknight_stand2 ] {cu_ai_stand();}
	QCPP_STATE(0.0f, G->cu_hknight_stand2);
	QCPP_CALL(823453, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:93
void cu_hknight_stand2 ()
{
	QCPP_ENTERF(23942, 2);
	// void() cu_hknight_stand2 =[ $stand2, cu_hknight_stand3 ] {cu_ai_stand();}
	QCPP_STATE(1.0f, G->cu_hknight_stand3);
	QCPP_CALL(823456, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:94
void cu_hknight_stand3 ()
{
	QCPP_ENTERF(23943, 2);
	// void() cu_hknight_stand3 =[ $stand3, cu_hknight_stand4 ] {cu_ai_stand();}
	QCPP_STATE(2.0f, G->cu_hknight_stand4);
	QCPP_CALL(823459, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:95
void cu_hknight_stand4 ()
{
	QCPP_ENTERF(23944, 2);
	// void() cu_hknight_stand4 =[ $stand4, cu_hknight_stand5 ] {cu_ai_stand();}
	QCPP_STATE(3.0f, G->cu_hknight_stand5);
	QCPP_CALL(823462, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:96
void cu_hknight_stand5 ()
{
	QCPP_ENTERF(23945, 2);
	// void() cu_hknight_stand5 =[ $stand5, cu_hknight_stand6 ] {cu_ai_stand();}
	QCPP_STATE(4.0f, G->cu_hknight_stand6);
	QCPP_CALL(823465, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:97
void cu_hknight_stand6 ()
{
	QCPP_ENTERF(23946, 2);
	// void() cu_hknight_stand6 =[ $stand6, cu_hknight_stand7 ] {cu_ai_stand();}
	QCPP_STATE(5.0f, G->cu_hknight_stand7);
	QCPP_CALL(823468, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:98
void cu_hknight_stand7 ()
{
	QCPP_ENTERF(23947, 2);
	// void() cu_hknight_stand7 =[ $stand7, cu_hknight_stand8 ] {cu_ai_stand();}
	QCPP_STATE(6.0f, G->cu_hknight_stand8);
	QCPP_CALL(823471, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:99
void cu_hknight_stand8 ()
{
	QCPP_ENTERF(23948, 2);
	// void() cu_hknight_stand8 =[ $stand8, cu_hknight_stand9 ] {cu_ai_stand();}
	QCPP_STATE(7.0f, G->cu_hknight_stand9);
	QCPP_CALL(823474, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:100
void cu_hknight_stand9 ()
{
	QCPP_ENTERF(23949, 2);
	// void() cu_hknight_stand9 =[ $stand9, cu_hknight_stand1 ] {cu_ai_stand();}
	QCPP_STATE(8.0f, G->cu_hknight_stand1);
	QCPP_CALL(823477, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:104
void cu_hknight_walk1 ()
{
	QCPP_ENTERF(23950, 2);
	// void() cu_hknight_walk1 =[ $walk1,  cu_hknight_walk2 ] {
	QCPP_STATE(9.0f, G->cu_hknight_walk2);
	// cu_hk_idle_sound();
	QCPP_CALL(823480, 0, qct::cu_hk_idle_sound);
	// cu_ai_walk(2);}
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(823482, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:107
void cu_hknight_walk2 ()
{
	QCPP_ENTERF(23951, 3);
	// void() cu_hknight_walk2 =[ $walk2,  cu_hknight_walk3 ] {cu_ai_walk(5);}
	QCPP_STATE(10.0f, G->cu_hknight_walk3);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(823486, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:108
void cu_hknight_walk3 ()
{
	QCPP_ENTERF(23952, 3);
	// void() cu_hknight_walk3 =[ $walk3,  cu_hknight_walk4 ] {cu_ai_walk(5);}
	QCPP_STATE(11.0f, G->cu_hknight_walk4);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(823490, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:109
void cu_hknight_walk4 ()
{
	QCPP_ENTERF(23953, 3);
	// void() cu_hknight_walk4 =[ $walk4,  cu_hknight_walk5 ] {cu_ai_walk(4);}
	QCPP_STATE(12.0f, G->cu_hknight_walk5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(823494, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:110
void cu_hknight_walk5 ()
{
	QCPP_ENTERF(23954, 3);
	// void() cu_hknight_walk5 =[ $walk5,  cu_hknight_walk6 ] {cu_ai_walk(4);}
	QCPP_STATE(13.0f, G->cu_hknight_walk6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(823498, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:111
void cu_hknight_walk6 ()
{
	QCPP_ENTERF(23955, 3);
	// void() cu_hknight_walk6 =[ $walk6,  cu_hknight_walk7 ] {cu_ai_walk(2);}
	QCPP_STATE(14.0f, G->cu_hknight_walk7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(823502, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:112
void cu_hknight_walk7 ()
{
	QCPP_ENTERF(23956, 3);
	// void() cu_hknight_walk7 =[ $walk7,  cu_hknight_walk8 ] {cu_ai_walk(2);}
	QCPP_STATE(15.0f, G->cu_hknight_walk8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(823506, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:113
void cu_hknight_walk8 ()
{
	QCPP_ENTERF(23957, 3);
	// void() cu_hknight_walk8 =[ $walk8,  cu_hknight_walk9 ] {cu_ai_walk(3);}
	QCPP_STATE(16.0f, G->cu_hknight_walk9);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(823510, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:114
void cu_hknight_walk9 ()
{
	QCPP_ENTERF(23958, 3);
	// void() cu_hknight_walk9 =[ $walk9,  cu_hknight_walk10 ] {cu_ai_walk(3);}
	QCPP_STATE(17.0f, G->cu_hknight_walk10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(823514, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:115
void cu_hknight_walk10 ()
{
	QCPP_ENTERF(23959, 3);
	// void() cu_hknight_walk10 =[ $walk10, cu_hknight_walk11 ] {cu_ai_walk(4);}
	QCPP_STATE(18.0f, G->cu_hknight_walk11);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(823518, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:116
void cu_hknight_walk11 ()
{
	QCPP_ENTERF(23960, 3);
	// void() cu_hknight_walk11 =[ $walk11, cu_hknight_walk12 ] {cu_ai_walk(3);}
	QCPP_STATE(19.0f, G->cu_hknight_walk12);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(823522, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:117
void cu_hknight_walk12 ()
{
	QCPP_ENTERF(23961, 3);
	// void() cu_hknight_walk12 =[ $walk12, cu_hknight_walk13 ] {cu_ai_walk(4);}
	QCPP_STATE(20.0f, G->cu_hknight_walk13);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(823526, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:118
void cu_hknight_walk13 ()
{
	QCPP_ENTERF(23962, 3);
	// void() cu_hknight_walk13 =[ $walk13, cu_hknight_walk14 ] {cu_ai_walk(6);}
	QCPP_STATE(21.0f, G->cu_hknight_walk14);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(823530, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:119
void cu_hknight_walk14 ()
{
	QCPP_ENTERF(23963, 3);
	// void() cu_hknight_walk14 =[ $walk14, cu_hknight_walk15 ] {cu_ai_walk(2);}
	QCPP_STATE(22.0f, G->cu_hknight_walk15);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(823534, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:120
void cu_hknight_walk15 ()
{
	QCPP_ENTERF(23964, 3);
	// void() cu_hknight_walk15 =[ $walk15, cu_hknight_walk16 ] {cu_ai_walk(2);}
	QCPP_STATE(23.0f, G->cu_hknight_walk16);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(823538, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:121
void cu_hknight_walk16 ()
{
	QCPP_ENTERF(23965, 3);
	// void() cu_hknight_walk16 =[ $walk16, cu_hknight_walk17 ] {cu_ai_walk(4);}
	QCPP_STATE(24.0f, G->cu_hknight_walk17);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(823542, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:122
void cu_hknight_walk17 ()
{
	QCPP_ENTERF(23966, 3);
	// void() cu_hknight_walk17 =[ $walk17, cu_hknight_walk18 ] {cu_ai_walk(3);}
	QCPP_STATE(25.0f, G->cu_hknight_walk18);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(823546, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:123
void cu_hknight_walk18 ()
{
	QCPP_ENTERF(23967, 3);
	// void() cu_hknight_walk18 =[ $walk18, cu_hknight_walk19 ] {cu_ai_walk(3);}
	QCPP_STATE(26.0f, G->cu_hknight_walk19);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(823550, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:124
void cu_hknight_walk19 ()
{
	QCPP_ENTERF(23968, 3);
	// void() cu_hknight_walk19 =[ $walk19, cu_hknight_walk20 ] {cu_ai_walk(3);}
	QCPP_STATE(27.0f, G->cu_hknight_walk20);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(823554, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:125
void cu_hknight_walk20 ()
{
	QCPP_ENTERF(23969, 3);
	// void() cu_hknight_walk20 =[ $walk20, cu_hknight_walk1 ] {cu_ai_walk(2);}
	QCPP_STATE(28.0f, G->cu_hknight_walk1);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(823558, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:129
void cu_hknight_run1 ()
{
	QCPP_ENTERF(23970, 2);
	float t0;
	// void() cu_hknight_run1 =[ $run1,  cu_hknight_run2 ] {
	QCPP_STATE(29.0f, G->cu_hknight_run2);
	// if (!cu_hkCheckCharge()) return;
	t0 = qc::cu_hkCheckCharge();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_hk_idle_sound();
	qc::cu_hk_idle_sound();
	// cu_ai_run (20);
	qc::cu_ai_run(20.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:134
void cu_hknight_run2 ()
{
	QCPP_ENTERF(23971, 3);
	// void() cu_hknight_run2 =[ $run2,  cu_hknight_run3 ] {cu_ai_run(25);}
	QCPP_STATE(30.0f, G->cu_hknight_run3);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(823571, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:135
void cu_hknight_run3 ()
{
	QCPP_ENTERF(23972, 3);
	// void() cu_hknight_run3 =[ $run3,  cu_hknight_run4 ] {cu_ai_run(18);}
	QCPP_STATE(31.0f, G->cu_hknight_run4);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(823575, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:136
void cu_hknight_run4 ()
{
	QCPP_ENTERF(23973, 3);
	// void() cu_hknight_run4 =[ $run4,  cu_hknight_run5 ] {cu_ai_run(16);}
	QCPP_STATE(32.0f, G->cu_hknight_run5);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(823579, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:137
void cu_hknight_run5 ()
{
	QCPP_ENTERF(23974, 3);
	// void() cu_hknight_run5 =[ $run5,  cu_hknight_run6 ] {cu_ai_run(14);}
	QCPP_STATE(33.0f, G->cu_hknight_run6);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(823583, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:138
void cu_hknight_run6 ()
{
	QCPP_ENTERF(23975, 3);
	// void() cu_hknight_run6 =[ $run6,  cu_hknight_run7 ] {cu_ai_run(25);}
	QCPP_STATE(34.0f, G->cu_hknight_run7);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(823587, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:139
void cu_hknight_run7 ()
{
	QCPP_ENTERF(23976, 3);
	// void() cu_hknight_run7 =[ $run7,  cu_hknight_run8 ] {cu_ai_run(21);}
	QCPP_STATE(35.0f, G->cu_hknight_run8);
	F(OFS_PARM0) = 21.0f;
	QCPP_CALL(823591, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:140
void cu_hknight_run8 ()
{
	QCPP_ENTERF(23977, 3);
	// void() cu_hknight_run8 =[ $run8,  cu_hknight_run1 ] {cu_ai_run(13);}
	QCPP_STATE(36.0f, G->cu_hknight_run1);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(823595, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:144
void cu_hknight_pain1 ()
{
	QCPP_ENTERF(23978, 7);
	// void() cu_hknight_pain1 =[ $pain1,  cu_hknight_pain2 ] { sound (self, cu_CHAN_VOICE, "hknight/pain1.wav", 1, cu_ATTN_NORM);}
	QCPP_STATE(37.0f, G->cu_hknight_pain2);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55563, "hknight/pain1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(823603, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:145
void cu_hknight_pain2 ()
{
	QCPP_ENTERF(23979, 2);
	// void() cu_hknight_pain2 =[ $pain2,  cu_hknight_pain3 ] {}
	QCPP_STATE(38.0f, G->cu_hknight_pain3);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:146
void cu_hknight_pain3 ()
{
	QCPP_ENTERF(23980, 2);
	// void() cu_hknight_pain3 =[ $pain3,  cu_hknight_pain4 ] {}
	QCPP_STATE(39.0f, G->cu_hknight_pain4);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:147
void cu_hknight_pain4 ()
{
	QCPP_ENTERF(23981, 2);
	// void() cu_hknight_pain4 =[ $pain4,  cu_hknight_pain5 ] {}
	QCPP_STATE(40.0f, G->cu_hknight_pain5);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:148
void cu_hknight_pain5 ()
{
	QCPP_ENTERF(23982, 2);
	// void() cu_hknight_pain5 =[ $pain5,  cu_hknight_pain6 ] {}
	QCPP_STATE(41.0f, G->cu_hknight_pain6);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:149
void cu_hknight_pain6 ()
{
	QCPP_ENTERF(23983, 2);
	// void() cu_hknight_pain6 =[ $stand1, cu_hknight_pain7 ] {}
	QCPP_STATE(0.0f, G->cu_hknight_pain7);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:150
void cu_hknight_pain7 ()
{
	QCPP_ENTERF(23984, 2);
	// void() cu_hknight_pain7 =[ $stand5, cu_hknight_run1 ] {}
	QCPP_STATE(4.0f, G->cu_hknight_run1);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:154
void cu_hknight_die1 ()
{
	QCPP_ENTERF(23985, 3);
	// void() cu_hknight_die1 =[ $death1, cu_hknight_die2 ] {cu_ai_forward(10);}
	QCPP_STATE(42.0f, G->cu_hknight_die2);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(823619, 1, qct::cu_ai_forward);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:155
void cu_hknight_die2 ()
{
	QCPP_ENTERF(23986, 3);
	// void() cu_hknight_die2 =[ $death2, cu_hknight_die3 ] {cu_ai_forward(8);}
	QCPP_STATE(43.0f, G->cu_hknight_die3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(823623, 1, qct::cu_ai_forward);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:156
void cu_hknight_die3 ()
{
	QCPP_ENTERF(23987, 5);
	// void() cu_hknight_die3 =[ $death3, cu_hknight_die4 ]
	QCPP_STATE(44.0f, G->cu_hknight_die4);
	// {self.solid = cu_SOLID_NOT; cu_ai_forward(7);}
	QSETF(G->self, fld::solid, 823626, 0.0f);
	qc::cu_ai_forward(7.0f);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:158
void cu_hknight_die4 ()
{
	QCPP_ENTERF(23988, 2);
	// void() cu_hknight_die4 =[ $death4, cu_hknight_die5 ] {}
	QCPP_STATE(45.0f, G->cu_hknight_die5);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:159
void cu_hknight_die5 ()
{
	QCPP_ENTERF(23989, 2);
	// void() cu_hknight_die5 =[ $death5, cu_hknight_die6 ] {}
	QCPP_STATE(46.0f, G->cu_hknight_die6);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:160
void cu_hknight_die6 ()
{
	QCPP_ENTERF(23990, 2);
	// void() cu_hknight_die6 =[ $death6, cu_hknight_die7 ] {}
	QCPP_STATE(47.0f, G->cu_hknight_die7);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:161
void cu_hknight_die7 ()
{
	QCPP_ENTERF(23991, 2);
	// void() cu_hknight_die7 =[ $death7, cu_hknight_die8 ] {}
	QCPP_STATE(48.0f, G->cu_hknight_die8);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:162
void cu_hknight_die8 ()
{
	QCPP_ENTERF(23992, 3);
	// void() cu_hknight_die8 =[ $death8, cu_hknight_die9 ] {cu_ai_forward(10);}
	QCPP_STATE(49.0f, G->cu_hknight_die9);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(823641, 1, qct::cu_ai_forward);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:163
void cu_hknight_die9 ()
{
	QCPP_ENTERF(23993, 3);
	// void() cu_hknight_die9 =[ $death9, cu_hknight_die10 ] {cu_ai_forward(11);}
	QCPP_STATE(50.0f, G->cu_hknight_die10);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(823645, 1, qct::cu_ai_forward);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:164
void cu_hknight_die10 ()
{
	QCPP_ENTERF(23994, 2);
	// void() cu_hknight_die10 =[ $death10, cu_hknight_die11 ] {}
	QCPP_STATE(51.0f, G->cu_hknight_die11);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:165
void cu_hknight_die11 ()
{
	QCPP_ENTERF(23995, 2);
	// void() cu_hknight_die11 =[ $death11, cu_hknight_die12 ] {}
	QCPP_STATE(52.0f, G->cu_hknight_die12);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:166
void cu_hknight_die12 ()
{
	QCPP_ENTERF(23996, 2);
	// void() cu_hknight_die12 =[ $death12, cu_SUB_Null ] {}
	QCPP_STATE(53.0f, G->cu_SUB_Null);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:168
void cu_hknight_dieb1 ()
{
	QCPP_ENTERF(23997, 2);
	// void() cu_hknight_dieb1 =[ $deathb1, cu_hknight_dieb2 ] {}
	QCPP_STATE(54.0f, G->cu_hknight_dieb2);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:169
void cu_hknight_dieb2 ()
{
	QCPP_ENTERF(23998, 2);
	// void() cu_hknight_dieb2 =[ $deathb2, cu_hknight_dieb3 ] {}
	QCPP_STATE(55.0f, G->cu_hknight_dieb3);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:170
void cu_hknight_dieb3 ()
{
	QCPP_ENTERF(23999, 4);
	// void() cu_hknight_dieb3 =[ $deathb3, cu_hknight_dieb4 ]
	QCPP_STATE(56.0f, G->cu_hknight_dieb4);
	// {self.solid = cu_SOLID_NOT;}
	QSETF(G->self, fld::solid, 823658, 0.0f);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:172
void cu_hknight_dieb4 ()
{
	QCPP_ENTERF(24000, 2);
	// void() cu_hknight_dieb4 =[ $deathb4, cu_hknight_dieb5 ] {}
	QCPP_STATE(57.0f, G->cu_hknight_dieb5);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:173
void cu_hknight_dieb5 ()
{
	QCPP_ENTERF(24001, 2);
	// void() cu_hknight_dieb5 =[ $deathb5, cu_hknight_dieb6 ] {}
	QCPP_STATE(58.0f, G->cu_hknight_dieb6);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:174
void cu_hknight_dieb6 ()
{
	QCPP_ENTERF(24002, 2);
	// void() cu_hknight_dieb6 =[ $deathb6, cu_hknight_dieb7 ] {}
	QCPP_STATE(59.0f, G->cu_hknight_dieb7);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:175
void cu_hknight_dieb7 ()
{
	QCPP_ENTERF(24003, 2);
	// void() cu_hknight_dieb7 =[ $deathb7, cu_hknight_dieb8 ] {}
	QCPP_STATE(60.0f, G->cu_hknight_dieb8);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:176
void cu_hknight_dieb8 ()
{
	QCPP_ENTERF(24004, 2);
	// void() cu_hknight_dieb8 =[ $deathb8, cu_hknight_dieb9 ] {}
	QCPP_STATE(61.0f, G->cu_hknight_dieb9);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:177
void cu_hknight_dieb9 ()
{
	QCPP_ENTERF(24005, 2);
	// void() cu_hknight_dieb9 =[ $deathb9, cu_SUB_Null ] {}
	QCPP_STATE(62.0f, G->cu_SUB_Null);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:180
void cu_hknight_die ()
{
	QCPP_ENTERF(24006, 3);
	float t0;
	// if (self.health < -40)
	if (E(G->self)->health < -40.0f)
	{
		// cu_Gib ("progs/h_hellkn.mdl", self.health);
		qc::cu_Gib(QSTR(53710, "progs/h_hellkn.mdl"), E(G->self)->health);
		// return;
		QCPP_LEAVE(); return;
	}
	// sound (self, cu_CHAN_VOICE, "hknight/death1.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55562, "hknight/death1.wav"), 1.0f, G->TRUE_);
	// if (random() > 0.5)
	t0 = qbi::random() > 0.5f;
	if (QI(t0))
	{
		// cu_hknight_die1 ();
		qc::cu_hknight_die1();
		// }
		QCPP_LEAVE(); return;
	}
	// cu_hknight_dieb1 ();
	qc::cu_hknight_dieb1();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:237
void cu_hknight_bolt (glm::vec3 cu_dir, glm::vec3 cu_org)
{
	QCPP_ENTERF(24007, 2);
	float t0;
	int cu_spike;
	glm::vec3 v0;
	// if (cu_skill == 3)
	if (G->cu_skill == 3.0f)
	{
		// cu_spike = cu_launch_projectile(self.origin + cu_org + cu_dir * 20, cu_dir * 600, "knightspike"); // FLYMISSILE
		v0 = (E(G->self)->origin + cu_org) + (cu_dir * 20.0f);
		cu_spike = qc::cu_launch_projectile(v0, cu_dir * 600.0f, QSTR(55222, "knightspike"));
		// cu_SUB_ChangeModel (cu_spike, VR_ModelOr("progs/k_spike2.mdl", "progs/k_spike.mdl"));
		I(OFS_RETURN) = qc::VR_ModelOr(QSTR(76083, "progs/k_spike2.mdl"), QSTR(55560, "progs/k_spike.mdl"));
		qc::cu_SUB_ChangeModel(cu_spike, QI(F(OFS_RETURN)));
		// cu_spike.dmg = 16 + 8 * random();
		t0 = 8.0f * qbi::random();
		QSETF(cu_spike, fld::dmg, 823714, 16.0f + t0);
		// else
		// cu_spike = cu_launch_projectile(self.origin + cu_org + cu_dir * 20, cu_dir * 400, "knightspike"); // FLYMISSILE
	}
	else
	{
		v0 = (E(G->self)->origin + cu_org) + (cu_dir * 20.0f);
		cu_spike = qc::cu_launch_projectile(v0, cu_dir * 400.0f, QSTR(55222, "knightspike"));
		// cu_SUB_ChangeModel (cu_spike, "progs/k_spike.mdl");
		qc::cu_SUB_ChangeModel(cu_spike, QSTR(55560, "progs/k_spike.mdl"));
		// cu_spike.dmg = 8;
		QSETF(cu_spike, fld::dmg, 823730, 8.0f);
		// cu_spike.touch = cu_spike_touch;
	}
	QSETI(cu_spike, fld::touch, 823732, G->cu_spike_touch);
	// sound (self, cu_CHAN_WEAPON, "hknight/attack1.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(55561, "hknight/attack1.wav"), 1.0f, G->TRUE_);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:257
void cu_hknight_shot (float cu_h_offset, float cu_v_offset)
{
	QCPP_ENTERF(24008, 1);
	float cu_badaim;
	glm::vec3 cu_offang, cu_vec;
	// cu_vec = cu_enemy_vispos() - self.origin;
	QSETV(OFS_RETURN, qc::cu_enemy_vispos());
	cu_vec = QV(OFS_RETURN) - E(G->self)->origin;
	// cu_vec += cu_enemy_aim_vertical();
	cu_vec = cu_vec + qc::cu_enemy_aim_vertical();
	// cu_offang = vectoangles(cu_vec);
	cu_offang = QBUILTINV(qb::vectoangles, cu_vec);
	// cu_offang_y = cu_offang_y + cu_h_offset * 6;
	cu_offang.y = cu_offang.y + (cu_h_offset * 6.0f);
	// cu_offang_x = -cu_offang_x;
	cu_offang.x = 0.0f - cu_offang.x;
	// cu_badaim = cu_angledif(vectoyaw(cu_vec), cu_offang_y) - 45;
	cu_badaim = qc::cu_angledif(QBUILTINF(qb::vectoyaw, cu_vec), cu_offang.y) - 45.0f;
	// cu_badaim = cu_max(0, cu_badaim);
	cu_badaim = qc::cu_max(0.0f, cu_badaim);
	// cu_badaim = cu_badaim / 135;
	cu_badaim = cu_badaim / 135.0f;
	// cu_vec = cu_lerpVector(cu_offang, self.angles + '0 6 0' * cu_h_offset, cu_badaim);
	cu_vec = qc::cu_lerpVector(cu_offang, E(G->self)->angles + (glm::vec3(0.0f, 6.0f, 0.0f) * cu_h_offset), cu_badaim);
	// makevectors(cu_vec);
	QBUILTIN(qb::makevectors, cu_vec);
	// cu_vec = normalize(v_forward) + '0 0 0.05' * cu_v_offset;
	QSETV(OFS_RETURN, qbi::normalize(G->v_forward));
	cu_vec = QV(OFS_RETURN) + (glm::vec3(0.0f, 0.0f, 0.0500000007f) * cu_v_offset);
	// cu_hknight_bolt(cu_vec, '0 0 8');
	qc::cu_hknight_bolt(cu_vec, glm::vec3(0.0f, 0.0f, 8.0f));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:280
void cu_hknight_shot2 (float cu_v_offset)
{
	QCPP_ENTERF(24009, 1);
	glm::vec3 cu_vec;
	// cu_vec = cu_enemy_vispos() - self.origin;
	QSETV(OFS_RETURN, qc::cu_enemy_vispos());
	cu_vec = QV(OFS_RETURN) - E(G->self)->origin;
	// cu_vec += cu_enemy_aim_vertical();
	cu_vec = cu_vec + qc::cu_enemy_aim_vertical();
	// cu_vec = normalize(cu_vec) + '0 0 0.02' * cu_v_offset;
	QSETV(OFS_RETURN, qbi::normalize(cu_vec));
	cu_vec = QV(OFS_RETURN) + (glm::vec3(0.0f, 0.0f, 0.0199999996f) * cu_v_offset);
	// cu_hknight_bolt(cu_vec, '0 0 22');
	qc::cu_hknight_bolt(cu_vec, glm::vec3(0.0f, 0.0f, 22.0f));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:292
void cu_hknight_magicnm1 ()
{
	QCPP_ENTERF(24010, 2);
	// void() cu_hknight_magicnm1 =[ $magica1, /* 79 ./ cu_hknight_magicnm2 ] {cu_ai_face();cu_ai_forward(1);}
	QCPP_STATE(79.0f, G->cu_hknight_magicnm2);
	QCPP_CALL(823795, 0, qct::cu_ai_face);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(823797, 1, qct::cu_ai_forward);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:293
void cu_hknight_magicnm2 ()
{
	QCPP_ENTERF(24011, 2);
	// void() cu_hknight_magicnm2 =[ $magica2, /* 80 ./ cu_hknight_magicnm3 ] {cu_ai_face();cu_ai_forward(1);}
	QCPP_STATE(80.0f, G->cu_hknight_magicnm3);
	QCPP_CALL(823800, 0, qct::cu_ai_face);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(823802, 1, qct::cu_ai_forward);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:294
void cu_hknight_magicnm3 ()
{
	QCPP_ENTERF(24012, 2);
	// void() cu_hknight_magicnm3 =[ $magica3, /* 81 ./ cu_hknight_magicnm4 ] {cu_ai_face();}
	QCPP_STATE(81.0f, G->cu_hknight_magicnm4);
	QCPP_CALL(823805, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:295
void cu_hknight_magicnm4 ()
{
	QCPP_ENTERF(24013, 2);
	// void() cu_hknight_magicnm4 =[ $magica4, /* 82 ./ cu_hknight_magicnm5 ] {cu_ai_face();}
	QCPP_STATE(82.0f, G->cu_hknight_magicnm5);
	QCPP_CALL(823808, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:296
void cu_hknight_magicnm5 ()
{
	QCPP_ENTERF(24014, 2);
	// void() cu_hknight_magicnm5 =[ $magica6, /* 84 ./ cu_hknight_magicnm6 ] {cu_ai_face();}
	QCPP_STATE(84.0f, G->cu_hknight_magicnm6);
	QCPP_CALL(823811, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:297
void cu_hknight_magicnm6 ()
{
	QCPP_ENTERF(24015, 2);
	// void() cu_hknight_magicnm6 =[ $magica7, /* 85 ./ cu_hknight_magicnm7 ] {cu_ai_face();}
	QCPP_STATE(85.0f, G->cu_hknight_magicnm7);
	QCPP_CALL(823814, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:298
void cu_hknight_magicnm7 ()
{
	QCPP_ENTERF(24016, 2);
	// void() cu_hknight_magicnm7 =[ $magica5, /* 83 ./ cu_hknight_magicnm8 ] {cu_ai_face();}
	QCPP_STATE(83.0f, G->cu_hknight_magicnm8);
	QCPP_CALL(823817, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:299
void cu_hknight_magicnm8 ()
{
	QCPP_ENTERF(24017, 2);
	// void() cu_hknight_magicnm8 =[ $magica8, /* 86 ./ cu_hknight_magicnm9 ] {cu_nmfast(); cu_ai_face();}
	QCPP_STATE(86.0f, G->cu_hknight_magicnm9);
	QCPP_CALL(823820, 0, qct::cu_nmfast);
	QCPP_CALL(823821, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:300
void cu_hknight_magicnm9 ()
{
	QCPP_ENTERF(24018, 2);
	// void() cu_hknight_magicnm9 =[ $magicb7, /* *99 ./ cu_hknight_magicnm10 ] {cu_nmfast(); cu_ai_face(); cu_hknight_shot2(2); cu_ai_back(1);}
	QCPP_STATE(99.0f, G->cu_hknight_magicnm10);
	QCPP_CALL(823824, 0, qct::cu_nmfast);
	QCPP_CALL(823825, 0, qct::cu_ai_face);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(823827, 1, qct::cu_hknight_shot2);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(823829, 1, qct::cu_ai_back);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:301
void cu_hknight_magicnm10 ()
{
	QCPP_ENTERF(24019, 2);
	// void() cu_hknight_magicnm10 =[ $magicb11, /* *103 ./ cu_hknight_magicnm11 ] {cu_nmfast(); cu_ai_face(); cu_hknight_shot2(1);}
	QCPP_STATE(103.0f, G->cu_hknight_magicnm11);
	QCPP_CALL(823832, 0, qct::cu_nmfast);
	QCPP_CALL(823833, 0, qct::cu_ai_face);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(823835, 1, qct::cu_hknight_shot2);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:302
void cu_hknight_magicnm11 ()
{
	QCPP_ENTERF(24020, 2);
	// void() cu_hknight_magicnm11 =[ $magicb9, /* *101 ./ cu_hknight_magicnm12 ] {cu_nmfast(); cu_ai_face(); cu_hknight_shot2(0);}
	QCPP_STATE(101.0f, G->cu_hknight_magicnm12);
	QCPP_CALL(823838, 0, qct::cu_nmfast);
	QCPP_CALL(823839, 0, qct::cu_ai_face);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(823841, 1, qct::cu_hknight_shot2);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:303
void cu_hknight_magicnm12 ()
{
	QCPP_ENTERF(24021, 2);
	// void() cu_hknight_magicnm12 =[ $magicb10, /* *102 ./ cu_hknight_magicnm13 ] {cu_nmfast(); cu_ai_face(); cu_hknight_shot2(-1);}
	QCPP_STATE(102.0f, G->cu_hknight_magicnm13);
	QCPP_CALL(823844, 0, qct::cu_nmfast);
	QCPP_CALL(823845, 0, qct::cu_ai_face);
	F(OFS_PARM0) = -1.0f;
	QCPP_CALL(823847, 1, qct::cu_hknight_shot2);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:304
void cu_hknight_magicnm13 ()
{
	QCPP_ENTERF(24022, 2);
	// void() cu_hknight_magicnm13 =[ $magicb6, /* *98 ./ cu_hknight_magicnm14 ] {cu_nmfast(); cu_ai_face(); cu_hknight_shot2(-2);}
	QCPP_STATE(98.0f, G->cu_hknight_magicnm14);
	QCPP_CALL(823850, 0, qct::cu_nmfast);
	QCPP_CALL(823851, 0, qct::cu_ai_face);
	F(OFS_PARM0) = -2.0f;
	QCPP_CALL(823853, 1, qct::cu_hknight_shot2);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:305
void cu_hknight_magicnm14 ()
{
	QCPP_ENTERF(24023, 2);
	// void() cu_hknight_magicnm14 =[ $magicb4, /* 96 ./ cu_hknight_magicnm15 ] {cu_nmfast();}
	QCPP_STATE(96.0f, G->cu_hknight_magicnm15);
	QCPP_CALL(823856, 0, qct::cu_nmfast);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:306
void cu_hknight_magicnm15 ()
{
	QCPP_ENTERF(24024, 2);
	// void() cu_hknight_magicnm15 =[ $magicb3, /* 95 ./ cu_hknight_magicnm16 ] {}
	QCPP_STATE(95.0f, G->cu_hknight_magicnm16);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:307
void cu_hknight_magicnm16 ()
{
	QCPP_ENTERF(24025, 3);
	// void() cu_hknight_magicnm16 =[ $magicb2, /* 94 ./ cu_hknight_magicnm17 ] {cu_ai_back(1);}
	QCPP_STATE(94.0f, G->cu_hknight_magicnm17);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(823862, 1, qct::cu_ai_back);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:308
void cu_hknight_magicnm17 ()
{
	QCPP_ENTERF(24026, 3);
	// void() cu_hknight_magicnm17 =[ $magicb1, /* 93 ./ cu_hknight_run1 ]   {cu_ai_back(1);cu_ai_face();}
	QCPP_STATE(93.0f, G->cu_hknight_run1);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(823866, 1, qct::cu_ai_back);
	QCPP_CALL(823867, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:313
void cu_hknight_magicc1 ()
{
	QCPP_ENTERF(24027, 2);
	// void() cu_hknight_magicc1 =[ $magicc1, cu_hknight_magicc2 ] {cu_ai_face();}
	QCPP_STATE(155.0f, G->cu_hknight_magicc2);
	QCPP_CALL(823870, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:314
void cu_hknight_magicc2 ()
{
	QCPP_ENTERF(24028, 2);
	// void() cu_hknight_magicc2 =[ $magicc2, cu_hknight_magicc3 ] {cu_ai_face();}
	QCPP_STATE(156.0f, G->cu_hknight_magicc3);
	QCPP_CALL(823873, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:315
void cu_hknight_magicc3 ()
{
	QCPP_ENTERF(24029, 2);
	// void() cu_hknight_magicc3 =[ $magicc3, cu_hknight_magicc4 ] {cu_ai_face();}
	QCPP_STATE(157.0f, G->cu_hknight_magicc4);
	QCPP_CALL(823876, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:316
void cu_hknight_magicc4 ()
{
	QCPP_ENTERF(24030, 2);
	// void() cu_hknight_magicc4 =[ $magicc4, cu_hknight_magicc5 ] {cu_ai_face();}
	QCPP_STATE(158.0f, G->cu_hknight_magicc5);
	QCPP_CALL(823879, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:317
void cu_hknight_magicc5 ()
{
	QCPP_ENTERF(24031, 2);
	// void() cu_hknight_magicc5 =[ $magicc5, cu_hknight_magicc6 ] {cu_nmfast(); cu_ai_face();
	QCPP_STATE(159.0f, G->cu_hknight_magicc6);
	qc::cu_nmfast();
	qc::cu_ai_face();
	// if (cu_skill == 3)
	if (G->cu_skill == 3.0f)
	{
		// self.think = cu_hknight_magicc6nm;
		QSETI(G->self, fld::think, 823886, G->cu_hknight_magicc6nm);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:321
void cu_hknight_magicc6 ()
{
	QCPP_ENTERF(24032, 2);
	// void() cu_hknight_magicc6 =[ $magicc6, cu_hknight_magicc7 ] {cu_ai_face(); cu_hknight_shot(-2, cu_crandom());}
	QCPP_STATE(160.0f, G->cu_hknight_magicc7);
	QCPP_CALL(823890, 0, qct::cu_ai_face);
	QCPP_CALL(823891, 0, qct::cu_crandom);
	F(OFS_PARM0) = -2.0f;
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_CALL(823894, 2, qct::cu_hknight_shot);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:322
void cu_hknight_magicc7 ()
{
	QCPP_ENTERF(24033, 2);
	// void() cu_hknight_magicc7 =[ $magicc7, cu_hknight_magicc8 ] {cu_ai_face(); cu_hknight_shot(-1, cu_crandom());}
	QCPP_STATE(161.0f, G->cu_hknight_magicc8);
	QCPP_CALL(823897, 0, qct::cu_ai_face);
	QCPP_CALL(823898, 0, qct::cu_crandom);
	F(OFS_PARM0) = -1.0f;
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_CALL(823901, 2, qct::cu_hknight_shot);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:323
void cu_hknight_magicc8 ()
{
	QCPP_ENTERF(24034, 2);
	// void() cu_hknight_magicc8 =[ $magicc8, cu_hknight_magicc9 ] {cu_ai_face(); cu_hknight_shot( 0, cu_crandom());}
	QCPP_STATE(162.0f, G->cu_hknight_magicc9);
	QCPP_CALL(823904, 0, qct::cu_ai_face);
	QCPP_CALL(823905, 0, qct::cu_crandom);
	F(OFS_PARM0) = 0.0f;
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_CALL(823908, 2, qct::cu_hknight_shot);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:324
void cu_hknight_magicc9 ()
{
	QCPP_ENTERF(24035, 2);
	// void() cu_hknight_magicc9 =[ $magicc9, cu_hknight_magicc10] {cu_ai_face(); cu_hknight_shot( 1, cu_crandom());}
	QCPP_STATE(163.0f, G->cu_hknight_magicc10);
	QCPP_CALL(823911, 0, qct::cu_ai_face);
	QCPP_CALL(823912, 0, qct::cu_crandom);
	F(OFS_PARM0) = 1.0f;
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_CALL(823915, 2, qct::cu_hknight_shot);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:325
void cu_hknight_magicc10 ()
{
	QCPP_ENTERF(24036, 2);
	// void() cu_hknight_magicc10 =[ $magicc10, cu_hknight_magicc11] {cu_ai_face(); cu_hknight_shot( 2, cu_crandom());}
	QCPP_STATE(164.0f, G->cu_hknight_magicc11);
	QCPP_CALL(823918, 0, qct::cu_ai_face);
	QCPP_CALL(823919, 0, qct::cu_crandom);
	F(OFS_PARM0) = 2.0f;
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_CALL(823922, 2, qct::cu_hknight_shot);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:326
void cu_hknight_magicc11 ()
{
	QCPP_ENTERF(24037, 2);
	// void() cu_hknight_magicc11 =[ $magicc11, cu_hknight_run1]   {cu_ai_face(); cu_hknight_shot( 3, cu_crandom());}
	QCPP_STATE(165.0f, G->cu_hknight_run1);
	QCPP_CALL(823925, 0, qct::cu_ai_face);
	QCPP_CALL(823926, 0, qct::cu_crandom);
	F(OFS_PARM0) = 3.0f;
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_CALL(823929, 2, qct::cu_hknight_shot);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:329
void cu_hknight_magicc6nm ()
{
	QCPP_ENTERF(24038, 2);
	// void() cu_hknight_magicc6nm =[ $magicc6, cu_hknight_magicc7nm ] {cu_nmfast(); cu_ai_face(); cu_hknight_shot(-2.6, cu_crandom() ); cu_hknight_shot(-1.6, cu_crand
	QCPP_STATE(160.0f, G->cu_hknight_magicc7nm);
	QCPP_CALL(823932, 0, qct::cu_nmfast);
	QCPP_CALL(823933, 0, qct::cu_ai_face);
	QCPP_CALL(823934, 0, qct::cu_crandom);
	F(OFS_PARM0) = -2.5999999f;
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_CALL(823937, 2, qct::cu_hknight_shot);
	QCPP_CALL(823938, 0, qct::cu_crandom);
	F(OFS_PARM0) = -1.60000002f;
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_CALL(823941, 2, qct::cu_hknight_shot);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:330
void cu_hknight_magicc7nm ()
{
	QCPP_ENTERF(24039, 2);
	// void() cu_hknight_magicc7nm =[ $magicc7, cu_hknight_magicc8nm ] {cu_nmfast(); cu_ai_face(); cu_hknight_shot( -0.6, cu_crandom() ); }
	QCPP_STATE(161.0f, G->cu_hknight_magicc8nm);
	QCPP_CALL(823944, 0, qct::cu_nmfast);
	QCPP_CALL(823945, 0, qct::cu_ai_face);
	QCPP_CALL(823946, 0, qct::cu_crandom);
	F(OFS_PARM0) = -0.600000024f;
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_CALL(823949, 2, qct::cu_hknight_shot);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:331
void cu_hknight_magicc8nm ()
{
	QCPP_ENTERF(24040, 2);
	// void() cu_hknight_magicc8nm =[ $magicc8, cu_hknight_magicc9nm ] {cu_nmfast(); cu_ai_face(); cu_hknight_shot(0, cu_crandom()); }
	QCPP_STATE(162.0f, G->cu_hknight_magicc9nm);
	QCPP_CALL(823952, 0, qct::cu_nmfast);
	QCPP_CALL(823953, 0, qct::cu_ai_face);
	QCPP_CALL(823954, 0, qct::cu_crandom);
	F(OFS_PARM0) = 0.0f;
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_CALL(823957, 2, qct::cu_hknight_shot);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:332
void cu_hknight_magicc9nm ()
{
	QCPP_ENTERF(24041, 2);
	// void() cu_hknight_magicc9nm =[ $magicc9, cu_hknight_magicc10nm ] {cu_nmfast(); cu_ai_face(); cu_hknight_shot( 0.6, cu_crandom() );}
	QCPP_STATE(163.0f, G->cu_hknight_magicc10nm);
	QCPP_CALL(823960, 0, qct::cu_nmfast);
	QCPP_CALL(823961, 0, qct::cu_ai_face);
	QCPP_CALL(823962, 0, qct::cu_crandom);
	F(OFS_PARM0) = 0.600000024f;
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_CALL(823965, 2, qct::cu_hknight_shot);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:333
void cu_hknight_magicc10nm ()
{
	QCPP_ENTERF(24042, 2);
	// void() cu_hknight_magicc10nm =[ $magicc10, cu_hknight_magicc11nm ] {cu_nmfast(); cu_ai_face(); cu_hknight_shot( 1.6, cu_crandom() ); cu_hknight_shot( 2.6, cu_cr
	QCPP_STATE(164.0f, G->cu_hknight_magicc11nm);
	QCPP_CALL(823968, 0, qct::cu_nmfast);
	QCPP_CALL(823969, 0, qct::cu_ai_face);
	QCPP_CALL(823970, 0, qct::cu_crandom);
	F(OFS_PARM0) = 1.60000002f;
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_CALL(823973, 2, qct::cu_hknight_shot);
	QCPP_CALL(823974, 0, qct::cu_crandom);
	F(OFS_PARM0) = 2.5999999f;
	F(OFS_PARM1) = F(OFS_RETURN);
	QCPP_CALL(823977, 2, qct::cu_hknight_shot);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:334
void cu_hknight_magicc11nm ()
{
	QCPP_ENTERF(24043, 2);
	// void() cu_hknight_magicc11nm =[ $magicc11, cu_hknight_run1]      {cu_nmfast(); }
	QCPP_STATE(165.0f, G->cu_hknight_run1);
	QCPP_CALL(823980, 0, qct::cu_nmfast);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:338
void cu_hknight_char_a1 ()
{
	QCPP_ENTERF(24044, 2);
	// void() cu_hknight_char_a1 =[ $char_a1, cu_hknight_char_a2 ] {cu_nmfast();cu_ai_rush(20);}
	QCPP_STATE(63.0f, G->cu_hknight_char_a2);
	QCPP_CALL(823983, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(823985, 1, qct::cu_ai_rush);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:339
void cu_hknight_char_a2 ()
{
	QCPP_ENTERF(24045, 2);
	// void() cu_hknight_char_a2 =[ $char_a2, cu_hknight_char_a3 ] {cu_nmfast();cu_ai_rush(25);}
	QCPP_STATE(64.0f, G->cu_hknight_char_a3);
	QCPP_CALL(823988, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(823990, 1, qct::cu_ai_rush);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:340
void cu_hknight_char_a3 ()
{
	QCPP_ENTERF(24046, 2);
	// void() cu_hknight_char_a3 =[ $char_a3, cu_hknight_char_a4 ] {cu_nmfast();cu_ai_rush(18);  }
	QCPP_STATE(65.0f, G->cu_hknight_char_a4);
	QCPP_CALL(823993, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(823995, 1, qct::cu_ai_rush);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:341
void cu_hknight_char_a4 ()
{
	QCPP_ENTERF(24047, 2);
	// void() cu_hknight_char_a4 =[ $char_a4, cu_hknight_char_a5 ] {cu_nmfast();cu_ai_rush(16); cu_ai_melee(); }
	QCPP_STATE(66.0f, G->cu_hknight_char_a5);
	QCPP_CALL(823998, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(824000, 1, qct::cu_ai_rush);
	QCPP_CALL(824001, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:342
void cu_hknight_char_a5 ()
{
	QCPP_ENTERF(24048, 2);
	// void() cu_hknight_char_a5 =[ $char_a5, cu_hknight_char_a6 ] {cu_nmfast();cu_ai_rush(14); cu_ai_melee(); }
	QCPP_STATE(67.0f, G->cu_hknight_char_a6);
	QCPP_CALL(824004, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(824006, 1, qct::cu_ai_rush);
	QCPP_CALL(824007, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:343
void cu_hknight_char_a6 ()
{
	QCPP_ENTERF(24049, 2);
	// void() cu_hknight_char_a6 =[ $char_a6, cu_hknight_char_a7 ] {cu_nmfast();cu_ai_rush(20); cu_ai_melee(); }
	QCPP_STATE(68.0f, G->cu_hknight_char_a7);
	QCPP_CALL(824010, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(824012, 1, qct::cu_ai_rush);
	QCPP_CALL(824013, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:344
void cu_hknight_char_a7 ()
{
	QCPP_ENTERF(24050, 2);
	// void() cu_hknight_char_a7 =[ $char_a7, cu_hknight_char_a8 ] {cu_nmfast();cu_ai_rush(21);  }
	QCPP_STATE(69.0f, G->cu_hknight_char_a8);
	QCPP_CALL(824016, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 21.0f;
	QCPP_CALL(824018, 1, qct::cu_ai_rush);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:345
void cu_hknight_char_a8 ()
{
	QCPP_ENTERF(24051, 2);
	// void() cu_hknight_char_a8 =[ $char_a8, cu_hknight_char_a9 ] {cu_nmfast();cu_ai_rush(13); }
	QCPP_STATE(70.0f, G->cu_hknight_char_a9);
	QCPP_CALL(824021, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(824023, 1, qct::cu_ai_rush);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:346
void cu_hknight_char_a9 ()
{
	QCPP_ENTERF(24052, 2);
	// void() cu_hknight_char_a9 =[ $char_a9, cu_hknight_char_a10] {cu_nmfast();cu_ai_rush(20);  }
	QCPP_STATE(71.0f, G->cu_hknight_char_a10);
	QCPP_CALL(824026, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(824028, 1, qct::cu_ai_rush);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:347
void cu_hknight_char_a10 ()
{
	QCPP_ENTERF(24053, 2);
	// void() cu_hknight_char_a10=[ $char_a10, cu_hknight_char_a11] {cu_nmfast();cu_ai_rush(20); cu_ai_melee();}
	QCPP_STATE(72.0f, G->cu_hknight_char_a11);
	QCPP_CALL(824031, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(824033, 1, qct::cu_ai_rush);
	QCPP_CALL(824034, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:348
void cu_hknight_char_a11 ()
{
	QCPP_ENTERF(24054, 2);
	// void() cu_hknight_char_a11=[ $char_a11, cu_hknight_char_a12] {cu_nmfast();cu_ai_rush(18); cu_ai_melee();}
	QCPP_STATE(73.0f, G->cu_hknight_char_a12);
	QCPP_CALL(824037, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(824039, 1, qct::cu_ai_rush);
	QCPP_CALL(824040, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:349
void cu_hknight_char_a12 ()
{
	QCPP_ENTERF(24055, 2);
	// void() cu_hknight_char_a12=[ $char_a12, cu_hknight_char_a13] {cu_nmfast();cu_ai_rush(16); cu_ai_melee();}
	QCPP_STATE(74.0f, G->cu_hknight_char_a13);
	QCPP_CALL(824043, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(824045, 1, qct::cu_ai_rush);
	QCPP_CALL(824046, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:350
void cu_hknight_char_a13 ()
{
	QCPP_ENTERF(24056, 2);
	// void() cu_hknight_char_a13=[ $char_a13, cu_hknight_char_a14] {cu_nmfast();cu_ai_rush(14); cu_ai_melee();}
	QCPP_STATE(75.0f, G->cu_hknight_char_a14);
	QCPP_CALL(824049, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(824051, 1, qct::cu_ai_rush);
	QCPP_CALL(824052, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:351
void cu_hknight_char_a14 ()
{
	QCPP_ENTERF(24057, 2);
	// void() cu_hknight_char_a14=[ $char_a14, cu_hknight_char_a15] {cu_nmfast();cu_ai_rush(25);  }
	QCPP_STATE(76.0f, G->cu_hknight_char_a15);
	QCPP_CALL(824055, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(824057, 1, qct::cu_ai_rush);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:352
void cu_hknight_char_a15 ()
{
	QCPP_ENTERF(24058, 2);
	// void() cu_hknight_char_a15=[ $char_a15, cu_hknight_char_a16] {cu_nmfast();cu_ai_rush(21);}
	QCPP_STATE(77.0f, G->cu_hknight_char_a16);
	QCPP_CALL(824060, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 21.0f;
	QCPP_CALL(824062, 1, qct::cu_ai_rush);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:353
void cu_hknight_char_a16 ()
{
	QCPP_ENTERF(24059, 2);
	// void() cu_hknight_char_a16=[ $char_a16, cu_hknight_run1 ] {cu_nmfast();cu_ai_rush(13);}
	QCPP_STATE(78.0f, G->cu_hknight_run1);
	QCPP_CALL(824065, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(824067, 1, qct::cu_ai_rush);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:357
void cu_hknight_char_b1 ()
{
	QCPP_ENTERF(24060, 2);
	bool t0;
	// void() cu_hknight_char_b1 =[ $char_b1, cu_hknight_char_b2 ] {
	QCPP_STATE(106.0f, G->cu_hknight_char_b2);
	// if (cu_hkCheckContinueCharge()) return;
	t0 = qc::cu_hkCheckContinueCharge() != 0.0f;
	if (t0)
	{
		QCPP_LEAVE(); return;
	}
	// cu_ai_rush(23);
	qc::cu_ai_rush(23.0f);
	// cu_ai_melee();
	qc::cu_ai_melee();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:362
void cu_hknight_char_b2 ()
{
	QCPP_ENTERF(24061, 3);
	// void() cu_hknight_char_b2 =[ $char_b2, cu_hknight_char_b3 ] {cu_ai_rush(17); cu_ai_melee();}
	QCPP_STATE(107.0f, G->cu_hknight_char_b3);
	F(OFS_PARM0) = 17.0f;
	QCPP_CALL(824080, 1, qct::cu_ai_rush);
	QCPP_CALL(824081, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:363
void cu_hknight_char_b3 ()
{
	QCPP_ENTERF(24062, 3);
	// void() cu_hknight_char_b3 =[ $char_b3, cu_hknight_char_b4 ] {cu_ai_rush(12); cu_ai_melee();}
	QCPP_STATE(108.0f, G->cu_hknight_char_b4);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(824085, 1, qct::cu_ai_rush);
	QCPP_CALL(824086, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:364
void cu_hknight_char_b4 ()
{
	QCPP_ENTERF(24063, 3);
	// void() cu_hknight_char_b4 =[ $char_b4, cu_hknight_char_b5 ] {cu_ai_rush(22); cu_ai_melee();}
	QCPP_STATE(109.0f, G->cu_hknight_char_b5);
	F(OFS_PARM0) = 22.0f;
	QCPP_CALL(824090, 1, qct::cu_ai_rush);
	QCPP_CALL(824091, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:365
void cu_hknight_char_b5 ()
{
	QCPP_ENTERF(24064, 3);
	// void() cu_hknight_char_b5 =[ $char_b5, cu_hknight_char_b6 ] {cu_ai_rush(18); cu_ai_melee();}
	QCPP_STATE(110.0f, G->cu_hknight_char_b6);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(824095, 1, qct::cu_ai_rush);
	QCPP_CALL(824096, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:366
void cu_hknight_char_b6 ()
{
	QCPP_ENTERF(24065, 3);
	// void() cu_hknight_char_b6 =[ $char_b6, cu_hknight_char_b1 ] {cu_ai_rush(8); cu_ai_melee();}
	QCPP_STATE(111.0f, G->cu_hknight_char_b1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(824100, 1, qct::cu_ai_rush);
	QCPP_CALL(824101, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:370
void cu_hknight_slice1 ()
{
	QCPP_ENTERF(24066, 3);
	// void() cu_hknight_slice1 =[ $slice1, cu_hknight_slice2 ] {cu_ai_charge(9);}
	QCPP_STATE(112.0f, G->cu_hknight_slice2);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(824105, 1, qct::cu_ai_charge);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:371
void cu_hknight_slice2 ()
{
	QCPP_ENTERF(24067, 3);
	// void() cu_hknight_slice2 =[ $slice2, cu_hknight_slice3 ] {cu_ai_charge(6);}
	QCPP_STATE(113.0f, G->cu_hknight_slice3);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(824109, 1, qct::cu_ai_charge);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:372
void cu_hknight_slice3 ()
{
	QCPP_ENTERF(24068, 3);
	// void() cu_hknight_slice3 =[ $slice3, cu_hknight_slice4 ] {cu_ai_charge(13);  }
	QCPP_STATE(114.0f, G->cu_hknight_slice4);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(824113, 1, qct::cu_ai_charge);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:373
void cu_hknight_slice4 ()
{
	QCPP_ENTERF(24069, 3);
	// void() cu_hknight_slice4 =[ $slice4, cu_hknight_slice5 ] {cu_ai_charge(4);}
	QCPP_STATE(115.0f, G->cu_hknight_slice5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(824117, 1, qct::cu_ai_charge);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:374
void cu_hknight_slice5 ()
{
	QCPP_ENTERF(24070, 3);
	// void() cu_hknight_slice5 =[ $slice5, cu_hknight_slice6 ] {cu_ai_charge(7); cu_ai_melee();}
	QCPP_STATE(116.0f, G->cu_hknight_slice6);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(824121, 1, qct::cu_ai_charge);
	QCPP_CALL(824122, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:375
void cu_hknight_slice6 ()
{
	QCPP_ENTERF(24071, 3);
	// void() cu_hknight_slice6 =[ $slice6, cu_hknight_slice7 ] {cu_ai_charge(15); cu_ai_melee();}
	QCPP_STATE(117.0f, G->cu_hknight_slice7);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(824126, 1, qct::cu_ai_charge);
	QCPP_CALL(824127, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:376
void cu_hknight_slice7 ()
{
	QCPP_ENTERF(24072, 3);
	// void() cu_hknight_slice7 =[ $slice7, cu_hknight_slice8 ] {cu_ai_charge(8); cu_ai_melee();}
	QCPP_STATE(118.0f, G->cu_hknight_slice8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(824131, 1, qct::cu_ai_charge);
	QCPP_CALL(824132, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:377
void cu_hknight_slice8 ()
{
	QCPP_ENTERF(24073, 3);
	// void() cu_hknight_slice8 =[ $slice8, cu_hknight_slice9 ] {cu_ai_charge(2); cu_ai_melee();}
	QCPP_STATE(119.0f, G->cu_hknight_slice9);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(824136, 1, qct::cu_ai_charge);
	QCPP_CALL(824137, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:378
void cu_hknight_slice9 ()
{
	QCPP_ENTERF(24074, 2);
	// void() cu_hknight_slice9 =[ $slice9, cu_hknight_slice10 ] {cu_ai_melee();}
	QCPP_STATE(120.0f, G->cu_hknight_slice10);
	QCPP_CALL(824140, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:379
void cu_hknight_slice10 ()
{
	QCPP_ENTERF(24075, 3);
	// void() cu_hknight_slice10 =[ $slice10, cu_hknight_run1 ] {cu_ai_charge(3);  }
	QCPP_STATE(121.0f, G->cu_hknight_run1);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(824144, 1, qct::cu_ai_charge);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:383
void cu_hknight_smash1 ()
{
	QCPP_ENTERF(24076, 3);
	// void() cu_hknight_smash1 =[ $smash1, cu_hknight_smash2 ] {cu_ai_charge(1);}
	QCPP_STATE(122.0f, G->cu_hknight_smash2);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(824148, 1, qct::cu_ai_charge);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:384
void cu_hknight_smash2 ()
{
	QCPP_ENTERF(24077, 3);
	// void() cu_hknight_smash2 =[ $smash2, cu_hknight_smash3 ] {cu_ai_charge(13);}
	QCPP_STATE(123.0f, G->cu_hknight_smash3);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(824152, 1, qct::cu_ai_charge);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:385
void cu_hknight_smash3 ()
{
	QCPP_ENTERF(24078, 3);
	// void() cu_hknight_smash3 =[ $smash3, cu_hknight_smash4 ] {cu_ai_charge(9);}
	QCPP_STATE(124.0f, G->cu_hknight_smash4);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(824156, 1, qct::cu_ai_charge);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:386
void cu_hknight_smash4 ()
{
	QCPP_ENTERF(24079, 3);
	// void() cu_hknight_smash4 =[ $smash4, cu_hknight_smash5 ] {cu_ai_charge(11);  }
	QCPP_STATE(125.0f, G->cu_hknight_smash5);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(824160, 1, qct::cu_ai_charge);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:387
void cu_hknight_smash5 ()
{
	QCPP_ENTERF(24080, 3);
	// void() cu_hknight_smash5 =[ $smash5, cu_hknight_smash6 ] {cu_ai_charge(10); cu_ai_melee();}
	QCPP_STATE(126.0f, G->cu_hknight_smash6);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(824164, 1, qct::cu_ai_charge);
	QCPP_CALL(824165, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:388
void cu_hknight_smash6 ()
{
	QCPP_ENTERF(24081, 3);
	// void() cu_hknight_smash6 =[ $smash6, cu_hknight_smash7 ] {cu_ai_charge(7); cu_ai_melee();}
	QCPP_STATE(127.0f, G->cu_hknight_smash7);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(824169, 1, qct::cu_ai_charge);
	QCPP_CALL(824170, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:389
void cu_hknight_smash7 ()
{
	QCPP_ENTERF(24082, 3);
	// void() cu_hknight_smash7 =[ $smash7, cu_hknight_smash8 ] {cu_ai_charge(12); cu_ai_melee();}
	QCPP_STATE(128.0f, G->cu_hknight_smash8);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(824174, 1, qct::cu_ai_charge);
	QCPP_CALL(824175, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:390
void cu_hknight_smash8 ()
{
	QCPP_ENTERF(24083, 3);
	// void() cu_hknight_smash8 =[ $smash8, cu_hknight_smash9 ] {cu_ai_charge(2); cu_ai_melee();}
	QCPP_STATE(129.0f, G->cu_hknight_smash9);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(824179, 1, qct::cu_ai_charge);
	QCPP_CALL(824180, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:391
void cu_hknight_smash9 ()
{
	QCPP_ENTERF(24084, 3);
	// void() cu_hknight_smash9 =[ $smash9, cu_hknight_smash10 ] {cu_ai_charge(3); cu_ai_melee();}
	QCPP_STATE(130.0f, G->cu_hknight_smash10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(824184, 1, qct::cu_ai_charge);
	QCPP_CALL(824185, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:392
void cu_hknight_smash10 ()
{
	QCPP_ENTERF(24085, 3);
	// void() cu_hknight_smash10 =[ $smash10, cu_hknight_smash11 ] {cu_ai_charge(0);  }
	QCPP_STATE(131.0f, G->cu_hknight_smash11);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(824189, 1, qct::cu_ai_charge);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:393
void cu_hknight_smash11 ()
{
	QCPP_ENTERF(24086, 3);
	// void() cu_hknight_smash11 =[ $smash11, cu_hknight_run1 ] {cu_ai_charge(0);}
	QCPP_STATE(132.0f, G->cu_hknight_run1);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(824193, 1, qct::cu_ai_charge);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:397
void cu_hknight_watk1 ()
{
	QCPP_ENTERF(24087, 3);
	// void() cu_hknight_watk1 =[ $w_attack1, cu_hknight_watk2 ] {cu_ai_charge(2);}
	QCPP_STATE(133.0f, G->cu_hknight_watk2);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(824197, 1, qct::cu_ai_charge);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:398
void cu_hknight_watk2 ()
{
	QCPP_ENTERF(24088, 3);
	// void() cu_hknight_watk2 =[ $w_attack2, cu_hknight_watk3 ] {cu_ai_charge(0); }
	QCPP_STATE(134.0f, G->cu_hknight_watk3);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(824201, 1, qct::cu_ai_charge);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:399
void cu_hknight_watk3 ()
{
	QCPP_ENTERF(24089, 3);
	// void() cu_hknight_watk3 =[ $w_attack3, cu_hknight_watk4 ] {cu_ai_charge(0);}
	QCPP_STATE(135.0f, G->cu_hknight_watk4);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(824205, 1, qct::cu_ai_charge);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:400
void cu_hknight_watk4 ()
{
	QCPP_ENTERF(24090, 3);
	// void() cu_hknight_watk4 =[ $w_attack4, cu_hknight_watk5 ] {cu_ai_charge(0);}
	QCPP_STATE(136.0f, G->cu_hknight_watk5);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(824209, 1, qct::cu_ai_charge);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:401
void cu_hknight_watk5 ()
{
	QCPP_ENTERF(24091, 3);
	// void() cu_hknight_watk5 =[ $w_attack5, cu_hknight_watk6 ] {cu_ai_charge(0);}
	QCPP_STATE(137.0f, G->cu_hknight_watk6);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(824213, 1, qct::cu_ai_charge);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:402
void cu_hknight_watk6 ()
{
	QCPP_ENTERF(24092, 3);
	// void() cu_hknight_watk6 =[ $w_attack6, cu_hknight_watk7 ] {cu_ai_charge(0); }
	QCPP_STATE(138.0f, G->cu_hknight_watk7);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(824217, 1, qct::cu_ai_charge);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:403
void cu_hknight_watk7 ()
{
	QCPP_ENTERF(24093, 3);
	// void() cu_hknight_watk7 =[ $w_attack7, cu_hknight_watk8 ] {cu_ai_charge(1); cu_ai_melee();}
	QCPP_STATE(139.0f, G->cu_hknight_watk8);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(824221, 1, qct::cu_ai_charge);
	QCPP_CALL(824222, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:404
void cu_hknight_watk8 ()
{
	QCPP_ENTERF(24094, 3);
	// void() cu_hknight_watk8 =[ $w_attack8, cu_hknight_watk9 ] {cu_ai_charge(4); cu_ai_melee();}
	QCPP_STATE(140.0f, G->cu_hknight_watk9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(824226, 1, qct::cu_ai_charge);
	QCPP_CALL(824227, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:405
void cu_hknight_watk9 ()
{
	QCPP_ENTERF(24095, 3);
	// void() cu_hknight_watk9 =[ $w_attack9, cu_hknight_watk10 ] {cu_ai_charge(5); cu_ai_melee(); }
	QCPP_STATE(141.0f, G->cu_hknight_watk10);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(824231, 1, qct::cu_ai_charge);
	QCPP_CALL(824232, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:406
void cu_hknight_watk10 ()
{
	QCPP_ENTERF(24096, 3);
	// void() cu_hknight_watk10 =[ $w_attack10, cu_hknight_watk11 ] {cu_ai_charge(3); cu_ai_melee();}
	QCPP_STATE(142.0f, G->cu_hknight_watk11);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(824236, 1, qct::cu_ai_charge);
	QCPP_CALL(824237, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:407
void cu_hknight_watk11 ()
{
	QCPP_ENTERF(24097, 3);
	// void() cu_hknight_watk11 =[ $w_attack11, cu_hknight_watk12 ] {cu_ai_charge(2); cu_ai_melee();}
	QCPP_STATE(143.0f, G->cu_hknight_watk12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(824241, 1, qct::cu_ai_charge);
	QCPP_CALL(824242, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:408
void cu_hknight_watk12 ()
{
	QCPP_ENTERF(24098, 3);
	// void() cu_hknight_watk12 =[ $w_attack12, cu_hknight_watk13 ] {cu_ai_charge(2); cu_ai_melee();}
	QCPP_STATE(144.0f, G->cu_hknight_watk13);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(824246, 1, qct::cu_ai_charge);
	QCPP_CALL(824247, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:409
void cu_hknight_watk13 ()
{
	QCPP_ENTERF(24099, 3);
	// void() cu_hknight_watk13 =[ $w_attack13, cu_hknight_watk14 ] {cu_ai_charge(0);  }
	QCPP_STATE(145.0f, G->cu_hknight_watk14);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(824251, 1, qct::cu_ai_charge);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:410
void cu_hknight_watk14 ()
{
	QCPP_ENTERF(24100, 3);
	// void() cu_hknight_watk14 =[ $w_attack14, cu_hknight_watk15 ] {cu_ai_charge(0);}
	QCPP_STATE(146.0f, G->cu_hknight_watk15);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(824255, 1, qct::cu_ai_charge);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:411
void cu_hknight_watk15 ()
{
	QCPP_ENTERF(24101, 3);
	// void() cu_hknight_watk15 =[ $w_attack15, cu_hknight_watk16 ] {cu_ai_charge(0);}
	QCPP_STATE(147.0f, G->cu_hknight_watk16);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(824259, 1, qct::cu_ai_charge);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:412
void cu_hknight_watk16 ()
{
	QCPP_ENTERF(24102, 3);
	// void() cu_hknight_watk16 =[ $w_attack16, cu_hknight_watk17 ] {cu_ai_charge(1);  }
	QCPP_STATE(148.0f, G->cu_hknight_watk17);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(824263, 1, qct::cu_ai_charge);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:413
void cu_hknight_watk17 ()
{
	QCPP_ENTERF(24103, 3);
	// void() cu_hknight_watk17 =[ $w_attack17, cu_hknight_watk18 ] {cu_ai_charge(1); cu_ai_melee();}
	QCPP_STATE(149.0f, G->cu_hknight_watk18);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(824267, 1, qct::cu_ai_charge);
	QCPP_CALL(824268, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:414
void cu_hknight_watk18 ()
{
	QCPP_ENTERF(24104, 3);
	// void() cu_hknight_watk18 =[ $w_attack18, cu_hknight_watk19 ] {cu_ai_charge(3); cu_ai_melee();}
	QCPP_STATE(150.0f, G->cu_hknight_watk19);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(824272, 1, qct::cu_ai_charge);
	QCPP_CALL(824273, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:415
void cu_hknight_watk19 ()
{
	QCPP_ENTERF(24105, 3);
	// void() cu_hknight_watk19 =[ $w_attack19, cu_hknight_watk20 ] {cu_ai_charge(4); cu_ai_melee();}
	QCPP_STATE(151.0f, G->cu_hknight_watk20);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(824277, 1, qct::cu_ai_charge);
	QCPP_CALL(824278, 0, qct::cu_ai_melee);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:416
void cu_hknight_watk20 ()
{
	QCPP_ENTERF(24106, 3);
	// void() cu_hknight_watk20 =[ $w_attack20, cu_hknight_watk21 ] {cu_ai_charge(6);  }
	QCPP_STATE(152.0f, G->cu_hknight_watk21);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(824282, 1, qct::cu_ai_charge);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:417
void cu_hknight_watk21 ()
{
	QCPP_ENTERF(24107, 3);
	// void() cu_hknight_watk21 =[ $w_attack21, cu_hknight_watk22 ] {cu_ai_charge(7);}
	QCPP_STATE(153.0f, G->cu_hknight_watk22);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(824286, 1, qct::cu_ai_charge);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:418
void cu_hknight_watk22 ()
{
	QCPP_ENTERF(24108, 3);
	// void() cu_hknight_watk22 =[ $w_attack22, cu_hknight_run1 ] {cu_ai_charge(3);}
	QCPP_STATE(154.0f, G->cu_hknight_run1);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(824290, 1, qct::cu_ai_charge);
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:423
void cu_hk_idle_sound ()
{
	QCPP_ENTERF(24109, 1);
	// if (random() < 0.2 && time > self.cu_show_hostile)
	if (qbi::random() < 0.200000003f && G->time > E(G->self)->cu_show_hostile)
	{
		// sound (self, cu_CHAN_VOICE, "hknight/idle.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55566, "hknight/idle.wav"), 1.0f, G->TRUE_);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:429
void cu_hknight_pain_go ()
{
	QCPP_ENTERF(24110, 1);
	// cu_hknight_pain1 ();
	QCPP_CALL(824306, 0, qct::cu_hknight_pain1);
	// cu_PainFinished(1);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(824308, 1, qct::cu_PainFinished);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:435
void cu_hknight_pain (int, float cu_damage)
{
	QCPP_ENTERF(24111, 3);
	float t0;
	// if (self.cu_pain_finished > time)
	if (E(G->self)->cu_pain_finished > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if (cu_skill < 3 && time - self.cu_pain_finished > 5)
	if (G->cu_skill < 3.0f && (G->time - E(G->self)->cu_pain_finished) > 5.0f)
	{
		// cu_hknight_pain_go();
		qc::cu_hknight_pain_go();
		// return;
		QCPP_LEAVE(); return;
	}
	// if ( ( random()*30 > cu_damage ) )
	t0 = qbi::random() * 30.0f;
	if (t0 > cu_damage)
	{
		// return;  // didn't flinch
		QCPP_LEAVE(); return;
	}
	// cu_hknight_pain_go();
	qc::cu_hknight_pain_go();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:454
void cu_hknight_melee ()
{
	QCPP_ENTERF(24112, 7);
	// cu_hknight_type = cu_hknight_type + 1;
	G->cu_hknight_type = G->cu_hknight_type + 1.0f;
	// sound (self, cu_CHAN_WEAPON, "hknight/slash1.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(55565, "hknight/slash1.wav"), 1.0f, G->TRUE_);
	// if (cu_hknight_type == 1)
	if (G->cu_hknight_type == 1.0f)
	{
		// cu_hknight_slice1 ();
		qc::cu_hknight_slice1();
		// }
		QCPP_LEAVE(); return;
	}
	// else if (cu_hknight_type == 2)
	if (G->cu_hknight_type == 2.0f)
	{
		// cu_hknight_smash1 ();
		qc::cu_hknight_smash1();
		// }
		QCPP_LEAVE(); return;
	}
	// else if (cu_hknight_type == 3)
	if (G->cu_hknight_type == 3.0f)
	{
		// cu_hknight_watk1 ();
		qc::cu_hknight_watk1();
		// cu_hknight_type = 0;
		G->cu_hknight_type = 0.0f;
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:470
void cu_hknight_ranged ()
{
	QCPP_ENTERF(24113, 2);
	// if (cu_skill == 3 && random() < 0.5)
	if (G->cu_skill == 3.0f && qbi::random() < 0.5f)
	{
		// cu_hknight_magicnm1();
		qc::cu_hknight_magicnm1();
		// }
		QCPP_LEAVE(); return;
	}
	// cu_hknight_magicc1();
	qc::cu_hknight_magicc1();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:478
void cu_monster_hell_knight_spawn ()
{
	QCPP_ENTERF(24114, 7);
	// self.classname = "monster_hell_knight";
	QSETI(G->self, fld::classname, 824360, QSTR(53638, "monster_hell_knight"));
	// self.solid = cu_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 824362, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel (self, "progs/hknight.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55472, "progs/hknight.mdl"));
	// setsize (self, '-16 -16 -24', '16 16 40');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 40.0f));
	// self.cu_th_stand = cu_hknight_stand1;
	QSETI(G->self, fld::cu_th_stand, 824371, G->cu_hknight_stand1);
	// self.cu_th_walk = cu_hknight_walk1;
	QSETI(G->self, fld::cu_th_walk, 824373, G->cu_hknight_walk1);
	// self.cu_th_run = cu_hknight_run1;
	QSETI(G->self, fld::cu_th_run, 824375, G->cu_hknight_run1);
	// self.cu_th_melee = cu_hknight_melee;
	QSETI(G->self, fld::cu_th_melee, 824377, G->cu_hknight_melee);
	// self.cu_th_missile = cu_hknight_ranged;
	QSETI(G->self, fld::cu_th_missile, 824379, G->cu_hknight_ranged);
	// self.cu_th_pain = cu_hknight_pain;
	QSETI(G->self, fld::cu_th_pain, 824381, G->cu_hknight_pain);
	// self.cu_th_die = cu_hknight_die;
	QSETI(G->self, fld::cu_th_die, 824383, G->cu_hknight_die);
	// self.cu_th_checkattack = cu_CheckAttack;
	QSETI(G->self, fld::cu_th_checkattack, 824385, G->cu_CheckAttack);
	// self.cu_type = "brigade"; // no infighting amongst the hell death brigade legion squad
	QSETI(G->self, fld::cu_type, 824387, QSTR(76092, "brigade"));
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ(E(G->self)->deathtype, G->cu_string_null))
	{
		// self.deathtype = "was slain by a Death Knight";
		QSETI(G->self, fld::deathtype, 824392, QSTR(76093, "was slain by a Death Knight"));
	}
	// cu_walkmonster_start ();
	qc::cu_walkmonster_start();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_hknight.qc:505
void cu_monster_hell_knight_spawner ()
{
	QCPP_ENTERF(24115, 2);
	// void() cu_monster_hell_knight_spawner = {cu_mon_spawner_use(cu_monster_hell_knight_spawn);}
	I(OFS_PARM0) = G->cu_monster_hell_knight_spawn;
	QCPP_CALL(824397, 1, qct::cu_mon_spawner_use);
	QCPP_LEAVE(); return;
}

/*cu:QUAKED monster_hell_knight (1 0 0) (-16 -16 -24) (16 16 40) AMBUSH ? ? ? TRIGGERED NOTFOG NOTELEFRAG INSTAWAKE
"Death" Knight, 250 health points.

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
// copper/cu_m_hknight.qc:526
void cu_monster_hell_knight ()
{
	QCPP_ENTERF(24116, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (cu_nomonster()) return;
	t0 = qc::cu_nomonster() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// precache_model2 ("progs/hknight.mdl");
	QBUILTIN(qb::precache_model2, QSTR(55472, "progs/hknight.mdl"));
	// precache_model2 ("progs/k_spike.mdl");
	QBUILTIN(qb::precache_model2, QSTR(55560, "progs/k_spike.mdl"));
	// precache_model2 (VR_ModelOr("progs/k_spike2.mdl", "progs/k_spike.mdl"));
	QBUILTIN(qb::precache_model2, QF(qc::VR_ModelOr(QSTR(76083, "progs/k_spike2.mdl"), QSTR(55560, "progs/k_spike.mdl"))));
	// precache_model2 ("progs/h_hellkn.mdl");
	QBUILTIN(qb::precache_model2, QSTR(53710, "progs/h_hellkn.mdl"));
	// precache_sound2 ("hknight/attack1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55561, "hknight/attack1.wav"));
	// precache_sound2 ("hknight/death1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55562, "hknight/death1.wav"));
	// precache_sound2 ("hknight/pain1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55563, "hknight/pain1.wav"));
	// precache_sound2 ("hknight/sight1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(53639, "hknight/sight1.wav"));
	// precache_sound ("hknight/hit.wav");  // used by C code, so don't sound2
	QBUILTIN(qb::precache_sound, QSTR(55564, "hknight/hit.wav"));
	// precache_sound2 ("hknight/slash1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55565, "hknight/slash1.wav"));
	// precache_sound2 ("hknight/idle.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55566, "hknight/idle.wav"));
	// precache_sound2 ("hknight/grunt.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55567, "hknight/grunt.wav"));
	// precache_sound ("knight/sword1.wav");
	QBUILTIN(qb::precache_sound, QSTR(54513, "knight/sword1.wav"));
	// precache_sound ("knight/sword2.wav");
	QBUILTIN(qb::precache_sound, QSTR(54237, "knight/sword2.wav"));
	// self.health = 250;
	QSETF(G->self, fld::health, 824443, 250.0f);
	// setsize (self, '-16 -16 -24', '16 16 40');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 40.0f));
	// if ( cu_monster_spawnsetup( cu_monster_hell_knight_spawner ) ) return;
	t0 = qc::cu_monster_spawnsetup(G->cu_monster_hell_knight_spawner) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_addmonster(1);
	qc::cu_addmonster(1.0f);
	// cu_monster_hell_knight_spawn();
	qc::cu_monster_hell_knight_spawn();
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_hkCheckCharge ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_hkCheckCharge ();
}
void cu_hkCheckContinueCharge ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_hkCheckContinueCharge ();
}
void cu_hknight_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_stand1 ();
	QCPP_DONEG();
}
void cu_hknight_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_stand2 ();
	QCPP_DONEG();
}
void cu_hknight_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_stand3 ();
	QCPP_DONEG();
}
void cu_hknight_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_stand4 ();
	QCPP_DONEG();
}
void cu_hknight_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_stand5 ();
	QCPP_DONEG();
}
void cu_hknight_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_stand6 ();
	QCPP_DONEG();
}
void cu_hknight_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_stand7 ();
	QCPP_DONEG();
}
void cu_hknight_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_stand8 ();
	QCPP_DONEG();
}
void cu_hknight_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_stand9 ();
	QCPP_DONEG();
}
void cu_hknight_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_walk1 ();
	QCPP_DONEG();
}
void cu_hknight_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_walk2 ();
	QCPP_DONEG();
}
void cu_hknight_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_walk3 ();
	QCPP_DONEG();
}
void cu_hknight_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_walk4 ();
	QCPP_DONEG();
}
void cu_hknight_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_walk5 ();
	QCPP_DONEG();
}
void cu_hknight_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_walk6 ();
	QCPP_DONEG();
}
void cu_hknight_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_walk7 ();
	QCPP_DONEG();
}
void cu_hknight_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_walk8 ();
	QCPP_DONEG();
}
void cu_hknight_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_walk9 ();
	QCPP_DONEG();
}
void cu_hknight_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_walk10 ();
	QCPP_DONEG();
}
void cu_hknight_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_walk11 ();
	QCPP_DONEG();
}
void cu_hknight_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_walk12 ();
	QCPP_DONEG();
}
void cu_hknight_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_walk13 ();
	QCPP_DONEG();
}
void cu_hknight_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_walk14 ();
	QCPP_DONEG();
}
void cu_hknight_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_walk15 ();
	QCPP_DONEG();
}
void cu_hknight_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_walk16 ();
	QCPP_DONEG();
}
void cu_hknight_walk17 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_walk17 ();
	QCPP_DONEG();
}
void cu_hknight_walk18 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_walk18 ();
	QCPP_DONEG();
}
void cu_hknight_walk19 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_walk19 ();
	QCPP_DONEG();
}
void cu_hknight_walk20 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_walk20 ();
	QCPP_DONEG();
}
void cu_hknight_run1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_run1 ();
	QCPP_DONEG();
}
void cu_hknight_run2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_run2 ();
	QCPP_DONEG();
}
void cu_hknight_run3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_run3 ();
	QCPP_DONEG();
}
void cu_hknight_run4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_run4 ();
	QCPP_DONEG();
}
void cu_hknight_run5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_run5 ();
	QCPP_DONEG();
}
void cu_hknight_run6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_run6 ();
	QCPP_DONEG();
}
void cu_hknight_run7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_run7 ();
	QCPP_DONEG();
}
void cu_hknight_run8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_run8 ();
	QCPP_DONEG();
}
void cu_hknight_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_pain1 ();
	QCPP_DONEG();
}
void cu_hknight_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_pain2 ();
	QCPP_DONEG();
}
void cu_hknight_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_pain3 ();
	QCPP_DONEG();
}
void cu_hknight_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_pain4 ();
	QCPP_DONEG();
}
void cu_hknight_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_pain5 ();
	QCPP_DONEG();
}
void cu_hknight_pain6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_pain6 ();
	QCPP_DONEG();
}
void cu_hknight_pain7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_pain7 ();
	QCPP_DONEG();
}
void cu_hknight_die1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_die1 ();
	QCPP_DONEG();
}
void cu_hknight_die2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_die2 ();
	QCPP_DONEG();
}
void cu_hknight_die3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_die3 ();
	QCPP_DONEG();
}
void cu_hknight_die4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_die4 ();
	QCPP_DONEG();
}
void cu_hknight_die5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_die5 ();
	QCPP_DONEG();
}
void cu_hknight_die6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_die6 ();
	QCPP_DONEG();
}
void cu_hknight_die7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_die7 ();
	QCPP_DONEG();
}
void cu_hknight_die8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_die8 ();
	QCPP_DONEG();
}
void cu_hknight_die9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_die9 ();
	QCPP_DONEG();
}
void cu_hknight_die10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_die10 ();
	QCPP_DONEG();
}
void cu_hknight_die11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_die11 ();
	QCPP_DONEG();
}
void cu_hknight_die12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_die12 ();
	QCPP_DONEG();
}
void cu_hknight_dieb1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_dieb1 ();
	QCPP_DONEG();
}
void cu_hknight_dieb2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_dieb2 ();
	QCPP_DONEG();
}
void cu_hknight_dieb3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_dieb3 ();
	QCPP_DONEG();
}
void cu_hknight_dieb4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_dieb4 ();
	QCPP_DONEG();
}
void cu_hknight_dieb5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_dieb5 ();
	QCPP_DONEG();
}
void cu_hknight_dieb6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_dieb6 ();
	QCPP_DONEG();
}
void cu_hknight_dieb7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_dieb7 ();
	QCPP_DONEG();
}
void cu_hknight_dieb8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_dieb8 ();
	QCPP_DONEG();
}
void cu_hknight_dieb9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_dieb9 ();
	QCPP_DONEG();
}
void cu_hknight_die ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_die ();
	QCPP_DONEG();
}
void cu_hknight_bolt ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_bolt (QV(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void cu_hknight_shot ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_shot (F(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_hknight_shot2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_shot2 (F(OFS_PARM0));
	QCPP_DONEG();
}
void cu_hknight_magicnm1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicnm1 ();
	QCPP_DONEG();
}
void cu_hknight_magicnm2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicnm2 ();
	QCPP_DONEG();
}
void cu_hknight_magicnm3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicnm3 ();
	QCPP_DONEG();
}
void cu_hknight_magicnm4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicnm4 ();
	QCPP_DONEG();
}
void cu_hknight_magicnm5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicnm5 ();
	QCPP_DONEG();
}
void cu_hknight_magicnm6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicnm6 ();
	QCPP_DONEG();
}
void cu_hknight_magicnm7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicnm7 ();
	QCPP_DONEG();
}
void cu_hknight_magicnm8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicnm8 ();
	QCPP_DONEG();
}
void cu_hknight_magicnm9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicnm9 ();
	QCPP_DONEG();
}
void cu_hknight_magicnm10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicnm10 ();
	QCPP_DONEG();
}
void cu_hknight_magicnm11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicnm11 ();
	QCPP_DONEG();
}
void cu_hknight_magicnm12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicnm12 ();
	QCPP_DONEG();
}
void cu_hknight_magicnm13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicnm13 ();
	QCPP_DONEG();
}
void cu_hknight_magicnm14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicnm14 ();
	QCPP_DONEG();
}
void cu_hknight_magicnm15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicnm15 ();
	QCPP_DONEG();
}
void cu_hknight_magicnm16 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicnm16 ();
	QCPP_DONEG();
}
void cu_hknight_magicnm17 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicnm17 ();
	QCPP_DONEG();
}
void cu_hknight_magicc1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicc1 ();
	QCPP_DONEG();
}
void cu_hknight_magicc2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicc2 ();
	QCPP_DONEG();
}
void cu_hknight_magicc3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicc3 ();
	QCPP_DONEG();
}
void cu_hknight_magicc4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicc4 ();
	QCPP_DONEG();
}
void cu_hknight_magicc5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicc5 ();
	QCPP_DONEG();
}
void cu_hknight_magicc6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicc6 ();
	QCPP_DONEG();
}
void cu_hknight_magicc7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicc7 ();
	QCPP_DONEG();
}
void cu_hknight_magicc8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicc8 ();
	QCPP_DONEG();
}
void cu_hknight_magicc9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicc9 ();
	QCPP_DONEG();
}
void cu_hknight_magicc10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicc10 ();
	QCPP_DONEG();
}
void cu_hknight_magicc11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicc11 ();
	QCPP_DONEG();
}
void cu_hknight_magicc6nm ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicc6nm ();
	QCPP_DONEG();
}
void cu_hknight_magicc7nm ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicc7nm ();
	QCPP_DONEG();
}
void cu_hknight_magicc8nm ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicc8nm ();
	QCPP_DONEG();
}
void cu_hknight_magicc9nm ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicc9nm ();
	QCPP_DONEG();
}
void cu_hknight_magicc10nm ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicc10nm ();
	QCPP_DONEG();
}
void cu_hknight_magicc11nm ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_magicc11nm ();
	QCPP_DONEG();
}
void cu_hknight_char_a1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_char_a1 ();
	QCPP_DONEG();
}
void cu_hknight_char_a2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_char_a2 ();
	QCPP_DONEG();
}
void cu_hknight_char_a3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_char_a3 ();
	QCPP_DONEG();
}
void cu_hknight_char_a4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_char_a4 ();
	QCPP_DONEG();
}
void cu_hknight_char_a5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_char_a5 ();
	QCPP_DONEG();
}
void cu_hknight_char_a6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_char_a6 ();
	QCPP_DONEG();
}
void cu_hknight_char_a7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_char_a7 ();
	QCPP_DONEG();
}
void cu_hknight_char_a8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_char_a8 ();
	QCPP_DONEG();
}
void cu_hknight_char_a9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_char_a9 ();
	QCPP_DONEG();
}
void cu_hknight_char_a10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_char_a10 ();
	QCPP_DONEG();
}
void cu_hknight_char_a11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_char_a11 ();
	QCPP_DONEG();
}
void cu_hknight_char_a12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_char_a12 ();
	QCPP_DONEG();
}
void cu_hknight_char_a13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_char_a13 ();
	QCPP_DONEG();
}
void cu_hknight_char_a14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_char_a14 ();
	QCPP_DONEG();
}
void cu_hknight_char_a15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_char_a15 ();
	QCPP_DONEG();
}
void cu_hknight_char_a16 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_char_a16 ();
	QCPP_DONEG();
}
void cu_hknight_char_b1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_char_b1 ();
	QCPP_DONEG();
}
void cu_hknight_char_b2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_char_b2 ();
	QCPP_DONEG();
}
void cu_hknight_char_b3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_char_b3 ();
	QCPP_DONEG();
}
void cu_hknight_char_b4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_char_b4 ();
	QCPP_DONEG();
}
void cu_hknight_char_b5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_char_b5 ();
	QCPP_DONEG();
}
void cu_hknight_char_b6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_char_b6 ();
	QCPP_DONEG();
}
void cu_hknight_slice1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_slice1 ();
	QCPP_DONEG();
}
void cu_hknight_slice2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_slice2 ();
	QCPP_DONEG();
}
void cu_hknight_slice3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_slice3 ();
	QCPP_DONEG();
}
void cu_hknight_slice4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_slice4 ();
	QCPP_DONEG();
}
void cu_hknight_slice5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_slice5 ();
	QCPP_DONEG();
}
void cu_hknight_slice6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_slice6 ();
	QCPP_DONEG();
}
void cu_hknight_slice7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_slice7 ();
	QCPP_DONEG();
}
void cu_hknight_slice8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_slice8 ();
	QCPP_DONEG();
}
void cu_hknight_slice9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_slice9 ();
	QCPP_DONEG();
}
void cu_hknight_slice10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_slice10 ();
	QCPP_DONEG();
}
void cu_hknight_smash1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_smash1 ();
	QCPP_DONEG();
}
void cu_hknight_smash2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_smash2 ();
	QCPP_DONEG();
}
void cu_hknight_smash3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_smash3 ();
	QCPP_DONEG();
}
void cu_hknight_smash4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_smash4 ();
	QCPP_DONEG();
}
void cu_hknight_smash5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_smash5 ();
	QCPP_DONEG();
}
void cu_hknight_smash6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_smash6 ();
	QCPP_DONEG();
}
void cu_hknight_smash7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_smash7 ();
	QCPP_DONEG();
}
void cu_hknight_smash8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_smash8 ();
	QCPP_DONEG();
}
void cu_hknight_smash9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_smash9 ();
	QCPP_DONEG();
}
void cu_hknight_smash10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_smash10 ();
	QCPP_DONEG();
}
void cu_hknight_smash11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_smash11 ();
	QCPP_DONEG();
}
void cu_hknight_watk1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_watk1 ();
	QCPP_DONEG();
}
void cu_hknight_watk2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_watk2 ();
	QCPP_DONEG();
}
void cu_hknight_watk3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_watk3 ();
	QCPP_DONEG();
}
void cu_hknight_watk4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_watk4 ();
	QCPP_DONEG();
}
void cu_hknight_watk5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_watk5 ();
	QCPP_DONEG();
}
void cu_hknight_watk6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_watk6 ();
	QCPP_DONEG();
}
void cu_hknight_watk7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_watk7 ();
	QCPP_DONEG();
}
void cu_hknight_watk8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_watk8 ();
	QCPP_DONEG();
}
void cu_hknight_watk9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_watk9 ();
	QCPP_DONEG();
}
void cu_hknight_watk10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_watk10 ();
	QCPP_DONEG();
}
void cu_hknight_watk11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_watk11 ();
	QCPP_DONEG();
}
void cu_hknight_watk12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_watk12 ();
	QCPP_DONEG();
}
void cu_hknight_watk13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_watk13 ();
	QCPP_DONEG();
}
void cu_hknight_watk14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_watk14 ();
	QCPP_DONEG();
}
void cu_hknight_watk15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_watk15 ();
	QCPP_DONEG();
}
void cu_hknight_watk16 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_watk16 ();
	QCPP_DONEG();
}
void cu_hknight_watk17 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_watk17 ();
	QCPP_DONEG();
}
void cu_hknight_watk18 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_watk18 ();
	QCPP_DONEG();
}
void cu_hknight_watk19 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_watk19 ();
	QCPP_DONEG();
}
void cu_hknight_watk20 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_watk20 ();
	QCPP_DONEG();
}
void cu_hknight_watk21 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_watk21 ();
	QCPP_DONEG();
}
void cu_hknight_watk22 ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_watk22 ();
	QCPP_DONEG();
}
void cu_hk_idle_sound ()
{
	float *const qg = qcvm->globals;
	qc::cu_hk_idle_sound ();
	QCPP_DONEG();
}
void cu_hknight_pain_go ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_pain_go ();
	QCPP_DONEG();
}
void cu_hknight_pain ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_hknight_melee ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_melee ();
	QCPP_DONEG();
}
void cu_hknight_ranged ()
{
	float *const qg = qcvm->globals;
	qc::cu_hknight_ranged ();
	QCPP_DONEG();
}
void cu_monster_hell_knight_spawn ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_hell_knight_spawn ();
	QCPP_DONEG();
}
void cu_monster_hell_knight_spawner ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_hell_knight_spawner ();
	QCPP_DONEG();
}
void cu_monster_hell_knight ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_hell_knight ();
	QCPP_DONEG();
}
} // namespace qct
