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
#include "vr_to.h"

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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm enforcer_enfire_wav {55589}; // "enforcer/enfire.wav"
constexpr game::StrImm enforcer_enfstop_wav {55590}; // "enforcer/enfstop.wav"
constexpr game::StrImm guard_death_wav {62409}; // "guard/death.wav"
constexpr game::StrImm guard_pain1_wav {62408}; // "guard/pain1.wav"
constexpr game::StrImm guard_see1_wav {62410}; // "guard/see1.wav"
constexpr game::StrImm monster_morph {53776}; // "monster_morph"
constexpr game::StrImm monster_morph_no_skin_selection {62417}; // "monster_morph: no skin selection!"
constexpr game::StrImm progs_laser_mdl {55587}; // "progs/laser.mdl"
constexpr game::StrImm progs_morph_az_mdl {62411}; // "progs/morph_az.mdl"
constexpr game::StrImm progs_morph_eg_mdl {56456}; // "progs/morph_eg.mdl"
constexpr game::StrImm progs_morph_gr_mdl {62412}; // "progs/morph_gr.mdl"
constexpr game::StrImm rogue {62305}; // "Rogue"
constexpr game::StrImm sound_enforcer_enfire_wav {62413}; // "sound/enforcer/enfire.wav"
constexpr game::StrImm sound_guard_death_wav {62414}; // "sound/guard/death.wav"
constexpr game::StrImm sound_guard_pain1_wav {62415}; // "sound/guard/pain1.wav"
constexpr game::StrImm sound_guard_see1_wav {62416}; // "sound/guard/see1.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_morph.qc:56
void morph_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_stand1);
	// void() morph_stand1 = [ $mfstand1, morph_stand1 ] { ai_stand(); };
	game::self ().state (0.0f, G->morph_stand1);
	qc::ai_stand ();
}

// rogue_morph.qc:65
void morph_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_walk1);
	// void() morph_walk1  = [ $mfwlk01, morph_walk2  ] {ai_walk(3);};
	game::self ().state (43.0f, G->morph_walk2);
	qc::ai_walk (3.0f);
}

// rogue_morph.qc:66
void morph_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_walk2);
	// void() morph_walk2  = [ $mfwlk02, morph_walk3  ] {ai_walk(2);};
	game::self ().state (44.0f, G->morph_walk3);
	qc::ai_walk (2.0f);
}

// rogue_morph.qc:67
void morph_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_walk3);
	// void() morph_walk3  = [ $mfwlk03, morph_walk4  ] {ai_walk(4);};
	game::self ().state (45.0f, G->morph_walk4);
	qc::ai_walk (4.0f);
}

// rogue_morph.qc:68
void morph_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_walk4);
	// void() morph_walk4  = [ $mfwlk04, morph_walk5  ] {ai_walk(5);};
	game::self ().state (46.0f, G->morph_walk5);
	qc::ai_walk (5.0f);
}

// rogue_morph.qc:69
void morph_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_walk5);
	// void() morph_walk5  = [ $mfwlk05, morph_walk6  ] {ai_walk(5);};
	game::self ().state (47.0f, G->morph_walk6);
	qc::ai_walk (5.0f);
}

// rogue_morph.qc:70
void morph_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_walk6);
	// void() morph_walk6  = [ $mfwlk06, morph_walk7  ] {ai_walk(4);};
	game::self ().state (48.0f, G->morph_walk7);
	qc::ai_walk (4.0f);
}

// rogue_morph.qc:72
void morph_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_walk7);
	// void() morph_walk7  = [ $mfwlk07, morph_walk8  ] {ai_walk(2);};
	game::self ().state (49.0f, G->morph_walk8);
	qc::ai_walk (2.0f);
}

// rogue_morph.qc:74
void morph_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_walk8);
	// void() morph_walk8  = [ $mfwlk08, morph_walk9  ] {ai_walk(3);};
	game::self ().state (50.0f, G->morph_walk9);
	qc::ai_walk (3.0f);
}

// rogue_morph.qc:75
void morph_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_walk9);
	// void() morph_walk9  = [ $mfwlk09, morph_walk10 ] {ai_walk(4);};
	game::self ().state (51.0f, G->morph_walk10);
	qc::ai_walk (4.0f);
}

// rogue_morph.qc:76
void morph_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_walk10);
	// void() morph_walk10 = [ $mfwlk10, morph_walk11 ] {ai_walk(5);};
	game::self ().state (52.0f, G->morph_walk11);
	qc::ai_walk (5.0f);
}

// rogue_morph.qc:77
void morph_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_walk11);
	// void() morph_walk11 = [ $mfwlk11, morph_walk12 ] {ai_walk(5);};
	game::self ().state (53.0f, G->morph_walk12);
	qc::ai_walk (5.0f);
}

// rogue_morph.qc:78
void morph_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_walk12);
	// void() morph_walk12 = [ $mfwlk12, morph_walk13 ] {ai_walk(4);};
	game::self ().state (54.0f, G->morph_walk13);
	qc::ai_walk (4.0f);
}

// rogue_morph.qc:79
void morph_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_walk13);
	// void() morph_walk13 = [ $mfwlk13, morph_walk1  ] {ai_walk(3);};
	game::self ().state (55.0f, G->morph_walk1);
	qc::ai_walk (3.0f);
}

// rogue_morph.qc:85
void morph_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_run1);
	// void() morph_run1 = [ $mfrun01, morph_run2 ] { ai_run(7);};
	game::self ().state (32.0f, G->morph_run2);
	qc::ai_run (7.0f);
}

// rogue_morph.qc:87
void morph_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_run2);
	// void() morph_run2 = [ $mfrun02, morph_run3 ] { ai_run(11);};
	game::self ().state (33.0f, G->morph_run3);
	qc::ai_run (11.0f);
}

// rogue_morph.qc:88
void morph_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_run3);
	// void() morph_run3 = [ $mfrun03, morph_run4 ] { ai_run(16);};
	game::self ().state (34.0f, G->morph_run4);
	qc::ai_run (16.0f);
}

// rogue_morph.qc:89
void morph_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_run4);
	// void() morph_run4 = [ $mfrun04, morph_run5 ] { ai_run(16);};
	game::self ().state (35.0f, G->morph_run5);
	qc::ai_run (16.0f);
}

// rogue_morph.qc:91
void morph_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_run5);
	// void() morph_run5 = [ $mfrun05, morph_run6 ] { ai_run(11);};
	game::self ().state (36.0f, G->morph_run6);
	qc::ai_run (11.0f);
}

// rogue_morph.qc:92
void morph_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_run6);
	// void() morph_run6 = [ $mfrun06, morph_run7 ] { ai_run(7);};
	game::self ().state (37.0f, G->morph_run7);
	qc::ai_run (7.0f);
}

// rogue_morph.qc:94
void morph_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_run7);
	// void() morph_run7 = [ $mfrun07, morph_run8 ] { ai_run(11);};
	game::self ().state (38.0f, G->morph_run8);
	qc::ai_run (11.0f);
}

// rogue_morph.qc:95
void morph_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_run8);
	// void() morph_run8 = [ $mfrun08, morph_run9 ] { ai_run(15);};
	game::self ().state (39.0f, G->morph_run9);
	qc::ai_run (15.0f);
}

// rogue_morph.qc:97
void morph_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_run9);
	// void() morph_run9 = [ $mfrun09, morph_run10 ] {ai_run(19);};
	game::self ().state (40.0f, G->morph_run10);
	qc::ai_run (19.0f);
}

// rogue_morph.qc:98
void morph_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_run10);
	// void() morph_run10 =[ $mfrun10, morph_run11 ] {ai_run(15);};
	game::self ().state (41.0f, G->morph_run11);
	qc::ai_run (15.0f);
}

// rogue_morph.qc:99
void morph_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_run11);
	// void() morph_run11 =[ $mfrun11, morph_run1 ] { ai_run(11);};
	game::self ().state (42.0f, G->morph_run1);
	qc::ai_run (11.0f);
}

// rogue_morph.qc:108
void morph_mface (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_mface);
	// self.vr_melee_time = time;
	self.set (&qfields::vr_melee_time, G->time);
	// VR_MeleeArc_Face();
	qc::VR_MeleeArc_Face (self);
	// };
}

