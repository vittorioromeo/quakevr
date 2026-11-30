// ad_mon_scorpion.cpp -- the game code of QuakeC's ad/ad_mon_scorpion.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_scorpion.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_scorpion.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int pos1 = 530;
constexpr int angles_y = 20;
constexpr int ad_pain_finished = 3035;
constexpr int ad_jumprange_x = 3540;
constexpr int ad_jumprange_y = 3541;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int checkbottom = 35;
constexpr int vectoangles = 44;
constexpr int pointcontents = 36;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int spawn = 13;
constexpr int setorigin = 3;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_pinch_idle1 = 16914;
constexpr int ad_pinch_idle2 = 16915;
constexpr int ad_pinch_idle3 = 16916;
constexpr int ad_pinch_idle4 = 16917;
constexpr int ad_pinch_idle5 = 16918;
constexpr int ad_pinch_idle6 = 16919;
constexpr int ad_pinch_idle7 = 16920;
constexpr int ad_pinch_idle8 = 16921;
constexpr int ad_pinch_idle9 = 16922;
constexpr int ad_pinch_idle10 = 16923;
constexpr int ad_pinch_walk1 = 16924;
constexpr int ad_pinch_walk2 = 16925;
constexpr int ad_pinch_walk3 = 16926;
constexpr int ad_pinch_walk4 = 16927;
constexpr int ad_pinch_walk5 = 16928;
constexpr int ad_pinch_walk6 = 16929;
constexpr int ad_pinch_walk7 = 16930;
constexpr int ad_pinch_walk8 = 16931;
constexpr int ad_pinch_run1 = 16932;
constexpr int ad_pinch_run2 = 16933;
constexpr int ad_pinch_run3 = 16934;
constexpr int ad_pinch_run4 = 16935;
constexpr int ad_pinch_run5 = 16936;
constexpr int ad_pinch_run6 = 16937;
constexpr int ad_pinch_run7 = 16938;
constexpr int ad_pinch_run8 = 16939;
constexpr int ad_pinch_melee = 16940;
constexpr int ad_pinch_claw1 = 16941;
constexpr int ad_pinch_claw2 = 16942;
constexpr int ad_pinch_claw3 = 16943;
constexpr int ad_pinch_claw4 = 16944;
constexpr int ad_pinch_claw5 = 16945;
constexpr int ad_pinch_claw6 = 16946;
constexpr int ad_pinch_claw7 = 16947;
constexpr int ad_pinch_claw8 = 16948;
constexpr int ad_pinch_claw9 = 16949;
constexpr int ad_pinch_claw10 = 16950;
constexpr int ad_pinch_tailsound = 16951;
constexpr int ad_pinch_tailspike = 16952;
constexpr int ad_pinch_tail1 = 16953;
constexpr int ad_pinch_tail2 = 16954;
constexpr int ad_pinch_tail3 = 16955;
constexpr int ad_pinch_tail4 = 16956;
constexpr int ad_pinch_tail5 = 16957;
constexpr int ad_pinch_tail6 = 16958;
constexpr int ad_pinch_tail7 = 16959;
constexpr int ad_pinch_tail8 = 16960;
constexpr int ad_pinch_tail9 = 16961;
constexpr int ad_pinch_tail10 = 16962;
constexpr int ad_pinch_tail11 = 16963;
constexpr int ad_pinch_jumptouch = 16964;
constexpr int ad_pinch_leap1 = 16965;
constexpr int ad_pinch_leap2 = 16966;
constexpr int ad_pinch_leap3 = 16967;
constexpr int ad_pinch_leap4 = 16968;
constexpr int ad_pinch_leap5 = 16969;
constexpr int ad_pinch_leap6 = 16970;
constexpr int ad_pinch_leap8 = 16971;
constexpr int ad_pinch_leap9 = 16972;
constexpr int ad_pinch_leap10 = 16973;
constexpr int ad_pinch_leap11 = 16974;
constexpr int ad_pinch_leap12 = 16975;
constexpr int ad_pinch_leap13 = 16976;
constexpr int ad_pinch_leap14 = 16977;
constexpr int ad_pinch_growangle = 16978;
constexpr int ad_pinch_grow1 = 16979;
constexpr int ad_pinch_grow2 = 16980;
constexpr int ad_pinch_grow3 = 16981;
constexpr int ad_pinch_grow4 = 16982;
constexpr int ad_pinch_grow5 = 16983;
constexpr int ad_pinch_grow6 = 16984;
constexpr int ad_pinch_grow7 = 16985;
constexpr int ad_pinch_grow8 = 16986;
constexpr int ad_pinch_grow9 = 16987;
constexpr int ad_pinch_grow10 = 16988;
constexpr int ad_pinch_grow = 16989;
constexpr int ad_pinch_painA1 = 16990;
constexpr int ad_pinch_painA2 = 16991;
constexpr int ad_pinch_painA3 = 16992;
constexpr int ad_pinch_painA4 = 16993;
constexpr int ad_pinch_painA5 = 16994;
constexpr int ad_pinch_painB1 = 16995;
constexpr int ad_pinch_painB2 = 16996;
constexpr int ad_pinch_painB3 = 16997;
constexpr int ad_pinch_painB4 = 16998;
constexpr int ad_pinch_painB5 = 16999;
constexpr int ad_pinch_pain = 17000;
constexpr int ad_pinch_die1 = 17001;
constexpr int ad_pinch_die2 = 17002;
constexpr int ad_pinch_die3 = 17003;
constexpr int ad_pinch_die4 = 17004;
constexpr int ad_pinch_die5 = 17005;
constexpr int ad_pinch_die6 = 17006;
constexpr int ad_pinch_die7 = 17007;
constexpr int ad_pinch_die8 = 17008;
constexpr int ad_pinch_die9 = 17009;
constexpr int ad_pinch_die10 = 17010;
constexpr int ad_pinch_die11 = 17011;
constexpr int ad_pinch_die = 17012;
constexpr int ad_monster_scorpion = 17013;
constexpr int ad_monster_wraithminion2 = 17014;
constexpr int ad_setup_scorpion = 17015;
constexpr int ad_minion_scorpion = 17016;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_scorpion.qc:48
void ad_pinch_idle1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_idle1, 2);
	// void() ad_pinch_idle1 =[ $ready6, ad_pinch_idle2 ] {ad_monster_idle_sound();ad_ai_stand();};
	QCPP_STATE(120.0f, G->ad_pinch_idle2);
	QCPP_CALL(578983, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(578984, 0, qct::ad_ai_stand);
}

// ad/ad_mon_scorpion.qc:49
void ad_pinch_idle2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_idle2, 2);
	// void() ad_pinch_idle2 =[ $ready7, ad_pinch_idle3 ] {ad_ai_stand();};
	QCPP_STATE(121.0f, G->ad_pinch_idle3);
	QCPP_CALL(578987, 0, qct::ad_ai_stand);
}

// ad/ad_mon_scorpion.qc:50
void ad_pinch_idle3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_idle3, 2);
	// void() ad_pinch_idle3 =[ $ready8, ad_pinch_idle4 ] {ad_ai_stand();};
	QCPP_STATE(122.0f, G->ad_pinch_idle4);
	QCPP_CALL(578990, 0, qct::ad_ai_stand);
}

// ad/ad_mon_scorpion.qc:51
void ad_pinch_idle4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_idle4, 2);
	// void() ad_pinch_idle4 =[ $ready9, ad_pinch_idle5 ] {ad_ai_stand();};
	QCPP_STATE(123.0f, G->ad_pinch_idle5);
	QCPP_CALL(578993, 0, qct::ad_ai_stand);
}

// ad/ad_mon_scorpion.qc:52
void ad_pinch_idle5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_idle5, 2);
	// void() ad_pinch_idle5 =[ $ready10, ad_pinch_idle6 ] {ad_ai_stand();};
	QCPP_STATE(124.0f, G->ad_pinch_idle6);
	QCPP_CALL(578996, 0, qct::ad_ai_stand);
}

// ad/ad_mon_scorpion.qc:53
void ad_pinch_idle6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_idle6, 2);
	// void() ad_pinch_idle6 =[ $ready11, ad_pinch_idle7 ] {ad_ai_stand();};
	QCPP_STATE(125.0f, G->ad_pinch_idle7);
	QCPP_CALL(578999, 0, qct::ad_ai_stand);
}

// ad/ad_mon_scorpion.qc:54
void ad_pinch_idle7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_idle7, 2);
	// void() ad_pinch_idle7 =[ $ready10, ad_pinch_idle8 ] {ad_ai_stand();};
	QCPP_STATE(124.0f, G->ad_pinch_idle8);
	QCPP_CALL(579002, 0, qct::ad_ai_stand);
}

// ad/ad_mon_scorpion.qc:55
void ad_pinch_idle8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_idle8, 2);
	// void() ad_pinch_idle8 =[ $ready9, ad_pinch_idle9 ] {ad_ai_stand();};
	QCPP_STATE(123.0f, G->ad_pinch_idle9);
	QCPP_CALL(579005, 0, qct::ad_ai_stand);
}

// ad/ad_mon_scorpion.qc:56
void ad_pinch_idle9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_idle9, 2);
	// void() ad_pinch_idle9 =[ $ready8, ad_pinch_idle10 ] {ad_ai_stand();};
	QCPP_STATE(122.0f, G->ad_pinch_idle10);
	QCPP_CALL(579008, 0, qct::ad_ai_stand);
}

// ad/ad_mon_scorpion.qc:57
void ad_pinch_idle10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_idle10, 2);
	// void() ad_pinch_idle10=[ $ready7, ad_pinch_idle1 ] {ad_ai_stand();};
	QCPP_STATE(121.0f, G->ad_pinch_idle1);
	QCPP_CALL(579011, 0, qct::ad_ai_stand);
}

