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
#include "gview/rogue_morph.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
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
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int morph_stand1 = 7547;
constexpr int morph_walk1 = 7548;
constexpr int morph_walk2 = 7549;
constexpr int morph_walk3 = 7550;
constexpr int morph_walk4 = 7551;
constexpr int morph_walk5 = 7552;
constexpr int morph_walk6 = 7553;
constexpr int morph_walk7 = 7554;
constexpr int morph_walk8 = 7555;
constexpr int morph_walk9 = 7556;
constexpr int morph_walk10 = 7557;
constexpr int morph_walk11 = 7558;
constexpr int morph_walk12 = 7559;
constexpr int morph_walk13 = 7560;
constexpr int morph_run1 = 7561;
constexpr int morph_run2 = 7562;
constexpr int morph_run3 = 7563;
constexpr int morph_run4 = 7564;
constexpr int morph_run5 = 7565;
constexpr int morph_run6 = 7566;
constexpr int morph_run7 = 7567;
constexpr int morph_run8 = 7568;
constexpr int morph_run9 = 7569;
constexpr int morph_run10 = 7570;
constexpr int morph_run11 = 7571;
constexpr int morph_mface = 7572;
constexpr int morph_stab2 = 7573;
constexpr int morph_attack01 = 7574;
constexpr int morph_attack02 = 7575;
constexpr int morph_attack03 = 7576;
constexpr int morph_attack04 = 7577;
constexpr int morph_attack05 = 7578;
constexpr int morph_attack06 = 7579;
constexpr int morph_attack07 = 7580;
constexpr int morph_attack08 = 7581;
constexpr int morph_attack09 = 7582;
constexpr int morph_attack10 = 7583;
constexpr int morph_attack11 = 7584;
constexpr int morph_attack12 = 7585;
constexpr int morph_bigattack01 = 7586;
constexpr int morph_bigattack02 = 7587;
constexpr int morph_bigattack03 = 7588;
constexpr int morph_bigattack04 = 7589;
constexpr int morph_bigattack05 = 7590;
constexpr int morph_bigattack06 = 7591;
constexpr int morph_bigattack07 = 7592;
constexpr int morph_bigattack08 = 7593;
constexpr int morph_bigattack09 = 7594;
constexpr int morph_bigattack10 = 7595;
constexpr int morph_bigattack11 = 7596;
constexpr int morph_bigattack12 = 7597;
constexpr int morph_bigattack13 = 7598;
constexpr int morph_bigattack14 = 7599;
constexpr int morph_bigattack15 = 7600;
constexpr int morph_bigattack16 = 7601;
constexpr int morph_bigattack17 = 7602;
constexpr int morph_smack = 7603;
constexpr int morph_knockback01 = 7604;
constexpr int morph_knockback02 = 7605;
constexpr int morph_knockback03 = 7606;
constexpr int morph_knockback04 = 7607;
constexpr int morph_knockback05 = 7608;
constexpr int morph_knockback06 = 7609;
constexpr int morph_knockback07 = 7610;
constexpr int morph_knockback08 = 7611;
constexpr int morph_knockback09 = 7612;
constexpr int morph_knockback10 = 7613;
constexpr int morph_knockback11 = 7614;
constexpr int morph_knockback12 = 7615;
constexpr int morph_attack = 7616;
constexpr int morph_fire = 7617;
constexpr int morph_fire1 = 7618;
constexpr int morph_fire2 = 7619;
constexpr int morph_fire3 = 7620;
constexpr int morph_fire4 = 7621;
constexpr int morph_fire5 = 7622;
constexpr int morph_fire6 = 7623;
constexpr int morph_fire7 = 7624;
constexpr int morph_fire8 = 7625;
constexpr int morph_fire9 = 7626;
constexpr int morph_painA1 = 7627;
constexpr int morph_painA2 = 7628;
constexpr int morph_painA3 = 7629;
constexpr int morph_painA4 = 7630;
constexpr int morph_painA5 = 7631;
constexpr int morph_painA6 = 7632;
constexpr int morph_painA7 = 7633;
constexpr int morph_painA8 = 7634;
constexpr int morph_painA9 = 7635;
constexpr int morph_painA10 = 7636;
constexpr int morph_painB1 = 7637;
constexpr int morph_painB2 = 7638;
constexpr int morph_painB3 = 7639;
constexpr int morph_painB4 = 7640;
constexpr int morph_painB5 = 7641;
constexpr int morph_painB6 = 7642;
constexpr int morph_painB7 = 7643;
constexpr int morph_pain = 7644;
constexpr int morph_die1 = 7645;
constexpr int morph_die2 = 7646;
constexpr int morph_die3 = 7647;
constexpr int morph_die4 = 7648;
constexpr int morph_die5 = 7649;
constexpr int morph_die6 = 7650;
constexpr int morph_die7 = 7651;
constexpr int morph_die8 = 7652;
constexpr int morph_die9 = 7653;
constexpr int morph_die10 = 7654;
constexpr int morph_die11 = 7655;
constexpr int morph_die12 = 7656;
constexpr int morph_die13 = 7657;
constexpr int morph_die14 = 7658;
constexpr int morph_die15 = 7659;
constexpr int morph_die16 = 7660;
constexpr int morph_die17 = 7661;
constexpr int morph_die18 = 7662;
constexpr int morph_die19 = 7663;
constexpr int morph_die20 = 7664;
constexpr int morph_die21 = 7665;
constexpr int morph_die = 7666;
constexpr int morph_wake1 = 7667;
constexpr int morph_wake2 = 7668;
constexpr int morph_wake3 = 7669;
constexpr int morph_wake4 = 7670;
constexpr int morph_wake5 = 7671;
constexpr int morph_wake6 = 7672;
constexpr int morph_wake7 = 7673;
constexpr int morph_wake8 = 7674;
constexpr int morph_wake9 = 7675;
constexpr int morph_wake10 = 7676;
constexpr int morph_wake11 = 7677;
constexpr int morph_wake12 = 7678;
constexpr int morph_wake13 = 7679;
constexpr int morph_wake14 = 7680;
constexpr int morph_wake15 = 7681;
constexpr int morph_wake16 = 7682;
constexpr int morph_wake17 = 7683;
constexpr int morph_wake18 = 7684;
constexpr int morph_wake20 = 7685;
constexpr int morph_wake21 = 7686;
constexpr int morph_wake22 = 7687;
constexpr int morph_wake23 = 7688;
constexpr int morph_wake24 = 7689;
constexpr int morph_wake25 = 7690;
constexpr int morph_wake26 = 7691;
constexpr int morph_wake27 = 7692;
constexpr int morph_wake28 = 7693;
constexpr int morph_wake29 = 7694;
constexpr int morph_wake30 = 7695;
constexpr int morph_wake31 = 7696;
constexpr int morph_setup = 7697;
constexpr int morph_wake = 7698;
constexpr int morph_use = 7699;
constexpr int morph_teleport = 7700;
constexpr int monster_morph = 7701;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// rogue_morph.qc:56
void morph_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_stand1, 2);
	// void() morph_stand1 = [ $mfstand1, morph_stand1 ] { ai_stand(); };
	QCPP_STATE(0.0f, G->morph_stand1);
	QCPP_CALL(383999, 0, qct::ai_stand);
}

// rogue_morph.qc:65
void morph_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_walk1, 3);
	// void() morph_walk1  = [ $mfwlk01, morph_walk2  ] {ai_walk(3);};
	QCPP_STATE(43.0f, G->morph_walk2);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(384003, 1, qct::ai_walk);
}

