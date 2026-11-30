// rogue_morph.cpp -- the game code of QuakeC's rogue_morph.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue_morph.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/orig_mon_enforcer.h"
#include "decls/rogue_s.h"
#include "decls/vr.h"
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
constexpr int vr_melee_time = 421;
constexpr int effects = 32;
constexpr int velocity = 16;
constexpr int pain_finished = 476;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int skin = 31;
constexpr int solid = 9;
constexpr int childrenSpawned = 2816;
constexpr int takedamage = 59;
constexpr int movetype = 8;
constexpr int flags = 76;
constexpr int ideal_yaw = 85;
constexpr int yaw_speed = 86;
constexpr int view_ofs = 62;
constexpr int frame = 30;
constexpr int th_stand = 462;
constexpr int th_walk = 463;
constexpr int th_run = 464;
constexpr int th_missile = 465;
constexpr int th_melee = 466;
constexpr int th_pain = 467;
constexpr int th_die = 468;
constexpr int health = 48;
constexpr int spawnflags = 89;
constexpr int model = 29;
constexpr int angles = 19;
constexpr int owner = 95;
constexpr int enemy = 75;
constexpr int movetarget = 516;
constexpr int goalentity = 88;
constexpr int mangle = 497;
constexpr int classname = 28;
constexpr int use = 43;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int droptofloor = 30;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int objerror = 10;
constexpr int precache_model2 = 51;
constexpr int precache_sound2 = 52;
} // namespace qb
} // namespace