// ad/ad_mon_scorpion.qc:60
void ad_pinch_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_walk1, 2);
	// void() ad_pinch_walk1 =[ $walk2,  ad_pinch_walk2 ] {ad_monster_idle_sound();ad_ai_walk(3);};
	QCPP_STATE(170.0f, G->ad_pinch_walk2);
	QCPP_CALL(579014, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(579016, 1, qct::ad_ai_walk);
}

// ad/ad_mon_scorpion.qc:61
void ad_pinch_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_walk2, 3);
	// void() ad_pinch_walk2 =[ $walk4,  ad_pinch_walk3 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(2);};
	QCPP_STATE(172.0f, G->ad_pinch_walk3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(579020, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(579022, 1, qct::ad_ai_walk);
}

// ad/ad_mon_scorpion.qc:62
void ad_pinch_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_walk3, 3);
	// void() ad_pinch_walk3 =[ $walk6,  ad_pinch_walk4 ] {ad_ai_walk(3);};
	QCPP_STATE(174.0f, G->ad_pinch_walk4);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(579026, 1, qct::ad_ai_walk);
}

// ad/ad_mon_scorpion.qc:63
void ad_pinch_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_walk4, 3);
	// void() ad_pinch_walk4 =[ $walk8,  ad_pinch_walk5 ] {ad_ai_walk(4);};
	QCPP_STATE(176.0f, G->ad_pinch_walk5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(579030, 1, qct::ad_ai_walk);
}

// ad/ad_mon_scorpion.qc:64
void ad_pinch_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_walk5, 3);
	// void() ad_pinch_walk5 =[ $walk10, ad_pinch_walk6 ] {ad_ai_walk(3);};
	QCPP_STATE(178.0f, G->ad_pinch_walk6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(579034, 1, qct::ad_ai_walk);
}

// ad/ad_mon_scorpion.qc:65
void ad_pinch_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_walk6, 3);
	// void() ad_pinch_walk6 =[ $walk12, ad_pinch_walk7 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(2);};
	QCPP_STATE(180.0f, G->ad_pinch_walk7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(579038, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(579040, 1, qct::ad_ai_walk);
}

// ad/ad_mon_scorpion.qc:66
void ad_pinch_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_walk7, 3);
	// void() ad_pinch_walk7 =[ $walk14, ad_pinch_walk8 ] {ad_ai_walk(3);};
	QCPP_STATE(182.0f, G->ad_pinch_walk8);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(579044, 1, qct::ad_ai_walk);
}

// ad/ad_mon_scorpion.qc:67
void ad_pinch_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_walk8, 3);
	// void() ad_pinch_walk8 =[ $walk16, ad_pinch_walk1 ] {ad_ai_walk(4);};
	QCPP_STATE(184.0f, G->ad_pinch_walk1);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(579048, 1, qct::ad_ai_walk);
}

// ad/ad_mon_scorpion.qc:70
void ad_pinch_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_run1, 2);
	// void() ad_pinch_run1 =[ $walk1,  ad_pinch_run2 ] {ad_monster_idle_sound();ad_ai_run(5);};
	QCPP_STATE(169.0f, G->ad_pinch_run2);
	QCPP_CALL(579051, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(579053, 1, qct::ad_ai_run);
}

// ad/ad_mon_scorpion.qc:71
void ad_pinch_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_run2, 3);
	// void() ad_pinch_run2 =[ $walk3,  ad_pinch_run3 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(4);};
	QCPP_STATE(171.0f, G->ad_pinch_run3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(579057, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(579059, 1, qct::ad_ai_run);
}

// ad/ad_mon_scorpion.qc:72
void ad_pinch_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_run3, 3);
	// void() ad_pinch_run3 =[ $walk5,  ad_pinch_run4 ] {ad_ai_run(5);};
	QCPP_STATE(173.0f, G->ad_pinch_run4);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(579063, 1, qct::ad_ai_run);
}

// ad/ad_mon_scorpion.qc:73
void ad_pinch_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_run4, 3);
	// void() ad_pinch_run4 =[ $walk7,  ad_pinch_run5 ] {ad_ai_run(6);};
	QCPP_STATE(175.0f, G->ad_pinch_run5);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(579067, 1, qct::ad_ai_run);
}

// ad/ad_mon_scorpion.qc:74
void ad_pinch_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_run5, 3);
	// void() ad_pinch_run5 =[ $walk9,  ad_pinch_run6 ] {ad_ai_run(5);};
	QCPP_STATE(177.0f, G->ad_pinch_run6);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(579071, 1, qct::ad_ai_run);
}

// ad/ad_mon_scorpion.qc:75
void ad_pinch_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_run6, 3);
	// void() ad_pinch_run6 =[ $walk11, ad_pinch_run7 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(4);};
	QCPP_STATE(179.0f, G->ad_pinch_run7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(579075, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(579077, 1, qct::ad_ai_run);
}

// ad/ad_mon_scorpion.qc:76
void ad_pinch_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_run7, 3);
	// void() ad_pinch_run7 =[ $walk13, ad_pinch_run8 ] {ad_ai_run(5);};
	QCPP_STATE(181.0f, G->ad_pinch_run8);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(579081, 1, qct::ad_ai_run);
}

// ad/ad_mon_scorpion.qc:77
void ad_pinch_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_run8, 3);
	// void() ad_pinch_run8 =[ $walk15, ad_pinch_run1 ] {ad_ai_run(6);};
	QCPP_STATE(183.0f, G->ad_pinch_run1);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(579085, 1, qct::ad_ai_run);
}

// ad/ad_mon_scorpion.qc:83
void ad_pinch_melee (float ad_side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_melee, 2);
	float ad_ldmg;
	int t0;
	// if (!self.enemy) return;
	if (!E(G->self)->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		return;
	}
	// ad_ai_charge(10);       // Get closer for extra bite
	qc::ad_ai_charge(10.0f);
	// ad_ai_damagebreakable(10);     // Damage any breakables
	qc::ad_ai_damagebreakable(10.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEESCORPION,ad_FALSE), ad_FALSE, ad_FALSE)) return; // Too far away // AD support: reach and melee arc (fight.qc V
	F(OFS_PARM0) = qc::ad_ai_checkmelee(G->VR_TD_FROM_, G->cVR_OffHand);
	F(OFS_PARM1) = G->cVR_OffHand;
	F(OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL(579104, 3, qct::VR_MeleeBlow);
	if (!QI(F(OFS_RETURN)))
	{
		return;
	}
	// if (!self.enemy.takedamage) return;
	if (!QI(E(E(G->self)->enemy)->takedamage))
	{
		return;
	}
	// if (self.ad_meleeattack < 1) sound(self, ad_CHAN_WEAPON, "scorpion/clawattack1.wav", ad_TRUE, ad_TRUE);
	if (E(G->self)->ad_meleeattack < 1.0f)
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(69387, "scorpion/clawattack1.wav"), G->TRUE_, G->TRUE_);
		// else sound(self, ad_CHAN_WEAPON, "scorpion/clawattack2.wav", ad_TRUE, ad_TRUE);
	}
	else
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(69388, "scorpion/clawattack2.wav"), G->TRUE_, G->TRUE_);
		// self.ad_meleeattack = 1 - self.ad_meleeattack;
	}
	game::self ().set (&qfields::ad_meleeattack, 1.0f - E(G->self)->ad_meleeattack);
	// ad_ldmg = (random() + random() + random()) * 4;
	t0 = QI(qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	ad_ldmg = QF(t0) * 4.0f;
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage(QI(E(G->self)->enemy.bits ()), G->self.ofs (), G->self.ofs (), ad_ldmg, G->TRUE_);
	// ad_SpawnMeatSpray (self, self.enemy, ad_side);
	qc::ad_SpawnMeatSpray(G->self.ofs (), QI(E(G->self)->enemy.bits ()), ad_side);
	// };
}

// ad/ad_mon_scorpion.qc:108
void ad_pinch_claw1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_claw1, 2);
	// void() ad_pinch_claw1 =[ $attackB2,  ad_pinch_claw2 ] {ad_ai_face();};
	QCPP_STATE(26.0f, G->ad_pinch_claw2);
	QCPP_CALL(579154, 0, qct::ad_ai_face);
}

// ad/ad_mon_scorpion.qc:109
void ad_pinch_claw2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_claw2, 2);
	// void() ad_pinch_claw2 =[ $attackB4,  ad_pinch_claw3 ] {ad_ai_face();};
	QCPP_STATE(28.0f, G->ad_pinch_claw3);
	QCPP_CALL(579157, 0, qct::ad_ai_face);
}

// ad/ad_mon_scorpion.qc:110
void ad_pinch_claw3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_claw3, 2);
	// void() ad_pinch_claw3 =[ $attackB6,  ad_pinch_claw4 ] {ad_ai_face();};
	QCPP_STATE(30.0f, G->ad_pinch_claw4);
	QCPP_CALL(579160, 0, qct::ad_ai_face);
}

// ad/ad_mon_scorpion.qc:111
void ad_pinch_claw4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_claw4, 3);
	// void() ad_pinch_claw4 =[ $attackB8,  ad_pinch_claw5 ] {ad_pinch_melee(-100);};
	QCPP_STATE(32.0f, G->ad_pinch_claw5);
	F(OFS_PARM0) = -100.0f;
	QCPP_CALL(579164, 1, qct::ad_pinch_melee);
}

// ad/ad_mon_scorpion.qc:112
void ad_pinch_claw5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_claw5, 2);
	// void() ad_pinch_claw5 =[ $attackB10,  ad_pinch_claw6 ] {ad_ai_face();};
	QCPP_STATE(34.0f, G->ad_pinch_claw6);
	QCPP_CALL(579167, 0, qct::ad_ai_face);
}

// ad/ad_mon_scorpion.qc:113
void ad_pinch_claw6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_claw6, 2);
	// void() ad_pinch_claw6 =[ $attackB12,  ad_pinch_claw7 ] {ad_ai_face();};
	QCPP_STATE(36.0f, G->ad_pinch_claw7);
	QCPP_CALL(579170, 0, qct::ad_ai_face);
}