// rogue_morph.qc:114
void morph_stab2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_stab2);
	float dist, attackDamage;
	int t0;
	glm::vec3 org, dir, v0;
	// if(!self.enemy)
	if (!E (G->self)->enemy)
	{
		// return;
		return;
	}
	// if(!CanDamage(self.enemy, self))
	t0 = QI (qc::CanDamage (game::self (), Ent (QI (E (G->self)->enemy.bits ())), G->self));
	if (!t0)
	{
		// return;
		return;
	}
	// morph_mface(); // QVR: (melee arc)
	qc::morph_mface (game::self ());
	// dir = self.enemy.origin - self.origin + self.enemy.view_ofs;
	v0 = E (E (G->self)->enemy)->origin - E (G->self)->origin;
	dir = v0 + E (E (G->self)->enemy)->view_ofs;
	// dist = vlen(dir);
	dist = qbi::vlen (dir);
	// dir = normalize(dir);
	dir = qbi::normalize (dir);
	// makevectors(self.angles);
	bi::makevectors (E (G->self)->angles);
	// if(dist <= VR_MeleeReach(90))
	t0 = QI (dist <= qc::VR_MeleeReach (game::self (), 90.0f));
	if (t0)
	{
		// if(!VR_MeleeBlow(TRUE, FALSE, FALSE))
		t0 = QI (qc::VR_MeleeBlow (game::self (), G->TRUE_, G->cVR_OffHand, G->cVR_OffHand));
		if (!t0)
		{
			// return; // QVR: (melee arc: the stab misses beside or behind it; no lasers point-blank either)
			return;
		}
		// sound(self, CHAN_WEAPON, "enforcer/enfstop.wav", 1, ATTN_STATIC);
		qc::sound (G->self, G->TRUE_, qstr::enforcer_enfstop_wav, 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// attackDamage = (random() * 10) + 20;
		t0 = QI (qbi::random () * 10.0f);
		attackDamage = QF (t0) + 20.0f;
		// T_Damage(self.enemy, self, self, attackDamage);
		qc::T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, attackDamage);
		// SpawnBlood (self.enemy.origin, v_forward * 150, 14);
		qc::SpawnBlood (E (E (G->self)->enemy)->origin, G->v_forward * 150.0f, 14.0f);
		// };
		return;
	}
	// self.effects = self.effects | EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// org = self.origin + v_forward * 80 + v_right * 4 + '0 0 4';
	v0 = E (G->self)->origin + (G->v_forward * 80.0f);
	org = (v0 + (G->v_right * 4.0f)) + glm::vec3 (0.0f, 0.0f, 4.0f);
	// LaunchLaser(org, dir);
	qc::LaunchLaser (game::self (), org, dir);
	// if(dist)
	if (dist != 0.0f)
	{
		// LaunchLaser(org, (dir + v_right * 0.04));
		qc::LaunchLaser (game::self (), org, dir + (G->v_right * 0.0399999991f));
		// LaunchLaser(org, (dir - v_right * 0.04));
		qc::LaunchLaser (game::self (), org, dir - (G->v_right * 0.0399999991f));
		// };
		return;
	}
	// LaunchLaser(org, (dir + v_right * 0.10));
	qc::LaunchLaser (game::self (), org, dir + (G->v_right * 0.100000001f));
	// LaunchLaser(org, (dir - v_right * 0.10));
	qc::LaunchLaser (game::self (), org, dir - (G->v_right * 0.100000001f));
	// };
}

// rogue_morph.qc:162
void morph_attack01 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_attack01);
	// void() morph_attack01 = [ $mfatb01, morph_attack02 ] {morph_mface();};
	self.state (65.0f, G->morph_attack02);
	qc::morph_mface (self);
}

// rogue_morph.qc:163
void morph_attack02 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_attack02);
	// void() morph_attack02 = [ $mfatb02, morph_attack03 ] {morph_mface();};
	self.state (66.0f, G->morph_attack03);
	qc::morph_mface (self);
}

// rogue_morph.qc:164
void morph_attack03 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_attack03);
	// void() morph_attack03 = [ $mfatb03, morph_attack04 ] {morph_mface();};
	self.state (67.0f, G->morph_attack04);
	qc::morph_mface (self);
}

// rogue_morph.qc:165
void morph_attack04 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_attack04);
	// void() morph_attack04 = [ $mfatb04, morph_attack05 ] {morph_mface();};
	self.state (68.0f, G->morph_attack05);
	qc::morph_mface (self);
}

// rogue_morph.qc:166
void morph_attack05 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_attack05);
	// void() morph_attack05 = [ $mfatb05, morph_attack06 ] {morph_mface();};
	self.state (69.0f, G->morph_attack06);
	qc::morph_mface (self);
}

// rogue_morph.qc:167
void morph_attack06 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_attack06);
	// void() morph_attack06 = [ $mfatb06, morph_attack07 ] {morph_mface();};
	self.state (70.0f, G->morph_attack07);
	qc::morph_mface (self);
}

// rogue_morph.qc:168
void morph_attack07 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_attack07);
	// void() morph_attack07 = [ $mfatb07, morph_attack08 ] {morph_stab2();};
	game::self ().state (71.0f, G->morph_attack08);
	qc::morph_stab2 ();
}

// rogue_morph.qc:169
void morph_attack08 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_attack08);
	// void() morph_attack08 = [ $mfatb08, morph_attack09 ] {morph_mface();};
	self.state (72.0f, G->morph_attack09);
	qc::morph_mface (self);
}

// rogue_morph.qc:170
void morph_attack09 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_attack09);
	// void() morph_attack09 = [ $mfatb09, morph_attack10 ] {morph_mface();};
	self.state (73.0f, G->morph_attack10);
	qc::morph_mface (self);
}

// rogue_morph.qc:171
void morph_attack10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_attack10);
	// void() morph_attack10 = [ $mfatb10, morph_attack11 ] {morph_mface();};
	self.state (74.0f, G->morph_attack11);
	qc::morph_mface (self);
}

// rogue_morph.qc:172
void morph_attack11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_attack11);
	// void() morph_attack11 = [ $mfatb11, morph_attack12 ] {morph_mface();};
	self.state (75.0f, G->morph_attack12);
	qc::morph_mface (self);
}

// rogue_morph.qc:173
void morph_attack12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_attack12);
	// void() morph_attack12 = [ $mfatb01, morph_run1     ] {morph_mface();};
	self.state (65.0f, G->morph_run1);
	qc::morph_mface (self);
}

// rogue_morph.qc:175
void morph_bigattack01 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack01);
	// void() morph_bigattack01 = [ $mfatc01, morph_bigattack02 ] { morph_mface(); };
	self.state (76.0f, G->morph_bigattack02);
	qc::morph_mface (self);
}

// rogue_morph.qc:176
void morph_bigattack02 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack02);
	// void() morph_bigattack02 = [ $mfatc02, morph_bigattack03 ] { morph_mface(); };
	self.state (77.0f, G->morph_bigattack03);
	qc::morph_mface (self);
}

// rogue_morph.qc:177
void morph_bigattack03 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack03);
	// void() morph_bigattack03 = [ $mfatc03, morph_bigattack04 ] { morph_mface(); };
	self.state (78.0f, G->morph_bigattack04);
	qc::morph_mface (self);
}

// rogue_morph.qc:178
void morph_bigattack04 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack04);
	// void() morph_bigattack04 = [ $mfatc04, morph_bigattack05 ] { morph_mface(); };
	self.state (79.0f, G->morph_bigattack05);
	qc::morph_mface (self);
}

// rogue_morph.qc:179
void morph_bigattack05 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack05);
	// void() morph_bigattack05 = [ $mfatc05, morph_bigattack06 ] { morph_mface(); };
	self.state (80.0f, G->morph_bigattack06);
	qc::morph_mface (self);
}

// rogue_morph.qc:180
void morph_bigattack06 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack06);
	// void() morph_bigattack06 = [ $mfatc06, morph_bigattack07 ] { morph_mface(); };
	self.state (81.0f, G->morph_bigattack07);
	qc::morph_mface (self);
}

// rogue_morph.qc:181
void morph_bigattack07 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack07);
	// void() morph_bigattack07 = [ $mfatc07, morph_bigattack08 ] { morph_mface(); };
	self.state (82.0f, G->morph_bigattack08);
	qc::morph_mface (self);
}

// rogue_morph.qc:182
void morph_bigattack08 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack08);
	// void() morph_bigattack08 = [ $mfatc08, morph_bigattack09 ] { morph_mface(); };
	self.state (83.0f, G->morph_bigattack09);
	qc::morph_mface (self);
}

// rogue_morph.qc:183
void morph_bigattack09 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack09);
	// void() morph_bigattack09 = [ $mfatc09, morph_bigattack10 ] { morph_mface(); };
	self.state (84.0f, G->morph_bigattack10);
	qc::morph_mface (self);
}

// rogue_morph.qc:184
void morph_bigattack10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack10);
	// void() morph_bigattack10 = [ $mfatc10, morph_bigattack11 ] { morph_stab2();};
	game::self ().state (85.0f, G->morph_bigattack11);
	qc::morph_stab2 ();
}

// rogue_morph.qc:185
void morph_bigattack11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack11);
	// void() morph_bigattack11 = [ $mfatc11, morph_bigattack12 ] { morph_mface(); };
	self.state (86.0f, G->morph_bigattack12);
	qc::morph_mface (self);
}

// rogue_morph.qc:186
void morph_bigattack12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack12);
	// void() morph_bigattack12 = [ $mfatc12, morph_bigattack13 ] { morph_mface(); };
	self.state (87.0f, G->morph_bigattack13);
	qc::morph_mface (self);
}