namespace qc
{

// rogue_morph.qc:56
void morph_stand1 ()
{
	QCPP_ENTERF(7547, 2);
	// void() morph_stand1 = [ $mfstand1, morph_stand1 ] { ai_stand(); };
	QCPP_STATE(0.0f, G->morph_stand1);
	QCPP_CALL(383999, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:65
void morph_walk1 ()
{
	QCPP_ENTERF(7548, 3);
	// void() morph_walk1  = [ $mfwlk01, morph_walk2  ] {ai_walk(3);};
	QCPP_STATE(43.0f, G->morph_walk2);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(384003, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:66
void morph_walk2 ()
{
	QCPP_ENTERF(7549, 3);
	// void() morph_walk2  = [ $mfwlk02, morph_walk3  ] {ai_walk(2);};
	QCPP_STATE(44.0f, G->morph_walk3);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(384007, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:67
void morph_walk3 ()
{
	QCPP_ENTERF(7550, 3);
	// void() morph_walk3  = [ $mfwlk03, morph_walk4  ] {ai_walk(4);};
	QCPP_STATE(45.0f, G->morph_walk4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(384011, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:68
void morph_walk4 ()
{
	QCPP_ENTERF(7551, 3);
	// void() morph_walk4  = [ $mfwlk04, morph_walk5  ] {ai_walk(5);};
	QCPP_STATE(46.0f, G->morph_walk5);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(384015, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:69
void morph_walk5 ()
{
	QCPP_ENTERF(7552, 3);
	// void() morph_walk5  = [ $mfwlk05, morph_walk6  ] {ai_walk(5);};
	QCPP_STATE(47.0f, G->morph_walk6);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(384019, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:70
void morph_walk6 ()
{
	QCPP_ENTERF(7553, 3);
	// void() morph_walk6  = [ $mfwlk06, morph_walk7  ] {ai_walk(4);};
	QCPP_STATE(48.0f, G->morph_walk7);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(384023, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:72
void morph_walk7 ()
{
	QCPP_ENTERF(7554, 3);
	// void() morph_walk7  = [ $mfwlk07, morph_walk8  ] {ai_walk(2);};
	QCPP_STATE(49.0f, G->morph_walk8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(384027, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:74
void morph_walk8 ()
{
	QCPP_ENTERF(7555, 3);
	// void() morph_walk8  = [ $mfwlk08, morph_walk9  ] {ai_walk(3);};
	QCPP_STATE(50.0f, G->morph_walk9);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(384031, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:75
void morph_walk9 ()
{
	QCPP_ENTERF(7556, 3);
	// void() morph_walk9  = [ $mfwlk09, morph_walk10 ] {ai_walk(4);};
	QCPP_STATE(51.0f, G->morph_walk10);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(384035, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:76
void morph_walk10 ()
{
	QCPP_ENTERF(7557, 3);
	// void() morph_walk10 = [ $mfwlk10, morph_walk11 ] {ai_walk(5);};
	QCPP_STATE(52.0f, G->morph_walk11);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(384039, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:77
void morph_walk11 ()
{
	QCPP_ENTERF(7558, 3);
	// void() morph_walk11 = [ $mfwlk11, morph_walk12 ] {ai_walk(5);};
	QCPP_STATE(53.0f, G->morph_walk12);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(384043, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:78
void morph_walk12 ()
{
	QCPP_ENTERF(7559, 3);
	// void() morph_walk12 = [ $mfwlk12, morph_walk13 ] {ai_walk(4);};
	QCPP_STATE(54.0f, G->morph_walk13);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(384047, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:79
void morph_walk13 ()
{
	QCPP_ENTERF(7560, 3);
	// void() morph_walk13 = [ $mfwlk13, morph_walk1  ] {ai_walk(3);};
	QCPP_STATE(55.0f, G->morph_walk1);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(384051, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:85
void morph_run1 ()
{
	QCPP_ENTERF(7561, 3);
	// void() morph_run1 = [ $mfrun01, morph_run2 ] { ai_run(7);};
	QCPP_STATE(32.0f, G->morph_run2);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(384055, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:87
void morph_run2 ()
{
	QCPP_ENTERF(7562, 3);
	// void() morph_run2 = [ $mfrun02, morph_run3 ] { ai_run(11);};
	QCPP_STATE(33.0f, G->morph_run3);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(384059, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:88
void morph_run3 ()
{
	QCPP_ENTERF(7563, 3);
	// void() morph_run3 = [ $mfrun03, morph_run4 ] { ai_run(16);};
	QCPP_STATE(34.0f, G->morph_run4);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(384063, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:89
void morph_run4 ()
{
	QCPP_ENTERF(7564, 3);
	// void() morph_run4 = [ $mfrun04, morph_run5 ] { ai_run(16);};
	QCPP_STATE(35.0f, G->morph_run5);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(384067, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:91
void morph_run5 ()
{
	QCPP_ENTERF(7565, 3);
	// void() morph_run5 = [ $mfrun05, morph_run6 ] { ai_run(11);};
	QCPP_STATE(36.0f, G->morph_run6);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(384071, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:92
void morph_run6 ()
{
	QCPP_ENTERF(7566, 3);
	// void() morph_run6 = [ $mfrun06, morph_run7 ] { ai_run(7);};
	QCPP_STATE(37.0f, G->morph_run7);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(384075, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:94
void morph_run7 ()
{
	QCPP_ENTERF(7567, 3);
	// void() morph_run7 = [ $mfrun07, morph_run8 ] { ai_run(11);};
	QCPP_STATE(38.0f, G->morph_run8);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(384079, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:95
void morph_run8 ()
{
	QCPP_ENTERF(7568, 3);
	// void() morph_run8 = [ $mfrun08, morph_run9 ] { ai_run(15);};
	QCPP_STATE(39.0f, G->morph_run9);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(384083, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:97
void morph_run9 ()
{
	QCPP_ENTERF(7569, 3);
	// void() morph_run9 = [ $mfrun09, morph_run10 ] {ai_run(19);};
	QCPP_STATE(40.0f, G->morph_run10);
	F(OFS_PARM0) = 19.0f;
	QCPP_CALL(384087, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:98
void morph_run10 ()
{
	QCPP_ENTERF(7570, 3);
	// void() morph_run10 =[ $mfrun10, morph_run11 ] {ai_run(15);};
	QCPP_STATE(41.0f, G->morph_run11);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(384091, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:99
void morph_run11 ()
{
	QCPP_ENTERF(7571, 3);
	// void() morph_run11 =[ $mfrun11, morph_run1 ] { ai_run(11);};
	QCPP_STATE(42.0f, G->morph_run1);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(384095, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:108
void morph_mface ()
{
	QCPP_ENTERF(7572, 3);
	// self.vr_melee_time = time;
	QSETF(G->self, fld::vr_melee_time, 384097, G->time);
	// VR_MeleeArc_Face();
	qc::VR_MeleeArc_Face();
	// };
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:114
void morph_stab2 ()
{
	QCPP_ENTERF(7573, 2);
	float dist, attackDamage;
	int t0;
	glm::vec3 org, dir, v0;
	// if(!self.enemy)
	if (!E(G->self)->enemy)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!CanDamage(self.enemy, self))
	t0 = QI(qc::CanDamage(QI(QF(E(G->self)->enemy)), G->self));
	if (!t0)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// morph_mface(); // QVR: (melee arc)
	qc::morph_mface();
	// dir = self.enemy.origin - self.origin + self.enemy.view_ofs;
	v0 = E(E(G->self)->enemy)->origin - E(G->self)->origin;
	dir = v0 + E(E(G->self)->enemy)->view_ofs;
	// dist = vlen(dir);
	dist = qbi::vlen(dir);
	// dir = normalize(dir);
	dir = qbi::normalize(dir);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// if(dist <= VR_MeleeReach(90))
	t0 = QI(dist <= qc::VR_MeleeReach(90.0f));
	if (t0)
	{
		// if(!VR_MeleeBlow(TRUE, FALSE, FALSE))
		t0 = QI(qc::VR_MeleeBlow(G->TRUE_, G->cVR_OffHand, G->cVR_OffHand));
		if (!t0)
		{
			// return; // QVR: (melee arc: the stab misses beside or behind it; no lasers point-blank either)
			QCPP_LEAVE(); return;
		}
		// sound(self, CHAN_WEAPON, "enforcer/enfstop.wav", 1, ATTN_STATIC);
		qc::sound(G->self, G->TRUE_, QSTR(55590, "enforcer/enfstop.wav"), 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// attackDamage = (random() * 10) + 20;
		t0 = QI(qbi::random() * 10.0f);
		attackDamage = QF(t0) + 20.0f;
		// T_Damage(self.enemy, self, self, attackDamage);
		qc::T_Damage(QI(QF(E(G->self)->enemy)), G->self, G->self, attackDamage);
		// SpawnBlood (self.enemy.origin, v_forward * 150, 14);
		qc::SpawnBlood(E(E(G->self)->enemy)->origin, G->v_forward * 150.0f, 14.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// self.effects = self.effects | EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 384160, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// org = self.origin + v_forward * 80 + v_right * 4 + '0 0 4';
	v0 = E(G->self)->origin + (G->v_forward * 80.0f);
	org = (v0 + (G->v_right * 4.0f)) + glm::vec3(0.0f, 0.0f, 4.0f);
	// LaunchLaser(org, dir);
	qc::LaunchLaser(org, dir);
	// if(dist)
	if (dist != 0.0f)
	{
		// LaunchLaser(org, (dir + v_right * 0.04));
		qc::LaunchLaser(org, dir + (G->v_right * 0.0399999991f));
		// LaunchLaser(org, (dir - v_right * 0.04));
		qc::LaunchLaser(org, dir - (G->v_right * 0.0399999991f));
		// };
		QCPP_LEAVE(); return;
	}
	// LaunchLaser(org, (dir + v_right * 0.10));
	qc::LaunchLaser(org, dir + (G->v_right * 0.100000001f));
	// LaunchLaser(org, (dir - v_right * 0.10));
	qc::LaunchLaser(org, dir - (G->v_right * 0.100000001f));
	// };
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:162
void morph_attack01 ()
{
	QCPP_ENTERF(7574, 2);
	// void() morph_attack01 = [ $mfatb01, morph_attack02 ] {morph_mface();};
	QCPP_STATE(65.0f, G->morph_attack02);
	QCPP_CALL(384196, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:163
void morph_attack02 ()
{
	QCPP_ENTERF(7575, 2);
	// void() morph_attack02 = [ $mfatb02, morph_attack03 ] {morph_mface();};
	QCPP_STATE(66.0f, G->morph_attack03);
	QCPP_CALL(384199, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:164
void morph_attack03 ()
{
	QCPP_ENTERF(7576, 2);
	// void() morph_attack03 = [ $mfatb03, morph_attack04 ] {morph_mface();};
	QCPP_STATE(67.0f, G->morph_attack04);
	QCPP_CALL(384202, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:165
void morph_attack04 ()
{
	QCPP_ENTERF(7577, 2);
	// void() morph_attack04 = [ $mfatb04, morph_attack05 ] {morph_mface();};
	QCPP_STATE(68.0f, G->morph_attack05);
	QCPP_CALL(384205, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:166
void morph_attack05 ()
{
	QCPP_ENTERF(7578, 2);
	// void() morph_attack05 = [ $mfatb05, morph_attack06 ] {morph_mface();};
	QCPP_STATE(69.0f, G->morph_attack06);
	QCPP_CALL(384208, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:167
void morph_attack06 ()
{
	QCPP_ENTERF(7579, 2);
	// void() morph_attack06 = [ $mfatb06, morph_attack07 ] {morph_mface();};
	QCPP_STATE(70.0f, G->morph_attack07);
	QCPP_CALL(384211, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:168
void morph_attack07 ()
{
	QCPP_ENTERF(7580, 2);
	// void() morph_attack07 = [ $mfatb07, morph_attack08 ] {morph_stab2();};
	QCPP_STATE(71.0f, G->morph_attack08);
	QCPP_CALL(384214, 0, qct::morph_stab2);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:169
void morph_attack08 ()
{
	QCPP_ENTERF(7581, 2);
	// void() morph_attack08 = [ $mfatb08, morph_attack09 ] {morph_mface();};
	QCPP_STATE(72.0f, G->morph_attack09);
	QCPP_CALL(384217, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:170
void morph_attack09 ()
{
	QCPP_ENTERF(7582, 2);
	// void() morph_attack09 = [ $mfatb09, morph_attack10 ] {morph_mface();};
	QCPP_STATE(73.0f, G->morph_attack10);
	QCPP_CALL(384220, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:171
void morph_attack10 ()
{
	QCPP_ENTERF(7583, 2);
	// void() morph_attack10 = [ $mfatb10, morph_attack11 ] {morph_mface();};
	QCPP_STATE(74.0f, G->morph_attack11);
	QCPP_CALL(384223, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:172
void morph_attack11 ()
{
	QCPP_ENTERF(7584, 2);
	// void() morph_attack11 = [ $mfatb11, morph_attack12 ] {morph_mface();};
	QCPP_STATE(75.0f, G->morph_attack12);
	QCPP_CALL(384226, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:173
void morph_attack12 ()
{
	QCPP_ENTERF(7585, 2);
	// void() morph_attack12 = [ $mfatb01, morph_run1     ] {morph_mface();};
	QCPP_STATE(65.0f, G->morph_run1);
	QCPP_CALL(384229, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:175
void morph_bigattack01 ()
{
	QCPP_ENTERF(7586, 2);
	// void() morph_bigattack01 = [ $mfatc01, morph_bigattack02 ] { morph_mface(); };
	QCPP_STATE(76.0f, G->morph_bigattack02);
	QCPP_CALL(384232, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:176
void morph_bigattack02 ()
{
	QCPP_ENTERF(7587, 2);
	// void() morph_bigattack02 = [ $mfatc02, morph_bigattack03 ] { morph_mface(); };
	QCPP_STATE(77.0f, G->morph_bigattack03);
	QCPP_CALL(384235, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:177
void morph_bigattack03 ()
{
	QCPP_ENTERF(7588, 2);
	// void() morph_bigattack03 = [ $mfatc03, morph_bigattack04 ] { morph_mface(); };
	QCPP_STATE(78.0f, G->morph_bigattack04);
	QCPP_CALL(384238, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:178
void morph_bigattack04 ()
{
	QCPP_ENTERF(7589, 2);
	// void() morph_bigattack04 = [ $mfatc04, morph_bigattack05 ] { morph_mface(); };
	QCPP_STATE(79.0f, G->morph_bigattack05);
	QCPP_CALL(384241, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:179
void morph_bigattack05 ()
{
	QCPP_ENTERF(7590, 2);
	// void() morph_bigattack05 = [ $mfatc05, morph_bigattack06 ] { morph_mface(); };
	QCPP_STATE(80.0f, G->morph_bigattack06);
	QCPP_CALL(384244, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:180
void morph_bigattack06 ()
{
	QCPP_ENTERF(7591, 2);
	// void() morph_bigattack06 = [ $mfatc06, morph_bigattack07 ] { morph_mface(); };
	QCPP_STATE(81.0f, G->morph_bigattack07);
	QCPP_CALL(384247, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:181
void morph_bigattack07 ()
{
	QCPP_ENTERF(7592, 2);
	// void() morph_bigattack07 = [ $mfatc07, morph_bigattack08 ] { morph_mface(); };
	QCPP_STATE(82.0f, G->morph_bigattack08);
	QCPP_CALL(384250, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:182
void morph_bigattack08 ()
{
	QCPP_ENTERF(7593, 2);
	// void() morph_bigattack08 = [ $mfatc08, morph_bigattack09 ] { morph_mface(); };
	QCPP_STATE(83.0f, G->morph_bigattack09);
	QCPP_CALL(384253, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:183
void morph_bigattack09 ()
{
	QCPP_ENTERF(7594, 2);
	// void() morph_bigattack09 = [ $mfatc09, morph_bigattack10 ] { morph_mface(); };
	QCPP_STATE(84.0f, G->morph_bigattack10);
	QCPP_CALL(384256, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:184
void morph_bigattack10 ()
{
	QCPP_ENTERF(7595, 2);
	// void() morph_bigattack10 = [ $mfatc10, morph_bigattack11 ] { morph_stab2();};
	QCPP_STATE(85.0f, G->morph_bigattack11);
	QCPP_CALL(384259, 0, qct::morph_stab2);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:185
void morph_bigattack11 ()
{
	QCPP_ENTERF(7596, 2);
	// void() morph_bigattack11 = [ $mfatc11, morph_bigattack12 ] { morph_mface(); };
	QCPP_STATE(86.0f, G->morph_bigattack12);
	QCPP_CALL(384262, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:186
void morph_bigattack12 ()
{
	QCPP_ENTERF(7597, 2);
	// void() morph_bigattack12 = [ $mfatc12, morph_bigattack13 ] { morph_mface(); };
	QCPP_STATE(87.0f, G->morph_bigattack13);
	QCPP_CALL(384265, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:187
void morph_bigattack13 ()
{
	QCPP_ENTERF(7598, 2);
	// void() morph_bigattack13 = [ $mfatc13, morph_bigattack14 ] { morph_mface(); };
	QCPP_STATE(88.0f, G->morph_bigattack14);
	QCPP_CALL(384268, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:188
void morph_bigattack14 ()
{
	QCPP_ENTERF(7599, 2);
	// void() morph_bigattack14 = [ $mfatc14, morph_bigattack15 ] { morph_mface(); };
	QCPP_STATE(89.0f, G->morph_bigattack15);
	QCPP_CALL(384271, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:189
void morph_bigattack15 ()
{
	QCPP_ENTERF(7600, 2);
	// void() morph_bigattack15 = [ $mfatc15, morph_bigattack16 ] { morph_mface(); };
	QCPP_STATE(90.0f, G->morph_bigattack16);
	QCPP_CALL(384274, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:190
void morph_bigattack16 ()
{
	QCPP_ENTERF(7601, 2);
	// void() morph_bigattack16 = [ $mfatc16, morph_bigattack17 ] { morph_mface(); };
	QCPP_STATE(91.0f, G->morph_bigattack17);
	QCPP_CALL(384277, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:191
void morph_bigattack17 ()
{
	QCPP_ENTERF(7602, 2);
	// void() morph_bigattack17 = [ $mfatc01, morph_run1        ] { morph_mface(); };
	QCPP_STATE(76.0f, G->morph_run1);
	QCPP_CALL(384280, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:194
void morph_smack ()
{
	QCPP_ENTERF(7603, 2);
	float ldmg;
	int t0;
	[[maybe_unused]] glm::vec3 delta;
	// if(!self.enemy)
	if (!E(G->self)->enemy)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!CanDamage(self.enemy, self))
	t0 = QI(qc::CanDamage(QI(QF(E(G->self)->enemy)), G->self));
	if (!t0)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// morph_mface(); // QVR: (melee arc)
	qc::morph_mface();
	// delta = self.enemy.origin - self.origin;
	delta = E(E(G->self)->enemy)->origin - E(G->self)->origin;
	// if(!VR_MeleeBlow_Near(100, FALSE, FALSE))
	t0 = QI(qc::VR_MeleeBlow_Near(100.0f, G->cVR_OffHand, G->cVR_OffHand));
	if (!t0)
	{
		// return; // QVR: (reach, melee arc: fight.qc VR_MeleeBlow)
		QCPP_LEAVE(); return;
	}
	// ldmg = (random() * 10) + 10;
	t0 = QI(qbi::random() * 10.0f);
	ldmg = QF(t0) + 10.0f;
	// T_Damage(self.enemy, self, self, ldmg);
	qc::T_Damage(QI(QF(E(G->self)->enemy)), G->self, G->self, ldmg);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.enemy.velocity = v_forward * 100 + '0 0 100';
	QSETV3(E(G->self)->enemy, fld::velocity, 384316, (G->v_forward * 100.0f) + glm::vec3(0.0f, 0.0f, 100.0f));
	// };
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:217
void morph_knockback01 ()
{
	QCPP_ENTERF(7604, 2);
	// void() morph_knockback01 = [ $mfknck01, morph_knockback02 ] { morph_mface(); };
	QCPP_STATE(92.0f, G->morph_knockback02);
	QCPP_CALL(384320, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:218
void morph_knockback02 ()
{
	QCPP_ENTERF(7605, 2);
	// void() morph_knockback02 = [ $mfknck02, morph_knockback03 ] { morph_mface(); };
	QCPP_STATE(93.0f, G->morph_knockback03);
	QCPP_CALL(384323, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:219
void morph_knockback03 ()
{
	QCPP_ENTERF(7606, 2);
	// void() morph_knockback03 = [ $mfknck03, morph_knockback04 ] { morph_mface(); };
	QCPP_STATE(94.0f, G->morph_knockback04);
	QCPP_CALL(384326, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:220
void morph_knockback04 ()
{
	QCPP_ENTERF(7607, 2);
	// void() morph_knockback04 = [ $mfknck04, morph_knockback05 ] { morph_mface(); };
	QCPP_STATE(95.0f, G->morph_knockback05);
	QCPP_CALL(384329, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:221
void morph_knockback05 ()
{
	QCPP_ENTERF(7608, 2);
	// void() morph_knockback05 = [ $mfknck05, morph_knockback06 ] { morph_mface(); };
	QCPP_STATE(96.0f, G->morph_knockback06);
	QCPP_CALL(384332, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:222
void morph_knockback06 ()
{
	QCPP_ENTERF(7609, 2);
	// void() morph_knockback06 = [ $mfknck06, morph_knockback07 ] { morph_mface(); };
	QCPP_STATE(97.0f, G->morph_knockback07);
	QCPP_CALL(384335, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:223
void morph_knockback07 ()
{
	QCPP_ENTERF(7610, 2);
	// void() morph_knockback07 = [ $mfknck07, morph_knockback08 ] { morph_mface(); };
	QCPP_STATE(98.0f, G->morph_knockback08);
	QCPP_CALL(384338, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:224
void morph_knockback08 ()
{
	QCPP_ENTERF(7611, 2);
	// void() morph_knockback08 = [ $mfknck08, morph_knockback09 ] { morph_mface(); };
	QCPP_STATE(99.0f, G->morph_knockback09);
	QCPP_CALL(384341, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:225
void morph_knockback09 ()
{
	QCPP_ENTERF(7612, 2);
	// void() morph_knockback09 = [ $mfknck09, morph_knockback10 ] { morph_smack(); };
	QCPP_STATE(100.0f, G->morph_knockback10);
	QCPP_CALL(384344, 0, qct::morph_smack);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:226
void morph_knockback10 ()
{
	QCPP_ENTERF(7613, 2);
	// void() morph_knockback10 = [ $mfknck10, morph_knockback11 ] { morph_mface(); };
	QCPP_STATE(101.0f, G->morph_knockback11);
	QCPP_CALL(384347, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:227
void morph_knockback11 ()
{
	QCPP_ENTERF(7614, 2);
	// void() morph_knockback11 = [ $mfknck11, morph_knockback12 ] { morph_mface(); };
	QCPP_STATE(102.0f, G->morph_knockback12);
	QCPP_CALL(384350, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:228
void morph_knockback12 ()
{
	QCPP_ENTERF(7615, 2);
	// void() morph_knockback12 = [ $mfknck12, morph_run1        ] { morph_mface(); };
	QCPP_STATE(103.0f, G->morph_run1);
	QCPP_CALL(384353, 0, qct::morph_mface);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:231
void morph_attack ()
{
	QCPP_ENTERF(7616, 1);
	float attackChoice;
	// attackChoice = random();
	attackChoice = qbi::random();
	// if(attackChoice < 0.50)
	if (attackChoice < 0.5f)
	{
		// morph_bigattack01();
		qc::morph_bigattack01();
		// };
		QCPP_LEAVE(); return;
	}
	// else if(attackChoice < 0.75)
	if (attackChoice < 0.75f)
	{
		// morph_attack01();
		qc::morph_attack01();
		// };
		QCPP_LEAVE(); return;
	}
	// morph_knockback01();
	qc::morph_knockback01();
	// };
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:248
void morph_fire ()
{
	QCPP_ENTERF(7617, 3);
	float t0;
	glm::vec3 org, dir, v0;
	// if(VR_AimCone_Wait(morph_fire, VR_AIM_NARROW)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->morph_fire, G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// ai_face();
	qc::ai_face();
	// self.effects = self.effects | EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 384376, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// org = self.origin + v_forward * 30 + v_right * 8.5 + '0 0 16';
	v0 = E(G->self)->origin + (G->v_forward * 30.0f);
	org = (v0 + (G->v_right * 8.5f)) + glm::vec3(0.0f, 0.0f, 16.0f);
	// if(!VR_AI_ShotReady(org)) { return; }
	t0 = qc::VR_AI_ShotReady(org);
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// dir = normalize(VR_AI_Origin(self.enemy) - self.origin) ;
	QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(QF(E(G->self)->enemy))));
	dir = qbi::normalize(QV(OFS_RETURN) - E(G->self)->origin);
	// LaunchLaser(org, dir);
	qc::LaunchLaser(org, dir);
	// if(vlen(VR_AI_Origin(self.enemy) - self.origin) > 400)
	QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(QF(E(G->self)->enemy))));
	t0 = qbi::vlen(QV(OFS_RETURN) - E(G->self)->origin) > 400.0f;
	if (QI(t0))
	{
		// LaunchLaser(org, (dir + v_right * 0.04));
		qc::LaunchLaser(org, dir + (G->v_right * 0.0399999991f));
		// LaunchLaser(org, (dir - v_right * 0.04));
		qc::LaunchLaser(org, dir - (G->v_right * 0.0399999991f));
		// };
		QCPP_LEAVE(); return;
	}
	// LaunchLaser(org, (dir + v_right * 0.10));
	qc::LaunchLaser(org, dir + (G->v_right * 0.100000001f));
	// LaunchLaser(org, (dir - v_right * 0.10));
	qc::LaunchLaser(org, dir - (G->v_right * 0.100000001f));
	// };
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:274
void morph_fire1 ()
{
	QCPP_ENTERF(7618, 2);
	// void() morph_fire1 = [ $mfata01, morph_fire2 ] {ai_face();};
	QCPP_STATE(56.0f, G->morph_fire2);
	QCPP_CALL(384430, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:275
void morph_fire2 ()
{
	QCPP_ENTERF(7619, 2);
	// void() morph_fire2 = [ $mfata02, morph_fire3 ] {ai_face();};
	QCPP_STATE(57.0f, G->morph_fire3);
	QCPP_CALL(384433, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:276
void morph_fire3 ()
{
	QCPP_ENTERF(7620, 2);
	// void() morph_fire3 = [ $mfata03, morph_fire4 ] {ai_face();};
	QCPP_STATE(58.0f, G->morph_fire4);
	QCPP_CALL(384436, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:277
void morph_fire4 ()
{
	QCPP_ENTERF(7621, 2);
	// void() morph_fire4 = [ $mfata04, morph_fire5 ] {morph_fire();};
	QCPP_STATE(59.0f, G->morph_fire5);
	QCPP_CALL(384439, 0, qct::morph_fire);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:278
void morph_fire5 ()
{
	QCPP_ENTERF(7622, 2);
	// void() morph_fire5 = [ $mfata05, morph_fire6 ] {ai_face();};
	QCPP_STATE(60.0f, G->morph_fire6);
	QCPP_CALL(384442, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:279
void morph_fire6 ()
{
	QCPP_ENTERF(7623, 2);
	// void() morph_fire6 = [ $mfata06, morph_fire7 ] {ai_face();};
	QCPP_STATE(61.0f, G->morph_fire7);
	QCPP_CALL(384445, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:280
void morph_fire7 ()
{
	QCPP_ENTERF(7624, 2);
	// void() morph_fire7 = [ $mfata07, morph_fire8 ] {ai_face();};
	QCPP_STATE(62.0f, G->morph_fire8);
	QCPP_CALL(384448, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:281
void morph_fire8 ()
{
	QCPP_ENTERF(7625, 2);
	// void() morph_fire8 = [ $mfata08, morph_fire9] {ai_face();};
	QCPP_STATE(63.0f, G->morph_fire9);
	QCPP_CALL(384451, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:282
void morph_fire9 ()
{
	QCPP_ENTERF(7626, 2);
	// void() morph_fire9 = [ $mfata09, morph_run1 ] {ai_face();};
	QCPP_STATE(64.0f, G->morph_run1);
	QCPP_CALL(384454, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:287
void morph_painA1 ()
{
	QCPP_ENTERF(7627, 2);
	// void() morph_painA1 = [ $mfpain01, morph_painA2 ] {};
	QCPP_STATE(104.0f, G->morph_painA2);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:288
void morph_painA2 ()
{
	QCPP_ENTERF(7628, 2);
	// void() morph_painA2 = [ $mfpain02, morph_painA3 ] {};
	QCPP_STATE(105.0f, G->morph_painA3);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:289
void morph_painA3 ()
{
	QCPP_ENTERF(7629, 2);
	// void() morph_painA3 = [ $mfpain03, morph_painA4 ] {};
	QCPP_STATE(106.0f, G->morph_painA4);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:290
void morph_painA4 ()
{
	QCPP_ENTERF(7630, 2);
	// void() morph_painA4 = [ $mfpain04, morph_painA5 ] {};
	QCPP_STATE(107.0f, G->morph_painA5);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:291
void morph_painA5 ()
{
	QCPP_ENTERF(7631, 2);
	// void() morph_painA5 = [ $mfpain05, morph_painA6 ] {};
	QCPP_STATE(108.0f, G->morph_painA6);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:292
void morph_painA6 ()
{
	QCPP_ENTERF(7632, 2);
	// void() morph_painA6 = [ $mfpain06, morph_painA7 ] {};
	QCPP_STATE(109.0f, G->morph_painA7);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:293
void morph_painA7 ()
{
	QCPP_ENTERF(7633, 2);
	// void() morph_painA7 = [ $mfpain07, morph_painA8 ] {};
	QCPP_STATE(110.0f, G->morph_painA8);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:294
void morph_painA8 ()
{
	QCPP_ENTERF(7634, 2);
	// void() morph_painA8 = [ $mfpain08, morph_painA9 ] {};
	QCPP_STATE(111.0f, G->morph_painA9);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:295
void morph_painA9 ()
{
	QCPP_ENTERF(7635, 2);
	// void() morph_painA9 = [ $mfpain09, morph_painA10 ] {};
	QCPP_STATE(112.0f, G->morph_painA10);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:296
void morph_painA10 ()
{
	QCPP_ENTERF(7636, 2);
	// void() morph_painA10 = [ $mfpain10, morph_run1 ] {morph_teleport();};
	QCPP_STATE(113.0f, G->morph_run1);
	QCPP_CALL(384475, 0, qct::morph_teleport);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:298
void morph_painB1 ()
{
	QCPP_ENTERF(7637, 2);
	// void() morph_painB1 = [ $mfpbin01, morph_painB2 ] {};
	QCPP_STATE(114.0f, G->morph_painB2);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:299
void morph_painB2 ()
{
	QCPP_ENTERF(7638, 2);
	// void() morph_painB2 = [ $mfpbin02, morph_painB3 ] {};
	QCPP_STATE(115.0f, G->morph_painB3);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:300
void morph_painB3 ()
{
	QCPP_ENTERF(7639, 2);
	// void() morph_painB3 = [ $mfpbin03, morph_painB4 ] {};
	QCPP_STATE(116.0f, G->morph_painB4);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:301
void morph_painB4 ()
{
	QCPP_ENTERF(7640, 2);
	// void() morph_painB4 = [ $mfpbin04, morph_painB5 ] {};
	QCPP_STATE(117.0f, G->morph_painB5);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:302
void morph_painB5 ()
{
	QCPP_ENTERF(7641, 2);
	// void() morph_painB5 = [ $mfpbin05, morph_painB6 ] {};
	QCPP_STATE(118.0f, G->morph_painB6);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:303
void morph_painB6 ()
{
	QCPP_ENTERF(7642, 2);
	// void() morph_painB6 = [ $mfpbin06, morph_painB7 ] {};
	QCPP_STATE(119.0f, G->morph_painB7);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:304
void morph_painB7 ()
{
	QCPP_ENTERF(7643, 2);
	// void() morph_painB7 = [ $mfpbin07, morph_run1 ] {morph_teleport();};
	QCPP_STATE(120.0f, G->morph_run1);
	QCPP_CALL(384490, 0, qct::morph_teleport);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:307
void morph_pain (int, float)
{
	QCPP_ENTERF(7644, 2);
	float painChoice, t0;
	// if(skill == 3)
	if (G->skill == 3.0f)
	{
		// if(random() > 0.5)
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			// morph_teleport();
			qc::morph_teleport();
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.pain_finished > time)
	if (E(G->self)->pain_finished > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(random() > 0.25)
	t0 = qbi::random() > 0.25f;
	if (QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// painChoice = random();
	painChoice = qbi::random();
	// self.pain_finished = time + 2;
	QSETF(G->self, fld::pain_finished, 384510, G->time + 2.0f);
	// sound(self, CHAN_VOICE, "guard/pain1.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62408, "guard/pain1.wav"), 1.0f, G->TRUE_);
	// if(painChoice > 0.6)
	if (painChoice > 0.600000024f)
	{
		// self.think = morph_painB1;
		QSETI(G->self, fld::think, 384520, G->morph_painB1);
		// else
		// self.think = morph_painA1;
	}
	else
	{
		QSETI(G->self, fld::think, 384523, G->morph_painA1);
		// self.nextthink = time + 0.1;
	}
	QSETF(G->self, fld::nextthink, 384526, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:338
void morph_die1 ()
{
	QCPP_ENTERF(7645, 2);
	// void() morph_die1 = [ $mfdth01, morph_die2 ] {};        // 122
	QCPP_STATE(121.0f, G->morph_die2);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:339
void morph_die2 ()
{
	QCPP_ENTERF(7646, 2);
	// void() morph_die2 = [ $mfdth02, morph_die3 ] {};
	QCPP_STATE(122.0f, G->morph_die3);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:340
void morph_die3 ()
{
	QCPP_ENTERF(7647, 2);
	// void() morph_die3 = [ $mfdth03, morph_die4 ] {};
	QCPP_STATE(123.0f, G->morph_die4);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:341
void morph_die4 ()
{
	QCPP_ENTERF(7648, 2);
	// void() morph_die4 = [ $mfdth04, morph_die5 ] {};
	QCPP_STATE(124.0f, G->morph_die5);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:342
void morph_die5 ()
{
	QCPP_ENTERF(7649, 2);
	// void() morph_die5 = [ $mfdth05, morph_die6 ] {};        // 126
	QCPP_STATE(125.0f, G->morph_die6);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:343
void morph_die6 ()
{
	QCPP_ENTERF(7650, 2);
	// void() morph_die6 = [ $mfdth06, morph_die7 ] {};
	QCPP_STATE(126.0f, G->morph_die7);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:344
void morph_die7 ()
{
	QCPP_ENTERF(7651, 2);
	// void() morph_die7 = [ $mfdth07, morph_die8 ] {};
	QCPP_STATE(127.0f, G->morph_die8);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:345
void morph_die8 ()
{
	QCPP_ENTERF(7652, 2);
	// void() morph_die8 = [ $mfdth08, morph_die9 ] {};        // 129
	QCPP_STATE(128.0f, G->morph_die9);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:346
void morph_die9 ()
{
	QCPP_ENTERF(7653, 6);
	// void() morph_die9 = [ $mfdth09, morph_die10 ] { self.skin = self.skin + 1; };
	QCPP_STATE(129.0f, G->morph_die10);
	QSETF(G->self, fld::skin, 384548, E(G->self)->skin + 1.0f);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:347
void morph_die10 ()
{
	QCPP_ENTERF(7654, 2);
	// void() morph_die10 = [ $mfdth10, morph_die11 ] {};
	QCPP_STATE(130.0f, G->morph_die11);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:348
void morph_die11 ()
{
	QCPP_ENTERF(7655, 2);
	// void() morph_die11 = [ $mfdth11, morph_die12 ] {};
	QCPP_STATE(131.0f, G->morph_die12);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:349
void morph_die12 ()
{
	QCPP_ENTERF(7656, 2);
	// void() morph_die12 = [ $mfdth12, morph_die13 ] {};        // 132
	QCPP_STATE(132.0f, G->morph_die13);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:350
void morph_die13 ()
{
	QCPP_ENTERF(7657, 2);
	// void() morph_die13 = [ $mfdth13, morph_die14 ] {};
	QCPP_STATE(133.0f, G->morph_die14);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:351
void morph_die14 ()
{
	QCPP_ENTERF(7658, 2);
	// void() morph_die14 = [ $mfdth14, morph_die15 ] {};
	QCPP_STATE(134.0f, G->morph_die15);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:352
void morph_die15 ()
{
	QCPP_ENTERF(7659, 2);
	// void() morph_die15 = [ $mfdth15, morph_die16 ] {};
	QCPP_STATE(135.0f, G->morph_die16);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:353
void morph_die16 ()
{
	QCPP_ENTERF(7660, 2);
	// void() morph_die16 = [ $mfdth16, morph_die17 ] {};        // 136
	QCPP_STATE(136.0f, G->morph_die17);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:354
void morph_die17 ()
{
	QCPP_ENTERF(7661, 2);
	// void() morph_die17 = [ $mfdth17, morph_die18 ] {};
	QCPP_STATE(137.0f, G->morph_die18);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:355
void morph_die18 ()
{
	QCPP_ENTERF(7662, 2);
	// void() morph_die18 = [ $mfdth18, morph_die19 ] {};
	QCPP_STATE(138.0f, G->morph_die19);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:356
void morph_die19 ()
{
	QCPP_ENTERF(7663, 2);
	// void() morph_die19 = [ $mfdth19, morph_die20 ] {};
	QCPP_STATE(139.0f, G->morph_die20);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:357
void morph_die20 ()
{
	QCPP_ENTERF(7664, 2);
	// void() morph_die20 = [ $mfdth20, morph_die21 ] {};        // 140
	QCPP_STATE(140.0f, G->morph_die21);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:358
void morph_die21 ()
{
	QCPP_ENTERF(7665, 3);
	// void() morph_die21 = [ $mfdth21, morph_die21 ]
	QCPP_STATE(141.0f, G->morph_die21);
	// remove(self);
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(384575, 1, 14); // remove
	// };
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:364
void morph_die ()
{
	QCPP_ENTERF(7666, 6);
	// sound(self, CHAN_VOICE, "guard/death.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62409, "guard/death.wav"), 1.0f, G->TRUE_);
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 384583, 0.0f);
	// self.think = morph_die1;
	QSETI(G->self, fld::think, 384585, G->morph_die1);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 384588, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:375
void morph_wake1 ()
{
	QCPP_ENTERF(7667, 7);
	// void() morph_wake1 = [ $start01, morph_wake2 ]
	QCPP_STATE(1.0f, G->morph_wake2);
	// sound(self, CHAN_VOICE, "guard/see1.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62410, "guard/see1.wav"), 1.0f, G->TRUE_);
	// if(self.owner)
	if (E(G->self)->owner)
	{
		// total_monsters = total_monsters + 1;
		G->total_monsters = G->total_monsters + 1.0f;
		// self.owner.childrenSpawned = self.owner.childrenSpawned + 1;
		QSETF(E(G->self)->owner, fld::childrenSpawned, 384605, E(E(G->self)->owner)->childrenSpawned + 1.0f);
		// WriteByte(MSG_BROADCAST, SVC_UPDATESTAT);
		qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteByte(MSG_BROADCAST, STAT_TOTALMONSTERS);
		qc::WriteByte(G->cVR_OffHand, G->IID_EMPATHY_SHIELDS_);
		// WriteLong (MSG_BROADCAST, total_monsters);
		qc::WriteLong(G->cVR_OffHand, G->total_monsters);
	}
	// };
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:391
void morph_wake2 ()
{
	QCPP_ENTERF(7668, 2);
	// void() morph_wake2 = [ $start02, morph_wake3 ] {};
	QCPP_STATE(2.0f, G->morph_wake3);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:392
void morph_wake3 ()
{
	QCPP_ENTERF(7669, 2);
	// void() morph_wake3 = [ $start03, morph_wake4 ] {};
	QCPP_STATE(3.0f, G->morph_wake4);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:393
void morph_wake4 ()
{
	QCPP_ENTERF(7670, 2);
	// void() morph_wake4 = [ $start04, morph_wake5 ] {};
	QCPP_STATE(4.0f, G->morph_wake5);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:394
void morph_wake5 ()
{
	QCPP_ENTERF(7671, 2);
	// void() morph_wake5 = [ $start05, morph_wake6 ] {};
	QCPP_STATE(5.0f, G->morph_wake6);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:395
void morph_wake6 ()
{
	QCPP_ENTERF(7672, 2);
	// void() morph_wake6 = [ $start06, morph_wake7 ] {};
	QCPP_STATE(6.0f, G->morph_wake7);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:396
void morph_wake7 ()
{
	QCPP_ENTERF(7673, 2);
	// void() morph_wake7 = [ $start07, morph_wake8 ] {};
	QCPP_STATE(7.0f, G->morph_wake8);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:397
void morph_wake8 ()
{
	QCPP_ENTERF(7674, 2);
	// void() morph_wake8 = [ $start08, morph_wake9 ] {};
	QCPP_STATE(8.0f, G->morph_wake9);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:398
void morph_wake9 ()
{
	QCPP_ENTERF(7675, 2);
	// void() morph_wake9 = [ $start09, morph_wake10 ] {};
	QCPP_STATE(9.0f, G->morph_wake10);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:399
void morph_wake10 ()
{
	QCPP_ENTERF(7676, 2);
	// void() morph_wake10 = [ $start10, morph_wake11 ] {};
	QCPP_STATE(10.0f, G->morph_wake11);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:400
void morph_wake11 ()
{
	QCPP_ENTERF(7677, 2);
	// void() morph_wake11 = [ $start11, morph_wake12 ] {};
	QCPP_STATE(11.0f, G->morph_wake12);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:401
void morph_wake12 ()
{
	QCPP_ENTERF(7678, 2);
	// void() morph_wake12 = [ $start12, morph_wake13 ] {};
	QCPP_STATE(12.0f, G->morph_wake13);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:402
void morph_wake13 ()
{
	QCPP_ENTERF(7679, 2);
	// void() morph_wake13 = [ $start13, morph_wake14 ] {};
	QCPP_STATE(13.0f, G->morph_wake14);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:403
void morph_wake14 ()
{
	QCPP_ENTERF(7680, 2);
	// void() morph_wake14 = [ $start14, morph_wake15 ] {};
	QCPP_STATE(14.0f, G->morph_wake15);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:404
void morph_wake15 ()
{
	QCPP_ENTERF(7681, 4);
	// void() morph_wake15 = [ $start15, morph_wake16 ]
	QCPP_STATE(15.0f, G->morph_wake16);
	// { self.skin = 1; };
	QSETF(G->self, fld::skin, 384644, 1.0f);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:406
void morph_wake16 ()
{
	QCPP_ENTERF(7682, 2);
	// void() morph_wake16 = [ $start16, morph_wake17 ] {};
	QCPP_STATE(16.0f, G->morph_wake17);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:407
void morph_wake17 ()
{
	QCPP_ENTERF(7683, 2);
	// void() morph_wake17 = [ $start17, morph_wake18 ] {};
	QCPP_STATE(17.0f, G->morph_wake18);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:408
void morph_wake18 ()
{
	QCPP_ENTERF(7684, 2);
	// void() morph_wake18 = [ $start18, morph_wake20 ] {};
	QCPP_STATE(18.0f, G->morph_wake20);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:411
void morph_wake20 ()
{
	QCPP_ENTERF(7685, 2);
	// void() morph_wake20 = [ $start20, morph_wake21 ] {};
	QCPP_STATE(20.0f, G->morph_wake21);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:412
void morph_wake21 ()
{
	QCPP_ENTERF(7686, 2);
	// void() morph_wake21 = [ $start21, morph_wake22 ] {};
	QCPP_STATE(21.0f, G->morph_wake22);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:413
void morph_wake22 ()
{
	QCPP_ENTERF(7687, 2);
	// void() morph_wake22 = [ $start22, morph_wake23 ] {};
	QCPP_STATE(22.0f, G->morph_wake23);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:414
void morph_wake23 ()
{
	QCPP_ENTERF(7688, 2);
	// void() morph_wake23 = [ $start23, morph_wake24 ] {};
	QCPP_STATE(23.0f, G->morph_wake24);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:415
void morph_wake24 ()
{
	QCPP_ENTERF(7689, 2);
	// void() morph_wake24 = [ $start24, morph_wake25 ] {};
	QCPP_STATE(24.0f, G->morph_wake25);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:416
void morph_wake25 ()
{
	QCPP_ENTERF(7690, 2);
	// void() morph_wake25 = [ $start25, morph_wake26 ] {};
	QCPP_STATE(25.0f, G->morph_wake26);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:417
void morph_wake26 ()
{
	QCPP_ENTERF(7691, 2);
	// void() morph_wake26 = [ $start26, morph_wake27 ] {};
	QCPP_STATE(26.0f, G->morph_wake27);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:418
void morph_wake27 ()
{
	QCPP_ENTERF(7692, 2);
	// void() morph_wake27 = [ $start27, morph_wake28 ] {};
	QCPP_STATE(27.0f, G->morph_wake28);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:419
void morph_wake28 ()
{
	QCPP_ENTERF(7693, 2);
	// void() morph_wake28 = [ $start28, morph_wake29 ] {};
	QCPP_STATE(28.0f, G->morph_wake29);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:420
void morph_wake29 ()
{
	QCPP_ENTERF(7694, 2);
	// void() morph_wake29 = [ $start29, morph_wake30 ] {};
	QCPP_STATE(29.0f, G->morph_wake30);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:421
void morph_wake30 ()
{
	QCPP_ENTERF(7695, 2);
	// void() morph_wake30 = [ $start30, morph_wake31 ] {};
	QCPP_STATE(30.0f, G->morph_wake31);
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:422
void morph_wake31 ()
{
	QCPP_ENTERF(7696, 11);
	// void() morph_wake31 = [ $start31, morph_stand1 ]
	QCPP_STATE(31.0f, G->morph_stand1);
	// self.solid = SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 384676, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.takedamage = DAMAGE_AIM;
	QSETF(G->self, fld::takedamage, 384678, G->VR_ATT_DAGGER_);
	// self.skin = self.skin - 1;
	QSETF(G->self, fld::skin, 384682, E(G->self)->skin - 1.0f);
	// if(self.owner)
	if (E(G->self)->owner)
	{
		// self.think = morph_run1;
		QSETI(G->self, fld::think, 384686, G->morph_run1);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 384689, G->time + 0.100000001f);
	}
	// };
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:435
void morph_setup (int theMorph)
{
	QCPP_ENTERF(7697, 16);
	// theMorph.solid = SOLID_SLIDEBOX;
	QSETF(theMorph, fld::solid, 384692, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// theMorph.movetype = MOVETYPE_STEP;
	QSETF(theMorph, fld::movetype, 384694, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// theMorph.takedamage = DAMAGE_NO;
	QSETF(theMorph, fld::takedamage, 384696, 0.0f);
	// theMorph.flags = theMorph.flags | FL_MONSTER;
	QSETF(theMorph, fld::flags, 384700, (float)((int)E(theMorph)->flags | (int)G->FL_MONSTER_));
	// theMorph.ideal_yaw = theMorph.angles * '0 1 0';
	QSETF(theMorph, fld::ideal_yaw, 384704, qdot(E(theMorph)->angles, glm::vec3(0.0f, 1.0f, 0.0f)));
	// if(!theMorph.yaw_speed)
	if (!QI(E(theMorph)->yaw_speed))
	{
		// theMorph.yaw_speed = 20;
		QSETF(theMorph, fld::yaw_speed, 384708, 20.0f);
	}
	// theMorph.view_ofs = '0 0 25';
	QSETV3(theMorph, fld::view_ofs, 384710, glm::vec3(0.0f, 0.0f, 25.0f));
	// theMorph.frame = $start01;
	QSETF(theMorph, fld::frame, 384712, 1.0f);
	// setmodel(theMorph, theMorph.model);
	QBUILTIN(qb::setmodel, theMorph, QF(E(theMorph)->model));
	// setsize(theMorph, VEC_HULL_MIN, VEC_HULL_MAX);
	QBUILTIN(qb::setsize, theMorph, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// theMorph.th_stand = morph_stand1;
	QSETI(theMorph, fld::th_stand, 384721, G->morph_stand1);
	// theMorph.th_walk = morph_walk1;
	QSETI(theMorph, fld::th_walk, 384723, G->morph_walk1);
	// theMorph.th_run = morph_run1;
	QSETI(theMorph, fld::th_run, 384725, G->morph_run1);
	// theMorph.th_missile = morph_fire1;
	QSETI(theMorph, fld::th_missile, 384727, G->morph_fire1);
	// theMorph.th_melee = morph_attack;
	QSETI(theMorph, fld::th_melee, 384729, G->morph_attack);
	// theMorph.th_pain = morph_pain;
	QSETI(theMorph, fld::th_pain, 384731, G->morph_pain);
	// theMorph.th_die = morph_die;
	QSETI(theMorph, fld::th_die, 384733, G->morph_die);
	// if(theMorph.owner)
	if (E(theMorph)->owner)
	{
		// theMorph.effects = 0;
		QSETF(theMorph, fld::effects, 384737, 0.0f);
		// theMorph.health = 200;
		QSETF(theMorph, fld::health, 384739, 200.0f);
		// theMorph.spawnflags = theMorph.owner.spawnflags;
		QSETF(theMorph, fld::spawnflags, 384743, E(E(theMorph)->owner)->spawnflags);
		// else
		// theMorph.effects = theMorph.effects | EF_DIMLIGHT;
	}
	else
	{
		QSETF(theMorph, fld::effects, 384748, (float)((int)E(theMorph)->effects | (int)G->FL_CLIENT_));
		// theMorph.health = 2000;
		QSETF(theMorph, fld::health, 384750, 2000.0f);
		// theMorph.skin = 2;
	}
	QSETF(theMorph, fld::skin, 384752, 2.0f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:476
void morph_wake ()
{
	QCPP_ENTERF(7698, 2);
	float t0;
	// if(isSpawnPointEmpty(self))
	t0 = qc::isSpawnPointEmpty(G->self) != 0.0f;
	if (QI(t0))
	{
		// morph_setup(self);
		qc::morph_setup(G->self);
		// self.think = morph_wake1;
		QSETI(G->self, fld::think, 384761, G->morph_wake1);
		// else
		// self.think = morph_wake;
	}
	else
	{
		QSETI(G->self, fld::think, 384764, G->morph_wake);
		// self.nextthink = time + 0.1;
	}
	QSETF(G->self, fld::nextthink, 384767, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:491
void morph_use ()
{
	QCPP_ENTERF(7699, 3);
	// if(self.delay)
	if (E(G->self)->delay != 0.0f)
	{
		// self.think = morph_wake;
		QSETI(G->self, fld::think, 384773, G->morph_wake);
		// self.nextthink = time + self.delay;
		QSETF(G->self, fld::nextthink, 384777, G->time + E(G->self)->delay);
		// };
		QCPP_LEAVE(); return;
	}
	// self.think = morph_wake;
	QSETI(G->self, fld::think, 384780, G->morph_wake);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 384783, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_morph.qc:507
void morph_teleport ()
{
	QCPP_ENTERF(7700, 2);
	int theDest, theChild;
	// if(self.owner)
	if (E(G->self)->owner)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.childrenSpawned > (1+skill))
	if (E(G->self)->childrenSpawned > (1.0f + G->skill))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// theDest = overlord_find_dest3();
	theDest = qc::overlord_find_dest3();
	// if(theDest == world)
	if (theDest == G->world)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// theChild = spawn();
	theChild = QBUILTINI(qb::spawn);
	// theChild.model = self.model;
	QSETI(theChild, fld::model, 384802, E(G->self)->model);
	// theChild.angles = theDest.mangle;
	QSETV3(theChild, fld::angles, 384805, E(theDest)->mangle);
	// theChild.owner = self;
	QSETI(theChild, fld::owner, 384807, G->self);
	// theChild.enemy = self.enemy;
	QSETI(theChild, fld::enemy, 384810, E(G->self)->enemy);
	// theChild.movetarget = self.movetarget;
	QSETI(theChild, fld::movetarget, 384813, E(G->self)->movetarget);
	// theChild.goalentity = self.goalentity;
	QSETI(theChild, fld::goalentity, 384816, E(G->self)->goalentity);
	// theChild.mangle = theDest.mangle;
	QSETV3(theChild, fld::mangle, 384819, E(theDest)->mangle);
	// theChild.classname = "monster_morph";
	QSETI(theChild, fld::classname, 384821, QSTR(53776, "monster_morph"));
	// morph_setup (theChild);
	qc::morph_setup(theChild);
	// setorigin(theChild, theDest.origin);
	QBUILTIN(qb::setorigin, theChild, E(theDest)->origin);
	// droptofloor();
	QBUILTIN(qb::droptofloor);
	// theChild.think = morph_wake1;
	QSETI(theChild, fld::think, 384829, G->morph_wake1);
	// theChild.nextthink = time + 0.3;
	QSETF(theChild, fld::nextthink, 384832, G->time + 0.300000012f);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED monster_morph (1 0 0) (-16 -16 -24) (16 16 32) Ambush Aztec Egyptian Greek
The morphing monster.

Select the look of the monster (Aztec,Greek,Egyptian).
If the monster has a targetname (triggered by something) he will rise up out of the floor when triggered.
*/
// rogue_morph.qc:545
void monster_morph ()
{
	QCPP_ENTERF(7701, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/laser.mdl", "progs/morph_az.mdl", "progs/morph_eg.mdl", "progs/morph_gr.mdl") && VR_Has4("sound/enforcer/enfire.wav", "s
	t0 = qc::VR_Has4(QSTR(55587, "progs/laser.mdl"), QSTR(62411, "progs/morph_az.mdl"), QSTR(56456, "progs/morph_eg.mdl"), QSTR(62412, "progs/morph_gr.mdl"));
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_Has4(QSTR(62413, "sound/enforcer/enfire.wav"), QSTR(62414, "sound/guard/death.wav"), QSTR(62415, "sound/guard/pain1.wav"), QSTR(62416, "sound/guard/see1.wav"));
	}
	t0 = qc::VR_Pack_RequireSpawn(float(t0 && F(OFS_RETURN)), QSTR(62305, "Rogue"));
	if (!QI(t0))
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
	// if(self.spawnflags & MORPH_AZTEC)        // Aztec
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// precache_model("progs/morph_az.mdl");
		QBUILTIN(qb::precache_model, QSTR(62411, "progs/morph_az.mdl"));
		// self.model = "progs/morph_az.mdl";
		QSETI(G->self, fld::model, 384865, QSTR(62411, "progs/morph_az.mdl"));
		// else if(self.spawnflags & MORPH_EGYPT)
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// precache_model("progs/morph_eg.mdl");
		QBUILTIN(qb::precache_model, QSTR(56456, "progs/morph_eg.mdl"));
		// self.model = "progs/morph_eg.mdl";
		QSETI(G->self, fld::model, 384874, QSTR(56456, "progs/morph_eg.mdl"));
		// else if(self.spawnflags & MORPH_GREEK)    // greek
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// precache_model("progs/morph_gr.mdl");
		QBUILTIN(qb::precache_model, QSTR(62412, "progs/morph_gr.mdl"));
		// self.model = "progs/morph_gr.mdl";
		QSETI(G->self, fld::model, 384883, QSTR(62412, "progs/morph_gr.mdl"));
		// else
		// objerror ("monster_morph: no skin selection!");
	}
	else
	{
		QBUILTIN(qb::objerror, QSTR(62417, "monster_morph: no skin selection!"));
		// precache_model2("progs/laser.mdl");
	}
	QBUILTIN(qb::precache_model2, QSTR(55587, "progs/laser.mdl"));
	// precache_sound2("enforcer/enfire.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55589, "enforcer/enfire.wav"));
	// precache_sound2("guard/death.wav");
	QBUILTIN(qb::precache_sound2, QSTR(62409, "guard/death.wav"));
	// precache_sound2("guard/pain1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(62408, "guard/pain1.wav"));
	// precache_sound2("guard/see1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(62410, "guard/see1.wav"));
	// monster_add_to_counter();
	qc::monster_add_to_counter();
	// if(self.targetname != NULLSTR)
	if (QI(QCPP_SNE(E(G->self)->targetname, I(616))))
	{
		// self.use = morph_use;
		QSETI(G->self, fld::use, 384902, G->morph_use);
		// };
		QCPP_LEAVE(); return;
	}
	// morph_wake ();
	qc::morph_wake();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void morph_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::morph_stand1 ();
	QCPP_DONEG();
}
void morph_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::morph_walk1 ();
	QCPP_DONEG();
}
void morph_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::morph_walk2 ();
	QCPP_DONEG();
}
void morph_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::morph_walk3 ();
	QCPP_DONEG();
}
void morph_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::morph_walk4 ();
	QCPP_DONEG();
}
void morph_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::morph_walk5 ();
	QCPP_DONEG();
}
void morph_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::morph_walk6 ();
	QCPP_DONEG();
}
void morph_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::morph_walk7 ();
	QCPP_DONEG();
}
void morph_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::morph_walk8 ();
	QCPP_DONEG();
}
void morph_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::morph_walk9 ();
	QCPP_DONEG();
}
void morph_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::morph_walk10 ();
	QCPP_DONEG();
}
void morph_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::morph_walk11 ();
	QCPP_DONEG();
}
void morph_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::morph_walk12 ();
	QCPP_DONEG();
}
void morph_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::morph_walk13 ();
	QCPP_DONEG();
}
void morph_run1 ()
{
	float *const qg = qcvm->globals;
	qc::morph_run1 ();
	QCPP_DONEG();
}
void morph_run2 ()
{
	float *const qg = qcvm->globals;
	qc::morph_run2 ();
	QCPP_DONEG();
}
void morph_run3 ()
{
	float *const qg = qcvm->globals;
	qc::morph_run3 ();
	QCPP_DONEG();
}
void morph_run4 ()
{
	float *const qg = qcvm->globals;
	qc::morph_run4 ();
	QCPP_DONEG();
}
void morph_run5 ()
{
	float *const qg = qcvm->globals;
	qc::morph_run5 ();
	QCPP_DONEG();
}
void morph_run6 ()
{
	float *const qg = qcvm->globals;
	qc::morph_run6 ();
	QCPP_DONEG();
}
void morph_run7 ()
{
	float *const qg = qcvm->globals;
	qc::morph_run7 ();
	QCPP_DONEG();
}
void morph_run8 ()
{
	float *const qg = qcvm->globals;
	qc::morph_run8 ();
	QCPP_DONEG();
}
void morph_run9 ()
{
	float *const qg = qcvm->globals;
	qc::morph_run9 ();
	QCPP_DONEG();
}
void morph_run10 ()
{
	float *const qg = qcvm->globals;
	qc::morph_run10 ();
	QCPP_DONEG();
}
void morph_run11 ()
{
	float *const qg = qcvm->globals;
	qc::morph_run11 ();
	QCPP_DONEG();
}
void morph_mface ()
{
	float *const qg = qcvm->globals;
	qc::morph_mface ();
	QCPP_DONEG();
}
void morph_stab2 ()
{
	float *const qg = qcvm->globals;
	qc::morph_stab2 ();
	QCPP_DONEG();
}
void morph_attack01 ()
{
	float *const qg = qcvm->globals;
	qc::morph_attack01 ();
	QCPP_DONEG();
}
void morph_attack02 ()
{
	float *const qg = qcvm->globals;
	qc::morph_attack02 ();
	QCPP_DONEG();
}
void morph_attack03 ()
{
	float *const qg = qcvm->globals;
	qc::morph_attack03 ();
	QCPP_DONEG();
}
void morph_attack04 ()
{
	float *const qg = qcvm->globals;
	qc::morph_attack04 ();
	QCPP_DONEG();
}
void morph_attack05 ()
{
	float *const qg = qcvm->globals;
	qc::morph_attack05 ();
	QCPP_DONEG();
}
void morph_attack06 ()
{
	float *const qg = qcvm->globals;
	qc::morph_attack06 ();
	QCPP_DONEG();
}
void morph_attack07 ()
{
	float *const qg = qcvm->globals;
	qc::morph_attack07 ();
	QCPP_DONEG();
}
void morph_attack08 ()
{
	float *const qg = qcvm->globals;
	qc::morph_attack08 ();
	QCPP_DONEG();
}
void morph_attack09 ()
{
	float *const qg = qcvm->globals;
	qc::morph_attack09 ();
	QCPP_DONEG();
}
void morph_attack10 ()
{
	float *const qg = qcvm->globals;
	qc::morph_attack10 ();
	QCPP_DONEG();
}
void morph_attack11 ()
{
	float *const qg = qcvm->globals;
	qc::morph_attack11 ();
	QCPP_DONEG();
}
void morph_attack12 ()
{
	float *const qg = qcvm->globals;
	qc::morph_attack12 ();
	QCPP_DONEG();
}
void morph_bigattack01 ()
{
	float *const qg = qcvm->globals;
	qc::morph_bigattack01 ();
	QCPP_DONEG();
}
void morph_bigattack02 ()
{
	float *const qg = qcvm->globals;
	qc::morph_bigattack02 ();
	QCPP_DONEG();
}
void morph_bigattack03 ()
{
	float *const qg = qcvm->globals;
	qc::morph_bigattack03 ();
	QCPP_DONEG();
}
void morph_bigattack04 ()
{
	float *const qg = qcvm->globals;
	qc::morph_bigattack04 ();
	QCPP_DONEG();
}
void morph_bigattack05 ()
{
	float *const qg = qcvm->globals;
	qc::morph_bigattack05 ();
	QCPP_DONEG();
}
void morph_bigattack06 ()
{
	float *const qg = qcvm->globals;
	qc::morph_bigattack06 ();
	QCPP_DONEG();
}
void morph_bigattack07 ()
{
	float *const qg = qcvm->globals;
	qc::morph_bigattack07 ();
	QCPP_DONEG();
}
void morph_bigattack08 ()
{
	float *const qg = qcvm->globals;
	qc::morph_bigattack08 ();
	QCPP_DONEG();
}
void morph_bigattack09 ()
{
	float *const qg = qcvm->globals;
	qc::morph_bigattack09 ();
	QCPP_DONEG();
}
void morph_bigattack10 ()
{
	float *const qg = qcvm->globals;
	qc::morph_bigattack10 ();
	QCPP_DONEG();
}
void morph_bigattack11 ()
{
	float *const qg = qcvm->globals;
	qc::morph_bigattack11 ();
	QCPP_DONEG();
}
void morph_bigattack12 ()
{
	float *const qg = qcvm->globals;
	qc::morph_bigattack12 ();
	QCPP_DONEG();
}
void morph_bigattack13 ()
{
	float *const qg = qcvm->globals;
	qc::morph_bigattack13 ();
	QCPP_DONEG();
}
void morph_bigattack14 ()
{
	float *const qg = qcvm->globals;
	qc::morph_bigattack14 ();
	QCPP_DONEG();
}
void morph_bigattack15 ()
{
	float *const qg = qcvm->globals;
	qc::morph_bigattack15 ();
	QCPP_DONEG();
}
void morph_bigattack16 ()
{
	float *const qg = qcvm->globals;
	qc::morph_bigattack16 ();
	QCPP_DONEG();
}
void morph_bigattack17 ()
{
	float *const qg = qcvm->globals;
	qc::morph_bigattack17 ();
	QCPP_DONEG();
}
void morph_smack ()
{
	float *const qg = qcvm->globals;
	qc::morph_smack ();
	QCPP_DONEG();
}
void morph_knockback01 ()
{
	float *const qg = qcvm->globals;
	qc::morph_knockback01 ();
	QCPP_DONEG();
}
void morph_knockback02 ()
{
	float *const qg = qcvm->globals;
	qc::morph_knockback02 ();
	QCPP_DONEG();
}
void morph_knockback03 ()
{
	float *const qg = qcvm->globals;
	qc::morph_knockback03 ();
	QCPP_DONEG();
}
void morph_knockback04 ()
{
	float *const qg = qcvm->globals;
	qc::morph_knockback04 ();
	QCPP_DONEG();
}
void morph_knockback05 ()
{
	float *const qg = qcvm->globals;
	qc::morph_knockback05 ();
	QCPP_DONEG();
}
void morph_knockback06 ()
{
	float *const qg = qcvm->globals;
	qc::morph_knockback06 ();
	QCPP_DONEG();
}
void morph_knockback07 ()
{
	float *const qg = qcvm->globals;
	qc::morph_knockback07 ();
	QCPP_DONEG();
}
void morph_knockback08 ()
{
	float *const qg = qcvm->globals;
	qc::morph_knockback08 ();
	QCPP_DONEG();
}
void morph_knockback09 ()
{
	float *const qg = qcvm->globals;
	qc::morph_knockback09 ();
	QCPP_DONEG();
}
void morph_knockback10 ()
{
	float *const qg = qcvm->globals;
	qc::morph_knockback10 ();
	QCPP_DONEG();
}
void morph_knockback11 ()
{
	float *const qg = qcvm->globals;
	qc::morph_knockback11 ();
	QCPP_DONEG();
}
void morph_knockback12 ()
{
	float *const qg = qcvm->globals;
	qc::morph_knockback12 ();
	QCPP_DONEG();
}
void morph_attack ()
{
	float *const qg = qcvm->globals;
	qc::morph_attack ();
	QCPP_DONEG();
}
void morph_fire ()
{
	float *const qg = qcvm->globals;
	qc::morph_fire ();
	QCPP_DONEG();
}
void morph_fire1 ()
{
	float *const qg = qcvm->globals;
	qc::morph_fire1 ();
	QCPP_DONEG();
}
void morph_fire2 ()
{
	float *const qg = qcvm->globals;
	qc::morph_fire2 ();
	QCPP_DONEG();
}
void morph_fire3 ()
{
	float *const qg = qcvm->globals;
	qc::morph_fire3 ();
	QCPP_DONEG();
}
void morph_fire4 ()
{
	float *const qg = qcvm->globals;
	qc::morph_fire4 ();
	QCPP_DONEG();
}
void morph_fire5 ()
{
	float *const qg = qcvm->globals;
	qc::morph_fire5 ();
	QCPP_DONEG();
}
void morph_fire6 ()
{
	float *const qg = qcvm->globals;
	qc::morph_fire6 ();
	QCPP_DONEG();
}
void morph_fire7 ()
{
	float *const qg = qcvm->globals;
	qc::morph_fire7 ();
	QCPP_DONEG();
}
void morph_fire8 ()
{
	float *const qg = qcvm->globals;
	qc::morph_fire8 ();
	QCPP_DONEG();
}
void morph_fire9 ()
{
	float *const qg = qcvm->globals;
	qc::morph_fire9 ();
	QCPP_DONEG();
}
void morph_painA1 ()
{
	float *const qg = qcvm->globals;
	qc::morph_painA1 ();
	QCPP_DONEG();
}
void morph_painA2 ()
{
	float *const qg = qcvm->globals;
	qc::morph_painA2 ();
	QCPP_DONEG();
}
void morph_painA3 ()
{
	float *const qg = qcvm->globals;
	qc::morph_painA3 ();
	QCPP_DONEG();
}
void morph_painA4 ()
{
	float *const qg = qcvm->globals;
	qc::morph_painA4 ();
	QCPP_DONEG();
}
void morph_painA5 ()
{
	float *const qg = qcvm->globals;
	qc::morph_painA5 ();
	QCPP_DONEG();
}
void morph_painA6 ()
{
	float *const qg = qcvm->globals;
	qc::morph_painA6 ();
	QCPP_DONEG();
}
void morph_painA7 ()
{
	float *const qg = qcvm->globals;
	qc::morph_painA7 ();
	QCPP_DONEG();
}
void morph_painA8 ()
{
	float *const qg = qcvm->globals;
	qc::morph_painA8 ();
	QCPP_DONEG();
}
void morph_painA9 ()
{
	float *const qg = qcvm->globals;
	qc::morph_painA9 ();
	QCPP_DONEG();
}
void morph_painA10 ()
{
	float *const qg = qcvm->globals;
	qc::morph_painA10 ();
	QCPP_DONEG();
}
void morph_painB1 ()
{
	float *const qg = qcvm->globals;
	qc::morph_painB1 ();
	QCPP_DONEG();
}
void morph_painB2 ()
{
	float *const qg = qcvm->globals;
	qc::morph_painB2 ();
	QCPP_DONEG();
}
void morph_painB3 ()
{
	float *const qg = qcvm->globals;
	qc::morph_painB3 ();
	QCPP_DONEG();
}
void morph_painB4 ()
{
	float *const qg = qcvm->globals;
	qc::morph_painB4 ();
	QCPP_DONEG();
}
void morph_painB5 ()
{
	float *const qg = qcvm->globals;
	qc::morph_painB5 ();
	QCPP_DONEG();
}
void morph_painB6 ()
{
	float *const qg = qcvm->globals;
	qc::morph_painB6 ();
	QCPP_DONEG();
}
void morph_painB7 ()
{
	float *const qg = qcvm->globals;
	qc::morph_painB7 ();
	QCPP_DONEG();
}
void morph_pain ()
{
	float *const qg = qcvm->globals;
	qc::morph_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void morph_die1 ()
{
	float *const qg = qcvm->globals;
	qc::morph_die1 ();
	QCPP_DONEG();
}
void morph_die2 ()
{
	float *const qg = qcvm->globals;
	qc::morph_die2 ();
	QCPP_DONEG();
}
void morph_die3 ()
{
	float *const qg = qcvm->globals;
	qc::morph_die3 ();
	QCPP_DONEG();
}
void morph_die4 ()
{
	float *const qg = qcvm->globals;
	qc::morph_die4 ();
	QCPP_DONEG();
}
void morph_die5 ()
{
	float *const qg = qcvm->globals;
	qc::morph_die5 ();
	QCPP_DONEG();
}
void morph_die6 ()
{
	float *const qg = qcvm->globals;
	qc::morph_die6 ();
	QCPP_DONEG();
}
void morph_die7 ()
{
	float *const qg = qcvm->globals;
	qc::morph_die7 ();
	QCPP_DONEG();
}
void morph_die8 ()
{
	float *const qg = qcvm->globals;
	qc::morph_die8 ();
	QCPP_DONEG();
}
void morph_die9 ()
{
	float *const qg = qcvm->globals;
	qc::morph_die9 ();
	QCPP_DONEG();
}
void morph_die10 ()
{
	float *const qg = qcvm->globals;
	qc::morph_die10 ();
	QCPP_DONEG();
}
void morph_die11 ()
{
	float *const qg = qcvm->globals;
	qc::morph_die11 ();
	QCPP_DONEG();
}
void morph_die12 ()
{
	float *const qg = qcvm->globals;
	qc::morph_die12 ();
	QCPP_DONEG();
}
void morph_die13 ()
{
	float *const qg = qcvm->globals;
	qc::morph_die13 ();
	QCPP_DONEG();
}
void morph_die14 ()
{
	float *const qg = qcvm->globals;
	qc::morph_die14 ();
	QCPP_DONEG();
}
void morph_die15 ()
{
	float *const qg = qcvm->globals;
	qc::morph_die15 ();
	QCPP_DONEG();
}
void morph_die16 ()
{
	float *const qg = qcvm->globals;
	qc::morph_die16 ();
	QCPP_DONEG();
}
void morph_die17 ()
{
	float *const qg = qcvm->globals;
	qc::morph_die17 ();
	QCPP_DONEG();
}
void morph_die18 ()
{
	float *const qg = qcvm->globals;
	qc::morph_die18 ();
	QCPP_DONEG();
}
void morph_die19 ()
{
	float *const qg = qcvm->globals;
	qc::morph_die19 ();
	QCPP_DONEG();
}
void morph_die20 ()
{
	float *const qg = qcvm->globals;
	qc::morph_die20 ();
	QCPP_DONEG();
}
void morph_die21 ()
{
	float *const qg = qcvm->globals;
	qc::morph_die21 ();
	QCPP_DONEG();
}
void morph_die ()
{
	float *const qg = qcvm->globals;
	qc::morph_die ();
	QCPP_DONEG();
}
void morph_wake1 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake1 ();
	QCPP_DONEG();
}
void morph_wake2 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake2 ();
	QCPP_DONEG();
}
void morph_wake3 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake3 ();
	QCPP_DONEG();
}
void morph_wake4 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake4 ();
	QCPP_DONEG();
}
void morph_wake5 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake5 ();
	QCPP_DONEG();
}
void morph_wake6 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake6 ();
	QCPP_DONEG();
}
void morph_wake7 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake7 ();
	QCPP_DONEG();
}
void morph_wake8 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake8 ();
	QCPP_DONEG();
}
void morph_wake9 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake9 ();
	QCPP_DONEG();
}
void morph_wake10 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake10 ();
	QCPP_DONEG();
}
void morph_wake11 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake11 ();
	QCPP_DONEG();
}
void morph_wake12 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake12 ();
	QCPP_DONEG();
}
void morph_wake13 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake13 ();
	QCPP_DONEG();
}
void morph_wake14 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake14 ();
	QCPP_DONEG();
}
void morph_wake15 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake15 ();
	QCPP_DONEG();
}
void morph_wake16 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake16 ();
	QCPP_DONEG();
}
void morph_wake17 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake17 ();
	QCPP_DONEG();
}
void morph_wake18 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake18 ();
	QCPP_DONEG();
}
void morph_wake20 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake20 ();
	QCPP_DONEG();
}
void morph_wake21 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake21 ();
	QCPP_DONEG();
}
void morph_wake22 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake22 ();
	QCPP_DONEG();
}
void morph_wake23 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake23 ();
	QCPP_DONEG();
}
void morph_wake24 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake24 ();
	QCPP_DONEG();
}
void morph_wake25 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake25 ();
	QCPP_DONEG();
}
void morph_wake26 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake26 ();
	QCPP_DONEG();
}
void morph_wake27 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake27 ();
	QCPP_DONEG();
}
void morph_wake28 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake28 ();
	QCPP_DONEG();
}
void morph_wake29 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake29 ();
	QCPP_DONEG();
}
void morph_wake30 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake30 ();
	QCPP_DONEG();
}
void morph_wake31 ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake31 ();
	QCPP_DONEG();
}
void morph_setup ()
{
	float *const qg = qcvm->globals;
	qc::morph_setup (I(OFS_PARM0));
	QCPP_DONEG();
}
void morph_wake ()
{
	float *const qg = qcvm->globals;
	qc::morph_wake ();
	QCPP_DONEG();
}
void morph_use ()
{
	float *const qg = qcvm->globals;
	qc::morph_use ();
	QCPP_DONEG();
}
void morph_teleport ()
{
	float *const qg = qcvm->globals;
	qc::morph_teleport ();
	QCPP_DONEG();
}
void monster_morph ()
{
	float *const qg = qcvm->globals;
	qc::monster_morph ();
	QCPP_DONEG();
}
} // namespace qct