// ad/ad_mon_scorpion.qc:114
void ad_pinch_claw7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_claw7, 3);
	// void() ad_pinch_claw7 =[ $attackB14,  ad_pinch_claw8 ] {ad_pinch_melee(100);};
	QCPP_STATE(38.0f, G->ad_pinch_claw8);
	F(OFS_PARM0) = 100.0f;
	QCPP_CALL(579174, 1, qct::ad_pinch_melee);
}

// ad/ad_mon_scorpion.qc:115
void ad_pinch_claw8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_claw8, 2);
	// void() ad_pinch_claw8 = [ $attackB16,  ad_pinch_claw9 ] {};
	QCPP_STATE(40.0f, G->ad_pinch_claw9);
}

// ad/ad_mon_scorpion.qc:116
void ad_pinch_claw9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_claw9, 2);
	// void() ad_pinch_claw9 = [ $attackB18,  ad_pinch_claw10 ] {};
	QCPP_STATE(42.0f, G->ad_pinch_claw10);
}

// ad/ad_mon_scorpion.qc:117
void ad_pinch_claw10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_claw10, 2);
	// void() ad_pinch_claw10 =[ $attackB20,  ad_pinch_run1 ] {};
	QCPP_STATE(44.0f, G->ad_pinch_run1);
}

// ad/ad_mon_scorpion.qc:126
void ad_pinch_tailsound ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_tailsound, 3);
	const Ent self = game::self ();
	// if (self.ad_meleeattack < 1) sound(self, ad_CHAN_WEAPON, "scorpion/tailfire1.wav", ad_TRUE, ad_TRUE);
	if (self->ad_meleeattack < 1.0f)
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(69389, "scorpion/tailfire1.wav"), G->TRUE_, G->TRUE_);
		// else sound(self, ad_CHAN_WEAPON, "scorpion/tailfire2.wav", ad_TRUE, ad_TRUE);
	}
	else
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(69390, "scorpion/tailfire2.wav"), G->TRUE_, G->TRUE_);
		// self.ad_meleeattack = 1 - self.ad_meleeattack;
	}
	self.set (&qfields::ad_meleeattack, 1.0f - self->ad_meleeattack);
	// };
}

// ad/ad_mon_scorpion.qc:134
void ad_pinch_tailspike (glm::vec3 ad_tailofs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_tailspike, 2);
	const Ent self = game::self ();
	int t0, t1;
	glm::vec3 ad_org, ad_dir, v0;
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// ad_ai_face();
	qc::ad_ai_face();
	// ad_pinch_tailsound();
	qc::ad_pinch_tailsound();
	// self.ad_attack_speed = ad_SPEED_SCORPTAIL + (ad_skill * ad_SPEED_SCORPSKILL);
	self.set (&qfields::ad_attack_speed, G->GH_HOLD_SPEED_ + (G->ad_skill * G->VR_SHOVE_MINSPEED_));
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(ad_tailofs);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(ad_tailofs);
	// ad_dir = self.enemy.origin + v_right*(ad_TAILOFFSET*3);
	ad_dir = E(self->enemy)->origin + (G->v_right * 24.0f);
	// ad_dir = normalize(ad_dir - ad_org);
	ad_dir = qbi::normalize(ad_dir - ad_org);
	// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_SCORP, self.ad_attack_speed+random()*25);
	t0 = QI(self->ad_attack_speed);
	t1 = QI(qbi::random() * 25.0f);
	qc::ad_launch_projectile(ad_org, ad_dir, G->ad_CT_PROJ_SCORP, QF(t0) + QF(t1));
	// ad_dir = self.enemy.origin;
	ad_dir = E(self->enemy)->origin;
	// ad_dir = normalize(ad_dir - ad_org);
	ad_dir = qbi::normalize(ad_dir - ad_org);
	// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_SCORP, self.ad_attack_speed+random()*25);
	t0 = QI(self->ad_attack_speed);
	t1 = QI(qbi::random() * 25.0f);
	qc::ad_launch_projectile(ad_org, ad_dir, G->ad_CT_PROJ_SCORP, QF(t0) + QF(t1));
	// ad_dir = self.enemy.origin - v_right*(ad_TAILOFFSET*3);
	ad_dir = E(self->enemy)->origin - (G->v_right * 24.0f);
	// ad_dir = normalize(ad_dir - ad_org);
	ad_dir = qbi::normalize(ad_dir - ad_org);
	// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_SCORP, self.ad_attack_speed+random()*25);
	t0 = QI(self->ad_attack_speed);
	t1 = QI(qbi::random() * 25.0f);
	qc::ad_launch_projectile(ad_org, ad_dir, G->ad_CT_PROJ_SCORP, QF(t0) + QF(t1));
	// }
}

// ad/ad_mon_scorpion.qc:161
void ad_pinch_tail1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_tail1, 2);
	const Ent self = game::self ();
	// void() ad_pinch_tail1 =[ $attackA2,  ad_pinch_tail2 ] {ad_ai_face();
	QCPP_STATE(1.0f, G->ad_pinch_tail2);
	qc::ad_ai_face();
	// if (self.lefty < 1) sound (self, ad_CHAN_VOICE, "scorpion/tailattack1.wav", 1, ad_ATTN_NORM);
	if (self->lefty < 1.0f)
	{
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(69391, "scorpion/tailattack1.wav"), 1.0f, G->TRUE_);
		// else sound (self, ad_CHAN_VOICE, "scorpion/tailattack2.wav", 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(69392, "scorpion/tailattack2.wav"), 1.0f, G->TRUE_);
		// self.lefty = 1 - self.lefty;
	}
	self.set (&qfields::lefty, 1.0f - self->lefty);
	// };
}

// ad/ad_mon_scorpion.qc:166
void ad_pinch_tail2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_tail2, 2);
	// void() ad_pinch_tail2 =[ $attackA4,  ad_pinch_tail3 ] {ad_ai_face();};
	QCPP_STATE(3.0f, G->ad_pinch_tail3);
	QCPP_CALL(579293, 0, qct::ad_ai_face);
}

// ad/ad_mon_scorpion.qc:167
void ad_pinch_tail3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_tail3, 2);
	// void() ad_pinch_tail3 =[ $attackA6,  ad_pinch_tail4 ] {ad_ai_face();};
	QCPP_STATE(5.0f, G->ad_pinch_tail4);
	QCPP_CALL(579296, 0, qct::ad_ai_face);
}

// ad/ad_mon_scorpion.qc:168
void ad_pinch_tail4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_tail4, 2);
	// void() ad_pinch_tail4 =[ $attackA8,  ad_pinch_tail5 ] {ad_ai_face();};
	QCPP_STATE(7.0f, G->ad_pinch_tail5);
	QCPP_CALL(579299, 0, qct::ad_ai_face);
}

// ad/ad_mon_scorpion.qc:169
void ad_pinch_tail5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_tail5, 2);
	// void() ad_pinch_tail5 =[ $attackA10,  ad_pinch_tail6 ] {ad_ai_face();};
	QCPP_STATE(9.0f, G->ad_pinch_tail6);
	QCPP_CALL(579302, 0, qct::ad_ai_face);
}

// ad/ad_mon_scorpion.qc:170
void ad_pinch_tail6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_tail6, 2);
	// void() ad_pinch_tail6 =[ $attackA12,  ad_pinch_tail7 ] {ad_ai_face();ad_pinch_tailsound();};
	QCPP_STATE(11.0f, G->ad_pinch_tail7);
	QCPP_CALL(579305, 0, qct::ad_ai_face);
	QCPP_CALL(579306, 0, qct::ad_pinch_tailsound);
}

// ad/ad_mon_scorpion.qc:171
void ad_pinch_tail7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_tail7, 4);
	bool t0;
	// void() ad_pinch_tail7 =[ $attackA14,  ad_pinch_tail8 ] {
	QCPP_STATE(13.0f, G->ad_pinch_tail8);
	// if (VR_AimCone_Wait(ad_pinch_tail7, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_pinch_tail7.num (), G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ad_pinch_tailspike('32 8 14');};
	qc::ad_pinch_tailspike(glm::vec3(32.0f, 8.0f, 14.0f));
}

// ad/ad_mon_scorpion.qc:174
void ad_pinch_tail8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_tail8, 2);
	// void() ad_pinch_tail8 = [ $attackA16,  ad_pinch_tail9 ] {ad_pinch_tailsound();};
	QCPP_STATE(15.0f, G->ad_pinch_tail9);
	QCPP_CALL(579319, 0, qct::ad_pinch_tailsound);
}

// ad/ad_mon_scorpion.qc:175
void ad_pinch_tail9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_tail9, 2);
	// void() ad_pinch_tail9 = [ $attackA18,  ad_pinch_tail10 ] {ad_ai_face();};
	QCPP_STATE(17.0f, G->ad_pinch_tail10);
	QCPP_CALL(579322, 0, qct::ad_ai_face);
}

// ad/ad_mon_scorpion.qc:176
void ad_pinch_tail10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_tail10, 2);
	// void() ad_pinch_tail10 =[ $attackA20,  ad_pinch_tail11 ] {};
	QCPP_STATE(19.0f, G->ad_pinch_tail11);
}

// ad/ad_mon_scorpion.qc:177
void ad_pinch_tail11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_tail11, 2);
	// void() ad_pinch_tail11 =[ $attackA22,  ad_pinch_run1 ] {ad_ai_face();};
	QCPP_STATE(21.0f, G->ad_pinch_run1);
	QCPP_CALL(579327, 0, qct::ad_ai_face);
}