// rogue_morph.qc:187
void morph_bigattack13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack13);
	// void() morph_bigattack13 = [ $mfatc13, morph_bigattack14 ] { morph_mface(); };
	self.state (88.0f, G->morph_bigattack14);
	qc::morph_mface (self);
}

// rogue_morph.qc:188
void morph_bigattack14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack14);
	// void() morph_bigattack14 = [ $mfatc14, morph_bigattack15 ] { morph_mface(); };
	self.state (89.0f, G->morph_bigattack15);
	qc::morph_mface (self);
}

// rogue_morph.qc:189
void morph_bigattack15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack15);
	// void() morph_bigattack15 = [ $mfatc15, morph_bigattack16 ] { morph_mface(); };
	self.state (90.0f, G->morph_bigattack16);
	qc::morph_mface (self);
}

// rogue_morph.qc:190
void morph_bigattack16 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack16);
	// void() morph_bigattack16 = [ $mfatc16, morph_bigattack17 ] { morph_mface(); };
	self.state (91.0f, G->morph_bigattack17);
	qc::morph_mface (self);
}

// rogue_morph.qc:191
void morph_bigattack17 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_bigattack17);
	// void() morph_bigattack17 = [ $mfatc01, morph_run1        ] { morph_mface(); };
	self.state (76.0f, G->morph_run1);
	qc::morph_mface (self);
}

// rogue_morph.qc:194
void morph_smack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_smack);
	float ldmg;
	int t0;
	[[maybe_unused]] glm::vec3 delta;
	// if(!self.enemy)
	if (!E (G->self)->enemy)
	{
		// return;
		return;
	}
	// if(!CanDamage(self.enemy, self))
	t0 = QI (qc::CanDamage (game::self (), Ent (QI (E (G->self)->enemy.bits ())), G->self));
	if (!t0)
	{
		// return;
		return;
	}
	// morph_mface(); // QVR: (melee arc)
	qc::morph_mface (game::self ());
	// delta = self.enemy.origin - self.origin;
	delta = E (E (G->self)->enemy)->origin - E (G->self)->origin;
	// if(!VR_MeleeBlow_Near(100, FALSE, FALSE))
	t0 = QI (qc::VR_MeleeBlow_Near (game::self (), 100.0f, G->cVR_OffHand, G->cVR_OffHand));
	if (!t0)
	{
		// return; // QVR: (reach, melee arc: fight.qc VR_MeleeBlow)
		return;
	}
	// ldmg = (random() * 10) + 10;
	t0 = QI (qbi::random () * 10.0f);
	ldmg = QF (t0) + 10.0f;
	// T_Damage(self.enemy, self, self, ldmg);
	qc::T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ldmg);
	// makevectors(self.angles);
	bi::makevectors (E (G->self)->angles);
	// self.enemy.velocity = v_forward * 100 + '0 0 100';
	Ent (E (G->self)->enemy).set (&qfields::velocity, (G->v_forward * 100.0f) + glm::vec3 (0.0f, 0.0f, 100.0f));
	// };
}

// rogue_morph.qc:217
void morph_knockback01 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_knockback01);
	// void() morph_knockback01 = [ $mfknck01, morph_knockback02 ] { morph_mface(); };
	self.state (92.0f, G->morph_knockback02);
	qc::morph_mface (self);
}

// rogue_morph.qc:218
void morph_knockback02 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_knockback02);
	// void() morph_knockback02 = [ $mfknck02, morph_knockback03 ] { morph_mface(); };
	self.state (93.0f, G->morph_knockback03);
	qc::morph_mface (self);
}

// rogue_morph.qc:219
void morph_knockback03 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_knockback03);
	// void() morph_knockback03 = [ $mfknck03, morph_knockback04 ] { morph_mface(); };
	self.state (94.0f, G->morph_knockback04);
	qc::morph_mface (self);
}

// rogue_morph.qc:220
void morph_knockback04 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_knockback04);
	// void() morph_knockback04 = [ $mfknck04, morph_knockback05 ] { morph_mface(); };
	self.state (95.0f, G->morph_knockback05);
	qc::morph_mface (self);
}

// rogue_morph.qc:221
void morph_knockback05 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_knockback05);
	// void() morph_knockback05 = [ $mfknck05, morph_knockback06 ] { morph_mface(); };
	self.state (96.0f, G->morph_knockback06);
	qc::morph_mface (self);
}

// rogue_morph.qc:222
void morph_knockback06 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_knockback06);
	// void() morph_knockback06 = [ $mfknck06, morph_knockback07 ] { morph_mface(); };
	self.state (97.0f, G->morph_knockback07);
	qc::morph_mface (self);
}

// rogue_morph.qc:223
void morph_knockback07 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_knockback07);
	// void() morph_knockback07 = [ $mfknck07, morph_knockback08 ] { morph_mface(); };
	self.state (98.0f, G->morph_knockback08);
	qc::morph_mface (self);
}

// rogue_morph.qc:224
void morph_knockback08 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_knockback08);
	// void() morph_knockback08 = [ $mfknck08, morph_knockback09 ] { morph_mface(); };
	self.state (99.0f, G->morph_knockback09);
	qc::morph_mface (self);
}

// rogue_morph.qc:225
void morph_knockback09 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_knockback09);
	// void() morph_knockback09 = [ $mfknck09, morph_knockback10 ] { morph_smack(); };
	game::self ().state (100.0f, G->morph_knockback10);
	qc::morph_smack ();
}

// rogue_morph.qc:226
void morph_knockback10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_knockback10);
	// void() morph_knockback10 = [ $mfknck10, morph_knockback11 ] { morph_mface(); };
	self.state (101.0f, G->morph_knockback11);
	qc::morph_mface (self);
}

// rogue_morph.qc:227
void morph_knockback11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_knockback11);
	// void() morph_knockback11 = [ $mfknck11, morph_knockback12 ] { morph_mface(); };
	self.state (102.0f, G->morph_knockback12);
	qc::morph_mface (self);
}

// rogue_morph.qc:228
void morph_knockback12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_knockback12);
	// void() morph_knockback12 = [ $mfknck12, morph_run1        ] { morph_mface(); };
	self.state (103.0f, G->morph_run1);
	qc::morph_mface (self);
}

// rogue_morph.qc:231
void morph_attack ()
{
	const FnFrame frame (fnum::morph_attack);
	float attackChoice;
	// attackChoice = random();
	attackChoice = qbi::random ();
	// if(attackChoice < 0.50)
	if (attackChoice < 0.5f)
	{
		// morph_bigattack01();
		qc::morph_bigattack01 (game::self ());
		// };
		return;
	}
	// else if(attackChoice < 0.75)
	if (attackChoice < 0.75f)
	{
		// morph_attack01();
		qc::morph_attack01 (game::self ());
		// };
		return;
	}
	// morph_knockback01();
	qc::morph_knockback01 (game::self ());
	// };
}

// rogue_morph.qc:248
void morph_fire (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_fire);
	float t0;
	glm::vec3 org, dir, v0;
	// if(VR_AimCone_Wait(morph_fire, VR_AIM_NARROW)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->morph_fire, G->TRUE_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// ai_face();
	qc::ai_face (self);
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// org = self.origin + v_forward * 30 + v_right * 8.5 + '0 0 16';
	v0 = self->origin + (G->v_forward * 30.0f);
	org = (v0 + (G->v_right * 8.5f)) + glm::vec3 (0.0f, 0.0f, 16.0f);
	// if(!VR_AI_ShotReady(org)) { return; }
	t0 = qc::VR_AI_ShotReady (self, org);
	if (!QI (t0))
	{
		return;
	}
	// dir = normalize(VR_AI_Origin(self.enemy) - self.origin) ;
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	dir = qbi::normalize (QV (OFS_RETURN) - self->origin);
	// LaunchLaser(org, dir);
	qc::LaunchLaser (self, org, dir);
	// if(vlen(VR_AI_Origin(self.enemy) - self.origin) > 400)
	QSETV (OFS_RETURN, qc::VR_AI_Origin (self, self->enemy));
	t0 = qbi::vlen (QV (OFS_RETURN) - self->origin) > 400.0f;
	if (QI (t0))
	{
		// LaunchLaser(org, (dir + v_right * 0.04));
		qc::LaunchLaser (self, org, dir + (G->v_right * 0.0399999991f));
		// LaunchLaser(org, (dir - v_right * 0.04));
		qc::LaunchLaser (self, org, dir - (G->v_right * 0.0399999991f));
		// };
		return;
	}
	// LaunchLaser(org, (dir + v_right * 0.10));
	qc::LaunchLaser (self, org, dir + (G->v_right * 0.100000001f));
	// LaunchLaser(org, (dir - v_right * 0.10));
	qc::LaunchLaser (self, org, dir - (G->v_right * 0.100000001f));
	// };
}

// rogue_morph.qc:274
void morph_fire1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_fire1);
	// void() morph_fire1 = [ $mfata01, morph_fire2 ] {ai_face();};
	self.state (56.0f, G->morph_fire2);
	qc::ai_face (self);
}