// rogue_morph.qc:66
void morph_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_walk2, 3);
	// void() morph_walk2  = [ $mfwlk02, morph_walk3  ] {ai_walk(2);};
	QCPP_STATE(44.0f, G->morph_walk3);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(384007, 1, qct::ai_walk);
}

// rogue_morph.qc:67
void morph_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_walk3, 3);
	// void() morph_walk3  = [ $mfwlk03, morph_walk4  ] {ai_walk(4);};
	QCPP_STATE(45.0f, G->morph_walk4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(384011, 1, qct::ai_walk);
}

// rogue_morph.qc:68
void morph_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_walk4, 3);
	// void() morph_walk4  = [ $mfwlk04, morph_walk5  ] {ai_walk(5);};
	QCPP_STATE(46.0f, G->morph_walk5);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(384015, 1, qct::ai_walk);
}

// rogue_morph.qc:69
void morph_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_walk5, 3);
	// void() morph_walk5  = [ $mfwlk05, morph_walk6  ] {ai_walk(5);};
	QCPP_STATE(47.0f, G->morph_walk6);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(384019, 1, qct::ai_walk);
}

// rogue_morph.qc:70
void morph_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_walk6, 3);
	// void() morph_walk6  = [ $mfwlk06, morph_walk7  ] {ai_walk(4);};
	QCPP_STATE(48.0f, G->morph_walk7);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(384023, 1, qct::ai_walk);
}

// rogue_morph.qc:72
void morph_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_walk7, 3);
	// void() morph_walk7  = [ $mfwlk07, morph_walk8  ] {ai_walk(2);};
	QCPP_STATE(49.0f, G->morph_walk8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(384027, 1, qct::ai_walk);
}

// rogue_morph.qc:74
void morph_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_walk8, 3);
	// void() morph_walk8  = [ $mfwlk08, morph_walk9  ] {ai_walk(3);};
	QCPP_STATE(50.0f, G->morph_walk9);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(384031, 1, qct::ai_walk);
}

// rogue_morph.qc:75
void morph_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_walk9, 3);
	// void() morph_walk9  = [ $mfwlk09, morph_walk10 ] {ai_walk(4);};
	QCPP_STATE(51.0f, G->morph_walk10);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(384035, 1, qct::ai_walk);
}

// rogue_morph.qc:76
void morph_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_walk10, 3);
	// void() morph_walk10 = [ $mfwlk10, morph_walk11 ] {ai_walk(5);};
	QCPP_STATE(52.0f, G->morph_walk11);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(384039, 1, qct::ai_walk);
}

// rogue_morph.qc:77
void morph_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_walk11, 3);
	// void() morph_walk11 = [ $mfwlk11, morph_walk12 ] {ai_walk(5);};
	QCPP_STATE(53.0f, G->morph_walk12);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(384043, 1, qct::ai_walk);
}

// rogue_morph.qc:78
void morph_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_walk12, 3);
	// void() morph_walk12 = [ $mfwlk12, morph_walk13 ] {ai_walk(4);};
	QCPP_STATE(54.0f, G->morph_walk13);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(384047, 1, qct::ai_walk);
}

// rogue_morph.qc:79
void morph_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_walk13, 3);
	// void() morph_walk13 = [ $mfwlk13, morph_walk1  ] {ai_walk(3);};
	QCPP_STATE(55.0f, G->morph_walk1);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(384051, 1, qct::ai_walk);
}

// rogue_morph.qc:85
void morph_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_run1, 3);
	// void() morph_run1 = [ $mfrun01, morph_run2 ] { ai_run(7);};
	QCPP_STATE(32.0f, G->morph_run2);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(384055, 1, qct::ai_run);
}

// rogue_morph.qc:87
void morph_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_run2, 3);
	// void() morph_run2 = [ $mfrun02, morph_run3 ] { ai_run(11);};
	QCPP_STATE(33.0f, G->morph_run3);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(384059, 1, qct::ai_run);
}

// rogue_morph.qc:88
void morph_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_run3, 3);
	// void() morph_run3 = [ $mfrun03, morph_run4 ] { ai_run(16);};
	QCPP_STATE(34.0f, G->morph_run4);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(384063, 1, qct::ai_run);
}

// rogue_morph.qc:89
void morph_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_run4, 3);
	// void() morph_run4 = [ $mfrun04, morph_run5 ] { ai_run(16);};
	QCPP_STATE(35.0f, G->morph_run5);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(384067, 1, qct::ai_run);
}

// rogue_morph.qc:91
void morph_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_run5, 3);
	// void() morph_run5 = [ $mfrun05, morph_run6 ] { ai_run(11);};
	QCPP_STATE(36.0f, G->morph_run6);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(384071, 1, qct::ai_run);
}

// rogue_morph.qc:92
void morph_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_run6, 3);
	// void() morph_run6 = [ $mfrun06, morph_run7 ] { ai_run(7);};
	QCPP_STATE(37.0f, G->morph_run7);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(384075, 1, qct::ai_run);
}

// rogue_morph.qc:94
void morph_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_run7, 3);
	// void() morph_run7 = [ $mfrun07, morph_run8 ] { ai_run(11);};
	QCPP_STATE(38.0f, G->morph_run8);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(384079, 1, qct::ai_run);
}

// rogue_morph.qc:95
void morph_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_run8, 3);
	// void() morph_run8 = [ $mfrun08, morph_run9 ] { ai_run(15);};
	QCPP_STATE(39.0f, G->morph_run9);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(384083, 1, qct::ai_run);
}

// rogue_morph.qc:97
void morph_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_run9, 3);
	// void() morph_run9 = [ $mfrun09, morph_run10 ] {ai_run(19);};
	QCPP_STATE(40.0f, G->morph_run10);
	F(OFS_PARM0) = 19.0f;
	QCPP_CALL(384087, 1, qct::ai_run);
}

// rogue_morph.qc:98
void morph_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_run10, 3);
	// void() morph_run10 =[ $mfrun10, morph_run11 ] {ai_run(15);};
	QCPP_STATE(41.0f, G->morph_run11);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(384091, 1, qct::ai_run);
}

// rogue_morph.qc:99
void morph_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_run11, 3);
	// void() morph_run11 =[ $mfrun11, morph_run1 ] { ai_run(11);};
	QCPP_STATE(42.0f, G->morph_run1);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(384095, 1, qct::ai_run);
}

// rogue_morph.qc:108
void morph_mface ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_mface, 3);
	const Ent self = game::self ();
	// self.vr_melee_time = time;
	self.set (&qfields::vr_melee_time, G->time);
	// VR_MeleeArc_Face();
	qc::VR_MeleeArc_Face();
	// };
}

// rogue_morph.qc:114
void morph_stab2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_stab2, 2);
	float dist, attackDamage;
	int t0;
	glm::vec3 org, dir, v0;
	// if(!self.enemy)
	if (!E(G->self)->enemy)
	{
		// return;
		return;
	}
	// if(!CanDamage(self.enemy, self))
	t0 = QI(qc::CanDamage(QI(E(G->self)->enemy.bits ()), G->self.ofs ()));
	if (!t0)
	{
		// return;
		return;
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
			return;
		}
		// sound(self, CHAN_WEAPON, "enforcer/enfstop.wav", 1, ATTN_STATIC);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(55590, "enforcer/enfstop.wav"), 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// attackDamage = (random() * 10) + 20;
		t0 = QI(qbi::random() * 10.0f);
		attackDamage = QF(t0) + 20.0f;
		// T_Damage(self.enemy, self, self, attackDamage);
		qc::T_Damage(QI(E(G->self)->enemy.bits ()), G->self.ofs (), G->self.ofs (), attackDamage);
		// SpawnBlood (self.enemy.origin, v_forward * 150, 14);
		qc::SpawnBlood(E(E(G->self)->enemy)->origin, G->v_forward * 150.0f, 14.0f);
		// };
		return;
	}
	// self.effects = self.effects | EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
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
		return;
	}
	// LaunchLaser(org, (dir + v_right * 0.10));
	qc::LaunchLaser(org, dir + (G->v_right * 0.100000001f));
	// LaunchLaser(org, (dir - v_right * 0.10));
	qc::LaunchLaser(org, dir - (G->v_right * 0.100000001f));
	// };
}