// ad/ad_mon_scorpion.qc:183
void ad_pinch_jumptouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_jumptouch, 3);
	float t0;
	// if (self.health <= 0) return;
	if (E(G->self)->health <= 0.0f)
	{
		return;
	}
	// ad_ai_jumpbreakable(20);   // Damage any breakables
	qc::ad_ai_jumpbreakable(20.0f);
	// self.touch = ad_SUB_Null;   // No more touching
	game::self ().set (&qfields::touch, G->ad_SUB_Null);
	// self.count = self.count + 1; //Total amount of touch jumps
	game::self ().set (&qfields::count, E(G->self)->count + 1.0f);
	// self.think = self.ad_th_jumpexit; // Exit frame
	game::self ().set (&qfields::think, E(G->self)->ad_th_jumpexit);
	// self.ad_jumptouch = other;   // Keep track of touch target
	game::self ().set (&qfields::ad_jumptouch, G->other);
	// if (self.ad_classgroup != other.ad_classgroup && other.takedamage) {
	t0 = E(G->self)->ad_classgroup != E(G->other)->ad_classgroup;
	if (t0 && E(G->other)->takedamage)
	{
		// sound (self, ad_CHAN_VOICE, "scorpion/jumphit.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(69396, "scorpion/jumphit.wav"), 1.0f, G->TRUE_);
		// ad_BleedDeBuff(other);
		qc::ad_BleedDeBuff(G->other.ofs ());
		// ad_spawn_touchblood (self, self.enemy, 100);
		qc::ad_spawn_touchblood(G->self.ofs (), QI(E(G->self)->enemy.bits ()), 100.0f);
	}
	// if (!checkbottom(self)) {
	t0 = QBUILTINF(qb::checkbottom, G->self);
	if (!QI(t0))
	{
		// if (self.flags & ad_FL_ONGROUND) {
		if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// if (self.count < 2)  self.think = self.ad_th_jump;
			if (E(G->self)->count < 2.0f)
			{
				game::self ().set (&qfields::think, E(G->self)->ad_th_jump);
			}
			// self.nextthink = time + 0.1;
		}
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_scorpion.qc:213
void ad_pinch_leap1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_leap1, 2);
	const Ent self = game::self ();
	// void() ad_pinch_leap1 =[ $attackC1, ad_pinch_leap2 ] {ad_ai_face();
	QCPP_STATE(52.0f, G->ad_pinch_leap2);
	qc::ad_ai_face();
	// self.jump_flag = time + ad_MONAI_JUMPSCORPTIME;
	self.set (&qfields::jump_flag, G->time + G->TRUE_);
	// if (self.lefty < 1) sound (self, ad_CHAN_VOICE, "scorpion/jumpattack1.wav", 1, ad_ATTN_NORM);
	if (self->lefty < 1.0f)
	{
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(69397, "scorpion/jumpattack1.wav"), 1.0f, G->TRUE_);
		// else sound (self, ad_CHAN_VOICE, "scorpion/jumpattack2.wav", 1, ad_ATTN_NORM);
	}
	else
	{
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(69398, "scorpion/jumpattack2.wav"), 1.0f, G->TRUE_);
		// self.lefty = 1 - self.lefty;
	}
	self.set (&qfields::lefty, 1.0f - self->lefty);
	// };
}

// ad/ad_mon_scorpion.qc:219
void ad_pinch_leap2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_leap2, 2);
	// void() ad_pinch_leap2 =[ $attackC3, ad_pinch_leap3 ] {ad_ai_face(); };
	QCPP_STATE(54.0f, G->ad_pinch_leap3);
	QCPP_CALL(579409, 0, qct::ad_ai_face);
}

// ad/ad_mon_scorpion.qc:220
void ad_pinch_leap3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_leap3, 2);
	const Ent self = game::self ();
	float t0;
	glm::vec3 v0;
	// void() ad_pinch_leap3 =[ $attackC5, ad_pinch_leap4 ] {ad_ai_face();
	QCPP_STATE(56.0f, G->ad_pinch_leap4);
	qc::ad_ai_face();
	// self.ad_attack_speed = self.ad_jumpdist_x + (random()*self.ad_jumpdist_z);
	t0 = self->ad_jumpdist.x;
	F(OFS_RETURN) = qbi::random();
	t0 = t0 + (F(OFS_RETURN) * self->ad_jumpdist.z);
	self.set (&qfields::ad_attack_speed, t0);
	// self.pos2 = self.enemy.origin + '0 0 24';
	v0 = E(self->enemy)->origin + glm::vec3(0.0f, 0.0f, 24.0f);
	self.set (&qfields::pos2, v0);
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.pos2, self.ad_attack_speed);
	F(OFS_RETURN) = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, self->origin, self->pos2, self->ad_attack_speed);
	self.set (&qfields::ad_attack_elev, F(OFS_RETURN));
	// self.pos1 = vectoangles(self.pos2 - self.origin);
	QBUILTIN(qb::vectoangles, self->pos2 - self->origin);
	self.set (&qfields::pos1, QV(OFS_RETURN));
	// self.pos1_x = -self.ad_attack_elev;
	QSETF(G->self, fld::pos1, 579440, 0.0f - self->ad_attack_elev);
	// makevectors (self.pos1);
	QBUILTIN(qb::makevectors, self->pos1);
	// self.velocity = v_forward * self.ad_attack_speed;
	v0 = G->v_forward * self->ad_attack_speed;
	self.set (&qfields::velocity, v0);
	// self.jump_flag = time + ad_MONAI_JUMPSCORPTIME;
	self.set (&qfields::jump_flag, G->time + G->TRUE_);
	// self.touch = ad_pinch_jumptouch;
	self.set (&qfields::touch, G->ad_pinch_jumptouch);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_);
	self.set (&qfields::flags, t0);
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_scorpion.qc:239
void ad_pinch_leap4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_leap4, 2);
	// void() ad_pinch_leap4 =[ $attackC7, ad_pinch_leap5 ] {ad_ai_face();};
	QCPP_STATE(58.0f, G->ad_pinch_leap5);
	QCPP_CALL(579464, 0, qct::ad_ai_face);
}

// ad/ad_mon_scorpion.qc:240
void ad_pinch_leap5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_leap5, 2);
	// void() ad_pinch_leap5 =[ $attackC8, ad_pinch_leap6 ] {ad_ai_face();};
	QCPP_STATE(59.0f, G->ad_pinch_leap6);
	QCPP_CALL(579467, 0, qct::ad_ai_face);
}

// ad/ad_mon_scorpion.qc:241
void ad_pinch_leap6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_leap6, 3);
	const Ent self = game::self ();
	float t0, t1;
	// void() ad_pinch_leap6 =[ $attackC9, ad_pinch_leap8 ] {
	QCPP_STATE(60.0f, G->ad_pinch_leap8);
	// if (ad_CheckZeroVector(self.velocity) || self.oldorigin == self.origin) {
	t0 = qc::ad_CheckZeroVector(self->velocity);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = qveq(self->oldorigin, self->origin);
	}
	if (t0 || t1)
	{
		// self.ideal_yaw = random() * 360; //random jump angle
		t0 = qbi::random() * 360.0f;
		self.set (&qfields::ideal_yaw, t0);
		// self.think = ad_pinch_leap3;
		self.set (&qfields::think, G->ad_pinch_leap3);
	}
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_scorpion.qc:251
void ad_pinch_leap8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_leap8, 3);
	// void() ad_pinch_leap8 =[ $attackC10, ad_pinch_leap9 ] {ad_ai_charge(4);};
	QCPP_STATE(61.0f, G->ad_pinch_leap9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(579492, 1, qct::ad_ai_charge);
}

// ad/ad_mon_scorpion.qc:252
void ad_pinch_leap9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_leap9, 3);
	// void() ad_pinch_leap9 =[ $attackC11, ad_pinch_leap10] {ad_ai_charge(4);};
	QCPP_STATE(62.0f, G->ad_pinch_leap10);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(579496, 1, qct::ad_ai_charge);
}

// ad/ad_mon_scorpion.qc:253
void ad_pinch_leap10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_leap10, 3);
	// void() ad_pinch_leap10 =[ $attackC12, ad_pinch_leap11] {ad_ai_charge(4);};
	QCPP_STATE(63.0f, G->ad_pinch_leap11);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(579500, 1, qct::ad_ai_charge);
}

// ad/ad_mon_scorpion.qc:254
void ad_pinch_leap11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_leap11, 3);
	// void() ad_pinch_leap11 =[ $attackC14, ad_pinch_leap12] {ad_ai_charge(4);};
	QCPP_STATE(65.0f, G->ad_pinch_leap12);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(579504, 1, qct::ad_ai_charge);
}

// ad/ad_mon_scorpion.qc:255
void ad_pinch_leap12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_leap12, 3);
	// void() ad_pinch_leap12 =[ $attackC16, ad_pinch_leap13] {ad_ai_charge(4);};
	QCPP_STATE(67.0f, G->ad_pinch_leap13);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(579508, 1, qct::ad_ai_charge);
}

// ad/ad_mon_scorpion.qc:256
void ad_pinch_leap13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_leap13, 4);
	const Ent self = game::self ();
	float t0, t1;
	// void() ad_pinch_leap13 =[ $attackC18, ad_pinch_leap14] {
	QCPP_STATE(69.0f, G->ad_pinch_leap14);
	// if (ad_ai_checkmelee(ad_MONAI_MELEESCORPION,ad_FALSE) && self.enemy.health > 0)
	t0 = qc::ad_ai_checkmelee(G->VR_TD_FROM_, G->cVR_OffHand);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(self->enemy)->health > 0.0f;
	}
	if (t0 && t1)
	{
		// self.think = ad_pinch_claw2;
		self.set (&qfields::think, G->ad_pinch_claw2);
	}
	// };
}

// ad/ad_mon_scorpion.qc:260
void ad_pinch_leap14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_leap14, 2);
	// void() ad_pinch_leap14 =[ $attackC20, ad_pinch_run1 ] {};
	QCPP_STATE(71.0f, G->ad_pinch_run1);
}

