// vr_mg3_chthon.cpp -- the game code of QuakeC's vr_mg3_chthon.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg3_chthon.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_mg3.h"
#include "decls/weapons.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int enemy = 75;
constexpr int mg3_ch_volley = 2895;
constexpr int mg3_ch_left = 2896;
constexpr int attack_finished = 475;
constexpr int think = 44;
constexpr int mg3_chthon_immune = 714;
constexpr int target = 90;
constexpr int wait = 511;
constexpr int frame = 30;
constexpr int nextthink = 46;
constexpr int frags = 49;
constexpr int velocity = 16;
constexpr int avelocity = 22;
constexpr int avelocity_y = 23;
constexpr int avelocity_z = 24;
constexpr int touch = 42;
constexpr int velocity_z = 18;
constexpr int angles = 19;
constexpr int count = 527;
constexpr int owner = 95;
constexpr int delay = 512;
constexpr int effects = 32;
constexpr int origin = 10;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int takedamage = 59;
constexpr int th_die = 468;
constexpr int health = 48;
constexpr int max_health = 79;
constexpr int use = 43;
constexpr int th_pain = 467;
constexpr int yaw_speed = 86;
constexpr int pain_finished = 476;
constexpr int flags = 76;
constexpr int fixangle = 69;
constexpr int mangle = 497;
constexpr int model = 29;
constexpr int ltime = 7;
constexpr int mg3_chthon = 713;
constexpr int th_run = 464;
constexpr int spawnflags = 89;
} // namespace fld
namespace qb
{
constexpr int fileexists = 301;
constexpr int find = 17;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int remove = 14;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int findradius = 20;
constexpr int makevectors = 2;
constexpr int WriteVec3 = 273;
constexpr int vectoangles = 44;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int particle2 = 67;
} // namespace qb
} // namespace