// rogue_morph.qc:275
void morph_fire2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_fire2);
	// void() morph_fire2 = [ $mfata02, morph_fire3 ] {ai_face();};
	self.state (57.0f, G->morph_fire3);
	qc::ai_face (self);
}

// rogue_morph.qc:276
void morph_fire3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_fire3);
	// void() morph_fire3 = [ $mfata03, morph_fire4 ] {ai_face();};
	self.state (58.0f, G->morph_fire4);
	qc::ai_face (self);
}

// rogue_morph.qc:277
void morph_fire4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_fire4);
	// void() morph_fire4 = [ $mfata04, morph_fire5 ] {morph_fire();};
	self.state (59.0f, G->morph_fire5);
	qc::morph_fire (self);
}

// rogue_morph.qc:278
void morph_fire5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_fire5);
	// void() morph_fire5 = [ $mfata05, morph_fire6 ] {ai_face();};
	self.state (60.0f, G->morph_fire6);
	qc::ai_face (self);
}

// rogue_morph.qc:279
void morph_fire6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_fire6);
	// void() morph_fire6 = [ $mfata06, morph_fire7 ] {ai_face();};
	self.state (61.0f, G->morph_fire7);
	qc::ai_face (self);
}

// rogue_morph.qc:280
void morph_fire7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_fire7);
	// void() morph_fire7 = [ $mfata07, morph_fire8 ] {ai_face();};
	self.state (62.0f, G->morph_fire8);
	qc::ai_face (self);
}

// rogue_morph.qc:281
void morph_fire8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_fire8);
	// void() morph_fire8 = [ $mfata08, morph_fire9] {ai_face();};
	self.state (63.0f, G->morph_fire9);
	qc::ai_face (self);
}

// rogue_morph.qc:282
void morph_fire9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_fire9);
	// void() morph_fire9 = [ $mfata09, morph_run1 ] {ai_face();};
	self.state (64.0f, G->morph_run1);
	qc::ai_face (self);
}

// rogue_morph.qc:287
void morph_painA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painA1);
	// void() morph_painA1 = [ $mfpain01, morph_painA2 ] {};
	game::self ().state (104.0f, G->morph_painA2);
}

// rogue_morph.qc:288
void morph_painA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painA2);
	// void() morph_painA2 = [ $mfpain02, morph_painA3 ] {};
	game::self ().state (105.0f, G->morph_painA3);
}

// rogue_morph.qc:289
void morph_painA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painA3);
	// void() morph_painA3 = [ $mfpain03, morph_painA4 ] {};
	game::self ().state (106.0f, G->morph_painA4);
}

// rogue_morph.qc:290
void morph_painA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painA4);
	// void() morph_painA4 = [ $mfpain04, morph_painA5 ] {};
	game::self ().state (107.0f, G->morph_painA5);
}

// rogue_morph.qc:291
void morph_painA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painA5);
	// void() morph_painA5 = [ $mfpain05, morph_painA6 ] {};
	game::self ().state (108.0f, G->morph_painA6);
}

// rogue_morph.qc:292
void morph_painA6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painA6);
	// void() morph_painA6 = [ $mfpain06, morph_painA7 ] {};
	game::self ().state (109.0f, G->morph_painA7);
}

// rogue_morph.qc:293
void morph_painA7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painA7);
	// void() morph_painA7 = [ $mfpain07, morph_painA8 ] {};
	game::self ().state (110.0f, G->morph_painA8);
}

// rogue_morph.qc:294
void morph_painA8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painA8);
	// void() morph_painA8 = [ $mfpain08, morph_painA9 ] {};
	game::self ().state (111.0f, G->morph_painA9);
}

// rogue_morph.qc:295
void morph_painA9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painA9);
	// void() morph_painA9 = [ $mfpain09, morph_painA10 ] {};
	game::self ().state (112.0f, G->morph_painA10);
}

// rogue_morph.qc:296
void morph_painA10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painA10);
	// void() morph_painA10 = [ $mfpain10, morph_run1 ] {morph_teleport();};
	self.state (113.0f, G->morph_run1);
	qc::morph_teleport (self);
}

// rogue_morph.qc:298
void morph_painB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painB1);
	// void() morph_painB1 = [ $mfpbin01, morph_painB2 ] {};
	game::self ().state (114.0f, G->morph_painB2);
}

// rogue_morph.qc:299
void morph_painB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painB2);
	// void() morph_painB2 = [ $mfpbin02, morph_painB3 ] {};
	game::self ().state (115.0f, G->morph_painB3);
}

// rogue_morph.qc:300
void morph_painB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painB3);
	// void() morph_painB3 = [ $mfpbin03, morph_painB4 ] {};
	game::self ().state (116.0f, G->morph_painB4);
}

// rogue_morph.qc:301
void morph_painB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painB4);
	// void() morph_painB4 = [ $mfpbin04, morph_painB5 ] {};
	game::self ().state (117.0f, G->morph_painB5);
}

// rogue_morph.qc:302
void morph_painB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painB5);
	// void() morph_painB5 = [ $mfpbin05, morph_painB6 ] {};
	game::self ().state (118.0f, G->morph_painB6);
}

// rogue_morph.qc:303
void morph_painB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painB6);
	// void() morph_painB6 = [ $mfpbin06, morph_painB7 ] {};
	game::self ().state (119.0f, G->morph_painB7);
}

// rogue_morph.qc:304
void morph_painB7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_painB7);
	// void() morph_painB7 = [ $mfpbin07, morph_run1 ] {morph_teleport();};
	self.state (120.0f, G->morph_run1);
	qc::morph_teleport (self);
}

// rogue_morph.qc:307
void morph_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_pain);
	float painChoice, t0;
	// if(skill == 3)
	if (G->skill == 3.0f)
	{
		// if(random() > 0.5)
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			// morph_teleport();
			qc::morph_teleport (self);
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
	t0 = qbi::random () > 0.25f;
	if (QI (t0))
	{
		// return;
		return;
	}
	// painChoice = random();
	painChoice = qbi::random ();
	// self.pain_finished = time + 2;
	self.set (&qfields::pain_finished, G->time + 2.0f);
	// sound(self, CHAN_VOICE, "guard/pain1.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::guard_pain1_wav, 1.0f, G->TRUE_);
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
	const FnFrame frame (fnum::morph_die1);
	// void() morph_die1 = [ $mfdth01, morph_die2 ] {};        // 122
	game::self ().state (121.0f, G->morph_die2);
}

// rogue_morph.qc:339
void morph_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die2);
	// void() morph_die2 = [ $mfdth02, morph_die3 ] {};
	game::self ().state (122.0f, G->morph_die3);
}

// rogue_morph.qc:340
void morph_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die3);
	// void() morph_die3 = [ $mfdth03, morph_die4 ] {};
	game::self ().state (123.0f, G->morph_die4);
}

// rogue_morph.qc:341
void morph_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die4);
	// void() morph_die4 = [ $mfdth04, morph_die5 ] {};
	game::self ().state (124.0f, G->morph_die5);
}

// rogue_morph.qc:342
void morph_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die5);
	// void() morph_die5 = [ $mfdth05, morph_die6 ] {};        // 126
	game::self ().state (125.0f, G->morph_die6);
}

// rogue_morph.qc:343
void morph_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die6);
	// void() morph_die6 = [ $mfdth06, morph_die7 ] {};
	game::self ().state (126.0f, G->morph_die7);
}

// rogue_morph.qc:344
void morph_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die7);
	// void() morph_die7 = [ $mfdth07, morph_die8 ] {};
	game::self ().state (127.0f, G->morph_die8);
}

// rogue_morph.qc:345
void morph_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die8);
	// void() morph_die8 = [ $mfdth08, morph_die9 ] {};        // 129
	game::self ().state (128.0f, G->morph_die9);
}

// rogue_morph.qc:346
void morph_die9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die9);
	// void() morph_die9 = [ $mfdth09, morph_die10 ] { self.skin = self.skin + 1; };
	self.state (129.0f, G->morph_die10);
	self.set (&qfields::skin, self->skin + 1.0f);
}

// rogue_morph.qc:347
void morph_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die10);
	// void() morph_die10 = [ $mfdth10, morph_die11 ] {};
	game::self ().state (130.0f, G->morph_die11);
}

// rogue_morph.qc:348
void morph_die11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die11);
	// void() morph_die11 = [ $mfdth11, morph_die12 ] {};
	game::self ().state (131.0f, G->morph_die12);
}

// rogue_morph.qc:349
void morph_die12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die12);
	// void() morph_die12 = [ $mfdth12, morph_die13 ] {};        // 132
	game::self ().state (132.0f, G->morph_die13);
}

// rogue_morph.qc:350
void morph_die13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die13);
	// void() morph_die13 = [ $mfdth13, morph_die14 ] {};
	game::self ().state (133.0f, G->morph_die14);
}

// rogue_morph.qc:351
void morph_die14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die14);
	// void() morph_die14 = [ $mfdth14, morph_die15 ] {};
	game::self ().state (134.0f, G->morph_die15);
}