// ad/ad_mon_scorpion.qc:265
void ad_pinch_growangle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_growangle, 6);
	const Ent self = game::self ();
	float t0;
	// void() ad_pinch_growangle = {self.angles_y = self.angles_y + self.lefty;};
	t0 = self->angles.y + self->lefty;
	QSETF(G->self, fld::angles_y, 579530, t0);
}

// ad/ad_mon_scorpion.qc:266
void ad_pinch_grow1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_grow1, 2);
	// void() ad_pinch_grow1 = [ $grow1, ad_pinch_grow2 ] {};
	QCPP_STATE(105.0f, G->ad_pinch_grow2);
}

// ad/ad_mon_scorpion.qc:267
void ad_pinch_grow2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_grow2, 2);
	// void() ad_pinch_grow2 = [ $grow2, ad_pinch_grow3 ] {ad_pinch_growangle();};
	QCPP_STATE(106.0f, G->ad_pinch_grow3);
	QCPP_CALL(579536, 0, qct::ad_pinch_growangle);
}

// ad/ad_mon_scorpion.qc:268
void ad_pinch_grow3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_grow3, 2);
	// void() ad_pinch_grow3 = [ $grow3, ad_pinch_grow4 ] {ad_pinch_growangle();};
	QCPP_STATE(107.0f, G->ad_pinch_grow4);
	QCPP_CALL(579539, 0, qct::ad_pinch_growangle);
}

// ad/ad_mon_scorpion.qc:269
void ad_pinch_grow4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_grow4, 2);
	// void() ad_pinch_grow4 = [ $grow4, ad_pinch_grow5 ] {ad_pinch_growangle();};
	QCPP_STATE(108.0f, G->ad_pinch_grow5);
	QCPP_CALL(579542, 0, qct::ad_pinch_growangle);
}

// ad/ad_mon_scorpion.qc:270
void ad_pinch_grow5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_grow5, 2);
	// void() ad_pinch_grow5 = [ $grow5, ad_pinch_grow6 ] {ad_pinch_growangle();};
	QCPP_STATE(109.0f, G->ad_pinch_grow6);
	QCPP_CALL(579545, 0, qct::ad_pinch_growangle);
}

// ad/ad_mon_scorpion.qc:271
void ad_pinch_grow6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_grow6, 2);
	// void() ad_pinch_grow6 = [ $grow6, ad_pinch_grow7 ] {ad_pinch_growangle();};
	QCPP_STATE(110.0f, G->ad_pinch_grow7);
	QCPP_CALL(579548, 0, qct::ad_pinch_growangle);
}

// ad/ad_mon_scorpion.qc:272
void ad_pinch_grow7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_grow7, 2);
	// void() ad_pinch_grow7 = [ $grow7, ad_pinch_grow8 ] {ad_pinch_growangle();};
	QCPP_STATE(111.0f, G->ad_pinch_grow8);
	QCPP_CALL(579551, 0, qct::ad_pinch_growangle);
}

// ad/ad_mon_scorpion.qc:273
void ad_pinch_grow8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_grow8, 2);
	// void() ad_pinch_grow8 = [ $grow8, ad_pinch_grow9 ] {ad_pinch_growangle();};
	QCPP_STATE(112.0f, G->ad_pinch_grow9);
	QCPP_CALL(579554, 0, qct::ad_pinch_growangle);
}

// ad/ad_mon_scorpion.qc:274
void ad_pinch_grow9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_grow9, 2);
	// void() ad_pinch_grow9 = [ $grow9, ad_pinch_grow10] {ad_pinch_growangle();};
	QCPP_STATE(113.0f, G->ad_pinch_grow10);
	QCPP_CALL(579557, 0, qct::ad_pinch_growangle);
}

// ad/ad_mon_scorpion.qc:275
void ad_pinch_grow10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_grow10, 3);
	const Ent self = game::self ();
	float t0;
	// void() ad_pinch_grow10= [ $grow10, ad_pinch_run1 ] {
	QCPP_STATE(114.0f, G->ad_pinch_run1);
	// if (pointcontents(self.origin) == ad_CONTENT_SOLID) {
	QBUILTIN(qb::pointcontents, self->origin);
	if (F(OFS_RETURN) == G->CONTENT_SOLID_)
	{
		// self.health = self.ad_gibhealth;
		self.set (&qfields::health, self->ad_gibhealth);
		// ad_Killed(self, self);
		qc::ad_Killed(G->self.ofs (), G->self.ofs ());
		// };
		return;
	}
	// self.angles_y = self.angles_y + self.lefty;
	t0 = self->angles.y + self->lefty;
	QSETF(G->self, fld::angles_y, 579574, t0);
	// ad_FoundHuntTarget(ad_TRUE);
	qc::ad_FoundHuntTarget(G->TRUE_);
	// self.ad_th_stand = ad_pinch_idle1;
	self.set (&qfields::ad_th_stand, G->ad_pinch_idle1);
	// self.ad_th_walk = ad_pinch_walk1;
	self.set (&qfields::ad_th_walk, G->ad_pinch_walk1);
	// self.ad_th_run = ad_pinch_run1;
	self.set (&qfields::ad_th_run, G->ad_pinch_run1);
	// self.ad_th_melee = ad_pinch_claw1;
	self.set (&qfields::ad_th_melee, G->ad_pinch_claw1);
	// self.ad_th_missile = ad_pinch_tail1;
	self.set (&qfields::ad_th_missile, G->ad_pinch_tail1);
	// };
}

// ad/ad_mon_scorpion.qc:299
void ad_pinch_grow ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_grow, 7);
	const Ent self = game::self ();
	int t0;
	// self.ad_th_stand = self.ad_th_walk = self.ad_th_run  = ad_SUB_Null;
	self.set (&qfields::ad_th_run, G->ad_SUB_Null);
	self.set (&qfields::ad_th_walk, G->ad_SUB_Null);
	self.set (&qfields::ad_th_stand, G->ad_SUB_Null);
	// if (random() < 0.5) self.lefty = 36;
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		self.set (&qfields::lefty, 36.0f);
		// else self.lefty = -36;
	}
	else
	{
		self.set (&qfields::lefty, -36.0f);
		// ad_monster_sightsound();
	}
	qc::ad_monster_sightsound();
	// ad_pinch_grow1();
	qc::ad_pinch_grow1();
	// };
}

// ad/ad_mon_scorpion.qc:309
void ad_pinch_painA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_painA1, 2);
	// void() ad_pinch_painA1 =[ $pain1, ad_pinch_painA2 ] {};
	QCPP_STATE(95.0f, G->ad_pinch_painA2);
}

// ad/ad_mon_scorpion.qc:310
void ad_pinch_painA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_painA2, 2);
	// void() ad_pinch_painA2 =[ $pain3, ad_pinch_painA3 ] {};
	QCPP_STATE(97.0f, G->ad_pinch_painA3);
}

// ad/ad_mon_scorpion.qc:311
void ad_pinch_painA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_painA3, 2);
	// void() ad_pinch_painA3 =[ $pain5, ad_pinch_painA4 ] {};
	QCPP_STATE(99.0f, G->ad_pinch_painA4);
}

// ad/ad_mon_scorpion.qc:312
void ad_pinch_painA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_painA4, 2);
	// void() ad_pinch_painA4 =[ $pain7, ad_pinch_painA5 ] {};
	QCPP_STATE(101.0f, G->ad_pinch_painA5);
}

// ad/ad_mon_scorpion.qc:313
void ad_pinch_painA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_painA5, 2);
	// void() ad_pinch_painA5 =[ $pain9, ad_pinch_run1  ] {};
	QCPP_STATE(103.0f, G->ad_pinch_run1);
}

// ad/ad_mon_scorpion.qc:315
void ad_pinch_painB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_painB1, 2);
	// void() ad_pinch_painB1 =[ $pain2, ad_pinch_painB2 ] {};
	QCPP_STATE(96.0f, G->ad_pinch_painB2);
}

// ad/ad_mon_scorpion.qc:316
void ad_pinch_painB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_painB2, 2);
	// void() ad_pinch_painB2 =[ $pain4, ad_pinch_painB3 ] {};
	QCPP_STATE(98.0f, G->ad_pinch_painB3);
}

// ad/ad_mon_scorpion.qc:317
void ad_pinch_painB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_painB3, 2);
	// void() ad_pinch_painB3 =[ $pain6, ad_pinch_painB4 ] {};
	QCPP_STATE(100.0f, G->ad_pinch_painB4);
}

// ad/ad_mon_scorpion.qc:318
void ad_pinch_painB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_painB4, 2);
	// void() ad_pinch_painB4 =[ $pain8, ad_pinch_painB5 ] {};
	QCPP_STATE(102.0f, G->ad_pinch_painB5);
}

// ad/ad_mon_scorpion.qc:319
void ad_pinch_painB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_painB5, 2);
	// void() ad_pinch_painB5 =[ $pain10,ad_pinch_run1  ] {};
	QCPP_STATE(104.0f, G->ad_pinch_run1);
}

// ad/ad_mon_scorpion.qc:323
void ad_pinch_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_pain, 3);
	const Ent self = game::self ();
	float t0;
	int t1;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// if (random() < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound2.bits ()), 1.0f, G->TRUE_);
			// self.ad_pain_finished = time + 1;
		}
		t1 = QCPP_ADDRESS(G->self, fld::ad_pain_finished, 579649);
		QCPP_STOREP(t1, QI(G->time + 1.0f));
		// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) {
		t0 = self->ad_pain_check == 1.0f;
		if (!QI(t0))
		{
			t1 = QI(self->ad_pain_check == 2.0f);
		}
		if (t0 || QF(t1))
		{
			// if (random() < 0.5) ad_pinch_painA1();
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				qc::ad_pinch_painA1();
				// };
				return;
			}
			// else ad_pinch_painB1();
			qc::ad_pinch_painB1();
		}
		// };
	}
}