// rogue_morph.qc:162
void morph_attack01 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_attack01, 2);
	// void() morph_attack01 = [ $mfatb01, morph_attack02 ] {morph_mface();};
	QCPP_STATE(65.0f, G->morph_attack02);
	QCPP_CALL(384196, 0, qct::morph_mface);
}

// rogue_morph.qc:163
void morph_attack02 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_attack02, 2);
	// void() morph_attack02 = [ $mfatb02, morph_attack03 ] {morph_mface();};
	QCPP_STATE(66.0f, G->morph_attack03);
	QCPP_CALL(384199, 0, qct::morph_mface);
}

// rogue_morph.qc:164
void morph_attack03 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_attack03, 2);
	// void() morph_attack03 = [ $mfatb03, morph_attack04 ] {morph_mface();};
	QCPP_STATE(67.0f, G->morph_attack04);
	QCPP_CALL(384202, 0, qct::morph_mface);
}

// rogue_morph.qc:165
void morph_attack04 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_attack04, 2);
	// void() morph_attack04 = [ $mfatb04, morph_attack05 ] {morph_mface();};
	QCPP_STATE(68.0f, G->morph_attack05);
	QCPP_CALL(384205, 0, qct::morph_mface);
}

// rogue_morph.qc:166
void morph_attack05 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_attack05, 2);
	// void() morph_attack05 = [ $mfatb05, morph_attack06 ] {morph_mface();};
	QCPP_STATE(69.0f, G->morph_attack06);
	QCPP_CALL(384208, 0, qct::morph_mface);
}

// rogue_morph.qc:167
void morph_attack06 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_attack06, 2);
	// void() morph_attack06 = [ $mfatb06, morph_attack07 ] {morph_mface();};
	QCPP_STATE(70.0f, G->morph_attack07);
	QCPP_CALL(384211, 0, qct::morph_mface);
}

// rogue_morph.qc:168
void morph_attack07 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_attack07, 2);
	// void() morph_attack07 = [ $mfatb07, morph_attack08 ] {morph_stab2();};
	QCPP_STATE(71.0f, G->morph_attack08);
	QCPP_CALL(384214, 0, qct::morph_stab2);
}

// rogue_morph.qc:169
void morph_attack08 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_attack08, 2);
	// void() morph_attack08 = [ $mfatb08, morph_attack09 ] {morph_mface();};
	QCPP_STATE(72.0f, G->morph_attack09);
	QCPP_CALL(384217, 0, qct::morph_mface);
}

// rogue_morph.qc:170
void morph_attack09 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_attack09, 2);
	// void() morph_attack09 = [ $mfatb09, morph_attack10 ] {morph_mface();};
	QCPP_STATE(73.0f, G->morph_attack10);
	QCPP_CALL(384220, 0, qct::morph_mface);
}

// rogue_morph.qc:171
void morph_attack10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_attack10, 2);
	// void() morph_attack10 = [ $mfatb10, morph_attack11 ] {morph_mface();};
	QCPP_STATE(74.0f, G->morph_attack11);
	QCPP_CALL(384223, 0, qct::morph_mface);
}

// rogue_morph.qc:172
void morph_attack11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_attack11, 2);
	// void() morph_attack11 = [ $mfatb11, morph_attack12 ] {morph_mface();};
	QCPP_STATE(75.0f, G->morph_attack12);
	QCPP_CALL(384226, 0, qct::morph_mface);
}

// rogue_morph.qc:173
void morph_attack12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_attack12, 2);
	// void() morph_attack12 = [ $mfatb01, morph_run1     ] {morph_mface();};
	QCPP_STATE(65.0f, G->morph_run1);
	QCPP_CALL(384229, 0, qct::morph_mface);
}

// rogue_morph.qc:175
void morph_bigattack01 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack01, 2);
	// void() morph_bigattack01 = [ $mfatc01, morph_bigattack02 ] { morph_mface(); };
	QCPP_STATE(76.0f, G->morph_bigattack02);
	QCPP_CALL(384232, 0, qct::morph_mface);
}

// rogue_morph.qc:176
void morph_bigattack02 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack02, 2);
	// void() morph_bigattack02 = [ $mfatc02, morph_bigattack03 ] { morph_mface(); };
	QCPP_STATE(77.0f, G->morph_bigattack03);
	QCPP_CALL(384235, 0, qct::morph_mface);
}

// rogue_morph.qc:177
void morph_bigattack03 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack03, 2);
	// void() morph_bigattack03 = [ $mfatc03, morph_bigattack04 ] { morph_mface(); };
	QCPP_STATE(78.0f, G->morph_bigattack04);
	QCPP_CALL(384238, 0, qct::morph_mface);
}

// rogue_morph.qc:178
void morph_bigattack04 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack04, 2);
	// void() morph_bigattack04 = [ $mfatc04, morph_bigattack05 ] { morph_mface(); };
	QCPP_STATE(79.0f, G->morph_bigattack05);
	QCPP_CALL(384241, 0, qct::morph_mface);
}

// rogue_morph.qc:179
void morph_bigattack05 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack05, 2);
	// void() morph_bigattack05 = [ $mfatc05, morph_bigattack06 ] { morph_mface(); };
	QCPP_STATE(80.0f, G->morph_bigattack06);
	QCPP_CALL(384244, 0, qct::morph_mface);
}

// rogue_morph.qc:180
void morph_bigattack06 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack06, 2);
	// void() morph_bigattack06 = [ $mfatc06, morph_bigattack07 ] { morph_mface(); };
	QCPP_STATE(81.0f, G->morph_bigattack07);
	QCPP_CALL(384247, 0, qct::morph_mface);
}

// rogue_morph.qc:181
void morph_bigattack07 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack07, 2);
	// void() morph_bigattack07 = [ $mfatc07, morph_bigattack08 ] { morph_mface(); };
	QCPP_STATE(82.0f, G->morph_bigattack08);
	QCPP_CALL(384250, 0, qct::morph_mface);
}

// rogue_morph.qc:182
void morph_bigattack08 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack08, 2);
	// void() morph_bigattack08 = [ $mfatc08, morph_bigattack09 ] { morph_mface(); };
	QCPP_STATE(83.0f, G->morph_bigattack09);
	QCPP_CALL(384253, 0, qct::morph_mface);
}

// rogue_morph.qc:183
void morph_bigattack09 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack09, 2);
	// void() morph_bigattack09 = [ $mfatc09, morph_bigattack10 ] { morph_mface(); };
	QCPP_STATE(84.0f, G->morph_bigattack10);
	QCPP_CALL(384256, 0, qct::morph_mface);
}

// rogue_morph.qc:184
void morph_bigattack10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack10, 2);
	// void() morph_bigattack10 = [ $mfatc10, morph_bigattack11 ] { morph_stab2();};
	QCPP_STATE(85.0f, G->morph_bigattack11);
	QCPP_CALL(384259, 0, qct::morph_stab2);
}

// rogue_morph.qc:185
void morph_bigattack11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack11, 2);
	// void() morph_bigattack11 = [ $mfatc11, morph_bigattack12 ] { morph_mface(); };
	QCPP_STATE(86.0f, G->morph_bigattack12);
	QCPP_CALL(384262, 0, qct::morph_mface);
}