// rogue_morph.qc:352
void morph_die15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die15);
	// void() morph_die15 = [ $mfdth15, morph_die16 ] {};
	game::self ().state (135.0f, G->morph_die16);
}

// rogue_morph.qc:353
void morph_die16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die16);
	// void() morph_die16 = [ $mfdth16, morph_die17 ] {};        // 136
	game::self ().state (136.0f, G->morph_die17);
}

// rogue_morph.qc:354
void morph_die17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die17);
	// void() morph_die17 = [ $mfdth17, morph_die18 ] {};
	game::self ().state (137.0f, G->morph_die18);
}

// rogue_morph.qc:355
void morph_die18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die18);
	// void() morph_die18 = [ $mfdth18, morph_die19 ] {};
	game::self ().state (138.0f, G->morph_die19);
}

// rogue_morph.qc:356
void morph_die19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die19);
	// void() morph_die19 = [ $mfdth19, morph_die20 ] {};
	game::self ().state (139.0f, G->morph_die20);
}

// rogue_morph.qc:357
void morph_die20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die20);
	// void() morph_die20 = [ $mfdth20, morph_die21 ] {};        // 140
	game::self ().state (140.0f, G->morph_die21);
}

// rogue_morph.qc:358
void morph_die21 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die21);
	// void() morph_die21 = [ $mfdth21, morph_die21 ]
	self.state (141.0f, G->morph_die21);
	// remove(self);
	bi::remove (self);
	// };
}

// rogue_morph.qc:364
void morph_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_die);
	// sound(self, CHAN_VOICE, "guard/death.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::guard_death_wav, 1.0f, G->TRUE_);
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.think = morph_die1;
	self.set (&qfields::think, G->morph_die1);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// rogue_morph.qc:375
void morph_wake1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake1);
	// void() morph_wake1 = [ $start01, morph_wake2 ]
	self.state (1.0f, G->morph_wake2);
	// sound(self, CHAN_VOICE, "guard/see1.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::guard_see1_wav, 1.0f, G->TRUE_);
	// if(self.owner)
	if (self->owner)
	{
		// total_monsters = total_monsters + 1;
		G->total_monsters = G->total_monsters + 1.0f;
		// self.owner.childrenSpawned = self.owner.childrenSpawned + 1;
		self->owner.set (&qfields::childrenSpawned, E (self->owner)->childrenSpawned + 1.0f);
		// WriteByte(MSG_BROADCAST, SVC_UPDATESTAT);
		qc::WriteByte (to::everyoneLossy (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// WriteByte(MSG_BROADCAST, STAT_TOTALMONSTERS);
		qc::WriteByte (to::everyoneLossy (), G->IID_EMPATHY_SHIELDS_);
		// WriteLong (MSG_BROADCAST, total_monsters);
		qc::WriteLong (to::everyoneLossy (), G->total_monsters);
	}
	// };
}

// rogue_morph.qc:391
void morph_wake2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake2);
	// void() morph_wake2 = [ $start02, morph_wake3 ] {};
	game::self ().state (2.0f, G->morph_wake3);
}

// rogue_morph.qc:392
void morph_wake3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake3);
	// void() morph_wake3 = [ $start03, morph_wake4 ] {};
	game::self ().state (3.0f, G->morph_wake4);
}

// rogue_morph.qc:393
void morph_wake4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake4);
	// void() morph_wake4 = [ $start04, morph_wake5 ] {};
	game::self ().state (4.0f, G->morph_wake5);
}

// rogue_morph.qc:394
void morph_wake5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake5);
	// void() morph_wake5 = [ $start05, morph_wake6 ] {};
	game::self ().state (5.0f, G->morph_wake6);
}

// rogue_morph.qc:395
void morph_wake6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake6);
	// void() morph_wake6 = [ $start06, morph_wake7 ] {};
	game::self ().state (6.0f, G->morph_wake7);
}

// rogue_morph.qc:396
void morph_wake7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake7);
	// void() morph_wake7 = [ $start07, morph_wake8 ] {};
	game::self ().state (7.0f, G->morph_wake8);
}

// rogue_morph.qc:397
void morph_wake8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake8);
	// void() morph_wake8 = [ $start08, morph_wake9 ] {};
	game::self ().state (8.0f, G->morph_wake9);
}

// rogue_morph.qc:398
void morph_wake9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake9);
	// void() morph_wake9 = [ $start09, morph_wake10 ] {};
	game::self ().state (9.0f, G->morph_wake10);
}

// rogue_morph.qc:399
void morph_wake10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake10);
	// void() morph_wake10 = [ $start10, morph_wake11 ] {};
	game::self ().state (10.0f, G->morph_wake11);
}

// rogue_morph.qc:400
void morph_wake11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake11);
	// void() morph_wake11 = [ $start11, morph_wake12 ] {};
	game::self ().state (11.0f, G->morph_wake12);
}

// rogue_morph.qc:401
void morph_wake12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake12);
	// void() morph_wake12 = [ $start12, morph_wake13 ] {};
	game::self ().state (12.0f, G->morph_wake13);
}

// rogue_morph.qc:402
void morph_wake13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake13);
	// void() morph_wake13 = [ $start13, morph_wake14 ] {};
	game::self ().state (13.0f, G->morph_wake14);
}

// rogue_morph.qc:403
void morph_wake14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake14);
	// void() morph_wake14 = [ $start14, morph_wake15 ] {};
	game::self ().state (14.0f, G->morph_wake15);
}

// rogue_morph.qc:404
void morph_wake15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake15);
	// void() morph_wake15 = [ $start15, morph_wake16 ]
	self.state (15.0f, G->morph_wake16);
	// { self.skin = 1; };
	self.set (&qfields::skin, 1.0f);
}

// rogue_morph.qc:406
void morph_wake16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake16);
	// void() morph_wake16 = [ $start16, morph_wake17 ] {};
	game::self ().state (16.0f, G->morph_wake17);
}

// rogue_morph.qc:407
void morph_wake17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake17);
	// void() morph_wake17 = [ $start17, morph_wake18 ] {};
	game::self ().state (17.0f, G->morph_wake18);
}

// rogue_morph.qc:408
void morph_wake18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake18);
	// void() morph_wake18 = [ $start18, morph_wake20 ] {};
	game::self ().state (18.0f, G->morph_wake20);
}

// rogue_morph.qc:411
void morph_wake20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake20);
	// void() morph_wake20 = [ $start20, morph_wake21 ] {};
	game::self ().state (20.0f, G->morph_wake21);
}

// rogue_morph.qc:412
void morph_wake21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake21);
	// void() morph_wake21 = [ $start21, morph_wake22 ] {};
	game::self ().state (21.0f, G->morph_wake22);
}

// rogue_morph.qc:413
void morph_wake22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake22);
	// void() morph_wake22 = [ $start22, morph_wake23 ] {};
	game::self ().state (22.0f, G->morph_wake23);
}

// rogue_morph.qc:414
void morph_wake23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake23);
	// void() morph_wake23 = [ $start23, morph_wake24 ] {};
	game::self ().state (23.0f, G->morph_wake24);
}

// rogue_morph.qc:415
void morph_wake24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake24);
	// void() morph_wake24 = [ $start24, morph_wake25 ] {};
	game::self ().state (24.0f, G->morph_wake25);
}

// rogue_morph.qc:416
void morph_wake25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake25);
	// void() morph_wake25 = [ $start25, morph_wake26 ] {};
	game::self ().state (25.0f, G->morph_wake26);
}

// rogue_morph.qc:417
void morph_wake26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake26);
	// void() morph_wake26 = [ $start26, morph_wake27 ] {};
	game::self ().state (26.0f, G->morph_wake27);
}

// rogue_morph.qc:418
void morph_wake27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake27);
	// void() morph_wake27 = [ $start27, morph_wake28 ] {};
	game::self ().state (27.0f, G->morph_wake28);
}

// rogue_morph.qc:419
void morph_wake28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake28);
	// void() morph_wake28 = [ $start28, morph_wake29 ] {};
	game::self ().state (28.0f, G->morph_wake29);
}

// rogue_morph.qc:420
void morph_wake29 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake29);
	// void() morph_wake29 = [ $start29, morph_wake30 ] {};
	game::self ().state (29.0f, G->morph_wake30);
}

// rogue_morph.qc:421
void morph_wake30 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake30);
	// void() morph_wake30 = [ $start30, morph_wake31 ] {};
	game::self ().state (30.0f, G->morph_wake31);
}