// ad/ad_mon_scorpion.qc:342
void ad_pinch_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_die1, 2);
	// void() ad_pinch_die1  =[ $death1, ad_pinch_die2 ] {};
	QCPP_STATE(74.0f, G->ad_pinch_die2);
}

// ad/ad_mon_scorpion.qc:343
void ad_pinch_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_die2, 2);
	// void() ad_pinch_die2  =[ $death3, ad_pinch_die3 ] {ad_monster_check_gib();};
	QCPP_STATE(76.0f, G->ad_pinch_die3);
	QCPP_CALL(579668, 0, qct::ad_monster_check_gib);
}

// ad/ad_mon_scorpion.qc:344
void ad_pinch_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_die3, 2);
	// void() ad_pinch_die3  =[ $death5, ad_pinch_die4 ] {ad_monster_check_gib();
	QCPP_STATE(78.0f, G->ad_pinch_die4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_scorpion.qc:346
void ad_pinch_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_die4, 2);
	// void() ad_pinch_die4  =[ $death7, ad_pinch_die5 ] {};
	QCPP_STATE(80.0f, G->ad_pinch_die5);
}

// ad/ad_mon_scorpion.qc:347
void ad_pinch_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_die5, 2);
	// void() ad_pinch_die5  =[ $death9, ad_pinch_die6 ] {};
	QCPP_STATE(82.0f, G->ad_pinch_die6);
}

// ad/ad_mon_scorpion.qc:348
void ad_pinch_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_die6, 2);
	// void() ad_pinch_die6  =[ $death11, ad_pinch_die7 ] {};
	QCPP_STATE(84.0f, G->ad_pinch_die7);
}

// ad/ad_mon_scorpion.qc:349
void ad_pinch_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_die7, 2);
	// void() ad_pinch_die7  =[ $death13, ad_pinch_die8 ] {};
	QCPP_STATE(86.0f, G->ad_pinch_die8);
}

// ad/ad_mon_scorpion.qc:350
void ad_pinch_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_die8, 2);
	// void() ad_pinch_die8  =[ $death15, ad_pinch_die9 ] {};
	QCPP_STATE(88.0f, G->ad_pinch_die9);
}

// ad/ad_mon_scorpion.qc:351
void ad_pinch_die9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_die9, 2);
	// void() ad_pinch_die9  =[ $death17, ad_pinch_die10] {};
	QCPP_STATE(90.0f, G->ad_pinch_die10);
}

// ad/ad_mon_scorpion.qc:352
void ad_pinch_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_die10, 2);
	// void() ad_pinch_die10  =[ $death19, ad_pinch_die11] {ad_monster_death_postcheck();};
	QCPP_STATE(92.0f, G->ad_pinch_die11);
	QCPP_CALL(579688, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_scorpion.qc:353
void ad_pinch_die11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_die11, 2);
	// void() ad_pinch_die11  =[ $death21, ad_pinch_die11] {ad_monster_deadbody_check();};
	QCPP_STATE(94.0f, G->ad_pinch_die11);
	QCPP_CALL(579691, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_scorpion.qc:357
void ad_pinch_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_pinch_die, 1);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(E(G->self)->ad_death_sound.bits ()), 1.0f, G->TRUE_);
		// ad_pinch_die1();
		qc::ad_pinch_die1();
	}
	// };
}

// ad/ad_mon_scorpion.qc:373
void ad_monster_scorpion ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_scorpion, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_scorpion.mdl";
	self.set (&qfields::mdl, game::Str (QSTR(69399, "progs/mon_scorpion.mdl")));
	// self.ad_headmdl = "progs/h_scorpion.mdl";  // Front Jaws
	self.set (&qfields::ad_headmdl, game::Str (QSTR(69400, "progs/h_scorpion.mdl")));
	// self.ad_gib1mdl = "progs/gib_scorpleg.mdl"; // Single Leg
	self.set (&qfields::ad_gib1mdl, game::Str (QSTR(69401, "progs/gib_scorpleg.mdl")));
	// self.ad_gib2mdl = "progs/gib_scorptail.mdl"; // Tail + Sting
	self.set (&qfields::ad_gib2mdl, game::Str (QSTR(69402, "progs/gib_scorptail.mdl")));
	// self.ad_gib3mdl = "progs/gib_scorpclaw.mdl"; // Claw
	self.set (&qfields::ad_gib3mdl, game::Str (QSTR(69403, "progs/gib_scorpclaw.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, self->ad_headmdl.bits ());
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, self->ad_gib1mdl.bits ());
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, self->ad_gib2mdl.bits ());
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, self->ad_gib3mdl.bits ());
	// if (random() < 0.5) self.ad_gib2mdl = self.ad_gib3mdl;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		self.set (&qfields::ad_gib2mdl, self->ad_gib3mdl);
		// else if (random() < 0.5) self.ad_gib2mdl = self.ad_gib1mdl;
	}
	else
	{
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			self.set (&qfields::ad_gib2mdl, self->ad_gib1mdl);
		}
		// if (self.spawnflags & ad_MON_SCORPION_STINGER) {
	}
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_idle_sound = "scorpion/idle1.wav";
		self.set (&qfields::ad_idle_sound, game::Str (QSTR(69404, "scorpion/idle1.wav")));
		// self.ad_idle_sound2 = "scorpion/idle2.wav";
		self.set (&qfields::ad_idle_sound2, game::Str (QSTR(69405, "scorpion/idle2.wav")));
		// self.ad_sight_sound = "scorpion/sight1.wav";
		self.set (&qfields::ad_sight_sound, game::Str (QSTR(69406, "scorpion/sight1.wav")));
		// precache_sound("scorpion/jumpattack1.wav");
		QBUILTIN(qb::precache_sound, QSTR(69397, "scorpion/jumpattack1.wav"));
		// precache_sound("scorpion/jumpattack2.wav");
		QBUILTIN(qb::precache_sound, QSTR(69398, "scorpion/jumpattack2.wav"));
		// precache_sound("scorpion/jumphit.wav");
		QBUILTIN(qb::precache_sound, QSTR(69396, "scorpion/jumphit.wav"));
		// if (self.health < 1) self.health = 120;
		if (self->health < 1.0f)
		{
			self.set (&qfields::health, 120.0f);
		}
		// self.ad_gibhealth = -25;
		self.set (&qfields::ad_gibhealth, -25.0f);
		// self.ad_idlemoreoften = ad_TRUE;  // More creepy idle sounds
		self.set (&qfields::ad_idlemoreoften, G->TRUE_);
		// self.ad_exactskin = 3;    // Black skin
		self.set (&qfields::ad_exactskin, 3.0f);
		// else {
		// precache_model (ad_MODEL_PROJ_SCORP);  // Large green spike
	}
	else
	{
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SCORP);
		// self.ad_idle_sound = "scorpion/warning1.wav";
		self.set (&qfields::ad_idle_sound, game::Str (QSTR(69407, "scorpion/warning1.wav")));
		// self.ad_idle_sound2 = "scorpion/warning2.wav";
		self.set (&qfields::ad_idle_sound2, game::Str (QSTR(69408, "scorpion/warning2.wav")));
		// self.ad_sight_sound = "scorpion/hiss.wav";
		self.set (&qfields::ad_sight_sound, game::Str (QSTR(69409, "scorpion/hiss.wav")));
		// precache_sound("scorpion/tailfire1.wav");
		QBUILTIN(qb::precache_sound, QSTR(69389, "scorpion/tailfire1.wav"));
		// precache_sound("scorpion/tailfire2.wav");
		QBUILTIN(qb::precache_sound, QSTR(69390, "scorpion/tailfire2.wav"));
		// precache_sound("scorpion/tailattack1.wav");
		QBUILTIN(qb::precache_sound, QSTR(69391, "scorpion/tailattack1.wav"));
		// precache_sound("scorpion/tailattack2.wav");
		QBUILTIN(qb::precache_sound, QSTR(69392, "scorpion/tailattack2.wav"));
		// if (self.health < 1) self.health = 80;
		if (self->health < 1.0f)
		{
			self.set (&qfields::health, 80.0f);
		}
		// self.ad_gibhealth = -20;
		self.set (&qfields::ad_gibhealth, -20.0f);
		// if (!self.ad_exactskin) self.ad_exactskin = rint((random()*3)-0.5);
		if (!QI(self->ad_exactskin))
		{
			t0 = qbi::random() * 3.0f;
			F(OFS_RETURN) = qbi::rint(t0 + -0.5f);
			self.set (&qfields::ad_exactskin, F(OFS_RETURN));
		}
		// precache_sound (self.ad_idle_sound);
	}
	QBUILTIN(qb::precache_sound, self->ad_idle_sound.bits ());
	// precache_sound (self.ad_idle_sound2);
	QBUILTIN(qb::precache_sound, self->ad_idle_sound2.bits ());
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, self->ad_sight_sound.bits ());
	// self.ad_pain_sound = "scorpion/pain1.wav";
	self.set (&qfields::ad_pain_sound, game::Str (QSTR(69410, "scorpion/pain1.wav")));
	// self.ad_pain_sound2 = "scorpion/pain2.wav";
	self.set (&qfields::ad_pain_sound2, game::Str (QSTR(69411, "scorpion/pain2.wav")));
	// precache_sound(self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound.bits ());
	// precache_sound(self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound2.bits ());
	// self.ad_death_sound = "scorpion/death1.wav";
	self.set (&qfields::ad_death_sound, game::Str (QSTR(69412, "scorpion/death1.wav")));
	// precache_sound(self.ad_death_sound);
	QBUILTIN(qb::precache_sound, self->ad_death_sound.bits ());
	// precache_sound("scorpion/clawattack1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69387, "scorpion/clawattack1.wav"));
	// precache_sound("scorpion/clawattack2.wav");
	QBUILTIN(qb::precache_sound, QSTR(69388, "scorpion/clawattack2.wav"));
	// if (self.ad_classtype != ad_CT_CACHESCORPION) ad_setup_scorpion();
	if (self->ad_classtype != G->ad_CT_CACHESCORPION)
	{
		qc::ad_setup_scorpion();
	}
	// };
}