// rogue_morph.qc:186
void morph_bigattack12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack12, 2);
	// void() morph_bigattack12 = [ $mfatc12, morph_bigattack13 ] { morph_mface(); };
	QCPP_STATE(87.0f, G->morph_bigattack13);
	QCPP_CALL(384265, 0, qct::morph_mface);
}

// rogue_morph.qc:187
void morph_bigattack13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack13, 2);
	// void() morph_bigattack13 = [ $mfatc13, morph_bigattack14 ] { morph_mface(); };
	QCPP_STATE(88.0f, G->morph_bigattack14);
	QCPP_CALL(384268, 0, qct::morph_mface);
}

// rogue_morph.qc:188
void morph_bigattack14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack14, 2);
	// void() morph_bigattack14 = [ $mfatc14, morph_bigattack15 ] { morph_mface(); };
	QCPP_STATE(89.0f, G->morph_bigattack15);
	QCPP_CALL(384271, 0, qct::morph_mface);
}

// rogue_morph.qc:189
void morph_bigattack15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack15, 2);
	// void() morph_bigattack15 = [ $mfatc15, morph_bigattack16 ] { morph_mface(); };
	QCPP_STATE(90.0f, G->morph_bigattack16);
	QCPP_CALL(384274, 0, qct::morph_mface);
}

// rogue_morph.qc:190
void morph_bigattack16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack16, 2);
	// void() morph_bigattack16 = [ $mfatc16, morph_bigattack17 ] { morph_mface(); };
	QCPP_STATE(91.0f, G->morph_bigattack17);
	QCPP_CALL(384277, 0, qct::morph_mface);
}

// rogue_morph.qc:191
void morph_bigattack17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack17, 2);
	// void() morph_bigattack17 = [ $mfatc01, morph_run1        ] { morph_mface(); };
	QCPP_STATE(76.0f, G->morph_run1);
	QCPP_CALL(384280, 0, qct::morph_mface);
}

// rogue_morph.qc:194
void morph_smack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_smack, 2);
	float ldmg;
	int t0;
	[[maybe_unused]] glm::vec3 delta;
	// if(!self.enemy)
	if (!E(G->self)->enemy)
	{
		// return;
		return;
	}
	// if(!CanDamage(self.enemy, self))
	t0 = QI(qc::CanDamage(QI(E(G->self)->enemy.bits ()), G->self.ofs ()));
	if (!t0)
	{
		// return;
		return;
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
		return;
	}
	// ldmg = (random() * 10) + 10;
	t0 = QI(qbi::random() * 10.0f);
	ldmg = QF(t0) + 10.0f;
	// T_Damage(self.enemy, self, self, ldmg);
	qc::T_Damage(QI(E(G->self)->enemy.bits ()), G->self.ofs (), G->self.ofs (), ldmg);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.enemy.velocity = v_forward * 100 + '0 0 100';
	Ent (E(G->self)->enemy).set (&qfields::velocity, (G->v_forward * 100.0f) + glm::vec3(0.0f, 0.0f, 100.0f));
	// };
}

// rogue_morph.qc:217
void morph_knockback01 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_knockback01, 2);
	// void() morph_knockback01 = [ $mfknck01, morph_knockback02 ] { morph_mface(); };
	QCPP_STATE(92.0f, G->morph_knockback02);
	QCPP_CALL(384320, 0, qct::morph_mface);
}

// rogue_morph.qc:218
void morph_knockback02 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_knockback02, 2);
	// void() morph_knockback02 = [ $mfknck02, morph_knockback03 ] { morph_mface(); };
	QCPP_STATE(93.0f, G->morph_knockback03);
	QCPP_CALL(384323, 0, qct::morph_mface);
}

// rogue_morph.qc:219
void morph_knockback03 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_knockback03, 2);
	// void() morph_knockback03 = [ $mfknck03, morph_knockback04 ] { morph_mface(); };
	QCPP_STATE(94.0f, G->morph_knockback04);
	QCPP_CALL(384326, 0, qct::morph_mface);
}

// rogue_morph.qc:220
void morph_knockback04 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_knockback04, 2);
	// void() morph_knockback04 = [ $mfknck04, morph_knockback05 ] { morph_mface(); };
	QCPP_STATE(95.0f, G->morph_knockback05);
	QCPP_CALL(384329, 0, qct::morph_mface);
}

// rogue_morph.qc:221
void morph_knockback05 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_knockback05, 2);
	// void() morph_knockback05 = [ $mfknck05, morph_knockback06 ] { morph_mface(); };
	QCPP_STATE(96.0f, G->morph_knockback06);
	QCPP_CALL(384332, 0, qct::morph_mface);
}

// rogue_morph.qc:222
void morph_knockback06 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_knockback06, 2);
	// void() morph_knockback06 = [ $mfknck06, morph_knockback07 ] { morph_mface(); };
	QCPP_STATE(97.0f, G->morph_knockback07);
	QCPP_CALL(384335, 0, qct::morph_mface);
}

// rogue_morph.qc:223
void morph_knockback07 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_knockback07, 2);
	// void() morph_knockback07 = [ $mfknck07, morph_knockback08 ] { morph_mface(); };
	QCPP_STATE(98.0f, G->morph_knockback08);
	QCPP_CALL(384338, 0, qct::morph_mface);
}

// rogue_morph.qc:224
void morph_knockback08 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_knockback08, 2);
	// void() morph_knockback08 = [ $mfknck08, morph_knockback09 ] { morph_mface(); };
	QCPP_STATE(99.0f, G->morph_knockback09);
	QCPP_CALL(384341, 0, qct::morph_mface);
}

// rogue_morph.qc:225
void morph_knockback09 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_knockback09, 2);
	// void() morph_knockback09 = [ $mfknck09, morph_knockback10 ] { morph_smack(); };
	QCPP_STATE(100.0f, G->morph_knockback10);
	QCPP_CALL(384344, 0, qct::morph_smack);
}

// rogue_morph.qc:226
void morph_knockback10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_knockback10, 2);
	// void() morph_knockback10 = [ $mfknck10, morph_knockback11 ] { morph_mface(); };
	QCPP_STATE(101.0f, G->morph_knockback11);
	QCPP_CALL(384347, 0, qct::morph_mface);
}

// rogue_morph.qc:227
void morph_knockback11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_knockback11, 2);
	// void() morph_knockback11 = [ $mfknck11, morph_knockback12 ] { morph_mface(); };
	QCPP_STATE(102.0f, G->morph_knockback12);
	QCPP_CALL(384350, 0, qct::morph_mface);
}

// rogue_morph.qc:228
void morph_knockback12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_knockback12, 2);
	// void() morph_knockback12 = [ $mfknck12, morph_run1        ] { morph_mface(); };
	QCPP_STATE(103.0f, G->morph_run1);
	QCPP_CALL(384353, 0, qct::morph_mface);
}

// rogue_morph.qc:231
void morph_attack ()
{
	const FnFrame frame (fnum::morph_attack, 1);
	float attackChoice;
	// attackChoice = random();
	attackChoice = qbi::random();
	// if(attackChoice < 0.50)
	if (attackChoice < 0.5f)
	{
		// morph_bigattack01();
		qc::morph_bigattack01();
		// };
		return;
	}
	// else if(attackChoice < 0.75)
	if (attackChoice < 0.75f)
	{
		// morph_attack01();
		qc::morph_attack01();
		// };
		return;
	}
	// morph_knockback01();
	qc::morph_knockback01();
	// };
}