// rogue_morph.qc:422
void morph_wake31 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake31);
	// void() morph_wake31 = [ $start31, morph_stand1 ]
	self.state (31.0f, G->morph_stand1);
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
void morph_setup (Ent theMorph)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_setup);
	// theMorph.solid = SOLID_SLIDEBOX;
	theMorph.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// theMorph.movetype = MOVETYPE_STEP;
	theMorph.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// theMorph.takedamage = DAMAGE_NO;
	theMorph.set (&qfields::takedamage, 0.0f);
	// theMorph.flags = theMorph.flags | FL_MONSTER;
	theMorph.set (&qfields::flags, (float)((int)E (theMorph)->flags | (int)G->FL_MONSTER_));
	// theMorph.ideal_yaw = theMorph.angles * '0 1 0';
	theMorph.set (&qfields::ideal_yaw, qdot (E (theMorph)->angles, glm::vec3 (0.0f, 1.0f, 0.0f)));
	// if(!theMorph.yaw_speed)
	if (!QI (E (theMorph)->yaw_speed))
	{
		// theMorph.yaw_speed = 20;
		theMorph.set (&qfields::yaw_speed, 20.0f);
	}
	// theMorph.view_ofs = '0 0 25';
	theMorph.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 25.0f));
	// theMorph.frame = $start01;
	theMorph.set (&qfields::frame, 1.0f);
	// setmodel(theMorph, theMorph.model);
	bi::setmodel (theMorph, E (theMorph)->model);
	// setsize(theMorph, VEC_HULL_MIN, VEC_HULL_MAX);
	bi::setsize (theMorph, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// theMorph.th_stand = morph_stand1;
	theMorph.set (&qfields::th_stand, G->morph_stand1);
	// theMorph.th_walk = morph_walk1;
	theMorph.set (&qfields::th_walk, G->morph_walk1);
	// theMorph.th_run = morph_run1;
	theMorph.set (&qfields::th_run, G->morph_run1);
	// theMorph.th_missile = morph_fire1;
	theMorph.set (&qfields::th_missile, G->morph_fire1);
	// theMorph.th_melee = morph_attack;
	theMorph.set (&qfields::th_melee, G->morph_attack);
	// theMorph.th_pain = morph_pain;
	theMorph.set (&qfields::th_pain, G->morph_pain);
	// theMorph.th_die = morph_die;
	theMorph.set (&qfields::th_die, G->morph_die);
	// if(theMorph.owner)
	if (E (theMorph)->owner)
	{
		// theMorph.effects = 0;
		theMorph.set (&qfields::effects, 0.0f);
		// theMorph.health = 200;
		theMorph.set (&qfields::health, 200.0f);
		// theMorph.spawnflags = theMorph.owner.spawnflags;
		theMorph.set (&qfields::spawnflags, E (E (theMorph)->owner)->spawnflags);
		// else
		// theMorph.effects = theMorph.effects | EF_DIMLIGHT;
	}
	else
	{
		theMorph.set (&qfields::effects, (float)((int)E (theMorph)->effects | (int)G->FL_CLIENT_));
		// theMorph.health = 2000;
		theMorph.set (&qfields::health, 2000.0f);
		// theMorph.skin = 2;
	}
	theMorph.set (&qfields::skin, 2.0f);
	// };
}