// ad/ad_mon_scorpion.qc:441
void ad_monster_wraithminion2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_wraithminion2, 3);
	const Ent self = game::self ();
	// self.ad_classtype = ad_CT_CACHESCORPION;
	self.set (&qfields::ad_classtype, G->ad_CT_CACHESCORPION);
	// ad_monster_scorpion();
	qc::ad_monster_scorpion();
	// };
}

// ad/ad_mon_scorpion.qc:448
void ad_setup_scorpion ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_scorpion, 7);
	const Ent self = game::self ();
	int t0;
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TINY;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->TRUE_);
	}
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 10;    // Always flinch
	self.set (&qfields::ad_pain_flinch, 10.0f);
	// self.yaw_speed = 30;    // Very fast turning (def=20)
	self.set (&qfields::yaw_speed, 30.0f);
	// self.ad_steptype = ad_FS_TYPELIGHT;
	self.set (&qfields::ad_steptype, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.ad_pain_longanim = ad_FALSE;   // No long pain animation
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_blockudeath = ad_TRUE;   // No humanoid death sound
	self.set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_meleeoffset = '32 0 10';  // Claw attack offset
	self.set (&qfields::ad_meleeoffset, glm::vec3(32.0f, 0.0f, 10.0f));
	// self.ad_attack_offset = '32 8 14';  // Nail attack offset
	self.set (&qfields::ad_attack_offset, glm::vec3(32.0f, 8.0f, 14.0f));
	// self.ad_poisonous = ad_FALSE;    // Scorpions have bleeding debuff
	self.set (&qfields::ad_poisonous, 0.0f);
	// self.ad_deathstring = " was stung by a Scorpion\n";
	self.set (&qfields::ad_deathstring, game::Str (QSTR(69413, " was stung by a Scorpion\n")));
	// if (ad_CheckZeroVector(self.ad_jumpdist)) self.ad_jumpdist = '575 0 50';
	t0 = QI(qc::ad_CheckZeroVector(self->ad_jumpdist) != 0.0f);
	if (t0)
	{
		self.set (&qfields::ad_jumpdist, glm::vec3(575.0f, 0.0f, 50.0f));
	}
	// if (self.ad_jumprange_x <= 0) self.ad_jumprange_x = ad_MONAI_JUMPSCORPNEAR;
	if (self->ad_jumprange.x <= 0.0f)
	{
		QSETF(G->self, fld::ad_jumprange_x, 579869, G->MIN_CHARMER_DISTANCE_);
	}
	// if (self.ad_jumprange_y <= self.ad_jumprange_x) self.ad_jumprange_y = ad_MONAI_JUMPSCORPFAR;
	if (self->ad_jumprange.y <= self->ad_jumprange.x)
	{
		QSETF(G->self, fld::ad_jumprange_y, 579875, G->VR_GRENSHOT_KNOCK_MIN_);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_ScorpionCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_ScorpionCheckAttack);
	// self.ad_th_pain = ad_pinch_pain;
	self.set (&qfields::ad_th_pain, G->ad_pinch_pain);
	// self.ad_th_die = ad_pinch_die;
	self.set (&qfields::ad_th_die, G->ad_pinch_die);
	// if (self.ad_classtype == ad_CT_MINIONSCORPION) {
	if (self->ad_classtype == G->ad_CT_MINIONSCORPION)
	{
		// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_pinch_grow;
		self.set (&qfields::ad_th_run, G->ad_pinch_grow);
		self.set (&qfields::ad_th_walk, G->ad_pinch_grow);
		self.set (&qfields::ad_th_stand, G->ad_pinch_grow);
		// self.ad_th_melee = self.ad_th_missile = ad_SUB_Null;
		self.set (&qfields::ad_th_missile, G->ad_SUB_Null);
		self.set (&qfields::ad_th_melee, G->ad_SUB_Null);
		// else {
		// self.ad_th_stand = ad_pinch_idle1;
	}
	else
	{
		self.set (&qfields::ad_th_stand, G->ad_pinch_idle1);
		// self.ad_th_walk = ad_pinch_walk1;
		self.set (&qfields::ad_th_walk, G->ad_pinch_walk1);
		// self.ad_th_run = ad_pinch_run1;
		self.set (&qfields::ad_th_run, G->ad_pinch_run1);
		// self.ad_th_melee = ad_pinch_claw1;
		self.set (&qfields::ad_th_melee, G->ad_pinch_claw1);
		// if (self.spawnflags & ad_MON_SCORPION_STINGER) {
		if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// self.ad_th_jump = ad_pinch_leap1;
			self.set (&qfields::ad_th_jump, G->ad_pinch_leap1);
			// self.ad_th_jumpexit = ad_pinch_leap8;
			self.set (&qfields::ad_th_jumpexit, G->ad_pinch_leap8);
			// else self.ad_th_missile = ad_pinch_tail1;
		}
		else
		{
			self.set (&qfields::ad_th_missile, G->ad_pinch_tail1);
			// self.ad_gib1skin = self.ad_gib2skin = self.ad_gib3skin = self.ad_exactskin;
		}
	}
	t0 = QI(self->ad_exactskin);
	self.set (&qfields::ad_gib3skin, QF(t0));
	self.set (&qfields::ad_gib2skin, QF(t0));
	self.set (&qfields::ad_gib1skin, QF(t0));
	// if(!self.ad_classtype) self.ad_classtype = ad_CT_MONSCORPION;
	if (!QI(self->ad_classtype))
	{
		self.set (&qfields::ad_classtype, G->ad_CT_MONSCORPION);
	}
	// self.ad_classgroup = ad_CG_SPIDER;
	self.set (&qfields::ad_classgroup, G->ad_CG_SPIDER);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
}