// rogue_morph.qc:248
void morph_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_fire, 3);
	const Ent self = game::self ();
	float t0;
	glm::vec3 org, dir, v0;
	// if(VR_AimCone_Wait(morph_fire, VR_AIM_NARROW)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->morph_fire.num (), G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// ai_face();
	qc::ai_face();
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// org = self.origin + v_forward * 30 + v_right * 8.5 + '0 0 16';
	v0 = self->origin + (G->v_forward * 30.0f);
	org = (v0 + (G->v_right * 8.5f)) + glm::vec3(0.0f, 0.0f, 16.0f);
	// if(!VR_AI_ShotReady(org)) { return; }
	t0 = qc::VR_AI_ShotReady(org);
	if (!QI(t0))
	{
		return;
	}
	// dir = normalize(VR_AI_Origin(self.enemy) - self.origin) ;
	QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(self->enemy.bits ())));
	dir = qbi::normalize(QV(OFS_RETURN) - self->origin);
	// LaunchLaser(org, dir);
	qc::LaunchLaser(org, dir);
	// if(vlen(VR_AI_Origin(self.enemy) - self.origin) > 400)
	QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(self->enemy.bits ())));
	t0 = qbi::vlen(QV(OFS_RETURN) - self->origin) > 400.0f;
	if (QI(t0))
	{
		// LaunchLaser(org, (dir + v_right * 0.04));
		qc::LaunchLaser(org, dir + (G->v_right * 0.0399999991f));
		// LaunchLaser(org, (dir - v_right * 0.04));
		qc::LaunchLaser(org, dir - (G->v_right * 0.0399999991f));
		// };
		return;
	}
	// LaunchLaser(org, (dir + v_right * 0.10));
	qc::LaunchLaser(org, dir + (G->v_right * 0.100000001f));
	// LaunchLaser(org, (dir - v_right * 0.10));
	qc::LaunchLaser(org, dir - (G->v_right * 0.100000001f));
	// };
}

// rogue_morph.qc:274
void morph_fire1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_fire1, 2);
	// void() morph_fire1 = [ $mfata01, morph_fire2 ] {ai_face();};
	QCPP_STATE(56.0f, G->morph_fire2);
	QCPP_CALL(384430, 0, qct::ai_face);
}

// rogue_morph.qc:275
void morph_fire2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_fire2, 2);
	// void() morph_fire2 = [ $mfata02, morph_fire3 ] {ai_face();};
	QCPP_STATE(57.0f, G->morph_fire3);
	QCPP_CALL(384433, 0, qct::ai_face);
}

// rogue_morph.qc:276
void morph_fire3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_fire3, 2);
	// void() morph_fire3 = [ $mfata03, morph_fire4 ] {ai_face();};
	QCPP_STATE(58.0f, G->morph_fire4);
	QCPP_CALL(384436, 0, qct::ai_face);
}

// rogue_morph.qc:277
void morph_fire4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_fire4, 2);
	// void() morph_fire4 = [ $mfata04, morph_fire5 ] {morph_fire();};
	QCPP_STATE(59.0f, G->morph_fire5);
	QCPP_CALL(384439, 0, qct::morph_fire);
}

// rogue_morph.qc:278
void morph_fire5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_fire5, 2);
	// void() morph_fire5 = [ $mfata05, morph_fire6 ] {ai_face();};
	QCPP_STATE(60.0f, G->morph_fire6);
	QCPP_CALL(384442, 0, qct::ai_face);
}

// rogue_morph.qc:279
void morph_fire6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_fire6, 2);
	// void() morph_fire6 = [ $mfata06, morph_fire7 ] {ai_face();};
	QCPP_STATE(61.0f, G->morph_fire7);
	QCPP_CALL(384445, 0, qct::ai_face);
}

// rogue_morph.qc:280
void morph_fire7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_fire7, 2);
	// void() morph_fire7 = [ $mfata07, morph_fire8 ] {ai_face();};
	QCPP_STATE(62.0f, G->morph_fire8);
	QCPP_CALL(384448, 0, qct::ai_face);
}

// rogue_morph.qc:281
void morph_fire8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_fire8, 2);
	// void() morph_fire8 = [ $mfata08, morph_fire9] {ai_face();};
	QCPP_STATE(63.0f, G->morph_fire9);
	QCPP_CALL(384451, 0, qct::ai_face);
}

// rogue_morph.qc:282
void morph_fire9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_fire9, 2);
	// void() morph_fire9 = [ $mfata09, morph_run1 ] {ai_face();};
	QCPP_STATE(64.0f, G->morph_run1);
	QCPP_CALL(384454, 0, qct::ai_face);
}

// rogue_morph.qc:287
void morph_painA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painA1, 2);
	// void() morph_painA1 = [ $mfpain01, morph_painA2 ] {};
	QCPP_STATE(104.0f, G->morph_painA2);
}

// rogue_morph.qc:288
void morph_painA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painA2, 2);
	// void() morph_painA2 = [ $mfpain02, morph_painA3 ] {};
	QCPP_STATE(105.0f, G->morph_painA3);
}

// rogue_morph.qc:289
void morph_painA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painA3, 2);
	// void() morph_painA3 = [ $mfpain03, morph_painA4 ] {};
	QCPP_STATE(106.0f, G->morph_painA4);
}

// rogue_morph.qc:290
void morph_painA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painA4, 2);
	// void() morph_painA4 = [ $mfpain04, morph_painA5 ] {};
	QCPP_STATE(107.0f, G->morph_painA5);
}

// rogue_morph.qc:291
void morph_painA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painA5, 2);
	// void() morph_painA5 = [ $mfpain05, morph_painA6 ] {};
	QCPP_STATE(108.0f, G->morph_painA6);
}

// rogue_morph.qc:292
void morph_painA6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painA6, 2);
	// void() morph_painA6 = [ $mfpain06, morph_painA7 ] {};
	QCPP_STATE(109.0f, G->morph_painA7);
}

// rogue_morph.qc:293
void morph_painA7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painA7, 2);
	// void() morph_painA7 = [ $mfpain07, morph_painA8 ] {};
	QCPP_STATE(110.0f, G->morph_painA8);
}

// rogue_morph.qc:294
void morph_painA8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painA8, 2);
	// void() morph_painA8 = [ $mfpain08, morph_painA9 ] {};
	QCPP_STATE(111.0f, G->morph_painA9);
}

// rogue_morph.qc:295
void morph_painA9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painA9, 2);
	// void() morph_painA9 = [ $mfpain09, morph_painA10 ] {};
	QCPP_STATE(112.0f, G->morph_painA10);
}

// rogue_morph.qc:296
void morph_painA10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painA10, 2);
	// void() morph_painA10 = [ $mfpain10, morph_run1 ] {morph_teleport();};
	QCPP_STATE(113.0f, G->morph_run1);
	QCPP_CALL(384475, 0, qct::morph_teleport);
}

// rogue_morph.qc:298
void morph_painB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painB1, 2);
	// void() morph_painB1 = [ $mfpbin01, morph_painB2 ] {};
	QCPP_STATE(114.0f, G->morph_painB2);
}

// rogue_morph.qc:299
void morph_painB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painB2, 2);
	// void() morph_painB2 = [ $mfpbin02, morph_painB3 ] {};
	QCPP_STATE(115.0f, G->morph_painB3);
}

// rogue_morph.qc:300
void morph_painB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painB3, 2);
	// void() morph_painB3 = [ $mfpbin03, morph_painB4 ] {};
	QCPP_STATE(116.0f, G->morph_painB4);
}

// rogue_morph.qc:301
void morph_painB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painB4, 2);
	// void() morph_painB4 = [ $mfpbin04, morph_painB5 ] {};
	QCPP_STATE(117.0f, G->morph_painB5);
}