// rogue_morph.qc:476
void morph_wake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_wake);
	float t0;
	// if(isSpawnPointEmpty(self))
	t0 = qc::isSpawnPointEmpty (self) != 0.0f;
	if (QI (t0))
	{
		// morph_setup(self);
		qc::morph_setup (self);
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
void morph_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_use);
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
void morph_teleport (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::morph_teleport);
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
	theDest = qc::overlord_find_dest3 ().ofs ();
	// if(theDest == world)
	if (theDest == G->world.ofs ())
	{
		// return;
		return;
	}
	// theChild = spawn();
	theChild = bi::spawn ().ofs ();
	// theChild.model = self.model;
	Ent (theChild).set (&qfields::model, self->model);
	// theChild.angles = theDest.mangle;
	Ent (theChild).set (&qfields::angles, E (theDest)->mangle);
	// theChild.owner = self;
	Ent (theChild).set (&qfields::owner, self);
	// theChild.enemy = self.enemy;
	Ent (theChild).set (&qfields::enemy, self->enemy);
	// theChild.movetarget = self.movetarget;
	Ent (theChild).set (&qfields::movetarget, self->movetarget);
	// theChild.goalentity = self.goalentity;
	Ent (theChild).set (&qfields::goalentity, self->goalentity);
	// theChild.mangle = theDest.mangle;
	Ent (theChild).set (&qfields::mangle, E (theDest)->mangle);
	// theChild.classname = "monster_morph";
	Ent (theChild).set (&qfields::classname, qstr::monster_morph);
	// morph_setup (theChild);
	qc::morph_setup (Ent (theChild));
	// setorigin(theChild, theDest.origin);
	bi::setorigin (Ent (theChild), E (theDest)->origin);
	// droptofloor();
	bi::droptofloor ();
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
void monster_morph (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_morph);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/laser.mdl", "progs/morph_az.mdl", "progs/morph_eg.mdl", "progs/morph_gr.mdl") && VR_Has4("sound/enforcer/enfire.wav", "s
	t0 = qc::VR_Has4 (qstr::progs_laser_mdl, qstr::progs_morph_az_mdl, qstr::progs_morph_eg_mdl, qstr::progs_morph_gr_mdl);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::sound_enforcer_enfire_wav,
		                              qstr::sound_guard_death_wav,
		                              qstr::sound_guard_pain1_wav,
		                              qstr::sound_guard_see1_wav);
	}
	t0 = qc::VR_Pack_RequireSpawn (self, float (t0 && F (OFS_RETURN)), qstr::rogue);
	if (!QI (t0))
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
	// if(self.spawnflags & MORPH_AZTEC)        // Aztec
	if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// precache_model("progs/morph_az.mdl");
		bi::precache_model (qstr::progs_morph_az_mdl);
		// self.model = "progs/morph_az.mdl";
		self.set (&qfields::model, qstr::progs_morph_az_mdl);
		// else if(self.spawnflags & MORPH_EGYPT)
	}
	else if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// precache_model("progs/morph_eg.mdl");
		bi::precache_model (qstr::progs_morph_eg_mdl);
		// self.model = "progs/morph_eg.mdl";
		self.set (&qfields::model, qstr::progs_morph_eg_mdl);
		// else if(self.spawnflags & MORPH_GREEK)    // greek
	}
	else if ((float)((int)self->spawnflags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// precache_model("progs/morph_gr.mdl");
		bi::precache_model (qstr::progs_morph_gr_mdl);
		// self.model = "progs/morph_gr.mdl";
		self.set (&qfields::model, qstr::progs_morph_gr_mdl);
		// else
		// objerror ("monster_morph: no skin selection!");
	}
	else
	{
		bi::objerror (qstr::monster_morph_no_skin_selection);
		// precache_model2("progs/laser.mdl");
	}
	bi::precache_model2 (qstr::progs_laser_mdl);
	// precache_sound2("enforcer/enfire.wav");
	bi::precache_sound2 (qstr::enforcer_enfire_wav);
	// precache_sound2("guard/death.wav");
	bi::precache_sound2 (qstr::guard_death_wav);
	// precache_sound2("guard/pain1.wav");
	bi::precache_sound2 (qstr::guard_pain1_wav);
	// precache_sound2("guard/see1.wav");
	bi::precache_sound2 (qstr::guard_see1_wav);
	// monster_add_to_counter();
	qc::monster_add_to_counter (self);
	// if(self.targetname != NULLSTR)
	if (QI (QCPP_SNE (self->targetname, I (616))))
	{
		// self.use = morph_use;
		self.set (&qfields::use, G->morph_use);
		// };
		return;
	}
	// morph_wake ();
	qc::morph_wake (self);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void morph_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::morph_stand1 ();
	QCPP_DONEG ();
}
void morph_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::morph_walk1 ();
	QCPP_DONEG ();
}
void morph_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::morph_walk2 ();
	QCPP_DONEG ();
}
void morph_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::morph_walk3 ();
	QCPP_DONEG ();
}
void morph_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::morph_walk4 ();
	QCPP_DONEG ();
}
void morph_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::morph_walk5 ();
	QCPP_DONEG ();
}
void morph_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::morph_walk6 ();
	QCPP_DONEG ();
}
void morph_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::morph_walk7 ();
	QCPP_DONEG ();
}
void morph_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::morph_walk8 ();
	QCPP_DONEG ();
}
void morph_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::morph_walk9 ();
	QCPP_DONEG ();
}
void morph_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::morph_walk10 ();
	QCPP_DONEG ();
}
void morph_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::morph_walk11 ();
	QCPP_DONEG ();
}
void morph_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::morph_walk12 ();
	QCPP_DONEG ();
}
void morph_walk13 ()
{
	float* const qg = qcvm->globals;
	qc::morph_walk13 ();
	QCPP_DONEG ();
}
void morph_run1 ()
{
	float* const qg = qcvm->globals;
	qc::morph_run1 ();
	QCPP_DONEG ();
}
void morph_run2 ()
{
	float* const qg = qcvm->globals;
	qc::morph_run2 ();
	QCPP_DONEG ();
}
void morph_run3 ()
{
	float* const qg = qcvm->globals;
	qc::morph_run3 ();
	QCPP_DONEG ();
}
void morph_run4 ()
{
	float* const qg = qcvm->globals;
	qc::morph_run4 ();
	QCPP_DONEG ();
}
void morph_run5 ()
{
	float* const qg = qcvm->globals;
	qc::morph_run5 ();
	QCPP_DONEG ();
}
void morph_run6 ()
{
	float* const qg = qcvm->globals;
	qc::morph_run6 ();
	QCPP_DONEG ();
}
void morph_run7 ()
{
	float* const qg = qcvm->globals;
	qc::morph_run7 ();
	QCPP_DONEG ();
}
void morph_run8 ()
{
	float* const qg = qcvm->globals;
	qc::morph_run8 ();
	QCPP_DONEG ();
}
void morph_run9 ()
{
	float* const qg = qcvm->globals;
	qc::morph_run9 ();
	QCPP_DONEG ();
}
void morph_run10 ()
{
	float* const qg = qcvm->globals;
	qc::morph_run10 ();
	QCPP_DONEG ();
}
void morph_run11 ()
{
	float* const qg = qcvm->globals;
	qc::morph_run11 ();
	QCPP_DONEG ();
}
void morph_mface ()
{
	float* const qg = qcvm->globals;
	qc::morph_mface (game::self ());
	QCPP_DONEG ();
}
void morph_stab2 ()
{
	float* const qg = qcvm->globals;
	qc::morph_stab2 ();
	QCPP_DONEG ();
}
void morph_attack01 ()
{
	float* const qg = qcvm->globals;
	qc::morph_attack01 (game::self ());
	QCPP_DONEG ();
}
void morph_attack02 ()
{
	float* const qg = qcvm->globals;
	qc::morph_attack02 (game::self ());
	QCPP_DONEG ();
}
void morph_attack03 ()
{
	float* const qg = qcvm->globals;
	qc::morph_attack03 (game::self ());
	QCPP_DONEG ();
}
void morph_attack04 ()
{
	float* const qg = qcvm->globals;
	qc::morph_attack04 (game::self ());
	QCPP_DONEG ();
}
void morph_attack05 ()
{
	float* const qg = qcvm->globals;
	qc::morph_attack05 (game::self ());
	QCPP_DONEG ();
}
void morph_attack06 ()
{
	float* const qg = qcvm->globals;
	qc::morph_attack06 (game::self ());
	QCPP_DONEG ();
}
void morph_attack07 ()
{
	float* const qg = qcvm->globals;
	qc::morph_attack07 ();
	QCPP_DONEG ();
}
void morph_attack08 ()
{
	float* const qg = qcvm->globals;
	qc::morph_attack08 (game::self ());
	QCPP_DONEG ();
}
void morph_attack09 ()
{
	float* const qg = qcvm->globals;
	qc::morph_attack09 (game::self ());
	QCPP_DONEG ();
}
void morph_attack10 ()
{
	float* const qg = qcvm->globals;
	qc::morph_attack10 (game::self ());
	QCPP_DONEG ();
}
void morph_attack11 ()
{
	float* const qg = qcvm->globals;
	qc::morph_attack11 (game::self ());
	QCPP_DONEG ();
}
void morph_attack12 ()
{
	float* const qg = qcvm->globals;
	qc::morph_attack12 (game::self ());
	QCPP_DONEG ();
}
void morph_bigattack01 ()
{
	float* const qg = qcvm->globals;
	qc::morph_bigattack01 (game::self ());
	QCPP_DONEG ();
}
void morph_bigattack02 ()
{
	float* const qg = qcvm->globals;
	qc::morph_bigattack02 (game::self ());
	QCPP_DONEG ();
}
void morph_bigattack03 ()
{
	float* const qg = qcvm->globals;
	qc::morph_bigattack03 (game::self ());
	QCPP_DONEG ();
}
void morph_bigattack04 ()
{
	float* const qg = qcvm->globals;
	qc::morph_bigattack04 (game::self ());
	QCPP_DONEG ();
}
void morph_bigattack05 ()
{
	float* const qg = qcvm->globals;
	qc::morph_bigattack05 (game::self ());
	QCPP_DONEG ();
}
void morph_bigattack06 ()
{
	float* const qg = qcvm->globals;
	qc::morph_bigattack06 (game::self ());
	QCPP_DONEG ();
}
void morph_bigattack07 ()
{
	float* const qg = qcvm->globals;
	qc::morph_bigattack07 (game::self ());
	QCPP_DONEG ();
}
void morph_bigattack08 ()
{
	float* const qg = qcvm->globals;
	qc::morph_bigattack08 (game::self ());
	QCPP_DONEG ();
}
void morph_bigattack09 ()
{
	float* const qg = qcvm->globals;
	qc::morph_bigattack09 (game::self ());
	QCPP_DONEG ();
}
void morph_bigattack10 ()
{
	float* const qg = qcvm->globals;
	qc::morph_bigattack10 ();
	QCPP_DONEG ();
}
void morph_bigattack11 ()
{
	float* const qg = qcvm->globals;
	qc::morph_bigattack11 (game::self ());
	QCPP_DONEG ();
}
void morph_bigattack12 ()
{
	float* const qg = qcvm->globals;
	qc::morph_bigattack12 (game::self ());
	QCPP_DONEG ();
}
void morph_bigattack13 ()
{
	float* const qg = qcvm->globals;
	qc::morph_bigattack13 (game::self ());
	QCPP_DONEG ();
}
void morph_bigattack14 ()
{
	float* const qg = qcvm->globals;
	qc::morph_bigattack14 (game::self ());
	QCPP_DONEG ();
}
void morph_bigattack15 ()
{
	float* const qg = qcvm->globals;
	qc::morph_bigattack15 (game::self ());
	QCPP_DONEG ();
}
void morph_bigattack16 ()
{
	float* const qg = qcvm->globals;
	qc::morph_bigattack16 (game::self ());
	QCPP_DONEG ();
}
void morph_bigattack17 ()
{
	float* const qg = qcvm->globals;
	qc::morph_bigattack17 (game::self ());
	QCPP_DONEG ();
}
void morph_smack ()
{
	float* const qg = qcvm->globals;
	qc::morph_smack ();
	QCPP_DONEG ();
}
void morph_knockback01 ()
{
	float* const qg = qcvm->globals;
	qc::morph_knockback01 (game::self ());
	QCPP_DONEG ();
}
void morph_knockback02 ()
{
	float* const qg = qcvm->globals;
	qc::morph_knockback02 (game::self ());
	QCPP_DONEG ();
}
void morph_knockback03 ()
{
	float* const qg = qcvm->globals;
	qc::morph_knockback03 (game::self ());
	QCPP_DONEG ();
}
void morph_knockback04 ()
{
	float* const qg = qcvm->globals;
	qc::morph_knockback04 (game::self ());
	QCPP_DONEG ();
}
void morph_knockback05 ()
{
	float* const qg = qcvm->globals;
	qc::morph_knockback05 (game::self ());
	QCPP_DONEG ();
}
void morph_knockback06 ()
{
	float* const qg = qcvm->globals;
	qc::morph_knockback06 (game::self ());
	QCPP_DONEG ();
}
void morph_knockback07 ()
{
	float* const qg = qcvm->globals;
	qc::morph_knockback07 (game::self ());
	QCPP_DONEG ();
}
void morph_knockback08 ()
{
	float* const qg = qcvm->globals;
	qc::morph_knockback08 (game::self ());
	QCPP_DONEG ();
}
void morph_knockback09 ()
{
	float* const qg = qcvm->globals;
	qc::morph_knockback09 ();
	QCPP_DONEG ();
}
void morph_knockback10 ()
{
	float* const qg = qcvm->globals;
	qc::morph_knockback10 (game::self ());
	QCPP_DONEG ();
}
void morph_knockback11 ()
{
	float* const qg = qcvm->globals;
	qc::morph_knockback11 (game::self ());
	QCPP_DONEG ();
}
void morph_knockback12 ()
{
	float* const qg = qcvm->globals;
	qc::morph_knockback12 (game::self ());
	QCPP_DONEG ();
}
void morph_attack ()
{
	float* const qg = qcvm->globals;
	qc::morph_attack ();
	QCPP_DONEG ();
}
void morph_fire ()
{
	float* const qg = qcvm->globals;
	qc::morph_fire (game::self ());
	QCPP_DONEG ();
}
void morph_fire1 ()
{
	float* const qg = qcvm->globals;
	qc::morph_fire1 (game::self ());
	QCPP_DONEG ();
}
void morph_fire2 ()
{
	float* const qg = qcvm->globals;
	qc::morph_fire2 (game::self ());
	QCPP_DONEG ();
}
void morph_fire3 ()
{
	float* const qg = qcvm->globals;
	qc::morph_fire3 (game::self ());
	QCPP_DONEG ();
}
void morph_fire4 ()
{
	float* const qg = qcvm->globals;
	qc::morph_fire4 (game::self ());
	QCPP_DONEG ();
}
void morph_fire5 ()
{
	float* const qg = qcvm->globals;
	qc::morph_fire5 (game::self ());
	QCPP_DONEG ();
}
void morph_fire6 ()
{
	float* const qg = qcvm->globals;
	qc::morph_fire6 (game::self ());
	QCPP_DONEG ();
}
void morph_fire7 ()
{
	float* const qg = qcvm->globals;
	qc::morph_fire7 (game::self ());
	QCPP_DONEG ();
}
void morph_fire8 ()
{
	float* const qg = qcvm->globals;
	qc::morph_fire8 (game::self ());
	QCPP_DONEG ();
}
void morph_fire9 ()
{
	float* const qg = qcvm->globals;
	qc::morph_fire9 (game::self ());
	QCPP_DONEG ();
}
void morph_painA1 ()
{
	float* const qg = qcvm->globals;
	qc::morph_painA1 ();
	QCPP_DONEG ();
}
void morph_painA2 ()
{
	float* const qg = qcvm->globals;
	qc::morph_painA2 ();
	QCPP_DONEG ();
}
void morph_painA3 ()
{
	float* const qg = qcvm->globals;
	qc::morph_painA3 ();
	QCPP_DONEG ();
}
void morph_painA4 ()
{
	float* const qg = qcvm->globals;
	qc::morph_painA4 ();
	QCPP_DONEG ();
}
void morph_painA5 ()
{
	float* const qg = qcvm->globals;
	qc::morph_painA5 ();
	QCPP_DONEG ();
}
void morph_painA6 ()
{
	float* const qg = qcvm->globals;
	qc::morph_painA6 ();
	QCPP_DONEG ();
}
void morph_painA7 ()
{
	float* const qg = qcvm->globals;
	qc::morph_painA7 ();
	QCPP_DONEG ();
}
void morph_painA8 ()
{
	float* const qg = qcvm->globals;
	qc::morph_painA8 ();
	QCPP_DONEG ();
}
void morph_painA9 ()
{
	float* const qg = qcvm->globals;
	qc::morph_painA9 ();
	QCPP_DONEG ();
}
void morph_painA10 ()
{
	float* const qg = qcvm->globals;
	qc::morph_painA10 (game::self ());
	QCPP_DONEG ();
}
void morph_painB1 ()
{
	float* const qg = qcvm->globals;
	qc::morph_painB1 ();
	QCPP_DONEG ();
}
void morph_painB2 ()
{
	float* const qg = qcvm->globals;
	qc::morph_painB2 ();
	QCPP_DONEG ();
}
void morph_painB3 ()
{
	float* const qg = qcvm->globals;
	qc::morph_painB3 ();
	QCPP_DONEG ();
}
void morph_painB4 ()
{
	float* const qg = qcvm->globals;
	qc::morph_painB4 ();
	QCPP_DONEG ();
}
void morph_painB5 ()
{
	float* const qg = qcvm->globals;
	qc::morph_painB5 ();
	QCPP_DONEG ();
}
void morph_painB6 ()
{
	float* const qg = qcvm->globals;
	qc::morph_painB6 ();
	QCPP_DONEG ();
}
void morph_painB7 ()
{
	float* const qg = qcvm->globals;
	qc::morph_painB7 (game::self ());
	QCPP_DONEG ();
}
void morph_pain ()
{
	float* const qg = qcvm->globals;
	qc::morph_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void morph_die1 ()
{
	float* const qg = qcvm->globals;
	qc::morph_die1 ();
	QCPP_DONEG ();
}
void morph_die2 ()
{
	float* const qg = qcvm->globals;
	qc::morph_die2 ();
	QCPP_DONEG ();
}
void morph_die3 ()
{
	float* const qg = qcvm->globals;
	qc::morph_die3 ();
	QCPP_DONEG ();
}
void morph_die4 ()
{
	float* const qg = qcvm->globals;
	qc::morph_die4 ();
	QCPP_DONEG ();
}
void morph_die5 ()
{
	float* const qg = qcvm->globals;
	qc::morph_die5 ();
	QCPP_DONEG ();
}
void morph_die6 ()
{
	float* const qg = qcvm->globals;
	qc::morph_die6 ();
	QCPP_DONEG ();
}
void morph_die7 ()
{
	float* const qg = qcvm->globals;
	qc::morph_die7 ();
	QCPP_DONEG ();
}
void morph_die8 ()
{
	float* const qg = qcvm->globals;
	qc::morph_die8 ();
	QCPP_DONEG ();
}
void morph_die9 ()
{
	float* const qg = qcvm->globals;
	qc::morph_die9 (game::self ());
	QCPP_DONEG ();
}
void morph_die10 ()
{
	float* const qg = qcvm->globals;
	qc::morph_die10 ();
	QCPP_DONEG ();
}
void morph_die11 ()
{
	float* const qg = qcvm->globals;
	qc::morph_die11 ();
	QCPP_DONEG ();
}
void morph_die12 ()
{
	float* const qg = qcvm->globals;
	qc::morph_die12 ();
	QCPP_DONEG ();
}
void morph_die13 ()
{
	float* const qg = qcvm->globals;
	qc::morph_die13 ();
	QCPP_DONEG ();
}
void morph_die14 ()
{
	float* const qg = qcvm->globals;
	qc::morph_die14 ();
	QCPP_DONEG ();
}
void morph_die15 ()
{
	float* const qg = qcvm->globals;
	qc::morph_die15 ();
	QCPP_DONEG ();
}
void morph_die16 ()
{
	float* const qg = qcvm->globals;
	qc::morph_die16 ();
	QCPP_DONEG ();
}
void morph_die17 ()
{
	float* const qg = qcvm->globals;
	qc::morph_die17 ();
	QCPP_DONEG ();
}
void morph_die18 ()
{
	float* const qg = qcvm->globals;
	qc::morph_die18 ();
	QCPP_DONEG ();
}
void morph_die19 ()
{
	float* const qg = qcvm->globals;
	qc::morph_die19 ();
	QCPP_DONEG ();
}
void morph_die20 ()
{
	float* const qg = qcvm->globals;
	qc::morph_die20 ();
	QCPP_DONEG ();
}
void morph_die21 ()
{
	float* const qg = qcvm->globals;
	qc::morph_die21 (game::self ());
	QCPP_DONEG ();
}
void morph_die ()
{
	float* const qg = qcvm->globals;
	qc::morph_die (game::self ());
	QCPP_DONEG ();
}
void morph_wake1 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake1 (game::self ());
	QCPP_DONEG ();
}
void morph_wake2 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake2 ();
	QCPP_DONEG ();
}
void morph_wake3 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake3 ();
	QCPP_DONEG ();
}
void morph_wake4 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake4 ();
	QCPP_DONEG ();
}
void morph_wake5 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake5 ();
	QCPP_DONEG ();
}
void morph_wake6 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake6 ();
	QCPP_DONEG ();
}
void morph_wake7 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake7 ();
	QCPP_DONEG ();
}
void morph_wake8 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake8 ();
	QCPP_DONEG ();
}
void morph_wake9 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake9 ();
	QCPP_DONEG ();
}
void morph_wake10 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake10 ();
	QCPP_DONEG ();
}
void morph_wake11 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake11 ();
	QCPP_DONEG ();
}
void morph_wake12 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake12 ();
	QCPP_DONEG ();
}
void morph_wake13 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake13 ();
	QCPP_DONEG ();
}
void morph_wake14 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake14 ();
	QCPP_DONEG ();
}
void morph_wake15 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake15 (game::self ());
	QCPP_DONEG ();
}
void morph_wake16 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake16 ();
	QCPP_DONEG ();
}
void morph_wake17 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake17 ();
	QCPP_DONEG ();
}
void morph_wake18 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake18 ();
	QCPP_DONEG ();
}
void morph_wake20 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake20 ();
	QCPP_DONEG ();
}
void morph_wake21 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake21 ();
	QCPP_DONEG ();
}
void morph_wake22 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake22 ();
	QCPP_DONEG ();
}
void morph_wake23 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake23 ();
	QCPP_DONEG ();
}
void morph_wake24 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake24 ();
	QCPP_DONEG ();
}
void morph_wake25 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake25 ();
	QCPP_DONEG ();
}
void morph_wake26 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake26 ();
	QCPP_DONEG ();
}
void morph_wake27 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake27 ();
	QCPP_DONEG ();
}
void morph_wake28 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake28 ();
	QCPP_DONEG ();
}
void morph_wake29 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake29 ();
	QCPP_DONEG ();
}
void morph_wake30 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake30 ();
	QCPP_DONEG ();
}
void morph_wake31 ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake31 (game::self ());
	QCPP_DONEG ();
}
void morph_setup ()
{
	float* const qg = qcvm->globals;
	qc::morph_setup (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void morph_wake ()
{
	float* const qg = qcvm->globals;
	qc::morph_wake (game::self ());
	QCPP_DONEG ();
}
void morph_use ()
{
	float* const qg = qcvm->globals;
	qc::morph_use (game::self ());
	QCPP_DONEG ();
}
void morph_teleport ()
{
	float* const qg = qcvm->globals;
	qc::morph_teleport (game::self ());
	QCPP_DONEG ();
}
void monster_morph ()
{
	float* const qg = qcvm->globals;
	qc::monster_morph (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