namespace qc
{

// vr_mg3_chthon.qc:63
float MG3_Chthon_Available ()
{
	QCPP_ENTERF(8925, 2);
	float t0;
	// return fileexists("progs/boss.mdl") && fileexists("owned/mg3/progs/rogue/sphere.mdl") &&
	t0 = QBUILTINF(qb::fileexists, QSTR(56466, "progs/boss.mdl"));
	if (t0 != 0.0f)
	{
		QBUILTIN(qb::fileexists, QSTR(63066, "owned/mg3/progs/rogue/sphere.mdl"));
	}
	t0 = t0 && F(OFS_RETURN);
	if (QI(t0))
	{
		// fileexists("owned/mg3/progs/rogue/plasma.mdl");
		QBUILTIN(qb::fileexists, QSTR(63097, "owned/mg3/progs/rogue/plasma.mdl"));
	}
	return QRET(t0 && F(OFS_RETURN));
}

// vr_mg3_chthon.qc:81
void boss_final_face ()
{
	QCPP_ENTERF(8926, 4);
	float t1 = F(86383); // (read before written on a path: the VM's slot)
	int t0;
	// if(self.enemy.health <= 0 || random() < 0.02)
	t0 = QI(E(E(G->self)->enemy)->health <= 0.0f);
	if (!t0)
	{
		t1 = qbi::random() < 0.0199999996f;
	}
	if (QF(t0) || t1)
	{
		// self.enemy = VR_NextPlayer(self.enemy);
		QBUILTIN(qb::find, E(G->self)->enemy, fld::classname, QSTR(53483, "player"));
		QSETI(G->self, fld::enemy, 406852, I(OFS_RETURN));
		// if(!self.enemy)
		if (!E(G->self)->enemy)
		{
			// self.enemy = VR_NextPlayer(self.enemy);
			QBUILTIN(qb::find, E(G->self)->enemy, fld::classname, QSTR(53483, "player"));
			QSETI(G->self, fld::enemy, 406861, I(OFS_RETURN));
		}
		// if(self.enemy.health > 0)
	}
	if (E(E(G->self)->enemy)->health > 0.0f)
	{
		// ai_face();
		qc::ai_face();
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:92
void boss_final_rise1 ()
{
	QCPP_ENTERF(8927, 7);
	// void() boss_final_rise1  = [$rise1,  boss_final_rise2 ] { sound(self, CHAN_WEAPON, "boss1/out1.wav", 1, ATTN_NORM); };
	QCPP_STATE(0.0f, G->boss_final_rise2);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(61922, "boss1/out1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(406875, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:93
void boss_final_rise2 ()
{
	QCPP_ENTERF(8928, 7);
	// void() boss_final_rise2  = [$rise2,  boss_final_rise3 ] { sound(self, CHAN_VOICE, "boss1/sight1.wav", 1, ATTN_NORM); };
	QCPP_STATE(1.0f, G->boss_final_rise3);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(61923, "boss1/sight1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(406883, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:94
void boss_final_rise3 ()
{
	QCPP_ENTERF(8929, 2);
	// void() boss_final_rise3  = [$rise3,  boss_final_rise4 ] {};
	QCPP_STATE(2.0f, G->boss_final_rise4);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:95
void boss_final_rise4 ()
{
	QCPP_ENTERF(8930, 2);
	// void() boss_final_rise4  = [$rise4,  boss_final_rise5 ] {};
	QCPP_STATE(3.0f, G->boss_final_rise5);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:96
void boss_final_rise5 ()
{
	QCPP_ENTERF(8931, 2);
	// void() boss_final_rise5  = [$rise5,  boss_final_rise6 ] {};
	QCPP_STATE(4.0f, G->boss_final_rise6);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:97
void boss_final_rise6 ()
{
	QCPP_ENTERF(8932, 2);
	// void() boss_final_rise6  = [$rise6,  boss_final_rise7 ] {};
	QCPP_STATE(5.0f, G->boss_final_rise7);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:98
void boss_final_rise7 ()
{
	QCPP_ENTERF(8933, 2);
	// void() boss_final_rise7  = [$rise7,  boss_final_rise8 ] {};
	QCPP_STATE(6.0f, G->boss_final_rise8);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:99
void boss_final_rise8 ()
{
	QCPP_ENTERF(8934, 2);
	// void() boss_final_rise8  = [$rise8,  boss_final_rise9 ] {};
	QCPP_STATE(7.0f, G->boss_final_rise9);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:100
void boss_final_rise9 ()
{
	QCPP_ENTERF(8935, 2);
	// void() boss_final_rise9  = [$rise9,  boss_final_rise10] {};
	QCPP_STATE(8.0f, G->boss_final_rise10);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:101
void boss_final_rise10 ()
{
	QCPP_ENTERF(8936, 2);
	// void() boss_final_rise10 = [$rise10, boss_final_rise11] {};
	QCPP_STATE(9.0f, G->boss_final_rise11);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:102
void boss_final_rise11 ()
{
	QCPP_ENTERF(8937, 2);
	// void() boss_final_rise11 = [$rise11, boss_final_rise12] {};
	QCPP_STATE(10.0f, G->boss_final_rise12);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:103
void boss_final_rise12 ()
{
	QCPP_ENTERF(8938, 2);
	// void() boss_final_rise12 = [$rise12, boss_final_rise13] {};
	QCPP_STATE(11.0f, G->boss_final_rise13);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:104
void boss_final_rise13 ()
{
	QCPP_ENTERF(8939, 2);
	// void() boss_final_rise13 = [$rise13, boss_final_rise14] {};
	QCPP_STATE(12.0f, G->boss_final_rise14);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:105
void boss_final_rise14 ()
{
	QCPP_ENTERF(8940, 2);
	// void() boss_final_rise14 = [$rise14, boss_final_rise15] {};
	QCPP_STATE(13.0f, G->boss_final_rise15);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:106
void boss_final_rise15 ()
{
	QCPP_ENTERF(8941, 2);
	// void() boss_final_rise15 = [$rise15, boss_final_rise16] {};
	QCPP_STATE(14.0f, G->boss_final_rise16);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:107
void boss_final_rise16 ()
{
	QCPP_ENTERF(8942, 2);
	// void() boss_final_rise16 = [$rise16, boss_final_rise17] {};
	QCPP_STATE(15.0f, G->boss_final_rise17);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:108
void boss_final_rise17 ()
{
	QCPP_ENTERF(8943, 2);
	// void() boss_final_rise17 = [$rise17, boss_final_missile1] {};
	QCPP_STATE(16.0f, G->boss_final_missile1);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:110
void boss_final_idle1 ()
{
	QCPP_ENTERF(8944, 2);
	// void() boss_final_idle1  = [$walk1,  boss_final_idle2 ] {};
	QCPP_STATE(17.0f, G->boss_final_idle2);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:111
void boss_final_idle2 ()
{
	QCPP_ENTERF(8945, 2);
	// void() boss_final_idle2  = [$walk2,  boss_final_idle3 ] { boss_final_face(); };
	QCPP_STATE(18.0f, G->boss_final_idle3);
	QCPP_CALL(406918, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:112
void boss_final_idle3 ()
{
	QCPP_ENTERF(8946, 2);
	// void() boss_final_idle3  = [$walk3,  boss_final_idle4 ] { boss_final_face(); };
	QCPP_STATE(19.0f, G->boss_final_idle4);
	QCPP_CALL(406921, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:113
void boss_final_idle4 ()
{
	QCPP_ENTERF(8947, 2);
	// void() boss_final_idle4  = [$walk4,  boss_final_idle5 ] { boss_final_face(); };
	QCPP_STATE(20.0f, G->boss_final_idle5);
	QCPP_CALL(406924, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:114
void boss_final_idle5 ()
{
	QCPP_ENTERF(8948, 2);
	// void() boss_final_idle5  = [$walk5,  boss_final_idle6 ] { boss_final_face(); };
	QCPP_STATE(21.0f, G->boss_final_idle6);
	QCPP_CALL(406927, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:115
void boss_final_idle6 ()
{
	QCPP_ENTERF(8949, 2);
	// void() boss_final_idle6  = [$walk6,  boss_final_idle7 ] { boss_final_face(); };
	QCPP_STATE(22.0f, G->boss_final_idle7);
	QCPP_CALL(406930, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:116
void boss_final_idle7 ()
{
	QCPP_ENTERF(8950, 2);
	// void() boss_final_idle7  = [$walk7,  boss_final_idle8 ] { boss_final_face(); };
	QCPP_STATE(23.0f, G->boss_final_idle8);
	QCPP_CALL(406933, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:117
void boss_final_idle8 ()
{
	QCPP_ENTERF(8951, 2);
	// void() boss_final_idle8  = [$walk8,  boss_final_idle9 ] { boss_final_face(); };
	QCPP_STATE(24.0f, G->boss_final_idle9);
	QCPP_CALL(406936, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:118
void boss_final_idle9 ()
{
	QCPP_ENTERF(8952, 2);
	// void() boss_final_idle9  = [$walk9,  boss_final_idle10] { boss_final_face(); };
	QCPP_STATE(25.0f, G->boss_final_idle10);
	QCPP_CALL(406939, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:119
void boss_final_idle10 ()
{
	QCPP_ENTERF(8953, 2);
	// void() boss_final_idle10 = [$walk10, boss_final_idle11] { boss_final_face(); };
	QCPP_STATE(26.0f, G->boss_final_idle11);
	QCPP_CALL(406942, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:120
void boss_final_idle11 ()
{
	QCPP_ENTERF(8954, 2);
	// void() boss_final_idle11 = [$walk11, boss_final_idle12] { boss_final_face(); };
	QCPP_STATE(27.0f, G->boss_final_idle12);
	QCPP_CALL(406945, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:121
void boss_final_idle12 ()
{
	QCPP_ENTERF(8955, 2);
	// void() boss_final_idle12 = [$walk12, boss_final_idle13] { boss_final_face(); };
	QCPP_STATE(28.0f, G->boss_final_idle13);
	QCPP_CALL(406948, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:122
void boss_final_idle13 ()
{
	QCPP_ENTERF(8956, 2);
	// void() boss_final_idle13 = [$walk13, boss_final_idle14] { boss_final_face(); };
	QCPP_STATE(29.0f, G->boss_final_idle14);
	QCPP_CALL(406951, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:123
void boss_final_idle14 ()
{
	QCPP_ENTERF(8957, 2);
	// void() boss_final_idle14 = [$walk14, boss_final_idle15] { boss_final_face(); };
	QCPP_STATE(30.0f, G->boss_final_idle15);
	QCPP_CALL(406954, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:124
void boss_final_idle15 ()
{
	QCPP_ENTERF(8958, 2);
	// void() boss_final_idle15 = [$walk15, boss_final_idle16] { boss_final_face(); };
	QCPP_STATE(31.0f, G->boss_final_idle16);
	QCPP_CALL(406957, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:125
void boss_final_idle16 ()
{
	QCPP_ENTERF(8959, 2);
	// void() boss_final_idle16 = [$walk16, boss_final_idle17] { boss_final_face(); };
	QCPP_STATE(32.0f, G->boss_final_idle17);
	QCPP_CALL(406960, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:126
void boss_final_idle17 ()
{
	QCPP_ENTERF(8960, 2);
	// void() boss_final_idle17 = [$walk17, boss_final_idle18] { boss_final_face(); };
	QCPP_STATE(33.0f, G->boss_final_idle18);
	QCPP_CALL(406963, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:127
void boss_final_idle18 ()
{
	QCPP_ENTERF(8961, 2);
	// void() boss_final_idle18 = [$walk18, boss_final_idle19] { boss_final_face(); };
	QCPP_STATE(34.0f, G->boss_final_idle19);
	QCPP_CALL(406966, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:128
void boss_final_idle19 ()
{
	QCPP_ENTERF(8962, 2);
	// void() boss_final_idle19 = [$walk19, boss_final_idle20] { boss_final_face(); };
	QCPP_STATE(35.0f, G->boss_final_idle20);
	QCPP_CALL(406969, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:129
void boss_final_idle20 ()
{
	QCPP_ENTERF(8963, 2);
	// void() boss_final_idle20 = [$walk20, boss_final_idle21] { boss_final_face(); };
	QCPP_STATE(36.0f, G->boss_final_idle21);
	QCPP_CALL(406972, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:130
void boss_final_idle21 ()
{
	QCPP_ENTERF(8964, 2);
	// void() boss_final_idle21 = [$walk21, boss_final_idle22] { boss_final_face(); };
	QCPP_STATE(37.0f, G->boss_final_idle22);
	QCPP_CALL(406975, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:131
void boss_final_idle22 ()
{
	QCPP_ENTERF(8965, 2);
	// void() boss_final_idle22 = [$walk22, boss_final_idle23] { boss_final_face(); };
	QCPP_STATE(38.0f, G->boss_final_idle23);
	QCPP_CALL(406978, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:132
void boss_final_idle23 ()
{
	QCPP_ENTERF(8966, 2);
	// void() boss_final_idle23 = [$walk23, boss_final_idle24] { boss_final_face(); };
	QCPP_STATE(39.0f, G->boss_final_idle24);
	QCPP_CALL(406981, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:133
void boss_final_idle24 ()
{
	QCPP_ENTERF(8967, 2);
	// void() boss_final_idle24 = [$walk24, boss_final_idle25] { boss_final_face(); };
	QCPP_STATE(40.0f, G->boss_final_idle25);
	QCPP_CALL(406984, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:134
void boss_final_idle25 ()
{
	QCPP_ENTERF(8968, 2);
	// void() boss_final_idle25 = [$walk25, boss_final_idle26] { boss_final_face(); };
	QCPP_STATE(41.0f, G->boss_final_idle26);
	QCPP_CALL(406987, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:135
void boss_final_idle26 ()
{
	QCPP_ENTERF(8969, 2);
	// void() boss_final_idle26 = [$walk26, boss_final_idle27] { boss_final_face(); };
	QCPP_STATE(42.0f, G->boss_final_idle27);
	QCPP_CALL(406990, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:136
void boss_final_idle27 ()
{
	QCPP_ENTERF(8970, 2);
	// void() boss_final_idle27 = [$walk27, boss_final_idle28] { boss_final_face(); };
	QCPP_STATE(43.0f, G->boss_final_idle28);
	QCPP_CALL(406993, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:137
void boss_final_idle28 ()
{
	QCPP_ENTERF(8971, 2);
	// void() boss_final_idle28 = [$walk28, boss_final_idle29] { boss_final_face(); };
	QCPP_STATE(44.0f, G->boss_final_idle29);
	QCPP_CALL(406996, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:138
void boss_final_idle29 ()
{
	QCPP_ENTERF(8972, 2);
	// void() boss_final_idle29 = [$walk29, boss_final_idle30] { boss_final_face(); };
	QCPP_STATE(45.0f, G->boss_final_idle30);
	QCPP_CALL(406999, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:139
void boss_final_idle30 ()
{
	QCPP_ENTERF(8973, 2);
	// void() boss_final_idle30 = [$walk30, boss_final_idle31] { boss_final_face(); };
	QCPP_STATE(46.0f, G->boss_final_idle31);
	QCPP_CALL(407002, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:141
void boss_final_idle31 ()
{
	QCPP_ENTERF(8974, 2);
	// void() boss_final_idle31 = [$walk31, boss_final_idle1 ]
	QCPP_STATE(47.0f, G->boss_final_idle1);
	// boss_final_face();
	qc::boss_final_face();
	// if(self.enemy)
	if (E(G->self)->enemy)
	{
		// boss_final_missile1();
		qc::boss_final_missile1();
		// };
		QCPP_LEAVE(); return;
	}
	// boss_final_idle1();
	qc::boss_final_idle1();
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:152
void boss_final_mg1 ()
{
	QCPP_ENTERF(8975, 2);
	// void() boss_final_mg1 = [$attack1, boss_final_mg2] { boss_final_face(); };
	QCPP_STATE(57.0f, G->boss_final_mg2);
	QCPP_CALL(407013, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:153
void boss_final_mg2 ()
{
	QCPP_ENTERF(8976, 2);
	// void() boss_final_mg2 = [$attack2, boss_final_mg3] { boss_final_face(); };
	QCPP_STATE(58.0f, G->boss_final_mg3);
	QCPP_CALL(407016, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:154
void boss_final_mg3 ()
{
	QCPP_ENTERF(8977, 2);
	// void() boss_final_mg3 = [$attack3, boss_final_mg4] { boss_final_face(); };
	QCPP_STATE(59.0f, G->boss_final_mg4);
	QCPP_CALL(407019, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:155
void boss_final_mg4 ()
{
	QCPP_ENTERF(8978, 2);
	// void() boss_final_mg4 = [$attack4, boss_final_mg5] { boss_final_face(); };
	QCPP_STATE(60.0f, G->boss_final_mg5);
	QCPP_CALL(407022, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:156
void boss_final_mg5 ()
{
	QCPP_ENTERF(8979, 2);
	// void() boss_final_mg5 = [$attack5, boss_final_mg6] { boss_final_face(); };
	QCPP_STATE(61.0f, G->boss_final_mg6);
	QCPP_CALL(407025, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:157
void boss_final_mg6 ()
{
	QCPP_ENTERF(8980, 2);
	// void() boss_final_mg6 = [$attack6, boss_final_mg7] { boss_final_face(); };
	QCPP_STATE(62.0f, G->boss_final_mg7);
	QCPP_CALL(407028, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:158
void boss_final_mg7 ()
{
	QCPP_ENTERF(8981, 8);
	float t0;
	int t1;
	// void() boss_final_mg7 = [$attack7, boss_final_mg8]
	QCPP_STATE(63.0f, G->boss_final_mg8);
	// self.mg3_ch_volley = ((skill + 3) / 6) * 30;
	QSETF(G->self, fld::mg3_ch_volley, 407034, ((G->skill + 3.0f) / 6.0f) * 30.0f);
	// self.mg3_ch_volley = self.mg3_ch_volley + floor(crandom() * 10 + 0.5);
	t0 = E(G->self)->mg3_ch_volley;
	t1 = QI(qc::crandom() * 10.0f);
	t0 = t0 + qbi::floor(QF(t1) + 0.5f);
	QSETF(G->self, fld::mg3_ch_volley, 407042, t0);
	// self.mg3_ch_left = self.mg3_ch_volley;
	QSETF(G->self, fld::mg3_ch_left, 407045, E(G->self)->mg3_ch_volley);
	// mg3_chthon_volleys = mg3_chthon_volleys + 1;
	G->mg3_chthon_volleys = G->mg3_chthon_volleys + 1.0f;
	// if(skill > 0)
	if (G->skill > 0.0f)
	{
		// self.attack_finished = time + 5; // (no fit interrupts it)
		QSETF(G->self, fld::attack_finished, 407051, G->time + 5.0f);
	}
	// boss_final_face();
	qc::boss_final_face();
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:168
void boss_final_mg8 ()
{
	QCPP_ENTERF(8982, 5);
	float spread, fx, t0;
	// void() boss_final_mg8 = [$attack8, boss_final_missile1]
	QCPP_STATE(64.0f, G->boss_final_missile1);
	// float spread = 1 - (self.mg3_ch_left / max(1, self.mg3_ch_volley)); // 0 at first, 1 at the end
	t0 = E(G->self)->mg3_ch_left;
	t0 = t0 / qbi::max_(1.0f, E(G->self)->mg3_ch_volley);
	spread = 1.0f - t0;
	// spread = spread * spread;
	spread = spread * spread;
	// float fx = 0;
	fx = 0.0f;
	// if(self.mg3_ch_left % 2 == 0)
	t0 = qc::mod(E(G->self)->mg3_ch_left, 2.0f) == 0.0f;
	if (QI(t0))
	{
		// fx = 1; // (wide)
		fx = 1.0f;
		// else
		// spread = spread * 0.5; // (focused)
	}
	else
	{
		spread = spread * 0.5f;
		// boss_final_missile_blast('270 60 210', spread, fx);
	}
	qc::boss_final_missile_blast(glm::vec3(270.0f, 60.0f, 210.0f), spread, fx);
	// if(self.mg3_ch_left > 0)
	if (E(G->self)->mg3_ch_left > 0.0f)
	{
		// self.think = boss_final_mg8;
		QSETI(G->self, fld::think, 407079, G->boss_final_mg8);
	}
	// self.mg3_ch_left = self.mg3_ch_left - 1;
	QSETF(G->self, fld::mg3_ch_left, 407083, E(G->self)->mg3_ch_left - 1.0f);
	// boss_final_face();
	qc::boss_final_face();
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:184
void boss_final_missile1 ()
{
	QCPP_ENTERF(8983, 4);
	// void() boss_final_missile1  = [$attack1,  boss_final_missile2 ] { self.mg3_chthon_immune = 0; boss_final_face(); };
	QCPP_STATE(57.0f, G->boss_final_missile2);
	QSETF(G->self, fld::mg3_chthon_immune, 407088, 0.0f);
	qc::boss_final_face();
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:185
void boss_final_missile2 ()
{
	QCPP_ENTERF(8984, 2);
	// void() boss_final_missile2  = [$attack2,  boss_final_missile3 ] { boss_final_face(); };
	QCPP_STATE(58.0f, G->boss_final_missile3);
	QCPP_CALL(407093, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:186
void boss_final_missile3 ()
{
	QCPP_ENTERF(8985, 2);
	// void() boss_final_missile3  = [$attack3,  boss_final_missile4 ] { boss_final_face(); };
	QCPP_STATE(59.0f, G->boss_final_missile4);
	QCPP_CALL(407096, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:187
void boss_final_missile4 ()
{
	QCPP_ENTERF(8986, 2);
	// void() boss_final_missile4  = [$attack4,  boss_final_missile5 ] { boss_final_face(); };
	QCPP_STATE(60.0f, G->boss_final_missile5);
	QCPP_CALL(407099, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:188
void boss_final_missile5 ()
{
	QCPP_ENTERF(8987, 2);
	// void() boss_final_missile5  = [$attack5,  boss_final_missile6 ] { boss_final_face(); };
	QCPP_STATE(61.0f, G->boss_final_missile6);
	QCPP_CALL(407102, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:189
void boss_final_missile6 ()
{
	QCPP_ENTERF(8988, 2);
	// void() boss_final_missile6  = [$attack6,  boss_final_missile7 ] { boss_final_face(); };
	QCPP_STATE(62.0f, G->boss_final_missile7);
	QCPP_CALL(407105, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:190
void boss_final_missile7 ()
{
	QCPP_ENTERF(8989, 2);
	// void() boss_final_missile7  = [$attack7,  boss_final_missile8 ] { boss_final_face(); };
	QCPP_STATE(63.0f, G->boss_final_missile8);
	QCPP_CALL(407108, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:191
void boss_final_missile8 ()
{
	QCPP_ENTERF(8990, 2);
	// void() boss_final_missile8  = [$attack8,  boss_final_missile9 ] { boss_final_face(); };
	QCPP_STATE(64.0f, G->boss_final_missile9);
	QCPP_CALL(407111, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:192
void boss_final_missile9 ()
{
	QCPP_ENTERF(8991, 2);
	// void() boss_final_missile9  = [$attack9,  boss_final_missile10] { boss_final_face(); };
	QCPP_STATE(65.0f, G->boss_final_missile10);
	QCPP_CALL(407114, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:193
void boss_final_missile10 ()
{
	QCPP_ENTERF(8992, 3);
	// void() boss_final_missile10 = [$attack10, boss_final_missile11] { boss_final_missile('200 100 60'); };
	QCPP_STATE(66.0f, G->boss_final_missile11);
	QSETV(OFS_PARM0, glm::vec3(200.0f, 100.0f, 60.0f));
	QCPP_CALL(407118, 1, qct::boss_final_missile);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:194
void boss_final_missile11 ()
{
	QCPP_ENTERF(8993, 2);
	// void() boss_final_missile11 = [$attack11, boss_final_missile12] { boss_final_face(); };
	QCPP_STATE(67.0f, G->boss_final_missile12);
	QCPP_CALL(407121, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:195
void boss_final_missile12 ()
{
	QCPP_ENTERF(8994, 2);
	// void() boss_final_missile12 = [$attack12, boss_final_missile13] { boss_final_face(); };
	QCPP_STATE(68.0f, G->boss_final_missile13);
	QCPP_CALL(407124, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:196
void boss_final_missile13 ()
{
	QCPP_ENTERF(8995, 2);
	// void() boss_final_missile13 = [$attack13, boss_final_missile14] { boss_final_face(); };
	QCPP_STATE(69.0f, G->boss_final_missile14);
	QCPP_CALL(407127, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:197
void boss_final_missile14 ()
{
	QCPP_ENTERF(8996, 2);
	// void() boss_final_missile14 = [$attack14, boss_final_missile15] { boss_final_face(); };
	QCPP_STATE(70.0f, G->boss_final_missile15);
	QCPP_CALL(407130, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:198
void boss_final_missile15 ()
{
	QCPP_ENTERF(8997, 2);
	// void() boss_final_missile15 = [$attack15, boss_final_missile16] { boss_final_face(); };
	QCPP_STATE(71.0f, G->boss_final_missile16);
	QCPP_CALL(407133, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:199
void boss_final_missile16 ()
{
	QCPP_ENTERF(8998, 2);
	// void() boss_final_missile16 = [$attack16, boss_final_missile17] { boss_final_face(); };
	QCPP_STATE(72.0f, G->boss_final_missile17);
	QCPP_CALL(407136, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:200
void boss_final_missile17 ()
{
	QCPP_ENTERF(8999, 2);
	// void() boss_final_missile17 = [$attack17, boss_final_missile18] { boss_final_face(); };
	QCPP_STATE(73.0f, G->boss_final_missile18);
	QCPP_CALL(407139, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:201
void boss_final_missile18 ()
{
	QCPP_ENTERF(9000, 2);
	// void() boss_final_missile18 = [$attack18, boss_final_missile19] { boss_final_face(); };
	QCPP_STATE(74.0f, G->boss_final_missile19);
	QCPP_CALL(407142, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:202
void boss_final_missile19 ()
{
	QCPP_ENTERF(9001, 2);
	// void() boss_final_missile19 = [$attack19, boss_final_missile20] { boss_final_face(); };
	QCPP_STATE(75.0f, G->boss_final_missile20);
	QCPP_CALL(407145, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:203
void boss_final_missile20 ()
{
	QCPP_ENTERF(9002, 2);
	// void() boss_final_missile20 = [$attack20, boss_final_missile21] { boss_final_face(); };
	QCPP_STATE(76.0f, G->boss_final_missile21);
	QCPP_CALL(407148, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:204
void boss_final_missile21 ()
{
	QCPP_ENTERF(9003, 3);
	// void() boss_final_missile21 = [$attack21, boss_final_missile22] { boss_final_missile('200 -100 60'); };
	QCPP_STATE(77.0f, G->boss_final_missile22);
	QSETV(OFS_PARM0, glm::vec3(200.0f, -100.0f, 60.0f));
	QCPP_CALL(407152, 1, qct::boss_final_missile);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:205
void boss_final_missile22 ()
{
	QCPP_ENTERF(9004, 2);
	// void() boss_final_missile22 = [$attack22, boss_final_missile23] { boss_final_face(); };
	QCPP_STATE(78.0f, G->boss_final_missile23);
	QCPP_CALL(407155, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:207
void boss_final_missile23 ()
{
	QCPP_ENTERF(9005, 2);
	// void() boss_final_missile23 = [$attack23, boss_final_decide  ] { boss_final_face(); };
	QCPP_STATE(79.0f, G->boss_final_decide);
	QCPP_CALL(407158, 0, qct::boss_final_face);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:210
void boss_final_decide ()
{
	QCPP_ENTERF(9006, 3);
	// if(self.wait > 0 && random() < 0.3)
	if (E(G->self)->wait > 0.0f && qbi::random() < 0.300000012f)
	{
		// boss_final_mg1();
		qc::boss_final_mg1();
		// };
		QCPP_LEAVE(); return;
	}
	// boss_final_missile1();
	qc::boss_final_missile1();
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:218
void boss_final_shocka1 ()
{
	QCPP_ENTERF(9007, 2);
	// void() boss_final_shocka1  = [$shocka1,  boss_final_shocka2 ] {};
	QCPP_STATE(80.0f, G->boss_final_shocka2);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:219
void boss_final_shocka2 ()
{
	QCPP_ENTERF(9008, 3);
	// void() boss_final_shocka2  = [$shocka2,  boss_final_shocka3 ] { MG3_PainLightning('0 0 100'); };
	QCPP_STATE(81.0f, G->boss_final_shocka3);
	QSETV(OFS_PARM0, glm::vec3(0.0f, 0.0f, 100.0f));
	QCPP_CALL(407175, 1, qct::MG3_PainLightning);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:220
void boss_final_shocka3 ()
{
	QCPP_ENTERF(9009, 2);
	// void() boss_final_shocka3  = [$shocka3,  boss_final_shocka4 ] {};
	QCPP_STATE(82.0f, G->boss_final_shocka4);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:221
void boss_final_shocka4 ()
{
	QCPP_ENTERF(9010, 2);
	// void() boss_final_shocka4  = [$shocka4,  boss_final_shocka5 ] {};
	QCPP_STATE(83.0f, G->boss_final_shocka5);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:222
void boss_final_shocka5 ()
{
	QCPP_ENTERF(9011, 3);
	// void() boss_final_shocka5  = [$shocka5,  boss_final_shocka6 ] { MG3_PainLightning('0 0 100'); };
	QCPP_STATE(84.0f, G->boss_final_shocka6);
	QSETV(OFS_PARM0, glm::vec3(0.0f, 0.0f, 100.0f));
	QCPP_CALL(407183, 1, qct::MG3_PainLightning);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:223
void boss_final_shocka6 ()
{
	QCPP_ENTERF(9012, 2);
	// void() boss_final_shocka6  = [$shocka6,  boss_final_shocka7 ] {};
	QCPP_STATE(85.0f, G->boss_final_shocka7);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:224
void boss_final_shocka7 ()
{
	QCPP_ENTERF(9013, 2);
	// void() boss_final_shocka7  = [$shocka7,  boss_final_shocka8 ] {};
	QCPP_STATE(86.0f, G->boss_final_shocka8);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:225
void boss_final_shocka8 ()
{
	QCPP_ENTERF(9014, 3);
	// void() boss_final_shocka8  = [$shocka8,  boss_final_shocka9 ] { MG3_PainLightning('0 0 100'); };
	QCPP_STATE(87.0f, G->boss_final_shocka9);
	QSETV(OFS_PARM0, glm::vec3(0.0f, 0.0f, 100.0f));
	QCPP_CALL(407191, 1, qct::MG3_PainLightning);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:226
void boss_final_shocka9 ()
{
	QCPP_ENTERF(9015, 2);
	// void() boss_final_shocka9  = [$shocka9,  boss_final_shocka10] {};
	QCPP_STATE(88.0f, G->boss_final_shocka10);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:227
void boss_final_shocka10 ()
{
	QCPP_ENTERF(9016, 2);
	// void() boss_final_shocka10 = [$shocka10, boss_final_missile1] { boss_final_upgrade(); };
	QCPP_STATE(89.0f, G->boss_final_missile1);
	QCPP_CALL(407196, 0, qct::boss_final_upgrade);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:229
void boss_final_shockb1 ()
{
	QCPP_ENTERF(9017, 2);
	// void() boss_final_shockb1  = [$shockb1, boss_final_shockb2 ] {};
	QCPP_STATE(90.0f, G->boss_final_shockb2);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:230
void boss_final_shockb2 ()
{
	QCPP_ENTERF(9018, 3);
	// void() boss_final_shockb2  = [$shockb2, boss_final_shockb3 ] { MG3_PainLightning('0 0 100'); };
	QCPP_STATE(91.0f, G->boss_final_shockb3);
	QSETV(OFS_PARM0, glm::vec3(0.0f, 0.0f, 100.0f));
	QCPP_CALL(407202, 1, qct::MG3_PainLightning);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:231
void boss_final_shockb3 ()
{
	QCPP_ENTERF(9019, 2);
	// void() boss_final_shockb3  = [$shockb3, boss_final_shockb4 ] {};
	QCPP_STATE(92.0f, G->boss_final_shockb4);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:232
void boss_final_shockb4 ()
{
	QCPP_ENTERF(9020, 2);
	// void() boss_final_shockb4  = [$shockb4, boss_final_shockb5 ] {};
	QCPP_STATE(93.0f, G->boss_final_shockb5);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:233
void boss_final_shockb5 ()
{
	QCPP_ENTERF(9021, 3);
	// void() boss_final_shockb5  = [$shockb5, boss_final_shockb6 ] { MG3_PainLightning('0 0 100'); };
	QCPP_STATE(94.0f, G->boss_final_shockb6);
	QSETV(OFS_PARM0, glm::vec3(0.0f, 0.0f, 100.0f));
	QCPP_CALL(407210, 1, qct::MG3_PainLightning);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:234
void boss_final_shockb6 ()
{
	QCPP_ENTERF(9022, 2);
	// void() boss_final_shockb6  = [$shockb6, boss_final_shockb7 ] {};
	QCPP_STATE(95.0f, G->boss_final_shockb7);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:235
void boss_final_shockb7 ()
{
	QCPP_ENTERF(9023, 2);
	// void() boss_final_shockb7  = [$shockb1, boss_final_shockb8 ] {};
	QCPP_STATE(90.0f, G->boss_final_shockb8);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:236
void boss_final_shockb8 ()
{
	QCPP_ENTERF(9024, 3);
	// void() boss_final_shockb8  = [$shockb2, boss_final_shockb9 ] { MG3_PainLightning('0 0 100'); };
	QCPP_STATE(91.0f, G->boss_final_shockb9);
	QSETV(OFS_PARM0, glm::vec3(0.0f, 0.0f, 100.0f));
	QCPP_CALL(407218, 1, qct::MG3_PainLightning);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:237
void boss_final_shockb9 ()
{
	QCPP_ENTERF(9025, 2);
	// void() boss_final_shockb9  = [$shockb3, boss_final_shockb10] {};
	QCPP_STATE(92.0f, G->boss_final_shockb10);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:238
void boss_final_shockb10 ()
{
	QCPP_ENTERF(9026, 2);
	// void() boss_final_shockb10 = [$shockb4, boss_final_missile1] { boss_final_upgrade(); };
	QCPP_STATE(93.0f, G->boss_final_missile1);
	QCPP_CALL(407223, 0, qct::boss_final_upgrade);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:242
float MG3_Chthon_HasArena ()
{
	QCPP_ENTERF(9027, 4);
	// float() MG3_Chthon_HasArena = { return find(world, classname, "info_boss_teleport_first") != world; };
	QBUILTIN(qb::find, G->world, fld::classname, QSTR(63108, "info_boss_teleport_first"));
	return QRET(I(OFS_RETURN) != G->world);
}

// vr_mg3_chthon.qc:246
void MG3_Chthon_UseField (int xTargets)
{
	QCPP_ENTERF(9028, 5);
	int oldtarget;
	// string oldtarget = self.target;
	oldtarget = E(G->self)->target;
	// self.target = xTargets;
	QSETI(G->self, fld::target, 407232, xTargets);
	// activator = self.enemy;
	G->activator = E(G->self)->enemy;
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// self.target = oldtarget;
	QSETI(G->self, fld::target, 407236, oldtarget);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:257
void boss_final_upgrade ()
{
	QCPP_ENTERF(9029, 9);
	float t0;
	// self.wait = self.wait + 1;
	QSETF(G->self, fld::wait, 407241, E(G->self)->wait + 1.0f);
	// self.mg3_chthon_immune = 0;
	QSETF(G->self, fld::mg3_chthon_immune, 407243, 0.0f);
	// dprint(sprintf("Chthon: phase %g\n", self.wait));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(63109, "Chthon: phase %g\n"), E(G->self)->wait));
	// if(self.wait == 2)
	if (E(G->self)->wait == 2.0f)
	{
		// MG3_Chthon_UseField(self.wave1);
		qc::MG3_Chthon_UseField(QI(QF(E(G->self)->wave1)));
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.wait == 3)
	if (E(G->self)->wait == 3.0f)
	{
		// MG3_Chthon_UseField(self.tele_target);
		qc::MG3_Chthon_UseField(QI(QF(E(G->self)->tele_target)));
		// if(MG3_Chthon_HasArena())
		t0 = qc::MG3_Chthon_HasArena() != 0.0f;
		if (!QI(t0)) goto s407287;
		// self.think = SUB_Null;
		QSETI(G->self, fld::think, 407264, G->SUB_Null);
		// self.frame = 0;
		QSETF(G->self, fld::frame, 407266, 0.0f);
		// self.nextthink = time;
		QSETF(G->self, fld::nextthink, 407268, G->time);
		// self.mg3_chthon_immune = 1;
		QSETF(G->self, fld::mg3_chthon_immune, 407270, 1.0f);
		// MG3_Chthon_Teleport(FALSE);
		qc::MG3_Chthon_Teleport(G->cVR_OffHand);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.wait == 4)
	if (E(G->self)->wait == 4.0f)
	{
		// MG3_Chthon_UseField(self.wave2);
		qc::MG3_Chthon_UseField(QI(QF(E(G->self)->wave2)));
		// };
		QCPP_LEAVE(); return;
	}
	// else if(self.wait == 5)
	if (E(G->self)->wait == 5.0f)
	{
		// MG3_Chthon_UseField(self.wave3);
		qc::MG3_Chthon_UseField(QI(QF(E(G->self)->wave3)));
		// MG3_Chthon_Spiral();
		qc::MG3_Chthon_Spiral();
	}
	// };
s407287:
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:289
void boss_final_shockc1 ()
{
	QCPP_ENTERF(9030, 2);
	// void() boss_final_shockc1  = [$shockc1,  boss_final_shockc2 ] {};
	QCPP_STATE(96.0f, G->boss_final_shockc2);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:290
void boss_final_shockc2 ()
{
	QCPP_ENTERF(9031, 3);
	// void() boss_final_shockc2  = [$shockc2,  boss_final_shockc3 ] { MG3_PainLightning('0 0 100'); };
	QCPP_STATE(97.0f, G->boss_final_shockc3);
	QSETV(OFS_PARM0, glm::vec3(0.0f, 0.0f, 100.0f));
	QCPP_CALL(407292, 1, qct::MG3_PainLightning);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:291
void boss_final_shockc3 ()
{
	QCPP_ENTERF(9032, 2);
	// void() boss_final_shockc3  = [$shockc3,  boss_final_shockc4 ] {};
	QCPP_STATE(98.0f, G->boss_final_shockc4);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:292
void boss_final_shockc4 ()
{
	QCPP_ENTERF(9033, 2);
	// void() boss_final_shockc4  = [$shockc4,  boss_final_shockc5 ] {};
	QCPP_STATE(99.0f, G->boss_final_shockc5);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:293
void boss_final_shockc5 ()
{
	QCPP_ENTERF(9034, 3);
	// void() boss_final_shockc5  = [$shockc5,  boss_final_shockc6 ] { MG3_PainLightning('0 0 100'); };
	QCPP_STATE(100.0f, G->boss_final_shockc6);
	QSETV(OFS_PARM0, glm::vec3(0.0f, 0.0f, 100.0f));
	QCPP_CALL(407300, 1, qct::MG3_PainLightning);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:294
void boss_final_shockc6 ()
{
	QCPP_ENTERF(9035, 2);
	// void() boss_final_shockc6  = [$shockc6,  boss_final_shockc7 ] {};
	QCPP_STATE(101.0f, G->boss_final_shockc7);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:295
void boss_final_shockc7 ()
{
	QCPP_ENTERF(9036, 2);
	// void() boss_final_shockc7  = [$shockc7,  boss_final_shockc8 ] {};
	QCPP_STATE(102.0f, G->boss_final_shockc8);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:296
void boss_final_shockc8 ()
{
	QCPP_ENTERF(9037, 3);
	// void() boss_final_shockc8  = [$shockc8,  boss_final_shockc9 ] { MG3_PainLightning('0 0 100'); };
	QCPP_STATE(103.0f, G->boss_final_shockc9);
	QSETV(OFS_PARM0, glm::vec3(0.0f, 0.0f, 100.0f));
	QCPP_CALL(407308, 1, qct::MG3_PainLightning);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:297
void boss_final_shockc9 ()
{
	QCPP_ENTERF(9038, 2);
	// void() boss_final_shockc9  = [$shockc9,  boss_final_shockc10] {};
	QCPP_STATE(104.0f, G->boss_final_shockc10);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:298
void boss_final_shockc10 ()
{
	QCPP_ENTERF(9039, 2);
	// void() boss_final_shockc10 = [$shockc10, boss_final_death1  ] {};
	QCPP_STATE(105.0f, G->boss_final_death1);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:302
void boss_final_death1 ()
{
	QCPP_ENTERF(9040, 7);
	// void() boss_final_death1 = [$death1, boss_final_death2]
	QCPP_STATE(48.0f, G->boss_final_death2);
	// sound(self, CHAN_VOICE, "boss1/death.wav", 1, ATTN_NORM);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(61930, "boss1/death.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(407320, 5, qct::sound);
	// MG3_Chthon_CircleLater(1);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(407322, 1, qct::MG3_Chthon_CircleLater);
	// MG3_Chthon_CircleLater(3);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(407324, 1, qct::MG3_Chthon_CircleLater);
	// MG3_Chthon_CircleLater(5);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(407326, 1, qct::MG3_Chthon_CircleLater);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:309
void boss_final_death2 ()
{
	QCPP_ENTERF(9041, 2);
	// void() boss_final_death2 = [$death2, boss_final_death3] {};
	QCPP_STATE(49.0f, G->boss_final_death3);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:310
void boss_final_death3 ()
{
	QCPP_ENTERF(9042, 2);
	// void() boss_final_death3 = [$death3, boss_final_death4] {};
	QCPP_STATE(50.0f, G->boss_final_death4);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:311
void boss_final_death4 ()
{
	QCPP_ENTERF(9043, 2);
	// void() boss_final_death4 = [$death4, boss_final_death5] {};
	QCPP_STATE(51.0f, G->boss_final_death5);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:312
void boss_final_death5 ()
{
	QCPP_ENTERF(9044, 2);
	// void() boss_final_death5 = [$death5, boss_final_death6] {};
	QCPP_STATE(52.0f, G->boss_final_death6);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:313
void boss_final_death6 ()
{
	QCPP_ENTERF(9045, 2);
	// void() boss_final_death6 = [$death6, boss_final_death7] {};
	QCPP_STATE(53.0f, G->boss_final_death7);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:314
void boss_final_death7 ()
{
	QCPP_ENTERF(9046, 2);
	// void() boss_final_death7 = [$death7, boss_final_death8] {};
	QCPP_STATE(54.0f, G->boss_final_death8);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:315
void boss_final_death8 ()
{
	QCPP_ENTERF(9047, 2);
	// void() boss_final_death8 = [$death8, boss_final_death9] {};
	QCPP_STATE(55.0f, G->boss_final_death9);
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:316
void boss_final_death9 ()
{
	QCPP_ENTERF(9048, 7);
	// void() boss_final_death9 = [$death9, boss_final_death10]
	QCPP_STATE(56.0f, G->boss_final_death10);
	// sound(self, CHAN_BODY, "boss1/out1.wav", 1, ATTN_NORM);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
	I(OFS_PARM2) = QSTR(61922, "boss1/out1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(407348, 5, qct::sound);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	F(OFS_PARM0) = G->cVR_OffHand;
	F(OFS_PARM1) = G->SVC_TEMPENTITY_;
	QCPP_CALL(407351, 2, qct::WriteByte);
	// WriteByte(MSG_BROADCAST, TE_LAVASPLASH);
	F(OFS_PARM0) = G->cVR_OffHand;
	F(OFS_PARM1) = G->MOVETYPE_BOUNCE_;
	QCPP_CALL(407354, 2, qct::WriteByte);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QSETV(OFS_PARM1, E(G->self)->origin);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_BUILTIN(407357, 2, 273); // WriteVec3
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:324
void boss_final_death10 ()
{
	QCPP_ENTERF(9049, 6);
	// void() boss_final_death10 = [$death9, boss_final_death10]
	QCPP_STATE(56.0f, G->boss_final_death10);
	// self.frags = self.frags + 1; // (the death already used his targets once: monster_death_use)
	QSETF(G->self, fld::frags, 407362, E(G->self)->frags + 1.0f);
	// activator = self.enemy;
	G->activator = E(G->self)->enemy;
	// while(self.frags < 5)
	for (;;)
	{
		QCPP_LOOP(3);
		if (!(E(G->self)->frags < 5.0f)) break;
		// SUB_UseTargets();
		qc::SUB_UseTargets();
		// self.frags = self.frags + 1;
		QSETF(G->self, fld::frags, 407371, E(G->self)->frags + 1.0f);
	}
	// }
	// MG3_Chthon_Finale();
	qc::MG3_Chthon_Finale();
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:344
int MG3_Chthon_Rock (glm::vec3 org, glm::vec3 dir, float speed, int mdl)
{
	QCPP_ENTERF(9050, 3);
	int m, t0;
	// entity m = launch_spike(org, dir);
	m = qc::launch_spike(org, dir);
	// m.classname = "rock";
	QSETI(m, fld::classname, 407382, QSTR(63110, "rock"));
	// setmodel(m, mdl);
	QBUILTIN(qb::setmodel, m, mdl);
	// setsize(m, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, m, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// m.velocity = dir * speed;
	QSETV3(m, fld::velocity, 407392, dir * speed);
	// m.avelocity = '300 300 300';
	QSETV3(m, fld::avelocity, 407394, glm::vec3(300.0f, 300.0f, 300.0f));
	// m.avelocity_x = m.avelocity_x * crandom();
	t0 = QI(E(m)->avelocity.x);
	t0 = QI(QF(t0) * qc::crandom());
	QSETF(m, fld::avelocity, 407399, QF(t0));
	// m.avelocity_y = m.avelocity_y * crandom();
	t0 = QI(E(m)->avelocity.y);
	t0 = QI(QF(t0) * qc::crandom());
	QSETF(m, fld::avelocity_y, 407404, QF(t0));
	// m.avelocity_z = m.avelocity_z * crandom();
	t0 = QI(E(m)->avelocity.z);
	t0 = QI(QF(t0) * qc::crandom());
	QSETF(m, fld::avelocity_z, 407409, QF(t0));
	// m.touch = T_OrbTouch;
	QSETI(m, fld::touch, 407411, G->T_OrbTouch);
	// mg3_chthon_spheres = mg3_chthon_spheres + 1;
	G->mg3_chthon_spheres = G->mg3_chthon_spheres + 1.0f;
	// return m;
	return QRET(m);
}

// vr_mg3_chthon.qc:362
void MG3_Chthon_RadiusDamage (int inflictor, int attacker, float damage, int ignore)
{
	QCPP_ENTERF(9051, 4);
	float points, t0, t1;
	int head;
	glm::vec3 org;
	// entity head = findradius(inflictor.origin, damage + 40);
	head = QBUILTINI(qb::findradius, E(inflictor)->origin, damage + 40.0f);
	// while(head)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!head) break;
		// if(head != ignore && head.takedamage && head.classname != "monster_lava_man")
		t1 = E(head)->takedamage;
		t0 = (head != ignore) && t1;
		if (QI(t0))
		{
			t1 = QCPP_SNE(E(head)->classname, QSTR(53859, "monster_lava_man"));
		}
		if (t0 && t1)
		{
			// vector org = head.origin + (head.mins + head.maxs) * 0.5;
			org = E(head)->origin + ((E(head)->mins + E(head)->maxs) * 0.5f);
			// float points = damage - max(0, 0.5 * vlen(inflictor.origin - org));
			t0 = 0.5f * qbi::vlen(E(inflictor)->origin - org);
			points = damage - qbi::max_(0.0f, t0);
			// if(head == attacker)
			if (head == attacker)
			{
				// points = points * 0.5;
				points = points * 0.5f;
			}
			// if(points > 0 && CanDamage(head, inflictor))
			t0 = points > 0.0f;
			if (QI(t0))
			{
				F(OFS_RETURN) = qc::CanDamage(head, inflictor);
			}
			if (t0 && F(OFS_RETURN))
			{
				// T_Damage(head, inflictor, attacker, points);
				qc::T_Damage(head, inflictor, attacker, points);
			}
			// head = head.chain;
		}
		head = E(head)->chain;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:382
void boss_final_missile_line_b (glm::vec3 p)
{
	QCPP_ENTERF(9052, 3);
	float count, offset, spread, i, t2;
	int m;
	glm::vec3 org, vec, nv, v0;
	// float count = 11;
	count = 11.0f;
	// if(skill == 0)
	switch (qcpp_case(G->skill))
	{
	case 0:
		// count = 4;
		count = 4.0f;
		// else if(skill == 1)
		break;
	case 1:
		// count = 8;
		count = 8.0f;
		// else if(skill == 3)
		break;
	case 3:
		// count = 15;
		count = 15.0f;
		break;
	}
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// vector org = self.origin + p_x * v_forward + p_y * v_right + p_z * '0 0 1';
	v0 = E(G->self)->origin + (p.x * G->v_forward);
	v0 = v0 + (p.y * G->v_right);
	org = v0 + (p.z * glm::vec3(0.0f, 0.0f, 1.0f));
	// if(!VR_AI_ShotReady(org)) { return; }
	t2 = qc::VR_AI_ShotReady(org);
	if (!QI(t2))
	{
		QCPP_LEAVE(); return;
	}
	// vector vec = VR_AI_Origin(self.enemy) - org;
	vec = qc::VR_AI_Origin(QI(QF(E(G->self)->enemy))) - org;
	// vec_z = 0; // (along the ground)
	vec.z = 0.0f;
	// vec = normalize(vec);
	vec = qbi::normalize(vec);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, org);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, org);
	// if(p_y < 0) // (his left hand: the fan sweeps left)
	if (p.y < 0.0f)
	{
		// offset = (1 / count) * 4;
		offset = (1.0f / count) * 4.0f;
		// spread = (1 / count) * -2;
		spread = (1.0f / count) * -2.0f;
		// else
		// offset = (1 / count) * -4;
	}
	else
	{
		offset = (1.0f / count) * -4.0f;
		// spread = (1 / count) * 2;
		spread = (1.0f / count) * 2.0f;
		// float i = 0;
	}
	i = 0.0f;
	// while(i < count)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(i < count)) break;
		// MG3_Chthon_RadiusDamage(self, self, 10 * random() + 10, self);
		t2 = 10.0f * qbi::random();
		qc::MG3_Chthon_RadiusDamage(G->self, G->self, t2 + 10.0f, G->self);
		// vector nv = normalize(vec + (v_right * offset) + (v_right * spread * i));
		nv = qbi::normalize((vec + (G->v_right * offset)) + ((G->v_right * spread) * i));
		// nv_z = 0;
		nv.z = 0.0f;
		// nv = normalize(nv);
		nv = qbi::normalize(nv);
		// entity m = MG3_Chthon_Rock(org + nv * 8, nv, 300 + crandom() * 100, "owned/mg3/progs/rogue/sphere.mdl");
		v0 = org + (nv * 8.0f);
		t2 = qc::crandom() * 100.0f;
		m = qc::MG3_Chthon_Rock(v0, nv, 300.0f + t2, QSTR(63066, "owned/mg3/progs/rogue/sphere.mdl"));
		// if(random() > 0.5)
		t2 = qbi::random() > 0.5f;
		if (QI(t2))
		{
			// m.velocity_z = (random() + 1) * 8;
			t2 = qbi::random() + 1.0f;
			QSETF(m, fld::velocity_z, 407553, t2 * 8.0f);
		}
		// if(i % 2 == 0)
		t2 = qc::mod(i, 2.0f) == 0.0f;
		if (QI(t2))
		{
			// m.frags = 1; // (upstream also lit these with KEX's candle light, which Quake VR doesn't draw)
			QSETF(m, fld::frags, 407560, 1.0f);
		}
		// i = i + 1;
		i = i + 1.0f;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:435
void boss_final_missile_blast (glm::vec3 p, float spread, float fx)
{
	QCPP_ENTERF(9053, 3);
	float baseSpeed, orbs, t, t3;
	glm::vec3 spreadVec, target, org, vel, vec, nv, v0;
	// float baseSpeed = 400;
	baseSpeed = 400.0f;
	// if(skill > 2)
	if (G->skill > 2.0f)
	{
		// baseSpeed = 500;
		baseSpeed = 500.0f;
		// else if(skill > 0)
	}
	else if (G->skill > 0.0f)
	{
		// baseSpeed = 450;
		baseSpeed = 450.0f;
	}
	// vector spreadVec = '0.15 0.15 0' + '0.2 0.2 0' * fabs(spread);
	v0 = glm::vec3(0.200000003f, 0.200000003f, 0.0f) * qbi::fabs(spread);
	spreadVec = glm::vec3(0.150000006f, 0.150000006f, 0.0f) + v0;
	// float orbs = floor(random() * 6 + 0.5);
	t3 = qbi::random() * 6.0f;
	orbs = qbi::floor(t3 + 0.5f);
	// vector target = VR_AI_Origin(self.enemy);
	target = qc::VR_AI_Origin(QI(QF(E(G->self)->enemy)));
	// makevectors(vectoangles(target - self.origin));
	QBUILTIN(qb::makevectors, QBUILTINV(qb::vectoangles, target - E(G->self)->origin));
	// vector org = self.origin + p_x * v_forward + p_y * v_right + p_z * '0 0 1';
	v0 = E(G->self)->origin + (p.x * G->v_forward);
	v0 = v0 + (p.y * G->v_right);
	org = v0 + (p.z * glm::vec3(0.0f, 0.0f, 1.0f));
	// if(!VR_AI_ShotReady(org)) { return; }
	t3 = qc::VR_AI_ShotReady(org);
	if (!QI(t3))
	{
		QCPP_LEAVE(); return;
	}
	// float t = vlen(target - org) / baseSpeed;
	t = qbi::vlen(target - org) / baseSpeed;
	// vector vel = VR_AI_Vector(self.enemy.velocity);
	vel = qc::VR_AI_Vector(E(E(G->self)->enemy)->velocity);
	// vel_z = 0;
	vel.z = 0.0f;
	// vector vec = normalize(target + t / 4 * vel - org);
	vec = qbi::normalize((target + ((t / 4.0f) * vel)) - org);
	// if(fx)
	if (fx != 0.0f)
	{
		// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
		qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
		// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
		qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteVec3(MSG_BROADCAST, org);
		QBUILTIN(qb::WriteVec3, G->cVR_OffHand, org);
	}
	// while(orbs > 0)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(orbs > 0.0f)) break;
		// vector nv = normalize(vec + crandom() * spreadVec_x * v_right + crandom() * spreadVec_y * v_up);
		t3 = qc::crandom() * spreadVec.x;
		v0 = vec + (t3 * G->v_right);
		t3 = qc::crandom() * spreadVec.y;
		nv = qbi::normalize(v0 + (t3 * G->v_up));
		// MG3_Chthon_Rock(org + nv * 8, nv, baseSpeed + crandom() * 100, "owned/mg3/progs/rogue/sphere.mdl");
		v0 = org + (nv * 8.0f);
		t3 = qc::crandom() * 100.0f;
		qc::MG3_Chthon_Rock(v0, nv, baseSpeed + t3, QSTR(63066, "owned/mg3/progs/rogue/sphere.mdl"));
		// orbs = orbs - 1;
		orbs = orbs - 1.0f;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:471
void boss_final_missile (glm::vec3 p)
{
	QCPP_ENTERF(9054, 4);
	float t0;
	int m;
	glm::vec3 org, vec, v0;
	// if(self.spawnflags & MG3_CHTHON_KILLABLE)
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// boss_final_missile_line_b(p);
		qc::boss_final_missile_line_b(p);
		// return;
		QCPP_LEAVE(); return;
	}
	// makevectors(vectoangles(VR_AI_Origin(self.enemy) - self.origin));
	QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(QF(E(G->self)->enemy))));
	QBUILTIN(qb::makevectors, QBUILTINV(qb::vectoangles, QV(OFS_RETURN) - E(G->self)->origin));
	// vector org = self.origin + p_x * v_forward + p_y * v_right + p_z * '0 0 1';
	v0 = E(G->self)->origin + (p.x * G->v_forward);
	v0 = v0 + (p.y * G->v_right);
	org = v0 + (p.z * glm::vec3(0.0f, 0.0f, 1.0f));
	// if(!VR_AI_ShotReady(org)) { return; }
	t0 = qc::VR_AI_ShotReady(org);
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// vector vec = normalize(VR_AI_Origin(self.enemy) - org); // (upstream: no lead on any skill)
	vec = qbi::normalize(qc::VR_AI_Origin(QI(QF(E(G->self)->enemy))) - org);
	// entity m = launch_spike(org, vec);
	m = qc::launch_spike(org, vec);
	// setmodel(m, "progs/lavaball.mdl");
	QBUILTIN(qb::setmodel, m, QSTR(56721, "progs/lavaball.mdl"));
	// m.avelocity = '200 100 300';
	QSETV3(m, fld::avelocity, 407690, glm::vec3(200.0f, 100.0f, 300.0f));
	// setsize(m, VEC_ORIGIN, VEC_ORIGIN);
	QBUILTIN(qb::setsize, m, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
	// m.velocity = vec * 300;
	QSETV3(m, fld::velocity, 407697, vec * 300.0f);
	// m.touch = T_MissileTouch; // (a rocket's blast)
	QSETI(m, fld::touch, 407699, G->T_MissileTouch);
	// mg3_chthon_lavaballs = mg3_chthon_lavaballs + 1;
	G->mg3_chthon_lavaballs = G->mg3_chthon_lavaballs + 1.0f;
	// sound(self, CHAN_WEAPON, "boss1/throw.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(61934, "boss1/throw.wav"), 1.0f, G->TRUE_);
	// if(self.enemy.health <= 0)
	if (E(E(G->self)->enemy)->health <= 0.0f)
	{
		// boss_final_idle1();
		qc::boss_final_idle1();
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:499
void MG3_Chthon_SpiralStep ()
{
	QCPP_ENTERF(9055, 3);
	float arm;
	int t1 = I(86383); // (read before written on a path: the VM's slot)
	int m, t0;
	// if(!self.owner || self.owner.health <= 0 || self.owner.classname != "monster_boss")
	t0 = QI(QCPP_ENOT(E(G->self)->owner));
	if (!t0)
	{
		t1 = QI(E(E(G->self)->owner)->health <= 0.0f);
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		t1 = QI(QCPP_SNE(E(E(G->self)->owner)->classname, QSTR(53517, "monster_boss")));
	}
	if (QF(t0) || QF(t1))
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time + self.delay;
	QSETF(G->self, fld::nextthink, 407732, G->time + E(G->self)->delay);
	// self.angles = self.angles + '0 5 0';
	QSETV3(G->self, fld::angles, 407736, E(G->self)->angles + glm::vec3(0.0f, 5.0f, 0.0f));
	// self.count = self.count - 1;
	t1 = QCPP_ADDRESS(G->self, fld::count, 407740);
	QCPP_STOREP(t1, QI(E(G->self)->count - 1.0f));
	// if(skill < 2 && (self.count % 10) < 5)
	t0 = QI(G->skill < 2.0f);
	if (t0)
	{
		t1 = QI(qc::mod(E(G->self)->count, 10.0f) < 5.0f);
	}
	if (QF(t0) && QF(t1))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// float arm = 3;
	arm = 3.0f;
	// while(arm >= 0)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(arm >= 0.0f)) break;
		// makevectors(self.angles + '0 1 0' * 90 * arm);
		QBUILTIN(qb::makevectors, E(G->self)->angles + (glm::vec3(0.0f, 90.0f, 0.0f) * arm));
		// entity m = MG3_Chthon_Rock(self.origin + v_forward * 100, v_forward, 100, "owned/mg3/progs/rogue/plasma.mdl");
		m = qc::MG3_Chthon_Rock(E(G->self)->origin + (G->v_forward * 100.0f), G->v_forward, 100.0f, QSTR(63097, "owned/mg3/progs/rogue/plasma.mdl"));
		// m.owner = self.owner;
		QSETI(m, fld::owner, 407767, E(G->self)->owner);
		// m.nextthink = time + 30;
		QSETF(m, fld::nextthink, 407770, G->time + 30.0f);
		// arm = arm - 1;
		arm = arm - 1.0f;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:521
void MG3_Chthon_Spiral ()
{
	QCPP_ENTERF(9056, 1);
	float ternary;
	int s;
	glm::vec3 vec;
	// entity s = spawn();
	s = QBUILTINI(qb::spawn);
	// s.classname = "chthon_spiral";
	QSETI(s, fld::classname, 407777, QSTR(63120, "chthon_spiral"));
	// setorigin(s, self.origin + '0 0 60');
	QBUILTIN(qb::setorigin, s, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 60.0f));
	// vector vec = self.enemy.origin - self.origin;
	vec = E(E(G->self)->enemy)->origin - E(G->self)->origin;
	// vec_z = 0;
	vec.z = 0.0f;
	// s.angles = vectoangles(normalize(vec));
	QBUILTIN(qb::vectoangles, qbi::normalize(vec));
	QSETV3(s, fld::angles, 407793, QV(OFS_RETURN));
	// s.owner = self;
	QSETI(s, fld::owner, 407795, G->self);
	// s.delay = (skill <= 2) ? 0.2 : 0.15;
	if (G->skill <= 2.0f)
	{
		ternary = 0.200000003f;
	}
	else
	{
		ternary = 0.150000006f;
	}
	QSETF(s, fld::delay, 407802, ternary);
	// s.count = 50;
	QSETF(s, fld::count, 407804, 50.0f);
	// s.think = MG3_Chthon_SpiralStep;
	QSETI(s, fld::think, 407806, G->MG3_Chthon_SpiralStep);
	// s.nextthink = time + s.delay;
	QSETF(s, fld::nextthink, 407810, G->time + E(s)->delay);
	// mg3_chthon_spirals = mg3_chthon_spirals + 1;
	G->mg3_chthon_spirals = G->mg3_chthon_spirals + 1.0f;
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:539
void MG3_Chthon_Circle ()
{
	QCPP_ENTERF(9057, 2);
	float steps, t0;
	int m;
	glm::vec3 tang;
	// vector tang = '0 0 0';
	tang = glm::vec3(0.0f, 0.0f, 0.0f);
	// float steps = 72;
	steps = 72.0f;
	// while(steps > 0)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(steps > 0.0f)) break;
		// makevectors(tang);
		QBUILTIN(qb::makevectors, tang);
		// entity m = MG3_Chthon_Rock(self.origin, v_forward, 250 + crandom() * 100, "owned/mg3/progs/rogue/sphere.mdl");
		t0 = qc::crandom() * 100.0f;
		m = qc::MG3_Chthon_Rock(E(G->self)->origin, G->v_forward, 250.0f + t0, QSTR(63066, "owned/mg3/progs/rogue/sphere.mdl"));
		// m.nextthink = time + 20;
		QSETF(m, fld::nextthink, 407830, G->time + 20.0f);
		// if(steps % 4 == 0)
		t0 = qc::mod(steps, 4.0f) == 0.0f;
		if (QI(t0))
		{
			// m.effects = m.effects | EF_DIMLIGHT;
			QSETF(m, fld::effects, 407839, (float)((int)E(m)->effects | (int)G->FL_CLIENT_));
		}
		// tang = tang + '0 5 0';
		tang = tang + glm::vec3(0.0f, 5.0f, 0.0f);
		// steps = steps - 1;
		steps = steps - 1.0f;
	}
	// }
	// self.think = SUB_Remove;
	QSETI(G->self, fld::think, 407844, G->SUB_Remove);
	// self.nextthink = time + 21;
	QSETF(G->self, fld::nextthink, 407847, G->time + 21.0f);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:556
void MG3_Chthon_CircleLater (float wait)
{
	QCPP_ENTERF(9058, 1);
	int t;
	// entity t = spawn();
	t = QBUILTINI(qb::spawn);
	// t.classname = "chthon_circle";
	QSETI(t, fld::classname, 407852, QSTR(63121, "chthon_circle"));
	// t.origin = self.origin + '0 0 60';
	QSETV3(t, fld::origin, 407856, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 60.0f));
	// t.think = MG3_Chthon_Circle;
	QSETI(t, fld::think, 407858, G->MG3_Chthon_Circle);
	// t.nextthink = time + wait;
	QSETF(t, fld::nextthink, 407861, G->time + wait);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:569
void MG3_Chthon_Body ()
{
	QCPP_ENTERF(9059, 7);
	// self.solid = SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 407864, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 407866, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/boss.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(56466, "progs/boss.mdl"));
	// setsize(self, '-128 -128 -24', '128 128 256');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-128.0f, -128.0f, -24.0f), glm::vec3(128.0f, 128.0f, 256.0f));
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:578
void boss_final_awake ()
{
	QCPP_ENTERF(9060, 1);
	// MG3_Chthon_Body();
	qc::MG3_Chthon_Body();
	// self.takedamage = DAMAGE_AIM;
	QSETF(G->self, fld::takedamage, 407877, G->VR_ATT_DAGGER_);
	// self.attack_finished = time + 3;
	QSETF(G->self, fld::attack_finished, 407880, G->time + 3.0f);
	// self.enemy = activator;
	QSETI(G->self, fld::enemy, 407882, G->activator);
	// self.th_die = boss_final_death1;
	QSETI(G->self, fld::th_die, 407884, G->boss_final_death1);
	// self.health = 12000;
	QSETF(G->self, fld::health, 407886, 12000.0f);
	// self.max_health = self.health;
	QSETF(G->self, fld::max_health, 407889, E(G->self)->health);
	// self.use = monster_use; // (not woken twice)
	QSETI(G->self, fld::use, 407891, G->monster_use);
	// self.th_pain = boss_final_pain;
	QSETI(G->self, fld::th_pain, 407893, G->boss_final_pain);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_LAVASPLASH);
	qc::WriteByte(G->cVR_OffHand, G->MOVETYPE_BOUNCE_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
	// self.yaw_speed = 20;
	QSETF(G->self, fld::yaw_speed, 407904, 20.0f);
	// boss_final_rise1();
	qc::boss_final_rise1();
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:600
void boss_final_pain (int, float)
{
	QCPP_ENTERF(9061, 3);
	float t1 = F(86383); // (read before written on a path: the VM's slot)
	float fit, t0;
	// if(self.attack_finished > time || self.pain_finished > time || self.mg3_chthon_immune)
	t0 = E(G->self)->attack_finished > G->time || E(G->self)->pain_finished > G->time;
	t1 = E(G->self)->mg3_chthon_immune;
	if (t0 || t1)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// float fit = 0; // 1 shock a, 2 shock b
	fit = 0.0f;
	// if(self.frags == 0)
	if (E(G->self)->frags == 0.0f)
	{
		// fit = 1; self.frags = 1;
		fit = 1.0f;
		QSETF(G->self, fld::frags, 407923, 1.0f);
	}
	// if(self.frags == 1 && self.health < self.max_health * 0.83)
	if (E(G->self)->frags == 1.0f && E(G->self)->health < (E(G->self)->max_health * 0.829999983f))
	{
		// fit = 1; self.frags = 2;
		fit = 1.0f;
		QSETF(G->self, fld::frags, 407935, 2.0f);
	}
	// if(self.frags == 2 && self.health < self.max_health * 0.66)
	if (E(G->self)->frags == 2.0f && E(G->self)->health < (E(G->self)->max_health * 0.660000026f))
	{
		// fit = 1; self.frags = 3;
		fit = 1.0f;
		QSETF(G->self, fld::frags, 407947, 3.0f);
	}
	// if(self.frags == 3 && self.health < self.max_health * 0.5)
	if (E(G->self)->frags == 3.0f && E(G->self)->health < (E(G->self)->max_health * 0.5f))
	{
		// fit = 2; self.frags = 4;
		fit = 2.0f;
		QSETF(G->self, fld::frags, 407959, 4.0f);
	}
	// if(self.frags == 4 && self.health < self.max_health * 0.33)
	if (E(G->self)->frags == 4.0f && E(G->self)->health < (E(G->self)->max_health * 0.330000013f))
	{
		// fit = 1; self.frags = 5;
		fit = 1.0f;
		QSETF(G->self, fld::frags, 407971, 5.0f);
	}
	// if(self.frags == 5 && self.health < self.max_health * 0.16)
	if (E(G->self)->frags == 5.0f && E(G->self)->health < (E(G->self)->max_health * 0.159999996f))
	{
		// fit = 2; self.frags = 6;
		fit = 2.0f;
		QSETF(G->self, fld::frags, 407983, 6.0f);
	}
	// if(!fit)
	if (!QI(fit))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.mg3_chthon_immune = 1;
	QSETF(G->self, fld::mg3_chthon_immune, 407987, 1.0f);
	// sound(self, CHAN_WEAPON, "boss1/pain.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(61941, "boss1/pain.wav"), 1.0f, G->TRUE_);
	// self.pain_finished = time + 3;
	QSETF(G->self, fld::pain_finished, 407996, G->time + 3.0f);
	// if(fit == 2)
	if (fit == 2.0f)
	{
		// boss_final_shockb1();
		qc::boss_final_shockb1();
		// };
		QCPP_LEAVE(); return;
	}
	// boss_final_shocka1();
	qc::boss_final_shocka1();
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:644
float MG3_ChthonDamage (int targ, int inflictor, int attacker, float damage)
{
	QCPP_ENTERF(9062, 3);
	float t5 = F(86387); // (read before written on a path: the VM's slot)
	float t0;
	// if(!(targ.spawnflags & MG3_CHTHON_KILLABLE))
	if (!QI((float)((int)E(targ)->spawnflags & (int)G->VR_ATT_DAGGER_)))
	{
		// return damage;
		return QRET(damage);
	}
	// if(targ.mg3_chthon_immune)
	if (E(targ)->mg3_chthon_immune != 0.0f)
	{
		// return 0;
		return QRET(0.0f);
	}
	// if(attacker.classname == "monster_lava_man")
	if (QCPP_SEQ(E(attacker)->classname, QSTR(53859, "monster_lava_man")))
	{
		// return 0;
		return QRET(0.0f);
	}
	// if(inflictor.classname == "hiplaser")
	if (QCPP_SEQ(E(inflictor)->classname, QSTR(55221, "hiplaser")))
	{
		// return damage;
		return QRET(damage);
	}
	// if(attacker.classname == "player" && hit_kind == QVR_HITKIND_SHOT && hit_hand >= 0 &&
	t0 = QCPP_SEQ(E(attacker)->classname, QSTR(53483, "player")) && (G->hit_kind == G->AID_LAVA_NAILS_);
	t0 = t0 && (G->hit_hand >= 0.0f);
	if (QI(t0))
	{
		// VRGetEntWeapon(attacker, hit_hand) == WID_LIGHTNING)
		t5 = ((E(attacker)->weapon * (G->hit_hand != G->cVR_OffHand)) + (E(attacker)->weapon2 * (G->hit_hand == G->cVR_OffHand))) == 11.0f;
	}
	if (t0 && t5)
	{
		// return damage;
		return QRET(damage);
	}
	// return damage * 0.8;
	return QRET(damage * 0.800000012f);
}

// vr_mg3_chthon.qc:665
void VR_ComfortFade (int p)
{
	QCPP_ENTERF(9063, 2);
	// if(!p.ishuman)
	if (!QI(E(p)->ishuman))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// stuffcmd(p, "vr_comfort_fade\n");
	qc::stuffcmd(p, QSTR(63124, "vr_comfort_fade\n"));
	// mg3_chthon_fades = mg3_chthon_fades + 1;
	G->mg3_chthon_fades = G->mg3_chthon_fades + 1.0f;
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:677
void MG3_Chthon_Teleport (float variant)
{
	QCPP_ENTERF(9064, 3);
	float t0;
	int pointClass, e, pt, p;
	glm::vec3 from;
	// string pointClass = "info_boss_teleport_first";
	pointClass = QSTR(63108, "info_boss_teleport_first");
	// if(variant)
	t0 = variant != 0.0f;
	if (QI(t0))
	{
		// pointClass = "info_boss_teleport_second";
		pointClass = QSTR(63125, "info_boss_teleport_second");
		// e = find(world, classname, "monster_boss"); // (the map's Chthon of Dawn of the Machine first, then any)
		e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53517, "monster_boss"));
		// while(e && !e.mg3_chthon)
		for (;;)
		{
			QCPP_LOOP(1);
			if (e)
			{
				t0 = !E(e)->mg3_chthon;
			}
			t0 = QF(e) && t0;
			if (!QI(t0)) break;
			// e = find(e, classname, "monster_boss");
			e = QBUILTINI(qb::find, e, fld::classname, QSTR(53517, "monster_boss"));
		}
		// if(!e)
		if (!e)
		{
			// e = find(world, classname, "monster_boss");
			e = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53517, "monster_boss"));
		}
		// pt = find(world, classname, "info_boss_teleport_boss");
		pt = QBUILTINI(qb::find, G->world, fld::classname, QSTR(63126, "info_boss_teleport_boss"));
		// if(pt && e)
		t0 = QF(pt) && QF(e);
		if (QI(t0))
		{
			// setorigin(e, pt.origin);
			QBUILTIN(qb::setorigin, e, E(pt)->origin);
			// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
			qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
			// WriteByte(MSG_BROADCAST, TE_LAVASPLASH);
			qc::WriteByte(G->cVR_OffHand, G->MOVETYPE_BOUNCE_);
			// WriteVec3(MSG_BROADCAST, e.origin);
			QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(e)->origin);
			// e.think = boss_final_rise1;
			QSETI(e, fld::think, 408093, G->boss_final_rise1);
			// e.nextthink = time + 0.1;
			t0 = G->time + 0.100000001f;
			QSETF(e, fld::nextthink, 408096, t0);
		}
		// pt = find(world, classname, pointClass);
	}
	pt = QBUILTINI(qb::find, G->world, fld::classname, pointClass);
	// while(pt)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!pt) break;
		// pt.wait = 0; // (free)
		t0 = QF(QCPP_ADDRESS(pt, fld::wait, 408104));
		QCPP_STOREP(QI(t0), I(616));
		// pt = find(pt, classname, pointClass);
		pt = QBUILTINI(qb::find, pt, fld::classname, pointClass);
	}
	// }
	// entity p = VR_Player();
	p = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while(p)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!p) break;
		// pt = find(world, classname, pointClass);
		pt = QBUILTINI(qb::find, G->world, fld::classname, pointClass);
		// while(pt && pt.wait != 0)
		for (;;)
		{
			QCPP_LOOP(1);
			if (pt)
			{
				t0 = E(pt)->wait != 0.0f;
			}
			t0 = QF(pt) && t0;
			if (!QI(t0)) break;
			// pt = find(pt, classname, pointClass);
			pt = QBUILTINI(qb::find, pt, fld::classname, pointClass);
		}
		// if(!pt)
		if (!pt)
		{
			// dprint("Chthon: no free teleport point for a player\n");
			QBUILTIN(qb::dprint, QSTR(63127, "Chthon: no free teleport point for a player\n"));
			// return;
			QCPP_LEAVE(); return;
		}
		// pt.wait = 1;
		QSETF(pt, fld::wait, 408138, 1.0f);
		// vector from = p.origin;
		from = E(p)->origin;
		// setorigin(p, pt.origin);
		QBUILTIN(qb::setorigin, p, E(pt)->origin);
		// p.angles = pt.mangle;
		QSETV3(p, fld::angles, 408145, E(pt)->mangle);
		// p.flags = p.flags - (p.flags & FL_ONGROUND);
		t0 = E(p)->flags - (float)((int)E(p)->flags & (int)G->FL_ONGROUND_);
		QSETF(p, fld::flags, 408151, t0);
		// p.fixangle = TRUE;
		QSETF(p, fld::fixangle, 408153, G->TRUE_);
		// p.velocity = '0 0 300';
		t0 = QF(QCPP_ADDRESS(p, fld::velocity, 408155));
		QCPP_STOREPV3(QI(t0), glm::vec3(0.0f, 0.0f, 300.0f));
		// VR_Carry_Teleported(p, from);
		qc::VR_Carry_Teleported(p, from);
		// VR_ComfortFade(p);
		qc::VR_ComfortFade(p);
		// makevectors(pt.mangle);
		QBUILTIN(qb::makevectors, E(pt)->mangle);
		// spawn_tfog(pt.origin + v_forward * 32);
		qc::spawn_tfog(E(pt)->origin + (G->v_forward * 32.0f));
		// p = VR_NextPlayer(p);
		p = QBUILTINI(qb::find, p, fld::classname, QSTR(53483, "player"));
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED info_boss_teleport_first (1 0 0) (-16 -16 -24) (16 16 32)
Where Dawn of the Machine's Chthon sends the players at his third phase (one point each).
*/
// vr_mg3_chthon.qc:737
void info_boss_teleport_first ()
{
	QCPP_ENTERF(9065, 12);
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 408176, E(G->self)->angles);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 408178, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.model = "";
	QSETI(G->self, fld::model, 408180, QSTR(53425, ""));
	// self.origin = self.origin + '0 0 27';
	QSETV3(G->self, fld::origin, 408184, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 27.0f));
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED info_boss_teleport_second (1 0 0) (-16 -16 -24) (16 16 32)
Where trigger_boss_teleport (spawnflag 1) sends the players (one point each).
*/
// vr_mg3_chthon.qc:748
void info_boss_teleport_second ()
{
	QCPP_ENTERF(9066, 12);
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 408188, E(G->self)->angles);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 408190, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.model = "";
	QSETI(G->self, fld::model, 408192, QSTR(53425, ""));
	// self.origin = self.origin + '0 0 27';
	QSETV3(G->self, fld::origin, 408196, E(G->self)->origin + glm::vec3(0.0f, 0.0f, 27.0f));
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED info_boss_teleport_boss (1 0 0) (-16 -16 -24) (16 16 32)
Where trigger_boss_teleport (spawnflag 1) sends Dawn of the Machine's Chthon; he rises there.
*/
// vr_mg3_chthon.qc:759
void info_boss_teleport_boss ()
{
	QCPP_ENTERF(9067, 8);
	// self.mangle = self.angles;
	QSETV3(G->self, fld::mangle, 408200, E(G->self)->angles);
	// self.angles = '0 0 0';
	QSETV3(G->self, fld::angles, 408202, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.model = "";
	QSETI(G->self, fld::model, 408204, QSTR(53425, ""));
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:766
void trigger_boss_teleport_use ()
{
	QCPP_ENTERF(9068, 3);
	// MG3_Chthon_Teleport(self.spawnflags & 1);
	qc::MG3_Chthon_Teleport((float)((int)E(G->self)->spawnflags & (int)1.0f));
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_boss_teleport (.5 .5 .5) (-8 -8 -8) (8 8 8) BOSS
When used: the players to the info_boss_teleport_first points; with BOSS, to the info_boss_teleport_second points and
Chthon to info_boss_teleport_boss, rising (Dawn of the Machine).
*/
// vr_mg3_chthon.qc:775
void trigger_boss_teleport ()
{
	QCPP_ENTERF(9069, 3);
	// self.use = trigger_boss_teleport_use;
	QSETI(G->self, fld::use, 408211, G->trigger_boss_teleport_use);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:785
void MG3_Chthon_Gib (glm::vec3 org, glm::vec3 dir)
{
	QCPP_ENTERF(9070, 1);
	float r;
	int g_, t0, t1;
	// entity g = spawn();
	g_ = QBUILTINI(qb::spawn);
	// g.origin = org;
	QSETV3(g_, fld::origin, 408216, org);
	// float r = random();
	r = qbi::random();
	// if(r < 0.3)
	if (r < 0.300000012f)
	{
		// setmodel(g, "progs/gib1.mdl");
		QBUILTIN(qb::setmodel, g_, QSTR(53702, "progs/gib1.mdl"));
		// else if(r < 0.6)
	}
	else if (r < 0.600000024f)
	{
		// setmodel(g, "progs/gib2.mdl");
		QBUILTIN(qb::setmodel, g_, QSTR(53703, "progs/gib2.mdl"));
		// else
		// setmodel(g, "progs/gib3.mdl");
	}
	else
	{
		QBUILTIN(qb::setmodel, g_, QSTR(53704, "progs/gib3.mdl"));
		// setsize(g, '0 0 0', '0 0 0');
	}
	QBUILTIN(qb::setsize, g_, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// g.velocity = VR_Gore_Fling(dir * (800 + crandom() * 200));
	t0 = QI(qc::crandom() * 200.0f);
	QSETV(OFS_RETURN, qc::VR_Gore_Fling(dir * (800.0f + QF(t0))));
	QSETV3(g_, fld::velocity, 408244, QV(OFS_RETURN));
	// g.movetype = MOVETYPE_BOUNCE;
	QSETF(g_, fld::movetype, 408246, G->MOVETYPE_BOUNCE_);
	// g.solid = SOLID_NOT;
	QSETF(g_, fld::solid, 408248, 0.0f);
	// g.avelocity_x = random() * 600;
	t0 = QI(qbi::random() * 600.0f);
	QSETF(g_, fld::avelocity, 408252, QF(t0));
	// g.avelocity_y = random() * 600;
	t0 = QI(qbi::random() * 600.0f);
	QSETF(g_, fld::avelocity_y, 408256, QF(t0));
	// g.avelocity_z = random() * 600;
	t0 = QI(qbi::random() * 600.0f);
	QSETF(g_, fld::avelocity_z, 408260, QF(t0));
	// g.think = SUB_Remove;
	QSETI(g_, fld::think, 408262, G->SUB_Remove);
	// g.ltime = time;
	QSETF(g_, fld::ltime, 408264, G->time);
	// g.nextthink = time + 10 + random() * 10;
	t0 = QI(G->time + 10.0f);
	t1 = QI(qbi::random() * 10.0f);
	t0 = QI(QF(t0) + QF(t1));
	QSETF(g_, fld::nextthink, 408270, QF(t0));
	// g.frame = 0;
	QSETF(g_, fld::frame, 408272, 0.0f);
	// g.flags = 0;
	QSETF(g_, fld::flags, 408274, 0.0f);
	// VR_MakeGibGrabbable(g);
	qc::VR_MakeGibGrabbable(g_);
	// VR_Gib_MakeDestroyable(g, 1);
	qc::VR_Gib_MakeDestroyable(g_, 1.0f);
	// VR_Gore_WatchFling(g);
	qc::VR_Gore_WatchFling(g_);
	// particle2(org, g.velocity, QVR_PARTICLE_PRESET_BLOOD, 40);
	QBUILTIN(qb::particle2, org, E(g_)->velocity, G->TRUE_, 40.0f);
	// mg3_chthon_gibs = mg3_chthon_gibs + 1;
	G->mg3_chthon_gibs = G->mg3_chthon_gibs + 1.0f;
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:817
void MG3_Chthon_End ()
{
	QCPP_ENTERF(9071, 2);
	// mg3_chthon_endings = mg3_chthon_endings + 1;
	G->mg3_chthon_endings = G->mg3_chthon_endings + 1.0f;
	// MG3_BossEnding();
	QCPP_CALL(408291, 0, qct::MG3_BossEnding);
	// remove(self);
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(408293, 1, 14); // remove
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:827
void MG3_Chthon_Finale ()
{
	QCPP_ENTERF(9072, 6);
	float i, z, rad, a;
	int t;
	glm::vec3 dir;
	// sound(self, CHAN_VOICE, "boss2/pop2.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62010, "boss2/pop2.wav"), 1.0f, G->TRUE_);
	// float i = 1;
	i = 1.0f;
	// while(i < 51)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(i < 51.0f)) break;
		// if(i != 19)
		if (i != 19.0f)
		{
			// float z = 1.01 - 0.02 * i;
			z = 1.00999999f - (0.0199999996f * i);
			// float rad = sqrt(1 - z * z);
			rad = qbi::sqrt(1.0f - (z * z));
			// float a = (i - 1) * -137.508;
			a = (i - 1.0f) * -137.507996f;
			// vector dir = '0 0 0';
			dir = glm::vec3(0.0f, 0.0f, 0.0f);
			// dir_x = rad * cos(a * (3.14159265 / 180));
			dir.x = rad * qbi::cos(a * 0.0174532924f);
			// dir_y = rad * sin(a * (3.14159265 / 180));
			dir.y = rad * qbi::sin(a * 0.0174532924f);
			// dir_z = z;
			dir.z = z;
			// MG3_Chthon_Gib(self.origin + dir * 64 + '0 0 48', dir);
			qc::MG3_Chthon_Gib((E(G->self)->origin + (dir * 64.0f)) + glm::vec3(0.0f, 0.0f, 48.0f), dir);
		}
		// i = i + 1;
		i = i + 1.0f;
	}
	// }
	// if(self.mg3_chthon == 1 && MG3_Campaign())
	if (E(G->self)->mg3_chthon == 1.0f && qc::MG3_Campaign())
	{
		// entity t = spawn();
		t = QBUILTINI(qb::spawn);
		// t.classname = "chthon_ending";
		QSETI(t, fld::classname, 408338, QSTR(63129, "chthon_ending"));
		// t.think = MG3_Chthon_End;
		QSETI(t, fld::think, 408340, G->MG3_Chthon_End);
		// t.nextthink = time + 8;
		QSETF(t, fld::nextthink, 408343, G->time + 8.0f);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:857
void MG3_Chthon_Precache ()
{
	QCPP_ENTERF(9073, 2);
	// precache_model("progs/boss.mdl");
	I(OFS_PARM0) = QSTR(56466, "progs/boss.mdl");
	QCPP_BUILTIN(408347, 1, 19); // precache_model
	// precache_model("progs/lavaball.mdl");
	I(OFS_PARM0) = QSTR(56721, "progs/lavaball.mdl");
	QCPP_BUILTIN(408349, 1, 19); // precache_model
	// precache_model("owned/mg3/progs/rogue/sphere.mdl");
	I(OFS_PARM0) = QSTR(63066, "owned/mg3/progs/rogue/sphere.mdl");
	QCPP_BUILTIN(408351, 1, 19); // precache_model
	// precache_model("owned/mg3/progs/rogue/plasma.mdl");
	I(OFS_PARM0) = QSTR(63097, "owned/mg3/progs/rogue/plasma.mdl");
	QCPP_BUILTIN(408353, 1, 19); // precache_model
	// precache_model("progs/gib1.mdl");
	I(OFS_PARM0) = QSTR(53702, "progs/gib1.mdl");
	QCPP_BUILTIN(408355, 1, 19); // precache_model
	// precache_model("progs/gib2.mdl");
	I(OFS_PARM0) = QSTR(53703, "progs/gib2.mdl");
	QCPP_BUILTIN(408357, 1, 19); // precache_model
	// precache_model("progs/gib3.mdl");
	I(OFS_PARM0) = QSTR(53704, "progs/gib3.mdl");
	QCPP_BUILTIN(408359, 1, 19); // precache_model
	// precache_sound("weapons/rocket1i.wav");
	I(OFS_PARM0) = QSTR(56741, "weapons/rocket1i.wav");
	QCPP_BUILTIN(408361, 1, 18); // precache_sound
	// precache_sound("boss1/out1.wav");
	I(OFS_PARM0) = QSTR(61922, "boss1/out1.wav");
	QCPP_BUILTIN(408363, 1, 18); // precache_sound
	// precache_sound("boss1/sight1.wav");
	I(OFS_PARM0) = QSTR(61923, "boss1/sight1.wav");
	QCPP_BUILTIN(408365, 1, 18); // precache_sound
	// precache_sound("misc/power.wav");
	I(OFS_PARM0) = QSTR(55499, "misc/power.wav");
	QCPP_BUILTIN(408367, 1, 18); // precache_sound
	// precache_sound("boss1/throw.wav");
	I(OFS_PARM0) = QSTR(61934, "boss1/throw.wav");
	QCPP_BUILTIN(408369, 1, 18); // precache_sound
	// precache_sound("boss1/pain.wav");
	I(OFS_PARM0) = QSTR(61941, "boss1/pain.wav");
	QCPP_BUILTIN(408371, 1, 18); // precache_sound
	// precache_sound("boss1/death.wav");
	I(OFS_PARM0) = QSTR(61930, "boss1/death.wav");
	QCPP_BUILTIN(408373, 1, 18); // precache_sound
	// precache_sound("boss2/pop2.wav");
	I(OFS_PARM0) = QSTR(62010, "boss2/pop2.wav");
	QCPP_BUILTIN(408375, 1, 18); // precache_sound
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED monster_boss_final (1 0 0) (-128 -128 -24) (128 128 256) X KILLABLE
Dawn of the Machine's Chthon (needs the owned Dawn of the Machine data, else nothing spawns): waits under the lava until
used, then rises at whoever used him; 12000 health, six fits as he is hurt. 'wave1', 'wave2', 'wave3': fired at his
phases 2, 4 and 5; 'tele_target' at phase 3, when he and the players move to the info_boss_teleport points (if the map
has them). KILLABLE: fans of spheres, 0.8 damage but from lightning and lasers, none during his fits.
*/
// vr_mg3_chthon.qc:882
void monster_boss_final ()
{
	QCPP_ENTERF(9074, 1);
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
	// if(!VR_Pack_RequireSpawn(MG3_Chthon_Available(), "Dawn of the Machine")) return;
	t0 = qc::VR_Pack_RequireSpawn(qc::MG3_Chthon_Available(), QSTR(56928, "Dawn of the Machine"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// MG3_Chthon_Precache();
	qc::MG3_Chthon_Precache();
	// self.classname = "monster_boss";
	QSETI(G->self, fld::classname, 408394, QSTR(53517, "monster_boss"));
	// self.mg3_chthon = 1;
	QSETF(G->self, fld::mg3_chthon, 408396, 1.0f);
	// self.mg3_chthon_immune = 1;
	QSETF(G->self, fld::mg3_chthon_immune, 408398, 1.0f);
	// self.flags = FL_MONSTER;
	QSETF(G->self, fld::flags, 408400, G->FL_MONSTER_);
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// self.th_run = boss_final_missile1; // (HuntTarget's, upstream)
	QSETI(G->self, fld::th_run, 408403, G->boss_final_missile1);
	// self.frags = 0;
	QSETF(G->self, fld::frags, 408405, 0.0f);
	// self.use = boss_final_awake;
	QSETI(G->self, fld::use, 408407, G->boss_final_awake);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:904
void MG3_Chthon_SpawnerWake ()
{
	QCPP_ENTERF(9075, 2);
	// activator = self.enemy;
	G->activator = E(G->self)->enemy;
	// if(!activator)
	if (!G->activator)
	{
		// activator = VR_Player();
		I(OFS_PARM0) = G->world;
		I(OFS_PARM1) = fld::classname;
		I(OFS_PARM2) = QSTR(53483, "player");
		QCPP_BUILTIN(408415, 3, 17); // find
		G->activator = I(OFS_RETURN);
	}
	// boss_final_awake();
	QCPP_CALL(408417, 0, qct::boss_final_awake);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_chthon.qc:911
void MG3_Chthon_FromSpawner (int user)
{
	QCPP_ENTERF(9076, 3);
	// self.classname = "monster_boss_final";
	QSETI(G->self, fld::classname, 408419, QSTR(55936, "monster_boss_final"));
	// monster_boss_final();
	qc::monster_boss_final();
	// if(self.classname != "monster_boss")
	if (QI(QCPP_SNE(E(G->self)->classname, QSTR(53517, "monster_boss"))))
	{
		// return; // (removed: no data)
		QCPP_LEAVE(); return;
	}
	// self.mg3_chthon = 2;
	QSETF(G->self, fld::mg3_chthon, 408426, 2.0f);
	// self.spawnflags = MG3_CHTHON_KILLABLE;
	QSETF(G->self, fld::spawnflags, 408428, G->VR_ATT_DAGGER_);
	// self.enemy = user;
	QSETI(G->self, fld::enemy, 408430, user);
	// self.think = MG3_Chthon_SpawnerWake;
	QSETI(G->self, fld::think, 408432, G->MG3_Chthon_SpawnerWake);
	// self.nextthink = time + 0.05;
	QSETF(G->self, fld::nextthink, 408435, G->time + 0.0500000007f);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG3_Chthon_Available ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_Chthon_Available ();
}
void boss_final_face ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_face ();
	QCPP_DONEG();
}
void boss_final_rise1 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_rise1 ();
	QCPP_DONEG();
}
void boss_final_rise2 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_rise2 ();
	QCPP_DONEG();
}
void boss_final_rise3 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_rise3 ();
	QCPP_DONEG();
}
void boss_final_rise4 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_rise4 ();
	QCPP_DONEG();
}
void boss_final_rise5 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_rise5 ();
	QCPP_DONEG();
}
void boss_final_rise6 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_rise6 ();
	QCPP_DONEG();
}
void boss_final_rise7 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_rise7 ();
	QCPP_DONEG();
}
void boss_final_rise8 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_rise8 ();
	QCPP_DONEG();
}
void boss_final_rise9 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_rise9 ();
	QCPP_DONEG();
}
void boss_final_rise10 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_rise10 ();
	QCPP_DONEG();
}
void boss_final_rise11 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_rise11 ();
	QCPP_DONEG();
}
void boss_final_rise12 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_rise12 ();
	QCPP_DONEG();
}
void boss_final_rise13 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_rise13 ();
	QCPP_DONEG();
}
void boss_final_rise14 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_rise14 ();
	QCPP_DONEG();
}
void boss_final_rise15 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_rise15 ();
	QCPP_DONEG();
}
void boss_final_rise16 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_rise16 ();
	QCPP_DONEG();
}
void boss_final_rise17 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_rise17 ();
	QCPP_DONEG();
}
void boss_final_idle1 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle1 ();
	QCPP_DONEG();
}
void boss_final_idle2 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle2 ();
	QCPP_DONEG();
}
void boss_final_idle3 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle3 ();
	QCPP_DONEG();
}
void boss_final_idle4 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle4 ();
	QCPP_DONEG();
}
void boss_final_idle5 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle5 ();
	QCPP_DONEG();
}
void boss_final_idle6 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle6 ();
	QCPP_DONEG();
}
void boss_final_idle7 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle7 ();
	QCPP_DONEG();
}
void boss_final_idle8 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle8 ();
	QCPP_DONEG();
}
void boss_final_idle9 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle9 ();
	QCPP_DONEG();
}
void boss_final_idle10 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle10 ();
	QCPP_DONEG();
}
void boss_final_idle11 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle11 ();
	QCPP_DONEG();
}
void boss_final_idle12 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle12 ();
	QCPP_DONEG();
}
void boss_final_idle13 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle13 ();
	QCPP_DONEG();
}
void boss_final_idle14 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle14 ();
	QCPP_DONEG();
}
void boss_final_idle15 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle15 ();
	QCPP_DONEG();
}
void boss_final_idle16 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle16 ();
	QCPP_DONEG();
}
void boss_final_idle17 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle17 ();
	QCPP_DONEG();
}
void boss_final_idle18 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle18 ();
	QCPP_DONEG();
}
void boss_final_idle19 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle19 ();
	QCPP_DONEG();
}
void boss_final_idle20 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle20 ();
	QCPP_DONEG();
}
void boss_final_idle21 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle21 ();
	QCPP_DONEG();
}
void boss_final_idle22 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle22 ();
	QCPP_DONEG();
}
void boss_final_idle23 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle23 ();
	QCPP_DONEG();
}
void boss_final_idle24 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle24 ();
	QCPP_DONEG();
}
void boss_final_idle25 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle25 ();
	QCPP_DONEG();
}
void boss_final_idle26 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle26 ();
	QCPP_DONEG();
}
void boss_final_idle27 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle27 ();
	QCPP_DONEG();
}
void boss_final_idle28 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle28 ();
	QCPP_DONEG();
}
void boss_final_idle29 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle29 ();
	QCPP_DONEG();
}
void boss_final_idle30 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle30 ();
	QCPP_DONEG();
}
void boss_final_idle31 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_idle31 ();
	QCPP_DONEG();
}
void boss_final_mg1 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_mg1 ();
	QCPP_DONEG();
}
void boss_final_mg2 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_mg2 ();
	QCPP_DONEG();
}
void boss_final_mg3 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_mg3 ();
	QCPP_DONEG();
}
void boss_final_mg4 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_mg4 ();
	QCPP_DONEG();
}
void boss_final_mg5 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_mg5 ();
	QCPP_DONEG();
}
void boss_final_mg6 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_mg6 ();
	QCPP_DONEG();
}
void boss_final_mg7 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_mg7 ();
	QCPP_DONEG();
}
void boss_final_mg8 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_mg8 ();
	QCPP_DONEG();
}
void boss_final_missile1 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_missile1 ();
	QCPP_DONEG();
}
void boss_final_missile2 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_missile2 ();
	QCPP_DONEG();
}
void boss_final_missile3 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_missile3 ();
	QCPP_DONEG();
}
void boss_final_missile4 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_missile4 ();
	QCPP_DONEG();
}
void boss_final_missile5 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_missile5 ();
	QCPP_DONEG();
}
void boss_final_missile6 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_missile6 ();
	QCPP_DONEG();
}
void boss_final_missile7 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_missile7 ();
	QCPP_DONEG();
}
void boss_final_missile8 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_missile8 ();
	QCPP_DONEG();
}
void boss_final_missile9 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_missile9 ();
	QCPP_DONEG();
}
void boss_final_missile10 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_missile10 ();
	QCPP_DONEG();
}
void boss_final_missile11 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_missile11 ();
	QCPP_DONEG();
}
void boss_final_missile12 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_missile12 ();
	QCPP_DONEG();
}
void boss_final_missile13 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_missile13 ();
	QCPP_DONEG();
}
void boss_final_missile14 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_missile14 ();
	QCPP_DONEG();
}
void boss_final_missile15 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_missile15 ();
	QCPP_DONEG();
}
void boss_final_missile16 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_missile16 ();
	QCPP_DONEG();
}
void boss_final_missile17 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_missile17 ();
	QCPP_DONEG();
}
void boss_final_missile18 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_missile18 ();
	QCPP_DONEG();
}
void boss_final_missile19 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_missile19 ();
	QCPP_DONEG();
}
void boss_final_missile20 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_missile20 ();
	QCPP_DONEG();
}
void boss_final_missile21 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_missile21 ();
	QCPP_DONEG();
}
void boss_final_missile22 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_missile22 ();
	QCPP_DONEG();
}
void boss_final_missile23 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_missile23 ();
	QCPP_DONEG();
}
void boss_final_decide ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_decide ();
	QCPP_DONEG();
}
void boss_final_shocka1 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shocka1 ();
	QCPP_DONEG();
}
void boss_final_shocka2 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shocka2 ();
	QCPP_DONEG();
}
void boss_final_shocka3 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shocka3 ();
	QCPP_DONEG();
}
void boss_final_shocka4 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shocka4 ();
	QCPP_DONEG();
}
void boss_final_shocka5 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shocka5 ();
	QCPP_DONEG();
}
void boss_final_shocka6 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shocka6 ();
	QCPP_DONEG();
}
void boss_final_shocka7 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shocka7 ();
	QCPP_DONEG();
}
void boss_final_shocka8 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shocka8 ();
	QCPP_DONEG();
}
void boss_final_shocka9 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shocka9 ();
	QCPP_DONEG();
}
void boss_final_shocka10 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shocka10 ();
	QCPP_DONEG();
}
void boss_final_shockb1 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shockb1 ();
	QCPP_DONEG();
}
void boss_final_shockb2 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shockb2 ();
	QCPP_DONEG();
}
void boss_final_shockb3 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shockb3 ();
	QCPP_DONEG();
}
void boss_final_shockb4 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shockb4 ();
	QCPP_DONEG();
}
void boss_final_shockb5 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shockb5 ();
	QCPP_DONEG();
}
void boss_final_shockb6 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shockb6 ();
	QCPP_DONEG();
}
void boss_final_shockb7 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shockb7 ();
	QCPP_DONEG();
}
void boss_final_shockb8 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shockb8 ();
	QCPP_DONEG();
}
void boss_final_shockb9 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shockb9 ();
	QCPP_DONEG();
}
void boss_final_shockb10 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shockb10 ();
	QCPP_DONEG();
}
void MG3_Chthon_HasArena ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_Chthon_HasArena ();
}
void MG3_Chthon_UseField ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Chthon_UseField (I(OFS_PARM0));
	QCPP_DONEG();
}
void boss_final_upgrade ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_upgrade ();
	QCPP_DONEG();
}
void boss_final_shockc1 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shockc1 ();
	QCPP_DONEG();
}
void boss_final_shockc2 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shockc2 ();
	QCPP_DONEG();
}
void boss_final_shockc3 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shockc3 ();
	QCPP_DONEG();
}
void boss_final_shockc4 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shockc4 ();
	QCPP_DONEG();
}
void boss_final_shockc5 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shockc5 ();
	QCPP_DONEG();
}
void boss_final_shockc6 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shockc6 ();
	QCPP_DONEG();
}
void boss_final_shockc7 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shockc7 ();
	QCPP_DONEG();
}
void boss_final_shockc8 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shockc8 ();
	QCPP_DONEG();
}
void boss_final_shockc9 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shockc9 ();
	QCPP_DONEG();
}
void boss_final_shockc10 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_shockc10 ();
	QCPP_DONEG();
}
void boss_final_death1 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_death1 ();
	QCPP_DONEG();
}
void boss_final_death2 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_death2 ();
	QCPP_DONEG();
}
void boss_final_death3 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_death3 ();
	QCPP_DONEG();
}
void boss_final_death4 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_death4 ();
	QCPP_DONEG();
}
void boss_final_death5 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_death5 ();
	QCPP_DONEG();
}
void boss_final_death6 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_death6 ();
	QCPP_DONEG();
}
void boss_final_death7 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_death7 ();
	QCPP_DONEG();
}
void boss_final_death8 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_death8 ();
	QCPP_DONEG();
}
void boss_final_death9 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_death9 ();
	QCPP_DONEG();
}
void boss_final_death10 ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_death10 ();
	QCPP_DONEG();
}
void MG3_Chthon_Rock ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::MG3_Chthon_Rock (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3));
}
void MG3_Chthon_RadiusDamage ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Chthon_RadiusDamage (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2), I(OFS_PARM3));
	QCPP_DONEG();
}
void boss_final_missile_line_b ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_missile_line_b (QV(OFS_PARM0));
	QCPP_DONEG();
}
void boss_final_missile_blast ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_missile_blast (QV(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void boss_final_missile ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_missile (QV(OFS_PARM0));
	QCPP_DONEG();
}
void MG3_Chthon_SpiralStep ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Chthon_SpiralStep ();
	QCPP_DONEG();
}
void MG3_Chthon_Spiral ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Chthon_Spiral ();
	QCPP_DONEG();
}
void MG3_Chthon_Circle ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Chthon_Circle ();
	QCPP_DONEG();
}
void MG3_Chthon_CircleLater ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Chthon_CircleLater (F(OFS_PARM0));
	QCPP_DONEG();
}
void MG3_Chthon_Body ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Chthon_Body ();
	QCPP_DONEG();
}
void boss_final_awake ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_awake ();
	QCPP_DONEG();
}
void boss_final_pain ()
{
	float *const qg = qcvm->globals;
	qc::boss_final_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void MG3_ChthonDamage ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_ChthonDamage (I(OFS_PARM0), I(OFS_PARM1), I(OFS_PARM2), F(OFS_PARM3));
}
void VR_ComfortFade ()
{
	float *const qg = qcvm->globals;
	qc::VR_ComfortFade (I(OFS_PARM0));
	QCPP_DONEG();
}
void MG3_Chthon_Teleport ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Chthon_Teleport (F(OFS_PARM0));
	QCPP_DONEG();
}
void info_boss_teleport_first ()
{
	float *const qg = qcvm->globals;
	qc::info_boss_teleport_first ();
	QCPP_DONEG();
}
void info_boss_teleport_second ()
{
	float *const qg = qcvm->globals;
	qc::info_boss_teleport_second ();
	QCPP_DONEG();
}
void info_boss_teleport_boss ()
{
	float *const qg = qcvm->globals;
	qc::info_boss_teleport_boss ();
	QCPP_DONEG();
}
void trigger_boss_teleport_use ()
{
	float *const qg = qcvm->globals;
	qc::trigger_boss_teleport_use ();
	QCPP_DONEG();
}
void trigger_boss_teleport ()
{
	float *const qg = qcvm->globals;
	qc::trigger_boss_teleport ();
	QCPP_DONEG();
}
void MG3_Chthon_Gib ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Chthon_Gib (QV(OFS_PARM0), QV(OFS_PARM1));
	QCPP_DONEG();
}
void MG3_Chthon_End ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Chthon_End ();
	QCPP_DONEG();
}
void MG3_Chthon_Finale ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Chthon_Finale ();
	QCPP_DONEG();
}
void MG3_Chthon_Precache ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Chthon_Precache ();
	QCPP_DONEG();
}
void monster_boss_final ()
{
	float *const qg = qcvm->globals;
	qc::monster_boss_final ();
	QCPP_DONEG();
}
void MG3_Chthon_SpawnerWake ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Chthon_SpawnerWake ();
	QCPP_DONEG();
}
void MG3_Chthon_FromSpawner ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Chthon_FromSpawner (I(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