// rogue_morph.qc:302
void morph_painB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painB5, 2);
	// void() morph_painB5 = [ $mfpbin05, morph_painB6 ] {};
	QCPP_STATE(118.0f, G->morph_painB6);
}

// rogue_morph.qc:303
void morph_painB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painB6, 2);
	// void() morph_painB6 = [ $mfpbin06, morph_painB7 ] {};
	QCPP_STATE(119.0f, G->morph_painB7);
}

// rogue_morph.qc:304
void morph_painB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painB7, 2);
	// void() morph_painB7 = [ $mfpbin07, morph_run1 ] {morph_teleport();};
	QCPP_STATE(120.0f, G->morph_run1);
	QCPP_CALL(384490, 0, qct::morph_teleport);
}

// rogue_morph.qc:307
void morph_pain (int, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_pain, 2);
	const Ent self = game::self ();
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
		return;
	}
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// if(random() > 0.25)
	t0 = qbi::random() > 0.25f;
	if (QI(t0))
	{
		// return;
		return;
	}
	// painChoice = random();
	painChoice = qbi::random();
	// self.pain_finished = time + 2;
	self.set (&qfields::pain_finished, G->time + 2.0f);
	// sound(self, CHAN_VOICE, "guard/pain1.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(62408, "guard/pain1.wav"), 1.0f, G->TRUE_);
	// if(painChoice > 0.6)
	if (painChoice > 0.600000024f)
	{
		// self.think = morph_painB1;
		self.set (&qfields::think, G->morph_painB1);
		// else
		// self.think = morph_painA1;
	}
	else
	{
		self.set (&qfields::think, G->morph_painA1);
		// self.nextthink = time + 0.1;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// rogue_morph.qc:338
void morph_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die1, 2);
	// void() morph_die1 = [ $mfdth01, morph_die2 ] {};        // 122
	QCPP_STATE(121.0f, G->morph_die2);
}

// rogue_morph.qc:339
void morph_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die2, 2);
	// void() morph_die2 = [ $mfdth02, morph_die3 ] {};
	QCPP_STATE(122.0f, G->morph_die3);
}

// rogue_morph.qc:340
void morph_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die3, 2);
	// void() morph_die3 = [ $mfdth03, morph_die4 ] {};
	QCPP_STATE(123.0f, G->morph_die4);
}

// rogue_morph.qc:341
void morph_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die4, 2);
	// void() morph_die4 = [ $mfdth04, morph_die5 ] {};
	QCPP_STATE(124.0f, G->morph_die5);
}

// rogue_morph.qc:342
void morph_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die5, 2);
	// void() morph_die5 = [ $mfdth05, morph_die6 ] {};        // 126
	QCPP_STATE(125.0f, G->morph_die6);
}

// rogue_morph.qc:343
void morph_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die6, 2);
	// void() morph_die6 = [ $mfdth06, morph_die7 ] {};
	QCPP_STATE(126.0f, G->morph_die7);
}

// rogue_morph.qc:344
void morph_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die7, 2);
	// void() morph_die7 = [ $mfdth07, morph_die8 ] {};
	QCPP_STATE(127.0f, G->morph_die8);
}

// rogue_morph.qc:345
void morph_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die8, 2);
	// void() morph_die8 = [ $mfdth08, morph_die9 ] {};        // 129
	QCPP_STATE(128.0f, G->morph_die9);
}

// rogue_morph.qc:346
void morph_die9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die9, 6);
	const Ent self = game::self ();
	// void() morph_die9 = [ $mfdth09, morph_die10 ] { self.skin = self.skin + 1; };
	QCPP_STATE(129.0f, G->morph_die10);
	self.set (&qfields::skin, self->skin + 1.0f);
}

// rogue_morph.qc:347
void morph_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die10, 2);
	// void() morph_die10 = [ $mfdth10, morph_die11 ] {};
	QCPP_STATE(130.0f, G->morph_die11);
}

// rogue_morph.qc:348
void morph_die11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die11, 2);
	// void() morph_die11 = [ $mfdth11, morph_die12 ] {};
	QCPP_STATE(131.0f, G->morph_die12);
}

// rogue_morph.qc:349
void morph_die12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die12, 2);
	// void() morph_die12 = [ $mfdth12, morph_die13 ] {};        // 132
	QCPP_STATE(132.0f, G->morph_die13);
}

// rogue_morph.qc:350
void morph_die13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die13, 2);
	// void() morph_die13 = [ $mfdth13, morph_die14 ] {};
	QCPP_STATE(133.0f, G->morph_die14);
}

// rogue_morph.qc:351
void morph_die14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die14, 2);
	// void() morph_die14 = [ $mfdth14, morph_die15 ] {};
	QCPP_STATE(134.0f, G->morph_die15);
}

// rogue_morph.qc:352
void morph_die15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die15, 2);
	// void() morph_die15 = [ $mfdth15, morph_die16 ] {};
	QCPP_STATE(135.0f, G->morph_die16);
}

// rogue_morph.qc:353
void morph_die16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die16, 2);
	// void() morph_die16 = [ $mfdth16, morph_die17 ] {};        // 136
	QCPP_STATE(136.0f, G->morph_die17);
}

// rogue_morph.qc:354
void morph_die17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die17, 2);
	// void() morph_die17 = [ $mfdth17, morph_die18 ] {};
	QCPP_STATE(137.0f, G->morph_die18);
}

// rogue_morph.qc:355
void morph_die18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die18, 2);
	// void() morph_die18 = [ $mfdth18, morph_die19 ] {};
	QCPP_STATE(138.0f, G->morph_die19);
}

// rogue_morph.qc:356
void morph_die19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die19, 2);
	// void() morph_die19 = [ $mfdth19, morph_die20 ] {};
	QCPP_STATE(139.0f, G->morph_die20);
}

// rogue_morph.qc:357
void morph_die20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die20, 2);
	// void() morph_die20 = [ $mfdth20, morph_die21 ] {};        // 140
	QCPP_STATE(140.0f, G->morph_die21);
}

// rogue_morph.qc:358
void morph_die21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die21, 3);
	// void() morph_die21 = [ $mfdth21, morph_die21 ]
	QCPP_STATE(141.0f, G->morph_die21);
	// remove(self);
	I(OFS_PARM0) = G->self.ofs ();
	QCPP_BUILTIN(384575, 1, 14); // remove
	// };
}

// rogue_morph.qc:364
void morph_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die, 6);
	const Ent self = game::self ();
	// sound(self, CHAN_VOICE, "guard/death.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(62409, "guard/death.wav"), 1.0f, G->TRUE_);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.think = morph_die1;
	self.set (&qfields::think, G->morph_die1);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// rogue_morph.qc:375
void morph_wake1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake1, 7);
	const Ent self = game::self ();
	// void() morph_wake1 = [ $start01, morph_wake2 ]
	QCPP_STATE(1.0f, G->morph_wake2);
	// sound(self, CHAN_VOICE, "guard/see1.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(62410, "guard/see1.wav"), 1.0f, G->TRUE_);
	// if(self.owner)
	if (self->owner)
	{
		// total_monsters = total_monsters + 1;
		G->total_monsters = G->total_monsters + 1.0f;
		// self.owner.childrenSpawned = self.owner.childrenSpawned + 1;
		Ent (self->owner).set (&qfields::childrenSpawned, E(self->owner)->childrenSpawned + 1.0f);
		// WriteByte(MSG_BROADCAST, SVC_UPDATESTAT);
		qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteByte(MSG_BROADCAST, STAT_TOTALMONSTERS);
		qc::WriteByte(G->cVR_OffHand, G->IID_EMPATHY_SHIELDS_);
		// WriteLong (MSG_BROADCAST, total_monsters);
		qc::WriteLong(G->cVR_OffHand, G->total_monsters);
	}
	// };
}