// ad/ad_mon_scorpion.qc:507
void ad_minion_scorpion (glm::vec3 ad_minion_org, int ad_minion_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_minion_scorpion, 2);
	const Ent self = game::self ();
	float t0;
	int ad_minion;
	// if (ad_entity_pcontent(ad_minion_org)) return;
	t0 = qc::ad_entity_pcontent(ad_minion_org) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// ad_update_minioncount(self.owner, 1);  // Update spawn counters
	qc::ad_update_minioncount(QI(self->owner.bits ()), 1.0f);
	// ad_minion = spawn();
	ad_minion = QBUILTINI(qb::spawn);
	// ad_minion.classname = "monster_scorpion"; // For function searching
	Ent (ad_minion).set (&qfields::classname, game::Str (QSTR(57083, "monster_scorpion")));
	// setorigin(ad_minion, ad_minion_org);   // Move to new location
	QBUILTIN(qb::setorigin, ad_minion, ad_minion_org);
	// ad_minion.owner = self.owner;    // Spawner Parent Link
	Ent (ad_minion).set (&qfields::owner, self->owner);
	// self.owner = ad_minion;     // Stop gibs interacting with minion
	self.set (&qfields::owner, Ent (ad_minion));
	// ad_minion.effects = ad_minion.flags = 0;  // make sure are blank
	Ent (ad_minion).set (&qfields::flags, 0.0f);
	Ent (ad_minion).set (&qfields::effects, 0.0f);
	// ad_minion.ad_gibondeath = 1;     // Always gib on death
	Ent (ad_minion).set (&qfields::ad_gibondeath, 1.0f);
	// ad_minion.ad_classtype = ad_CT_MINIONSCORPION; // Special minion class
	Ent (ad_minion).set (&qfields::ad_classtype, G->ad_CT_MINIONSCORPION);
	// ad_minion.enemy = ad_minion_targ;    // Target to attack
	Ent (ad_minion).set (&qfields::enemy, Ent (ad_minion_targ));
	// ad_minion.ad_minion_active = ad_TRUE;   // Minion flag
	Ent (ad_minion).set (&qfields::ad_minion_active, G->TRUE_);
	// ad_minion.ad_bodyfadeaway = ad_TRUE;    // Get rid of body
	Ent (ad_minion).set (&qfields::ad_bodyfadeaway, G->TRUE_);
	// ad_minion.spawnflags = 0;
	Ent (ad_minion).set (&qfields::spawnflags, 0.0f);
	// ad_minion.mdl = "progs/mon_scorpion.mdl";
	Ent (ad_minion).set (&qfields::mdl, game::Str (QSTR(69399, "progs/mon_scorpion.mdl")));
	// ad_minion.ad_headmdl = "progs/h_scorpion.mdl"; // Front Jaws
	Ent (ad_minion).set (&qfields::ad_headmdl, game::Str (QSTR(69400, "progs/h_scorpion.mdl")));
	// ad_minion.ad_gib1mdl = "progs/gib_scorpleg.mdl"; // Single Leg
	Ent (ad_minion).set (&qfields::ad_gib1mdl, game::Str (QSTR(69401, "progs/gib_scorpleg.mdl")));
	// ad_minion.ad_gib2mdl = "progs/gib_scorptail.mdl"; // Tail + Sting
	Ent (ad_minion).set (&qfields::ad_gib2mdl, game::Str (QSTR(69402, "progs/gib_scorptail.mdl")));
	// ad_minion.ad_gib3mdl = "progs/gib_scorpclaw.mdl"; // Claw
	Ent (ad_minion).set (&qfields::ad_gib3mdl, game::Str (QSTR(69403, "progs/gib_scorpclaw.mdl")));
	// ad_minion.ad_exactskin = rint((random()*3)-0.5);
	t0 = qbi::random() * 3.0f;
	F(OFS_RETURN) = qbi::rint(t0 + -0.5f);
	Ent (ad_minion).set (&qfields::ad_exactskin, F(OFS_RETURN));
	// ad_minion.ad_gibhealth = -20;
	Ent (ad_minion).set (&qfields::ad_gibhealth, -20.0f);
	// ad_minion.health = 80;
	Ent (ad_minion).set (&qfields::health, 80.0f);
	// ad_minion.ad_idle_sound = "scorpion/warning1.wav";
	Ent (ad_minion).set (&qfields::ad_idle_sound, game::Str (QSTR(69407, "scorpion/warning1.wav")));
	// ad_minion.ad_idle_sound2 = "scorpion/warning2.wav";
	Ent (ad_minion).set (&qfields::ad_idle_sound2, game::Str (QSTR(69408, "scorpion/warning2.wav")));
	// ad_minion.ad_sight_sound = "scorpion/hiss.wav";
	Ent (ad_minion).set (&qfields::ad_sight_sound, game::Str (QSTR(69409, "scorpion/hiss.wav")));
	// ad_minion.ad_pain_sound = "spider/pain1.wav";
	Ent (ad_minion).set (&qfields::ad_pain_sound, game::Str (QSTR(69417, "spider/pain1.wav")));
	// ad_minion.ad_pain_sound2 = "spider/pain2.wav";
	Ent (ad_minion).set (&qfields::ad_pain_sound2, game::Str (QSTR(69418, "spider/pain2.wav")));
	// ad_minion.nextthink = time + 0.01;
	Ent (ad_minion).set (&qfields::nextthink, G->time + 0.00999999978f);
	// ad_minion.think = ad_setup_scorpion;
	Ent (ad_minion).set (&qfields::think, G->ad_setup_scorpion);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_pinch_idle1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_idle1 ();
	QCPP_DONEG();
}
void ad_pinch_idle2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_idle2 ();
	QCPP_DONEG();
}
void ad_pinch_idle3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_idle3 ();
	QCPP_DONEG();
}
void ad_pinch_idle4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_idle4 ();
	QCPP_DONEG();
}
void ad_pinch_idle5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_idle5 ();
	QCPP_DONEG();
}
void ad_pinch_idle6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_idle6 ();
	QCPP_DONEG();
}
void ad_pinch_idle7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_idle7 ();
	QCPP_DONEG();
}
void ad_pinch_idle8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_idle8 ();
	QCPP_DONEG();
}
void ad_pinch_idle9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_idle9 ();
	QCPP_DONEG();
}
void ad_pinch_idle10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_idle10 ();
	QCPP_DONEG();
}
void ad_pinch_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_walk1 ();
	QCPP_DONEG();
}
void ad_pinch_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_walk2 ();
	QCPP_DONEG();
}
void ad_pinch_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_walk3 ();
	QCPP_DONEG();
}
void ad_pinch_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_walk4 ();
	QCPP_DONEG();
}
void ad_pinch_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_walk5 ();
	QCPP_DONEG();
}
void ad_pinch_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_walk6 ();
	QCPP_DONEG();
}
void ad_pinch_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_walk7 ();
	QCPP_DONEG();
}
void ad_pinch_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_walk8 ();
	QCPP_DONEG();
}
void ad_pinch_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_run1 ();
	QCPP_DONEG();
}
void ad_pinch_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_run2 ();
	QCPP_DONEG();
}
void ad_pinch_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_run3 ();
	QCPP_DONEG();
}
void ad_pinch_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_run4 ();
	QCPP_DONEG();
}
void ad_pinch_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_run5 ();
	QCPP_DONEG();
}
void ad_pinch_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_run6 ();
	QCPP_DONEG();
}
void ad_pinch_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_run7 ();
	QCPP_DONEG();
}
void ad_pinch_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_run8 ();
	QCPP_DONEG();
}
void ad_pinch_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_melee (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_pinch_claw1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_claw1 ();
	QCPP_DONEG();
}
void ad_pinch_claw2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_claw2 ();
	QCPP_DONEG();
}
void ad_pinch_claw3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_claw3 ();
	QCPP_DONEG();
}
void ad_pinch_claw4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_claw4 ();
	QCPP_DONEG();
}
void ad_pinch_claw5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_claw5 ();
	QCPP_DONEG();
}
void ad_pinch_claw6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_claw6 ();
	QCPP_DONEG();
}
void ad_pinch_claw7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_claw7 ();
	QCPP_DONEG();
}
void ad_pinch_claw8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_claw8 ();
	QCPP_DONEG();
}
void ad_pinch_claw9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_claw9 ();
	QCPP_DONEG();
}
void ad_pinch_claw10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_claw10 ();
	QCPP_DONEG();
}
void ad_pinch_tailsound ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_tailsound ();
	QCPP_DONEG();
}
void ad_pinch_tailspike ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_tailspike (QV(OFS_PARM0));
	QCPP_DONEG();
}
void ad_pinch_tail1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_tail1 ();
	QCPP_DONEG();
}
void ad_pinch_tail2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_tail2 ();
	QCPP_DONEG();
}
void ad_pinch_tail3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_tail3 ();
	QCPP_DONEG();
}
void ad_pinch_tail4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_tail4 ();
	QCPP_DONEG();
}
void ad_pinch_tail5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_tail5 ();
	QCPP_DONEG();
}
void ad_pinch_tail6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_tail6 ();
	QCPP_DONEG();
}
void ad_pinch_tail7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_tail7 ();
	QCPP_DONEG();
}
void ad_pinch_tail8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_tail8 ();
	QCPP_DONEG();
}
void ad_pinch_tail9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_tail9 ();
	QCPP_DONEG();
}
void ad_pinch_tail10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_tail10 ();
	QCPP_DONEG();
}
void ad_pinch_tail11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_tail11 ();
	QCPP_DONEG();
}
void ad_pinch_jumptouch ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_jumptouch ();
	QCPP_DONEG();
}
void ad_pinch_leap1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_leap1 ();
	QCPP_DONEG();
}
void ad_pinch_leap2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_leap2 ();
	QCPP_DONEG();
}
void ad_pinch_leap3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_leap3 ();
	QCPP_DONEG();
}
void ad_pinch_leap4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_leap4 ();
	QCPP_DONEG();
}
void ad_pinch_leap5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_leap5 ();
	QCPP_DONEG();
}
void ad_pinch_leap6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_leap6 ();
	QCPP_DONEG();
}
void ad_pinch_leap8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_leap8 ();
	QCPP_DONEG();
}
void ad_pinch_leap9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_leap9 ();
	QCPP_DONEG();
}
void ad_pinch_leap10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_leap10 ();
	QCPP_DONEG();
}
void ad_pinch_leap11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_leap11 ();
	QCPP_DONEG();
}
void ad_pinch_leap12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_leap12 ();
	QCPP_DONEG();
}
void ad_pinch_leap13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_leap13 ();
	QCPP_DONEG();
}
void ad_pinch_leap14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_leap14 ();
	QCPP_DONEG();
}
void ad_pinch_growangle ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_growangle ();
	QCPP_DONEG();
}
void ad_pinch_grow1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_grow1 ();
	QCPP_DONEG();
}
void ad_pinch_grow2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_grow2 ();
	QCPP_DONEG();
}
void ad_pinch_grow3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_grow3 ();
	QCPP_DONEG();
}
void ad_pinch_grow4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_grow4 ();
	QCPP_DONEG();
}
void ad_pinch_grow5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_grow5 ();
	QCPP_DONEG();
}
void ad_pinch_grow6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_grow6 ();
	QCPP_DONEG();
}
void ad_pinch_grow7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_grow7 ();
	QCPP_DONEG();
}
void ad_pinch_grow8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_grow8 ();
	QCPP_DONEG();
}
void ad_pinch_grow9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_grow9 ();
	QCPP_DONEG();
}
void ad_pinch_grow10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_grow10 ();
	QCPP_DONEG();
}
void ad_pinch_grow ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_grow ();
	QCPP_DONEG();
}
void ad_pinch_painA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_painA1 ();
	QCPP_DONEG();
}
void ad_pinch_painA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_painA2 ();
	QCPP_DONEG();
}
void ad_pinch_painA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_painA3 ();
	QCPP_DONEG();
}
void ad_pinch_painA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_painA4 ();
	QCPP_DONEG();
}
void ad_pinch_painA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_painA5 ();
	QCPP_DONEG();
}
void ad_pinch_painB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_painB1 ();
	QCPP_DONEG();
}
void ad_pinch_painB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_painB2 ();
	QCPP_DONEG();
}
void ad_pinch_painB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_painB3 ();
	QCPP_DONEG();
}
void ad_pinch_painB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_painB4 ();
	QCPP_DONEG();
}
void ad_pinch_painB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_painB5 ();
	QCPP_DONEG();
}
void ad_pinch_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_pinch_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_die1 ();
	QCPP_DONEG();
}
void ad_pinch_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_die2 ();
	QCPP_DONEG();
}
void ad_pinch_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_die3 ();
	QCPP_DONEG();
}
void ad_pinch_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_die4 ();
	QCPP_DONEG();
}
void ad_pinch_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_die5 ();
	QCPP_DONEG();
}
void ad_pinch_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_die6 ();
	QCPP_DONEG();
}
void ad_pinch_die7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_die7 ();
	QCPP_DONEG();
}
void ad_pinch_die8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_die8 ();
	QCPP_DONEG();
}
void ad_pinch_die9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_die9 ();
	QCPP_DONEG();
}
void ad_pinch_die10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_die10 ();
	QCPP_DONEG();
}
void ad_pinch_die11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_die11 ();
	QCPP_DONEG();
}
void ad_pinch_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_pinch_die ();
	QCPP_DONEG();
}
void ad_monster_scorpion ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_scorpion ();
	QCPP_DONEG();
}
void ad_monster_wraithminion2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_wraithminion2 ();
	QCPP_DONEG();
}
void ad_setup_scorpion ()
{
	float *const qg = qcvm->globals;
	qc::ad_setup_scorpion ();
	QCPP_DONEG();
}
void ad_minion_scorpion ()
{
	float *const qg = qcvm->globals;
	qc::ad_minion_scorpion (QV(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
} // namespace qct