// rogue_morph.qc:391
void morph_wake2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake2, 2);
	// void() morph_wake2 = [ $start02, morph_wake3 ] {};
	QCPP_STATE(2.0f, G->morph_wake3);
}

// rogue_morph.qc:392
void morph_wake3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake3, 2);
	// void() morph_wake3 = [ $start03, morph_wake4 ] {};
	QCPP_STATE(3.0f, G->morph_wake4);
}

// rogue_morph.qc:393
void morph_wake4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake4, 2);
	// void() morph_wake4 = [ $start04, morph_wake5 ] {};
	QCPP_STATE(4.0f, G->morph_wake5);
}

// rogue_morph.qc:394
void morph_wake5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake5, 2);
	// void() morph_wake5 = [ $start05, morph_wake6 ] {};
	QCPP_STATE(5.0f, G->morph_wake6);
}

// rogue_morph.qc:395
void morph_wake6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake6, 2);
	// void() morph_wake6 = [ $start06, morph_wake7 ] {};
	QCPP_STATE(6.0f, G->morph_wake7);
}

// rogue_morph.qc:396
void morph_wake7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake7, 2);
	// void() morph_wake7 = [ $start07, morph_wake8 ] {};
	QCPP_STATE(7.0f, G->morph_wake8);
}

// rogue_morph.qc:397
void morph_wake8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake8, 2);
	// void() morph_wake8 = [ $start08, morph_wake9 ] {};
	QCPP_STATE(8.0f, G->morph_wake9);
}

// rogue_morph.qc:398
void morph_wake9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake9, 2);
	// void() morph_wake9 = [ $start09, morph_wake10 ] {};
	QCPP_STATE(9.0f, G->morph_wake10);
}

// rogue_morph.qc:399
void morph_wake10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake10, 2);
	// void() morph_wake10 = [ $start10, morph_wake11 ] {};
	QCPP_STATE(10.0f, G->morph_wake11);
}

// rogue_morph.qc:400
void morph_wake11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake11, 2);
	// void() morph_wake11 = [ $start11, morph_wake12 ] {};
	QCPP_STATE(11.0f, G->morph_wake12);
}

// rogue_morph.qc:401
void morph_wake12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake12, 2);
	// void() morph_wake12 = [ $start12, morph_wake13 ] {};
	QCPP_STATE(12.0f, G->morph_wake13);
}

// rogue_morph.qc:402
void morph_wake13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake13, 2);
	// void() morph_wake13 = [ $start13, morph_wake14 ] {};
	QCPP_STATE(13.0f, G->morph_wake14);
}

// rogue_morph.qc:403
void morph_wake14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake14, 2);
	// void() morph_wake14 = [ $start14, morph_wake15 ] {};
	QCPP_STATE(14.0f, G->morph_wake15);
}

// rogue_morph.qc:404
void morph_wake15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake15, 4);
	const Ent self = game::self ();
	// void() morph_wake15 = [ $start15, morph_wake16 ]
	QCPP_STATE(15.0f, G->morph_wake16);
	// { self.skin = 1; };
	self.set (&qfields::skin, 1.0f);
}

// rogue_morph.qc:406
void morph_wake16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake16, 2);
	// void() morph_wake16 = [ $start16, morph_wake17 ] {};
	QCPP_STATE(16.0f, G->morph_wake17);
}

// rogue_morph.qc:407
void morph_wake17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake17, 2);
	// void() morph_wake17 = [ $start17, morph_wake18 ] {};
	QCPP_STATE(17.0f, G->morph_wake18);
}

// rogue_morph.qc:408
void morph_wake18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake18, 2);
	// void() morph_wake18 = [ $start18, morph_wake20 ] {};
	QCPP_STATE(18.0f, G->morph_wake20);
}

// rogue_morph.qc:411
void morph_wake20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake20, 2);
	// void() morph_wake20 = [ $start20, morph_wake21 ] {};
	QCPP_STATE(20.0f, G->morph_wake21);
}

// rogue_morph.qc:412
void morph_wake21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake21, 2);
	// void() morph_wake21 = [ $start21, morph_wake22 ] {};
	QCPP_STATE(21.0f, G->morph_wake22);
}

// rogue_morph.qc:413
void morph_wake22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake22, 2);
	// void() morph_wake22 = [ $start22, morph_wake23 ] {};
	QCPP_STATE(22.0f, G->morph_wake23);
}

// rogue_morph.qc:414
void morph_wake23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake23, 2);
	// void() morph_wake23 = [ $start23, morph_wake24 ] {};
	QCPP_STATE(23.0f, G->morph_wake24);
}

// rogue_morph.qc:415
void morph_wake24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake24, 2);
	// void() morph_wake24 = [ $start24, morph_wake25 ] {};
	QCPP_STATE(24.0f, G->morph_wake25);
}

// rogue_morph.qc:416
void morph_wake25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake25, 2);
	// void() morph_wake25 = [ $start25, morph_wake26 ] {};
	QCPP_STATE(25.0f, G->morph_wake26);
}

// rogue_morph.qc:417
void morph_wake26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake26, 2);
	// void() morph_wake26 = [ $start26, morph_wake27 ] {};
	QCPP_STATE(26.0f, G->morph_wake27);
}

// rogue_morph.qc:418
void morph_wake27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake27, 2);
	// void() morph_wake27 = [ $start27, morph_wake28 ] {};
	QCPP_STATE(27.0f, G->morph_wake28);
}

// rogue_morph.qc:419
void morph_wake28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake28, 2);
	// void() morph_wake28 = [ $start28, morph_wake29 ] {};
	QCPP_STATE(28.0f, G->morph_wake29);
}

// rogue_morph.qc:420
void morph_wake29 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake29, 2);
	// void() morph_wake29 = [ $start29, morph_wake30 ] {};
	QCPP_STATE(29.0f, G->morph_wake30);
}

// rogue_morph.qc:421
void morph_wake30 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake30, 2);
	// void() morph_wake30 = [ $start30, morph_wake31 ] {};
	QCPP_STATE(30.0f, G->morph_wake31);
}

// rogue_morph.qc:422
void morph_wake31 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake31, 11);
	const Ent self = game::self ();
	// void() morph_wake31 = [ $start31, morph_stand1 ]
	QCPP_STATE(31.0f, G->morph_stand1);
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.takedamage = DAMAGE_AIM;
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.skin = self.skin - 1;
	self.set (&qfields::skin, self->skin - 1.0f);
	// if(self.owner)
	if (self->owner)
	{
		// self.think = morph_run1;
		self.set (&qfields::think, G->morph_run1);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// };
}

// rogue_morph.qc:435
void morph_setup (int theMorph)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_setup, 16);
	// theMorph.solid = SOLID_SLIDEBOX;
	Ent (theMorph).set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// theMorph.movetype = MOVETYPE_STEP;
	Ent (theMorph).set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// theMorph.takedamage = DAMAGE_NO;
	Ent (theMorph).set (&qfields::takedamage, 0.0f);
	// theMorph.flags = theMorph.flags | FL_MONSTER;
	Ent (theMorph).set (&qfields::flags, (float)((int)E(theMorph)->flags | (int)G->FL_MONSTER_));
	// theMorph.ideal_yaw = theMorph.angles * '0 1 0';
	Ent (theMorph).set (&qfields::ideal_yaw, qdot(E(theMorph)->angles, glm::vec3(0.0f, 1.0f, 0.0f)));
	// if(!theMorph.yaw_speed)
	if (!QI(E(theMorph)->yaw_speed))
	{
		// theMorph.yaw_speed = 20;
		Ent (theMorph).set (&qfields::yaw_speed, 20.0f);
	}
	// theMorph.view_ofs = '0 0 25';
	Ent (theMorph).set (&qfields::view_ofs, glm::vec3(0.0f, 0.0f, 25.0f));
	// theMorph.frame = $start01;
	Ent (theMorph).set (&qfields::frame, 1.0f);
	// setmodel(theMorph, theMorph.model);
	QBUILTIN(qb::setmodel, theMorph, E(theMorph)->model.bits ());
	// setsize(theMorph, VEC_HULL_MIN, VEC_HULL_MAX);
	QBUILTIN(qb::setsize, theMorph, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// theMorph.th_stand = morph_stand1;
	Ent (theMorph).set (&qfields::th_stand, G->morph_stand1);
	// theMorph.th_walk = morph_walk1;
	Ent (theMorph).set (&qfields::th_walk, G->morph_walk1);
	// theMorph.th_run = morph_run1;
	Ent (theMorph).set (&qfields::th_run, G->morph_run1);
	// theMorph.th_missile = morph_fire1;
	Ent (theMorph).set (&qfields::th_missile, G->morph_fire1);
	// theMorph.th_melee = morph_attack;
	Ent (theMorph).set (&qfields::th_melee, G->morph_attack);
	// theMorph.th_pain = morph_pain;
	Ent (theMorph).set (&qfields::th_pain, G->morph_pain);
	// theMorph.th_die = morph_die;
	Ent (theMorph).set (&qfields::th_die, G->morph_die);
	// if(theMorph.owner)
	if (E(theMorph)->owner)
	{
		// theMorph.effects = 0;
		Ent (theMorph).set (&qfields::effects, 0.0f);
		// theMorph.health = 200;
		Ent (theMorph).set (&qfields::health, 200.0f);
		// theMorph.spawnflags = theMorph.owner.spawnflags;
		Ent (theMorph).set (&qfields::spawnflags, E(E(theMorph)->owner)->spawnflags);
		// else
		// theMorph.effects = theMorph.effects | EF_DIMLIGHT;
	}
	else
	{
		Ent (theMorph).set (&qfields::effects, (float)((int)E(theMorph)->effects | (int)G->FL_CLIENT_));
		// theMorph.health = 2000;
		Ent (theMorph).set (&qfields::health, 2000.0f);
		// theMorph.skin = 2;
	}
	Ent (theMorph).set (&qfields::skin, 2.0f);
	// };
}

// rogue_morph.qc:476
void morph_wake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake, 2);
	const Ent self = game::self ();
	float t0;
	// if(isSpawnPointEmpty(self))
	t0 = qc::isSpawnPointEmpty(G->self.ofs ()) != 0.0f;
	if (QI(t0))
	{
		// morph_setup(self);
		qc::morph_setup(G->self.ofs ());
		// self.think = morph_wake1;
		self.set (&qfields::think, G->morph_wake1);
		// else
		// self.think = morph_wake;
	}
	else
	{
		self.set (&qfields::think, G->morph_wake);
		// self.nextthink = time + 0.1;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// rogue_morph.qc:491
void morph_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_use, 3);
	const Ent self = game::self ();
	// if(self.delay)
	if (self->delay != 0.0f)
	{
		// self.think = morph_wake;
		self.set (&qfields::think, G->morph_wake);
		// self.nextthink = time + self.delay;
		self.set (&qfields::nextthink, G->time + self->delay);
		// };
		return;
	}
	// self.think = morph_wake;
	self.set (&qfields::think, G->morph_wake);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// rogue_morph.qc:507
void morph_teleport ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_teleport, 2);
	const Ent self = game::self ();
	int theDest, theChild;
	// if(self.owner)
	if (self->owner)
	{
		// return;
		return;
	}
	// if(self.childrenSpawned > (1+skill))
	if (self->childrenSpawned > (1.0f + G->skill))
	{
		// return;
		return;
	}
	// theDest = overlord_find_dest3();
	theDest = qc::overlord_find_dest3();
	// if(theDest == world)
	if (theDest == G->world.ofs ())
	{
		// return;
		return;
	}
	// theChild = spawn();
	theChild = QBUILTINI(qb::spawn);
	// theChild.model = self.model;
	Ent (theChild).set (&qfields::model, self->model);
	// theChild.angles = theDest.mangle;
	Ent (theChild).set (&qfields::angles, E(theDest)->mangle);
	// theChild.owner = self;
	Ent (theChild).set (&qfields::owner, G->self);
	// theChild.enemy = self.enemy;
	Ent (theChild).set (&qfields::enemy, self->enemy);
	// theChild.movetarget = self.movetarget;
	Ent (theChild).set (&qfields::movetarget, self->movetarget);
	// theChild.goalentity = self.goalentity;
	Ent (theChild).set (&qfields::goalentity, self->goalentity);
	// theChild.mangle = theDest.mangle;
	Ent (theChild).set (&qfields::mangle, E(theDest)->mangle);
	// theChild.classname = "monster_morph";
	Ent (theChild).set (&qfields::classname, game::Str (QSTR(53776, "monster_morph")));
	// morph_setup (theChild);
	qc::morph_setup(theChild);
	// setorigin(theChild, theDest.origin);
	QBUILTIN(qb::setorigin, theChild, E(theDest)->origin);
	// droptofloor();
	QBUILTIN(qb::droptofloor);
	// theChild.think = morph_wake1;
	Ent (theChild).set (&qfields::think, G->morph_wake1);
	// theChild.nextthink = time + 0.3;
	Ent (theChild).set (&qfields::nextthink, G->time + 0.300000012f);
	// };
}

/*QUAKED monster_morph (1 0 0) (-16 -16 -24) (16 16 32) Ambush Aztec Egyptian Greek
The morphing monster.

Select the look of the monster (Aztec,Greek,Egyptian).
If the monster has a targetname (triggered by something) he will rise up out of the floor when triggered.
*/
// rogue_morph.qc:545
void monster_morph ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_morph, 5);
	const Ent self = game::self ();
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
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if(self.spawnflags & MORPH_AZTEC)        // Aztec
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// precache_model("progs/morph_az.mdl");
		QBUILTIN(qb::precache_model, QSTR(62411, "progs/morph_az.mdl"));
		// self.model = "progs/morph_az.mdl";
		self.set (&qfields::model, game::Str (QSTR(62411, "progs/morph_az.mdl")));
		// else if(self.spawnflags & MORPH_EGYPT)
	}
	else if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// precache_model("progs/morph_eg.mdl");
		QBUILTIN(qb::precache_model, QSTR(56456, "progs/morph_eg.mdl"));
		// self.model = "progs/morph_eg.mdl";
		self.set (&qfields::model, game::Str (QSTR(56456, "progs/morph_eg.mdl")));
		// else if(self.spawnflags & MORPH_GREEK)    // greek
	}
	else if ((float)((int)self->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// precache_model("progs/morph_gr.mdl");
		QBUILTIN(qb::precache_model, QSTR(62412, "progs/morph_gr.mdl"));
		// self.model = "progs/morph_gr.mdl";
		self.set (&qfields::model, game::Str (QSTR(62412, "progs/morph_gr.mdl")));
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
	if (QI(QCPP_SNE(self->targetname, I(616))))
	{
		// self.use = morph_use;
		self.set (&qfields::use, G->morph_use);
		// };
		return;
	}
	// morph_wake ();
	qc::morph_wake();
	// };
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
