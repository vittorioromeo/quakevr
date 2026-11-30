// ad_mon_soldier.cpp -- the game code of QuakeC's ad/ad_mon_soldier.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_soldier.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_items.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_soldier.h"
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
constexpr int weaponfired = 76;
constexpr int makevectors = 2;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_army_stand1 = 12562;
constexpr int ad_army_stand2 = 12563;
constexpr int ad_army_stand3 = 12564;
constexpr int ad_army_stand4 = 12565;
constexpr int ad_army_stand5 = 12566;
constexpr int ad_army_stand6 = 12567;
constexpr int ad_army_stand7 = 12568;
constexpr int ad_army_stand8 = 12569;
constexpr int ad_army_walk1 = 12570;
constexpr int ad_army_walk2 = 12571;
constexpr int ad_army_walk3 = 12572;
constexpr int ad_army_walk4 = 12573;
constexpr int ad_army_walk5 = 12574;
constexpr int ad_army_walk6 = 12575;
constexpr int ad_army_walk7 = 12576;
constexpr int ad_army_walk8 = 12577;
constexpr int ad_army_walk9 = 12578;
constexpr int ad_army_walk10 = 12579;
constexpr int ad_army_walk11 = 12580;
constexpr int ad_army_walk12 = 12581;
constexpr int ad_army_walk13 = 12582;
constexpr int ad_army_walk14 = 12583;
constexpr int ad_army_walk15 = 12584;
constexpr int ad_army_walk16 = 12585;
constexpr int ad_army_walk17 = 12586;
constexpr int ad_army_walk18 = 12587;
constexpr int ad_army_walk19 = 12588;
constexpr int ad_army_walk20 = 12589;
constexpr int ad_army_walk21 = 12590;
constexpr int ad_army_walk22 = 12591;
constexpr int ad_army_walk23 = 12592;
constexpr int ad_army_walk24 = 12593;
constexpr int ad_army_run1 = 12594;
constexpr int ad_army_run2 = 12595;
constexpr int ad_army_run3 = 12596;
constexpr int ad_army_run4 = 12597;
constexpr int ad_army_run5 = 12598;
constexpr int ad_army_run6 = 12599;
constexpr int ad_army_run7 = 12600;
constexpr int ad_army_run8 = 12601;
constexpr int ad_army_runback1 = 12602;
constexpr int ad_army_runback2 = 12603;
constexpr int ad_army_runback3 = 12604;
constexpr int ad_army_runback4 = 12605;
constexpr int ad_army_runback5 = 12606;
constexpr int ad_army_runback6 = 12607;
constexpr int ad_army_runback7 = 12608;
constexpr int ad_army_runback8 = 12609;
constexpr int ad_army_fire = 12610;
constexpr int ad_army_atk1 = 12611;
constexpr int ad_army_atk2 = 12612;
constexpr int ad_army_atk3 = 12613;
constexpr int ad_army_atk4 = 12614;
constexpr int ad_army_atk5 = 12615;
constexpr int ad_army_atk6 = 12616;
constexpr int ad_army_atk7 = 12617;
constexpr int ad_army_atk8 = 12618;
constexpr int ad_army_atk9 = 12619;
constexpr int ad_army_fire_rocket = 12620;
constexpr int ad_army_rocket_atk1 = 12621;
constexpr int ad_army_rocket_atk2 = 12622;
constexpr int ad_army_rocket_atk3 = 12623;
constexpr int ad_army_rocket_atk4 = 12624;
constexpr int ad_army_rocket_atk5 = 12625;
constexpr int ad_army_rocket_atk6 = 12626;
constexpr int ad_army_rocket_atk7 = 12627;
constexpr int ad_army_rocket_atk8 = 12628;
constexpr int ad_army_rocket_atk9 = 12629;
constexpr int ad_army_rocket_atk10 = 12630;
constexpr int ad_army_rocket_atk11 = 12631;
constexpr int ad_army_rocket_atk12 = 12632;
constexpr int ad_army_grenade_atk1 = 12633;
constexpr int ad_army_grenade_atk2 = 12634;
constexpr int ad_army_grenade_atk3 = 12635;
constexpr int ad_army_grenade_atk4 = 12636;
constexpr int ad_army_grenade_atk5 = 12637;
constexpr int ad_army_grenade_atk6 = 12638;
constexpr int ad_army_grenade_atk7 = 12639;
constexpr int ad_army_grenade_atk8 = 12640;
constexpr int ad_army_grenade_atk9 = 12641;
constexpr int ad_army_plasma_fire = 12642;
constexpr int ad_army_plasma_atk1 = 12643;
constexpr int ad_army_plasma_atk2 = 12644;
constexpr int ad_army_plasma_atk3 = 12645;
constexpr int ad_army_plasma_atk4 = 12646;
constexpr int ad_army_plasma_atk5 = 12647;
constexpr int ad_army_plasma_atk6 = 12648;
constexpr int ad_army_plasma_atk7 = 12649;
constexpr int ad_army_plasma_atk8 = 12650;
constexpr int ad_army_plasma_atk9 = 12651;
constexpr int ad_army_pain1 = 12652;
constexpr int ad_army_pain2 = 12653;
constexpr int ad_army_pain3 = 12654;
constexpr int ad_army_pain4 = 12655;
constexpr int ad_army_pain5 = 12656;
constexpr int ad_army_pain6 = 12657;
constexpr int ad_army_painb1 = 12658;
constexpr int ad_army_painb2 = 12659;
constexpr int ad_army_painb3 = 12660;
constexpr int ad_army_painb4 = 12661;
constexpr int ad_army_painb5 = 12662;
constexpr int ad_army_painb6 = 12663;
constexpr int ad_army_painb7 = 12664;
constexpr int ad_army_painb8 = 12665;
constexpr int ad_army_painb9 = 12666;
constexpr int ad_army_painb10 = 12667;
constexpr int ad_army_painb11 = 12668;
constexpr int ad_army_painb12 = 12669;
constexpr int ad_army_painb13 = 12670;
constexpr int ad_army_painb14 = 12671;
constexpr int ad_army_painc1 = 12672;
constexpr int ad_army_painc2 = 12673;
constexpr int ad_army_painc3 = 12674;
constexpr int ad_army_painc4 = 12675;
constexpr int ad_army_painc5 = 12676;
constexpr int ad_army_painc6 = 12677;
constexpr int ad_army_painc7 = 12678;
constexpr int ad_army_painc8 = 12679;
constexpr int ad_army_painc9 = 12680;
constexpr int ad_army_painc10 = 12681;
constexpr int ad_army_painc11 = 12682;
constexpr int ad_army_painc12 = 12683;
constexpr int ad_army_painc13 = 12684;
constexpr int ad_army_pain = 12685;
constexpr int ad_army_die1 = 12686;
constexpr int ad_army_die2 = 12687;
constexpr int ad_army_die3 = 12688;
constexpr int ad_army_die4 = 12689;
constexpr int ad_army_die5 = 12690;
constexpr int ad_army_die6 = 12691;
constexpr int ad_army_die7 = 12692;
constexpr int ad_army_die8 = 12693;
constexpr int ad_army_die9 = 12694;
constexpr int ad_army_die10 = 12695;
constexpr int ad_army_cdie1 = 12696;
constexpr int ad_army_cdie2 = 12697;
constexpr int ad_army_cdie3 = 12698;
constexpr int ad_army_cdie4 = 12699;
constexpr int ad_army_cdie5 = 12700;
constexpr int ad_army_cdie6 = 12701;
constexpr int ad_army_cdie7 = 12702;
constexpr int ad_army_cdie8 = 12703;
constexpr int ad_army_cdie9 = 12704;
constexpr int ad_army_cdie10 = 12705;
constexpr int ad_army_cdie11 = 12706;
constexpr int ad_army_die = 12707;
constexpr int ad_monster_army = 12708;
constexpr int ad_monster_army_rocket = 12709;
constexpr int ad_monster_army_grenade = 12710;
constexpr int ad_monster_army_plasma = 12711;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_soldier.qc:42
void ad_army_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_stand1, 2);
	// void() ad_army_stand1 =[ $stand1, ad_army_stand2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_army_stand2);
	QCPP_CALL(546423, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(546424, 0, qct::ad_ai_stand);
}

// ad/ad_mon_soldier.qc:43
void ad_army_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_stand2, 2);
	// void() ad_army_stand2 =[ $stand2, ad_army_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_army_stand3);
	QCPP_CALL(546427, 0, qct::ad_ai_stand);
}

// ad/ad_mon_soldier.qc:44
void ad_army_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_stand3, 2);
	// void() ad_army_stand3 =[ $stand3, ad_army_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_army_stand4);
	QCPP_CALL(546430, 0, qct::ad_ai_stand);
}

// ad/ad_mon_soldier.qc:45
void ad_army_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_stand4, 2);
	// void() ad_army_stand4 =[ $stand4, ad_army_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_army_stand5);
	QCPP_CALL(546433, 0, qct::ad_ai_stand);
}

// ad/ad_mon_soldier.qc:46
void ad_army_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_stand5, 2);
	// void() ad_army_stand5 =[ $stand5, ad_army_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_army_stand6);
	QCPP_CALL(546436, 0, qct::ad_ai_stand);
}

// ad/ad_mon_soldier.qc:47
void ad_army_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_stand6, 2);
	// void() ad_army_stand6 =[ $stand6, ad_army_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_army_stand7);
	QCPP_CALL(546439, 0, qct::ad_ai_stand);
}

// ad/ad_mon_soldier.qc:48
void ad_army_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_stand7, 2);
	// void() ad_army_stand7 =[ $stand7, ad_army_stand8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_army_stand8);
	QCPP_CALL(546442, 0, qct::ad_ai_stand);
}

// ad/ad_mon_soldier.qc:49
void ad_army_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_stand8, 2);
	// void() ad_army_stand8 =[ $stand8, ad_army_stand1 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_army_stand1);
	QCPP_CALL(546445, 0, qct::ad_ai_stand);
}

// ad/ad_mon_soldier.qc:52
void ad_army_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk1, 3);
	// void() ad_army_walk1 =[ $walk_1, ad_army_walk2 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(1);};
	QCPP_STATE(90.0f, G->ad_army_walk2);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(546449, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(546451, 1, qct::ad_ai_walk);
}

// ad/ad_mon_soldier.qc:53
void ad_army_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk2, 2);
	// void() ad_army_walk2 =[ $walk_2, ad_army_walk3 ] {ad_monster_idle_sound();ad_ai_walk(1);};
	QCPP_STATE(91.0f, G->ad_army_walk3);
	QCPP_CALL(546454, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(546456, 1, qct::ad_ai_walk);
}

// ad/ad_mon_soldier.qc:54
void ad_army_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk3, 3);
	// void() ad_army_walk3 =[ $walk_3, ad_army_walk4 ] {ad_ai_walk(1);};
	QCPP_STATE(92.0f, G->ad_army_walk4);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(546460, 1, qct::ad_ai_walk);
}

// ad/ad_mon_soldier.qc:55
void ad_army_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk4, 3);
	// void() ad_army_walk4 =[ $walk_4, ad_army_walk5 ] {ad_ai_walk(1);};
	QCPP_STATE(93.0f, G->ad_army_walk5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(546464, 1, qct::ad_ai_walk);
}

// ad/ad_mon_soldier.qc:56
void ad_army_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk5, 3);
	// void() ad_army_walk5 =[ $walk_5, ad_army_walk6 ] {ad_ai_walk(2);};
	QCPP_STATE(94.0f, G->ad_army_walk6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(546468, 1, qct::ad_ai_walk);
}

// ad/ad_mon_soldier.qc:57
void ad_army_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk6, 3);
	// void() ad_army_walk6 =[ $walk_6, ad_army_walk7 ] {ad_ai_walk(3);};
	QCPP_STATE(95.0f, G->ad_army_walk7);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(546472, 1, qct::ad_ai_walk);
}

// ad/ad_mon_soldier.qc:58
void ad_army_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk7, 3);
	// void() ad_army_walk7 =[ $walk_7, ad_army_walk8 ] {ad_ai_walk(4);};
	QCPP_STATE(96.0f, G->ad_army_walk8);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(546476, 1, qct::ad_ai_walk);
}

// ad/ad_mon_soldier.qc:59
void ad_army_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk8, 3);
	// void() ad_army_walk8 =[ $walk_8, ad_army_walk9 ] {ad_ai_walk(4);};
	QCPP_STATE(97.0f, G->ad_army_walk9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(546480, 1, qct::ad_ai_walk);
}

// ad/ad_mon_soldier.qc:60
void ad_army_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk9, 3);
	// void() ad_army_walk9 =[ $walk_9, ad_army_walk10 ] {ad_ai_walk(2);};
	QCPP_STATE(98.0f, G->ad_army_walk10);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(546484, 1, qct::ad_ai_walk);
}

// ad/ad_mon_soldier.qc:61
void ad_army_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk10, 3);
	// void() ad_army_walk10 =[ $walk_10, ad_army_walk11 ] {ad_ai_walk(2);};
	QCPP_STATE(99.0f, G->ad_army_walk11);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(546488, 1, qct::ad_ai_walk);
}

// ad/ad_mon_soldier.qc:62
void ad_army_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk11, 3);
	// void() ad_army_walk11 =[ $walk_11, ad_army_walk12 ] {ad_ai_walk(2);};
	QCPP_STATE(100.0f, G->ad_army_walk12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(546492, 1, qct::ad_ai_walk);
}

// ad/ad_mon_soldier.qc:63
void ad_army_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk12, 3);
	// void() ad_army_walk12 =[ $walk_12, ad_army_walk13 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(1);};
	QCPP_STATE(101.0f, G->ad_army_walk13);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(546496, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(546498, 1, qct::ad_ai_walk);
}

// ad/ad_mon_soldier.qc:64
void ad_army_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk13, 3);
	// void() ad_army_walk13 =[ $walk_13, ad_army_walk14 ] {ad_ai_walk(0);};
	QCPP_STATE(102.0f, G->ad_army_walk14);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(546502, 1, qct::ad_ai_walk);
}

// ad/ad_mon_soldier.qc:65
void ad_army_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk14, 3);
	// void() ad_army_walk14 =[ $walk_14, ad_army_walk15 ] {ad_ai_walk(1);};
	QCPP_STATE(103.0f, G->ad_army_walk15);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(546506, 1, qct::ad_ai_walk);
}

// ad/ad_mon_soldier.qc:66
void ad_army_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk15, 3);
	// void() ad_army_walk15 =[ $walk_15, ad_army_walk16 ] {ad_ai_walk(1);};
	QCPP_STATE(104.0f, G->ad_army_walk16);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(546510, 1, qct::ad_ai_walk);
}

// ad/ad_mon_soldier.qc:67
void ad_army_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk16, 3);
	// void() ad_army_walk16 =[ $walk_16, ad_army_walk17 ] {ad_ai_walk(1);};
	QCPP_STATE(105.0f, G->ad_army_walk17);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(546514, 1, qct::ad_ai_walk);
}

// ad/ad_mon_soldier.qc:68
void ad_army_walk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk17, 3);
	// void() ad_army_walk17 =[ $walk_17, ad_army_walk18 ] {ad_ai_walk(3);};
	QCPP_STATE(106.0f, G->ad_army_walk18);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(546518, 1, qct::ad_ai_walk);
}

// ad/ad_mon_soldier.qc:69
void ad_army_walk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk18, 3);
	// void() ad_army_walk18 =[ $walk_18, ad_army_walk19 ] {ad_ai_walk(3);};
	QCPP_STATE(107.0f, G->ad_army_walk19);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(546522, 1, qct::ad_ai_walk);
}

// ad/ad_mon_soldier.qc:70
void ad_army_walk19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk19, 3);
	// void() ad_army_walk19 =[ $walk_19, ad_army_walk20 ] {ad_ai_walk(3);};
	QCPP_STATE(108.0f, G->ad_army_walk20);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(546526, 1, qct::ad_ai_walk);
}

// ad/ad_mon_soldier.qc:71
void ad_army_walk20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk20, 3);
	// void() ad_army_walk20 =[ $walk_20, ad_army_walk21 ] {ad_ai_walk(3);};
	QCPP_STATE(109.0f, G->ad_army_walk21);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(546530, 1, qct::ad_ai_walk);
}

// ad/ad_mon_soldier.qc:72
void ad_army_walk21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk21, 3);
	// void() ad_army_walk21 =[ $walk_21, ad_army_walk22 ] {ad_ai_walk(2);};
	QCPP_STATE(110.0f, G->ad_army_walk22);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(546534, 1, qct::ad_ai_walk);
}

// ad/ad_mon_soldier.qc:73
void ad_army_walk22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk22, 3);
	// void() ad_army_walk22 =[ $walk_22, ad_army_walk23 ] {ad_ai_walk(1);};
	QCPP_STATE(111.0f, G->ad_army_walk23);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(546538, 1, qct::ad_ai_walk);
}

// ad/ad_mon_soldier.qc:74
void ad_army_walk23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk23, 3);
	// void() ad_army_walk23 =[ $walk_23, ad_army_walk24 ] {ad_ai_walk(1);};
	QCPP_STATE(112.0f, G->ad_army_walk24);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(546542, 1, qct::ad_ai_walk);
}

// ad/ad_mon_soldier.qc:75
void ad_army_walk24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk24, 3);
	// void() ad_army_walk24 =[ $walk_24, ad_army_walk1 ] {ad_ai_walk(1);};
	QCPP_STATE(113.0f, G->ad_army_walk1);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(546546, 1, qct::ad_ai_walk);
}

// ad/ad_mon_soldier.qc:78
void ad_army_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_run1, 2);
	// void() ad_army_run1 =[ $run1,  ad_army_run2 ] {ad_monster_idle_sound();ad_ai_run(11);};
	QCPP_STATE(73.0f, G->ad_army_run2);
	QCPP_CALL(546549, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(546551, 1, qct::ad_ai_run);
}

// ad/ad_mon_soldier.qc:79
void ad_army_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_run2, 3);
	// void() ad_army_run2 =[ $run2,  ad_army_run3 ] {ad_monster_footstep(ad_FALSE);ad_ai_run(15);};
	QCPP_STATE(74.0f, G->ad_army_run3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(546555, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(546557, 1, qct::ad_ai_run);
}

// ad/ad_mon_soldier.qc:80
void ad_army_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_run3, 3);
	// void() ad_army_run3 =[ $run3,  ad_army_run4 ] {ad_ai_run(10);};
	QCPP_STATE(75.0f, G->ad_army_run4);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(546561, 1, qct::ad_ai_run);
}

// ad/ad_mon_soldier.qc:81
void ad_army_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_run4, 3);
	// void() ad_army_run4 =[ $run4,  ad_army_run5 ] {ad_ai_run(10);};
	QCPP_STATE(76.0f, G->ad_army_run5);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(546565, 1, qct::ad_ai_run);
}

// ad/ad_mon_soldier.qc:82
void ad_army_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_run5, 3);
	// void() ad_army_run5 =[ $run5,  ad_army_run6 ] {ad_ai_run(8);};
	QCPP_STATE(77.0f, G->ad_army_run6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(546569, 1, qct::ad_ai_run);
}

// ad/ad_mon_soldier.qc:83
void ad_army_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_run6, 3);
	// void() ad_army_run6 =[ $run6,  ad_army_run7 ] {ad_monster_footstep(ad_FALSE);ad_ai_run(15);};
	QCPP_STATE(78.0f, G->ad_army_run7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(546573, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(546575, 1, qct::ad_ai_run);
}

// ad/ad_mon_soldier.qc:84
void ad_army_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_run7, 3);
	// void() ad_army_run7 =[ $run7,  ad_army_run8 ] {ad_ai_run(10);};
	QCPP_STATE(79.0f, G->ad_army_run8);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(546579, 1, qct::ad_ai_run);
}

// ad/ad_mon_soldier.qc:85
void ad_army_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_run8, 3);
	// void() ad_army_run8 =[ $run8,  ad_army_run1 ] {ad_ai_run(8);};
	QCPP_STATE(80.0f, G->ad_army_run1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(546583, 1, qct::ad_ai_run);
}

// ad/ad_mon_soldier.qc:88
void ad_army_runback1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_runback1, 3);
	// void() ad_army_runback1 =[ $run8, ad_army_runback2 ] {ad_ai_backface(8);};
	QCPP_STATE(80.0f, G->ad_army_runback2);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(546587, 1, qct::ad_ai_backface);
}

// ad/ad_mon_soldier.qc:89
void ad_army_runback2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_runback2, 3);
	// void() ad_army_runback2 =[ $run7, ad_army_runback3 ] {ad_ai_backface(10);};
	QCPP_STATE(79.0f, G->ad_army_runback3);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(546591, 1, qct::ad_ai_backface);
}

// ad/ad_mon_soldier.qc:90
void ad_army_runback3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_runback3, 3);
	// void() ad_army_runback3 =[ $run6, ad_army_runback4 ] {ad_monster_footstep(ad_FALSE);ad_ai_backface(15);};
	QCPP_STATE(78.0f, G->ad_army_runback4);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(546595, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(546597, 1, qct::ad_ai_backface);
}

// ad/ad_mon_soldier.qc:91
void ad_army_runback4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_runback4, 3);
	// void() ad_army_runback4 =[ $run5, ad_army_runback5 ] {ad_ai_backface(8);};
	QCPP_STATE(77.0f, G->ad_army_runback5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(546601, 1, qct::ad_ai_backface);
}

// ad/ad_mon_soldier.qc:92
void ad_army_runback5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_runback5, 3);
	// void() ad_army_runback5 =[ $run4, ad_army_runback6 ] {ad_ai_backface(10);};
	QCPP_STATE(76.0f, G->ad_army_runback6);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(546605, 1, qct::ad_ai_backface);
}

// ad/ad_mon_soldier.qc:93
void ad_army_runback6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_runback6, 3);
	// void() ad_army_runback6 =[ $run3, ad_army_runback7 ] {ad_ai_backface(10);};
	QCPP_STATE(75.0f, G->ad_army_runback7);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(546609, 1, qct::ad_ai_backface);
}

// ad/ad_mon_soldier.qc:94
void ad_army_runback7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_runback7, 3);
	// void() ad_army_runback7 =[ $run2, ad_army_runback8 ] {ad_monster_footstep(ad_FALSE);ad_ai_backface(15);};
	QCPP_STATE(74.0f, G->ad_army_runback8);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(546613, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(546615, 1, qct::ad_ai_backface);
}

// ad/ad_mon_soldier.qc:95
void ad_army_runback8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_runback8, 3);
	// void() ad_army_runback8 =[ $run1, ad_army_run1 ] {ad_ai_backface(11);};
	QCPP_STATE(73.0f, G->ad_army_run1);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(546619, 1, qct::ad_ai_backface);
}

// ad/ad_mon_soldier.qc:99
void ad_army_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_fire, 3);
	float t0;
	// if (VR_AimCone_Wait(ad_army_fire, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_army_fire.num (), G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		return;
	}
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
	// ad_ai_face();
	qc::ad_ai_face();
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "soldier/sattck1.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(55586, "soldier/sattck1.wav"), 1.0f, G->TRUE_);
	// if (ad_query_configflag(ad_SVR_SHOTGPROJ))
	t0 = qc::ad_query_configflag(G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f;
	if (QI(t0))
	{
		// ad_FireBullets (ad_QUANTITY_GRUNT, ad_SPREAD_GRUNT);
		qc::ad_FireBullets(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->ad_SPREAD_GRUNT);
		// };
		return;
	}
	// ad_Launch_Shells(ad_QUANTITY_GRUNT, ad_SPREAD_GRUNT, ad_CT_PROJ_SG);
	qc::ad_Launch_Shells(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->ad_SPREAD_GRUNT, G->ad_CT_PROJ_SG);
	// ad_Launch_ShellCasing(1);
	qc::ad_Launch_ShellCasing(1.0f);
	// };
}

// ad/ad_mon_soldier.qc:119
void ad_army_atk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_atk1, 2);
	// void() ad_army_atk1 =[ $shoot1, ad_army_atk2 ] {ad_ai_face();};
	QCPP_STATE(81.0f, G->ad_army_atk2);
	QCPP_CALL(546661, 0, qct::ad_ai_face);
}

// ad/ad_mon_soldier.qc:120
void ad_army_atk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_atk2, 2);
	// void() ad_army_atk2 =[ $shoot2, ad_army_atk3 ] {ad_ai_face();};
	QCPP_STATE(82.0f, G->ad_army_atk3);
	QCPP_CALL(546664, 0, qct::ad_ai_face);
}

// ad/ad_mon_soldier.qc:121
void ad_army_atk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_atk3, 2);
	// void() ad_army_atk3 =[ $shoot3, ad_army_atk4 ] {ad_ai_face();};
	QCPP_STATE(83.0f, G->ad_army_atk4);
	QCPP_CALL(546667, 0, qct::ad_ai_face);
}

// ad/ad_mon_soldier.qc:122
void ad_army_atk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_atk4, 2);
	// void() ad_army_atk4 =[ $shoot4, ad_army_atk5 ] {ad_ai_face();};
	QCPP_STATE(84.0f, G->ad_army_atk5);
	QCPP_CALL(546670, 0, qct::ad_ai_face);
}

// ad/ad_mon_soldier.qc:123
void ad_army_atk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_atk5, 2);
	// void() ad_army_atk5 =[ $shoot5, ad_army_atk6 ] {ad_ai_face();ad_army_fire();};
	QCPP_STATE(85.0f, G->ad_army_atk6);
	QCPP_CALL(546673, 0, qct::ad_ai_face);
	QCPP_CALL(546674, 0, qct::ad_army_fire);
}

// ad/ad_mon_soldier.qc:124
void ad_army_atk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_atk6, 2);
	// void() ad_army_atk6 =[ $shoot6, ad_army_atk7 ] {};
	QCPP_STATE(86.0f, G->ad_army_atk7);
}

// ad/ad_mon_soldier.qc:125
void ad_army_atk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_atk7, 2);
	// void() ad_army_atk7 =[ $shoot7, ad_army_atk8 ] {ad_ai_face();ad_SUB_CheckRefire (ad_army_atk1);};
	QCPP_STATE(87.0f, G->ad_army_atk8);
	QCPP_CALL(546679, 0, qct::ad_ai_face);
	I(OFS_PARM0) = G->ad_army_atk1.num ();
	QCPP_CALL(546681, 1, qct::ad_SUB_CheckRefire);
}

// ad/ad_mon_soldier.qc:126
void ad_army_atk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_atk8, 2);
	// void() ad_army_atk8 =[ $shoot8, ad_army_atk9 ] {};
	QCPP_STATE(88.0f, G->ad_army_atk9);
}

// ad/ad_mon_soldier.qc:127
void ad_army_atk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_atk9, 2);
	// void() ad_army_atk9 =[ $shoot9, ad_army_run1 ] {ad_ai_face();};
	QCPP_STATE(89.0f, G->ad_army_run1);
	QCPP_CALL(546686, 0, qct::ad_ai_face);
}

// ad/ad_mon_soldier.qc:131
void ad_army_fire_rocket ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_fire_rocket, 3);
	const Ent self = game::self ();
	float t0;
	glm::vec3 ad_org, ad_dir, v0;
	// if (VR_AimCone_Wait(ad_army_fire_rocket, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_army_fire_rocket.num (), G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		return;
	}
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
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "soldier/rocket_fire.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(68842, "soldier/rocket_fire.wav"), 1.0f, G->TRUE_);
	// weaponfired(self, QVR_FIRED_ROCKET); // AD support: its tube's flash, smoke and backblast (vr_weaponfx.cpp, vr_gunfx.cpp)
	QBUILTIN(qb::weaponfired, G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_attack_speed = ad_SPEED_ARMYROCKPROJ + (ad_skill * ad_SPEED_ARMYROCKPROJSKILL);
	self.set (&qfields::ad_attack_speed, G->ad_SPEED_ARMYROCKPROJ + (G->ad_skill * G->VR_PROP_BREAK_HEALTH_));
	// ad_ai_trackenemy();
	qc::ad_ai_trackenemy();
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(self->ad_attack_offset);
	// ad_dir = normalize(self.ad_attack_track - ad_org);
	ad_dir = qbi::normalize(self->ad_attack_track - ad_org);
	// ad_Launch_Missile (ad_org, ad_dir, '0 0 0', ad_CT_PROJ_ARMY, self.ad_attack_speed);
	qc::ad_Launch_Missile(ad_org, ad_dir, glm::vec3(0.0f, 0.0f, 0.0f), G->ad_CT_PROJ_ARMY, self->ad_attack_speed);
	// };
}

// ad/ad_mon_soldier.qc:158
void ad_army_rocket_atk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_rocket_atk1, 2);
	const Ent self = game::self ();
	glm::vec3 v0;
	// void() ad_army_rocket_atk1 =[ $load2, ad_army_rocket_atk2 ] {ad_ai_face();
	QCPP_STATE(30.0f, G->ad_army_rocket_atk2);
	qc::ad_ai_face();
	// self.ad_pain_finished = time + 1;
	self.set (&qfields::ad_pain_finished, G->time + 1.0f);
	// self.ad_attack_track = self.enemy.origin;
	v0 = E(self->enemy)->origin;
	self.set (&qfields::ad_attack_track, v0);
	// sound (self, ad_CHAN_WEAPON, "soldier/rocket_load.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(68843, "soldier/rocket_load.wav"), 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_soldier.qc:163
void ad_army_rocket_atk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_rocket_atk2, 2);
	// void() ad_army_rocket_atk2 =[ $load3, ad_army_rocket_atk3 ] {ad_ai_trackenemy();};
	QCPP_STATE(31.0f, G->ad_army_rocket_atk3);
	QCPP_CALL(546753, 0, qct::ad_ai_trackenemy);
}

// ad/ad_mon_soldier.qc:164
void ad_army_rocket_atk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_rocket_atk3, 2);
	// void() ad_army_rocket_atk3 =[ $load4, ad_army_rocket_atk4 ] {ad_ai_trackenemy();};
	QCPP_STATE(32.0f, G->ad_army_rocket_atk4);
	QCPP_CALL(546756, 0, qct::ad_ai_trackenemy);
}

// ad/ad_mon_soldier.qc:165
void ad_army_rocket_atk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_rocket_atk4, 2);
	// void() ad_army_rocket_atk4 =[ $load5, ad_army_rocket_atk5 ] {ad_ai_trackenemy();};
	QCPP_STATE(33.0f, G->ad_army_rocket_atk5);
	QCPP_CALL(546759, 0, qct::ad_ai_trackenemy);
}

// ad/ad_mon_soldier.qc:166
void ad_army_rocket_atk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_rocket_atk5, 2);
	// void() ad_army_rocket_atk5 =[ $load6, ad_army_rocket_atk6 ] {ad_ai_trackenemy();};
	QCPP_STATE(34.0f, G->ad_army_rocket_atk6);
	QCPP_CALL(546762, 0, qct::ad_ai_trackenemy);
}

// ad/ad_mon_soldier.qc:167
void ad_army_rocket_atk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_rocket_atk6, 2);
	// void() ad_army_rocket_atk6 =[ $load7, ad_army_rocket_atk7 ] {ad_ai_trackenemy();};
	QCPP_STATE(35.0f, G->ad_army_rocket_atk7);
	QCPP_CALL(546765, 0, qct::ad_ai_trackenemy);
}

// ad/ad_mon_soldier.qc:168
void ad_army_rocket_atk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_rocket_atk7, 2);
	// void() ad_army_rocket_atk7 =[ $load8, ad_army_rocket_atk8 ] {ad_ai_trackenemy();};
	QCPP_STATE(36.0f, G->ad_army_rocket_atk8);
	QCPP_CALL(546768, 0, qct::ad_ai_trackenemy);
}

// ad/ad_mon_soldier.qc:169
void ad_army_rocket_atk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_rocket_atk8, 2);
	// void() ad_army_rocket_atk8 =[ $load9, ad_army_rocket_atk9 ] {ad_ai_trackenemy();};
	QCPP_STATE(37.0f, G->ad_army_rocket_atk9);
	QCPP_CALL(546771, 0, qct::ad_ai_trackenemy);
}

// ad/ad_mon_soldier.qc:170
void ad_army_rocket_atk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_rocket_atk9, 2);
	// void() ad_army_rocket_atk9 =[ $shoot6, ad_army_rocket_atk10 ] {ad_army_fire_rocket();};
	QCPP_STATE(86.0f, G->ad_army_rocket_atk10);
	QCPP_CALL(546774, 0, qct::ad_army_fire_rocket);
}

// ad/ad_mon_soldier.qc:171
void ad_army_rocket_atk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_rocket_atk10, 2);
	// void() ad_army_rocket_atk10 =[ $shoot7, ad_army_rocket_atk11 ] {};
	QCPP_STATE(87.0f, G->ad_army_rocket_atk11);
}

// ad/ad_mon_soldier.qc:172
void ad_army_rocket_atk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_rocket_atk11, 3);
	// void() ad_army_rocket_atk11 =[ $shoot8, ad_army_rocket_atk12 ] {ad_SUB_CheckRefire (ad_army_rocket_atk1);};
	QCPP_STATE(88.0f, G->ad_army_rocket_atk12);
	I(OFS_PARM0) = G->ad_army_rocket_atk1.num ();
	QCPP_CALL(546780, 1, qct::ad_SUB_CheckRefire);
}

// ad/ad_mon_soldier.qc:173
void ad_army_rocket_atk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_rocket_atk12, 2);
	// void() ad_army_rocket_atk12 =[ $shoot9, ad_army_run1 ] {ad_ai_face();};
	QCPP_STATE(89.0f, G->ad_army_run1);
	QCPP_CALL(546783, 0, qct::ad_ai_face);
}

// ad/ad_mon_soldier.qc:176
void ad_army_grenade_atk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_grenade_atk1, 2);
	const Ent self = game::self ();
	// void() ad_army_grenade_atk1 =[ $shoot1, ad_army_grenade_atk2 ] {ad_ai_face();
	QCPP_STATE(81.0f, G->ad_army_grenade_atk2);
	qc::ad_ai_face();
	// self.ad_pain_finished = time + 1;
	self.set (&qfields::ad_pain_finished, G->time + 1.0f);
	// if (self.enemy.ad_bouncegrenade) ad_army_atk1();
	if (E(self->enemy)->ad_bouncegrenade != 0.0f)
	{
		qc::ad_army_atk1();
	}
	// };
}

// ad/ad_mon_soldier.qc:181
void ad_army_grenade_atk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_grenade_atk2, 2);
	const Ent self = game::self ();
	// void() ad_army_grenade_atk2 =[ $shoot2, ad_army_grenade_atk3 ] {ad_ai_face();
	QCPP_STATE(82.0f, G->ad_army_grenade_atk3);
	qc::ad_ai_face();
	// ad_MonsterGrenadeSound(); self.ad_attack_speed = ad_MonsterGrenadeSpeed();
	qc::ad_MonsterGrenadeSound();
	F(OFS_RETURN) = qc::ad_MonsterGrenadeSpeed();
	self.set (&qfields::ad_attack_speed, F(OFS_RETURN));
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, self.ad_attack_speed);};
	F(OFS_RETURN) = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, self->origin, E(self->enemy)->origin, self->ad_attack_speed);
	self.set (&qfields::ad_attack_elev, F(OFS_RETURN));
}

// ad/ad_mon_soldier.qc:184
void ad_army_grenade_atk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_grenade_atk3, 2);
	const Ent self = game::self ();
	// void() ad_army_grenade_atk3 =[ $shoot3, ad_army_grenade_atk4 ] {ad_ai_face();
	QCPP_STATE(83.0f, G->ad_army_grenade_atk4);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed);};
	F(OFS_RETURN) = qc::ad_SUB_Elevation(self->ad_attack_elev, self->origin, E(self->enemy)->origin, self->ad_attack_speed);
	self.set (&qfields::ad_attack_elev, F(OFS_RETURN));
}

// ad/ad_mon_soldier.qc:186
void ad_army_grenade_atk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_grenade_atk4, 2);
	const Ent self = game::self ();
	// void() ad_army_grenade_atk4 =[ $shoot4, ad_army_grenade_atk5 ] {ad_ai_face();
	QCPP_STATE(84.0f, G->ad_army_grenade_atk5);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed);};
	F(OFS_RETURN) = qc::ad_SUB_Elevation(self->ad_attack_elev, self->origin, E(self->enemy)->origin, self->ad_attack_speed);
	self.set (&qfields::ad_attack_elev, F(OFS_RETURN));
}

// ad/ad_mon_soldier.qc:188
void ad_army_grenade_atk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_grenade_atk5, 4);
	const Ent self = game::self ();
	float t0;
	glm::vec3 v0;
	// void() ad_army_grenade_atk5 =[ $shoot5, ad_army_grenade_atk6 ] {
	QCPP_STATE(85.0f, G->ad_army_grenade_atk6);
	// if (VR_AimCone_Wait(ad_army_grenade_atk5, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_army_grenade_atk5.num (), G->VR_ATT_DAGGER_) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// ad_ai_face();
	qc::ad_ai_face();
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// self.pos1 = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	v0 = v0 + qc::ad_attack_vector(self->ad_attack_offset);
	self.set (&qfields::pos1, v0);
	// ad_MonsterFireGrenade(self.pos1, self.enemy.origin);
	qc::ad_MonsterFireGrenade(self->pos1, E(self->enemy)->origin);
	// };
}

// ad/ad_mon_soldier.qc:195
void ad_army_grenade_atk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_grenade_atk6, 2);
	// void() ad_army_grenade_atk6 =[ $shoot6, ad_army_grenade_atk7 ] {};
	QCPP_STATE(86.0f, G->ad_army_grenade_atk7);
}

// ad/ad_mon_soldier.qc:196
void ad_army_grenade_atk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_grenade_atk7, 2);
	// void() ad_army_grenade_atk7 =[ $shoot7, ad_army_grenade_atk8 ] {ad_ai_face();};
	QCPP_STATE(87.0f, G->ad_army_grenade_atk8);
	QCPP_CALL(546857, 0, qct::ad_ai_face);
}

// ad/ad_mon_soldier.qc:197
void ad_army_grenade_atk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_grenade_atk8, 3);
	// void() ad_army_grenade_atk8 =[ $shoot8, ad_army_grenade_atk9 ] {ad_SUB_CheckRefire (ad_army_grenade_atk1);};
	QCPP_STATE(88.0f, G->ad_army_grenade_atk9);
	I(OFS_PARM0) = G->ad_army_grenade_atk1.num ();
	QCPP_CALL(546861, 1, qct::ad_SUB_CheckRefire);
}

// ad/ad_mon_soldier.qc:198
void ad_army_grenade_atk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_grenade_atk9, 2);
	// void() ad_army_grenade_atk9 =[ $shoot9, ad_army_run1 ] {ad_ai_face();};
	QCPP_STATE(89.0f, G->ad_army_run1);
	QCPP_CALL(546864, 0, qct::ad_ai_face);
}

// ad/ad_mon_soldier.qc:202
void ad_army_plasma_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_plasma_fire, 3);
	const Ent self = game::self ();
	float t0;
	glm::vec3 ad_org, ad_vec, v0;
	// if (VR_AimCone_Wait(ad_army_plasma_fire, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_army_plasma_fire.num (), G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		return;
	}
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
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "weapons/plasma_fire.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(66913, "weapons/plasma_fire.wav"), 1.0f, G->TRUE_);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(self->ad_attack_offset);
	// ad_vec = normalize(self.enemy.origin - self.origin);
	ad_vec = qbi::normalize(E(self->enemy)->origin - self->origin);
	// ad_launch_plasma(ad_org, ad_vec, ad_CT_MONARMYPLASMA, ad_SPEED_PLASMA);
	qc::ad_launch_plasma(ad_org, ad_vec, G->ad_CT_MONARMYPLASMA, G->VR_TRAILER_CLEAN_RADIUS_);
	// };
}

// ad/ad_mon_soldier.qc:221
void ad_army_plasma_atk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_plasma_atk1, 2);
	const Ent self = game::self ();
	// void() ad_army_plasma_atk1 =[ $shoot1, ad_army_plasma_atk2 ] {ad_ai_face();
	QCPP_STATE(81.0f, G->ad_army_plasma_atk2);
	qc::ad_ai_face();
	// self.ad_pain_finished = time + 1;
	self.set (&qfields::ad_pain_finished, G->time + 1.0f);
	// sound (self, ad_CHAN_WEAPON, "enforcer/elim_pg_load.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(68759, "enforcer/elim_pg_load.wav"), 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_soldier.qc:225
void ad_army_plasma_atk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_plasma_atk2, 2);
	// void() ad_army_plasma_atk2 =[ $shoot2, ad_army_plasma_atk3 ] {ad_ai_face();};
	QCPP_STATE(82.0f, G->ad_army_plasma_atk3);
	QCPP_CALL(546920, 0, qct::ad_ai_face);
}

// ad/ad_mon_soldier.qc:226
void ad_army_plasma_atk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_plasma_atk3, 2);
	// void() ad_army_plasma_atk3 =[ $shoot3, ad_army_plasma_atk4 ] {ad_ai_face();};
	QCPP_STATE(83.0f, G->ad_army_plasma_atk4);
	QCPP_CALL(546923, 0, qct::ad_ai_face);
}

// ad/ad_mon_soldier.qc:227
void ad_army_plasma_atk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_plasma_atk4, 2);
	// void() ad_army_plasma_atk4 =[ $shoot4, ad_army_plasma_atk5 ] {ad_ai_face();};
	QCPP_STATE(84.0f, G->ad_army_plasma_atk5);
	QCPP_CALL(546926, 0, qct::ad_ai_face);
}

// ad/ad_mon_soldier.qc:228
void ad_army_plasma_atk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_plasma_atk5, 2);
	// void() ad_army_plasma_atk5 =[ $shoot5, ad_army_plasma_atk6 ] {ad_ai_face();ad_army_plasma_fire();};
	QCPP_STATE(85.0f, G->ad_army_plasma_atk6);
	QCPP_CALL(546929, 0, qct::ad_ai_face);
	QCPP_CALL(546930, 0, qct::ad_army_plasma_fire);
}

// ad/ad_mon_soldier.qc:229
void ad_army_plasma_atk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_plasma_atk6, 2);
	// void() ad_army_plasma_atk6 =[ $shoot6, ad_army_plasma_atk7 ] {};
	QCPP_STATE(86.0f, G->ad_army_plasma_atk7);
}

// ad/ad_mon_soldier.qc:230
void ad_army_plasma_atk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_plasma_atk7, 2);
	// void() ad_army_plasma_atk7 =[ $shoot7, ad_army_plasma_atk8 ] {ad_ai_face();};
	QCPP_STATE(87.0f, G->ad_army_plasma_atk8);
	QCPP_CALL(546935, 0, qct::ad_ai_face);
}

// ad/ad_mon_soldier.qc:231
void ad_army_plasma_atk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_plasma_atk8, 3);
	// void() ad_army_plasma_atk8 =[ $shoot8, ad_army_plasma_atk9 ] {ad_SUB_CheckRefire (ad_army_plasma_atk1);};
	QCPP_STATE(88.0f, G->ad_army_plasma_atk9);
	I(OFS_PARM0) = G->ad_army_plasma_atk1.num ();
	QCPP_CALL(546939, 1, qct::ad_SUB_CheckRefire);
}

// ad/ad_mon_soldier.qc:232
void ad_army_plasma_atk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_plasma_atk9, 2);
	// void() ad_army_plasma_atk9 =[ $shoot9, ad_army_run1 ] {ad_ai_face();};
	QCPP_STATE(89.0f, G->ad_army_run1);
	QCPP_CALL(546942, 0, qct::ad_ai_face);
}

// ad/ad_mon_soldier.qc:235
void ad_army_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_pain1, 2);
	// void() ad_army_pain1 =[ $pain1,  ad_army_pain2 ] {};
	QCPP_STATE(40.0f, G->ad_army_pain2);
}

// ad/ad_mon_soldier.qc:236
void ad_army_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_pain2, 2);
	// void() ad_army_pain2 =[ $pain2,  ad_army_pain3 ] {};
	QCPP_STATE(41.0f, G->ad_army_pain3);
}

// ad/ad_mon_soldier.qc:237
void ad_army_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_pain3, 2);
	// void() ad_army_pain3 =[ $pain3,  ad_army_pain4 ] {};
	QCPP_STATE(42.0f, G->ad_army_pain4);
}

// ad/ad_mon_soldier.qc:238
void ad_army_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_pain4, 2);
	// void() ad_army_pain4 =[ $pain4,  ad_army_pain5 ] {};
	QCPP_STATE(43.0f, G->ad_army_pain5);
}

// ad/ad_mon_soldier.qc:239
void ad_army_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_pain5, 2);
	// void() ad_army_pain5 =[ $pain5,  ad_army_pain6 ] {};
	QCPP_STATE(44.0f, G->ad_army_pain6);
}

// ad/ad_mon_soldier.qc:240
void ad_army_pain6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_pain6, 3);
	// void() ad_army_pain6 =[ $pain6,  ad_army_run1 ] {ad_ai_pain(1);};
	QCPP_STATE(45.0f, G->ad_army_run1);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(546956, 1, qct::ad_ai_pain);
}

// ad/ad_mon_soldier.qc:243
void ad_army_painb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painb1, 2);
	// void() ad_army_painb1 =[ $painb1, ad_army_painb2 ] {};
	QCPP_STATE(46.0f, G->ad_army_painb2);
}

// ad/ad_mon_soldier.qc:244
void ad_army_painb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painb2, 3);
	// void() ad_army_painb2 =[ $painb2, ad_army_painb3 ] {ad_ai_painforward(13);};
	QCPP_STATE(47.0f, G->ad_army_painb3);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(546962, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_soldier.qc:245
void ad_army_painb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painb3, 3);
	// void() ad_army_painb3 =[ $painb3, ad_army_painb4 ] {ad_ai_painforward(9);};
	QCPP_STATE(48.0f, G->ad_army_painb4);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(546966, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_soldier.qc:246
void ad_army_painb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painb4, 2);
	// void() ad_army_painb4 =[ $painb4, ad_army_painb5 ] {};
	QCPP_STATE(49.0f, G->ad_army_painb5);
}

// ad/ad_mon_soldier.qc:247
void ad_army_painb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painb5, 2);
	// void() ad_army_painb5 =[ $painb5, ad_army_painb6 ] {};
	QCPP_STATE(50.0f, G->ad_army_painb6);
}

// ad/ad_mon_soldier.qc:248
void ad_army_painb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painb6, 2);
	// void() ad_army_painb6 =[ $painb6, ad_army_painb7 ] {};
	QCPP_STATE(51.0f, G->ad_army_painb7);
}

// ad/ad_mon_soldier.qc:249
void ad_army_painb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painb7, 2);
	// void() ad_army_painb7 =[ $painb7, ad_army_painb8 ] {};
	QCPP_STATE(52.0f, G->ad_army_painb8);
}

// ad/ad_mon_soldier.qc:250
void ad_army_painb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painb8, 2);
	// void() ad_army_painb8 =[ $painb8, ad_army_painb9 ] {};
	QCPP_STATE(53.0f, G->ad_army_painb9);
}

// ad/ad_mon_soldier.qc:251
void ad_army_painb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painb9, 2);
	// void() ad_army_painb9 =[ $painb9, ad_army_painb10] {};
	QCPP_STATE(54.0f, G->ad_army_painb10);
}

// ad/ad_mon_soldier.qc:252
void ad_army_painb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painb10, 2);
	// void() ad_army_painb10=[ $painb10, ad_army_painb11] {};
	QCPP_STATE(55.0f, G->ad_army_painb11);
}

// ad/ad_mon_soldier.qc:253
void ad_army_painb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painb11, 3);
	// void() ad_army_painb11=[ $painb11, ad_army_painb12] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(56.0f, G->ad_army_painb12);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(546984, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_soldier.qc:254
void ad_army_painb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painb12, 3);
	// void() ad_army_painb12=[ $painb12, ad_army_painb13] {ad_ai_pain(2);};
	QCPP_STATE(57.0f, G->ad_army_painb13);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(546988, 1, qct::ad_ai_pain);
}

// ad/ad_mon_soldier.qc:255
void ad_army_painb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painb13, 2);
	// void() ad_army_painb13=[ $painb13, ad_army_painb14] {};
	QCPP_STATE(58.0f, G->ad_army_painb14);
}

// ad/ad_mon_soldier.qc:256
void ad_army_painb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painb14, 2);
	// void() ad_army_painb14=[ $painb14, ad_army_run1 ] {};
	QCPP_STATE(59.0f, G->ad_army_run1);
}

// ad/ad_mon_soldier.qc:259
void ad_army_painc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painc1, 2);
	// void() ad_army_painc1 =[ $painc1, ad_army_painc2 ] {};
	QCPP_STATE(60.0f, G->ad_army_painc2);
}

// ad/ad_mon_soldier.qc:260
void ad_army_painc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painc2, 3);
	// void() ad_army_painc2 =[ $painc2, ad_army_painc3 ] {ad_ai_pain(1);};
	QCPP_STATE(61.0f, G->ad_army_painc3);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(546998, 1, qct::ad_ai_pain);
}

// ad/ad_mon_soldier.qc:261
void ad_army_painc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painc3, 2);
	// void() ad_army_painc3 =[ $painc3, ad_army_painc4 ] {};
	QCPP_STATE(62.0f, G->ad_army_painc4);
}

// ad/ad_mon_soldier.qc:262
void ad_army_painc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painc4, 2);
	// void() ad_army_painc4 =[ $painc4, ad_army_painc5 ] {};
	QCPP_STATE(63.0f, G->ad_army_painc5);
}

// ad/ad_mon_soldier.qc:263
void ad_army_painc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painc5, 3);
	// void() ad_army_painc5 =[ $painc5, ad_army_painc6 ] {ad_ai_painforward(1);};
	QCPP_STATE(64.0f, G->ad_army_painc6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(547006, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_soldier.qc:264
void ad_army_painc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painc6, 3);
	// void() ad_army_painc6 =[ $painc6, ad_army_painc7 ] {ad_ai_painforward(1);};
	QCPP_STATE(65.0f, G->ad_army_painc7);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(547010, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_soldier.qc:265
void ad_army_painc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painc7, 2);
	// void() ad_army_painc7 =[ $painc7, ad_army_painc8 ] {};
	QCPP_STATE(66.0f, G->ad_army_painc8);
}

// ad/ad_mon_soldier.qc:266
void ad_army_painc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painc8, 3);
	// void() ad_army_painc8 =[ $painc8, ad_army_painc9 ] {ad_ai_pain(1);};
	QCPP_STATE(67.0f, G->ad_army_painc9);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(547016, 1, qct::ad_ai_pain);
}

// ad/ad_mon_soldier.qc:267
void ad_army_painc9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painc9, 3);
	// void() ad_army_painc9 =[ $painc9, ad_army_painc10] {ad_monster_footstep(ad_FALSE); ad_ai_painforward(4);};
	QCPP_STATE(68.0f, G->ad_army_painc10);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(547020, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(547022, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_soldier.qc:268
void ad_army_painc10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painc10, 3);
	// void() ad_army_painc10=[ $painc10, ad_army_painc11] {ad_ai_painforward(3);};
	QCPP_STATE(69.0f, G->ad_army_painc11);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(547026, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_soldier.qc:269
void ad_army_painc11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painc11, 3);
	// void() ad_army_painc11=[ $painc11, ad_army_painc12] {ad_ai_painforward(6);};
	QCPP_STATE(70.0f, G->ad_army_painc12);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(547030, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_soldier.qc:270
void ad_army_painc12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painc12, 3);
	// void() ad_army_painc12=[ $painc12, ad_army_painc13] {ad_ai_painforward(8);};
	QCPP_STATE(71.0f, G->ad_army_painc13);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(547034, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_soldier.qc:271
void ad_army_painc13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painc13, 2);
	// void() ad_army_painc13=[ $painc13, ad_army_run1] {};
	QCPP_STATE(72.0f, G->ad_army_run1);
}

// ad/ad_mon_soldier.qc:275
void ad_army_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_pain, 3);
	const Ent self = game::self ();
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// if (self.ad_pain_check == 1) {
		if (self->ad_pain_check == 1.0f)
		{
			// self.lip = random();
			F(OFS_RETURN) = qbi::random();
			self.set (&qfields::lip, F(OFS_RETURN));
			// if (self.lip < 0.2) {
			if (self->lip < 0.200000003f)
			{
				// self.ad_pain_finished = time + 0.6;
				self.set (&qfields::ad_pain_finished, G->time + 0.600000024f);
				// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
				qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
				// ad_army_pain1();
				qc::ad_army_pain1();
				// else if (self.lip < 0.6) {
				goto s547119;
			}
			if (self->lip < 0.600000024f)
			{
				// self.ad_pain_finished = time + 1.1;
				self.set (&qfields::ad_pain_finished, G->time + 1.10000002f);
				// sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
				qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound2.bits ()), 1.0f, G->TRUE_);
				// ad_army_painb1();
				qc::ad_army_painb1();
				// else {
				goto s547119;
			}
			// self.ad_pain_finished = time + 1.1;
			self.set (&qfields::ad_pain_finished, G->time + 1.10000002f);
			// sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound2.bits ()), 1.0f, G->TRUE_);
			// ad_army_painc1();
			qc::ad_army_painc1();
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 1.3;
			self.set (&qfields::ad_pain_finished, G->time + 1.29999995f);
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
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
				// if (random() < 0.5) ad_army_painb1();
			}
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				qc::ad_army_painb1();
				// };
				return;
			}
			// else ad_army_painc1();
			qc::ad_army_painc1();
		}
		// };
	}
s547119:
}

// ad/ad_mon_soldier.qc:315
void ad_army_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_die1, 2);
	// void() ad_army_die1 =[ $death1, ad_army_die2 ] {};
	QCPP_STATE(8.0f, G->ad_army_die2);
}

// ad/ad_mon_soldier.qc:316
void ad_army_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_die2, 2);
	// void() ad_army_die2 =[ $death2, ad_army_die3 ] {ad_monster_check_gib();};
	QCPP_STATE(9.0f, G->ad_army_die3);
	QCPP_CALL(547123, 0, qct::ad_monster_check_gib);
}

// ad/ad_mon_soldier.qc:317
void ad_army_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_die3, 2);
	// void() ad_army_die3 =[ $death3, ad_army_die4 ] {ad_monster_check_gib();
	QCPP_STATE(10.0f, G->ad_army_die4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();};
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI(E(G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack();
	}
}

// ad/ad_mon_soldier.qc:319
void ad_army_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_die4, 2);
	// void() ad_army_die4 =[ $death4, ad_army_die5 ] {};
	QCPP_STATE(11.0f, G->ad_army_die5);
}

// ad/ad_mon_soldier.qc:320
void ad_army_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_die5, 2);
	// void() ad_army_die5 =[ $death5, ad_army_die6 ] {};
	QCPP_STATE(12.0f, G->ad_army_die6);
}

// ad/ad_mon_soldier.qc:321
void ad_army_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_die6, 2);
	// void() ad_army_die6 =[ $death6, ad_army_die7 ] {};
	QCPP_STATE(13.0f, G->ad_army_die7);
}

// ad/ad_mon_soldier.qc:322
void ad_army_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_die7, 2);
	// void() ad_army_die7 =[ $death7, ad_army_die8 ] {};
	QCPP_STATE(14.0f, G->ad_army_die8);
}

// ad/ad_mon_soldier.qc:323
void ad_army_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_die8, 2);
	// void() ad_army_die8 =[ $death8, ad_army_die9 ] {};
	QCPP_STATE(15.0f, G->ad_army_die9);
}

// ad/ad_mon_soldier.qc:324
void ad_army_die9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_die9, 2);
	// void() ad_army_die9 =[ $death9, ad_army_die10 ] {ad_monster_death_postcheck();};
	QCPP_STATE(16.0f, G->ad_army_die10);
	QCPP_CALL(547144, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_soldier.qc:325
void ad_army_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_die10, 2);
	// void() ad_army_die10 =[ $death10, ad_army_die10 ] {ad_monster_deadbody_check();};
	QCPP_STATE(17.0f, G->ad_army_die10);
	QCPP_CALL(547147, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_soldier.qc:328
void ad_army_cdie1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_cdie1, 2);
	// void() ad_army_cdie1 =[ $deathc1, ad_army_cdie2 ] {};
	QCPP_STATE(18.0f, G->ad_army_cdie2);
}

// ad/ad_mon_soldier.qc:329
void ad_army_cdie2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_cdie2, 2);
	// void() ad_army_cdie2 =[ $deathc2, ad_army_cdie3 ] {ad_monster_check_gib();ad_ai_back(5);};
	QCPP_STATE(19.0f, G->ad_army_cdie3);
	QCPP_CALL(547152, 0, qct::ad_monster_check_gib);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(547154, 1, qct::ad_ai_back);
}

// ad/ad_mon_soldier.qc:330
void ad_army_cdie3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_cdie3, 2);
	// void() ad_army_cdie3 =[ $deathc3, ad_army_cdie4 ] {ad_monster_check_gib();
	QCPP_STATE(20.0f, G->ad_army_cdie4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack(); ad_ai_back(4);};
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI(E(G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack();
	}
	qc::ad_ai_back(4.0f);
}

// ad/ad_mon_soldier.qc:332
void ad_army_cdie4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_cdie4, 3);
	// void() ad_army_cdie4 =[ $deathc4, ad_army_cdie5 ] {ad_ai_back(13);};
	QCPP_STATE(21.0f, G->ad_army_cdie5);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(547168, 1, qct::ad_ai_back);
}

// ad/ad_mon_soldier.qc:333
void ad_army_cdie5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_cdie5, 3);
	// void() ad_army_cdie5 =[ $deathc5, ad_army_cdie6 ] {ad_ai_back(3);};
	QCPP_STATE(22.0f, G->ad_army_cdie6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(547172, 1, qct::ad_ai_back);
}

// ad/ad_mon_soldier.qc:334
void ad_army_cdie6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_cdie6, 3);
	// void() ad_army_cdie6 =[ $deathc6, ad_army_cdie7 ] {ad_ai_back(4);};
	QCPP_STATE(23.0f, G->ad_army_cdie7);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(547176, 1, qct::ad_ai_back);
}

// ad/ad_mon_soldier.qc:335
void ad_army_cdie7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_cdie7, 2);
	// void() ad_army_cdie7 =[ $deathc7, ad_army_cdie8 ] {};
	QCPP_STATE(24.0f, G->ad_army_cdie8);
}

// ad/ad_mon_soldier.qc:336
void ad_army_cdie8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_cdie8, 2);
	// void() ad_army_cdie8 =[ $deathc8, ad_army_cdie9 ] {};
	QCPP_STATE(25.0f, G->ad_army_cdie9);
}

// ad/ad_mon_soldier.qc:337
void ad_army_cdie9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_cdie9, 2);
	// void() ad_army_cdie9 =[ $deathc9, ad_army_cdie10 ] {};
	QCPP_STATE(26.0f, G->ad_army_cdie10);
}

// ad/ad_mon_soldier.qc:338
void ad_army_cdie10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_cdie10, 2);
	// void() ad_army_cdie10 =[ $deathc10, ad_army_cdie11 ] {ad_monster_death_postcheck();};
	QCPP_STATE(27.0f, G->ad_army_cdie11);
	QCPP_CALL(547185, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_soldier.qc:339
void ad_army_cdie11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_cdie11, 2);
	// void() ad_army_cdie11 =[ $deathc11, ad_army_cdie11 ] {ad_monster_deadbody_check();};
	QCPP_STATE(28.0f, G->ad_army_cdie11);
	QCPP_CALL(547188, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_soldier.qc:343
void ad_army_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_die, 1);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "soldier/death1.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55582, "soldier/death1.wav"), 1.0f, G->TRUE_);
		// if (random() < 0.5) ad_army_die1 ();  // Forward
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			qc::ad_army_die1();
			// };
			return;
		}
		// else ad_army_cdie1 ();         // Backward/side
		qc::ad_army_cdie1();
	}
	// };
}

// ad/ad_mon_soldier.qc:359
void ad_monster_army ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_army, 1);
	float t0;
	// if (ad_monster_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_soldier.mdl";
	game::self ().set (&qfields::mdl, game::Str (QSTR(68844, "progs/mon_soldier.mdl")));
	// self.ad_headmdl = "progs/h_soldier.mdl";
	game::self ().set (&qfields::ad_headmdl, game::Str (QSTR(58023, "progs/h_soldier.mdl")));
	// self.ad_gib1mdl = "progs/w_soldiergun.mdl"; // Unique weapon
	game::self ().set (&qfields::ad_gib1mdl, game::Str (QSTR(68446, "progs/w_soldiergun.mdl")));
	// self.ad_gib2mdl = "progs/gib_soldfoot1.mdl"; // Upright foot
	game::self ().set (&qfields::ad_gib2mdl, game::Str (QSTR(68443, "progs/gib_soldfoot1.mdl")));
	// self.ad_gib3mdl = "progs/gib_soldfoot2.mdl"; // Fallen down foot
	game::self ().set (&qfields::ad_gib3mdl, game::Str (QSTR(68444, "progs/gib_soldfoot2.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, E(G->self)->mdl.bits ());
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_headmdl.bits ());
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib1mdl.bits ());
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib2mdl.bits ());
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_gib3mdl.bits ());
	// self.ad_gib1sound = ad_GIB_IMPACT_WOOD;
	game::self ().set (&qfields::ad_gib1sound, G->VR_MELEE_JUMP_);
	// if (random() < 0.5) self.ad_gib1skin = 1;  // Bloody weapon
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		game::self ().set (&qfields::ad_gib1skin, 1.0f);
	}
	// if (random() < 0.5) self.ad_gib2mdl = ad_string_null;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		game::self ().set (&qfields::ad_gib2mdl, G->ad_string_null);
	}
	// if (random() < 0.5) self.ad_gib3mdl = ad_string_null;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		game::self ().set (&qfields::ad_gib3mdl, G->ad_string_null);
	}
	// self.ad_idle_sound = "soldier/idle.wav";
	game::self ().set (&qfields::ad_idle_sound, game::Str (QSTR(55583, "soldier/idle.wav")));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_idle_sound.bits ());
	// precache_sound ("soldier/death1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55582, "soldier/death1.wav"));
	// self.ad_pain_sound = "soldier/pain1.wav";
	game::self ().set (&qfields::ad_pain_sound, game::Str (QSTR(55584, "soldier/pain1.wav")));
	// self.ad_pain_sound2 = "soldier/pain2.wav";
	game::self ().set (&qfields::ad_pain_sound2, game::Str (QSTR(55585, "soldier/pain2.wav")));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_pain_sound.bits ());
	// precache_sound (self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_pain_sound2.bits ());
	// precache_sound ("player/udeath.wav"); // gib death
	QBUILTIN(qb::precache_sound, QSTR(53745, "player/udeath.wav"));
	// precache_sound ("soldier/sattck1.wav"); // Shotgun sound
	QBUILTIN(qb::precache_sound, QSTR(55586, "soldier/sattck1.wav"));
	// self.ad_sight_sound = "soldier/sight1.wav";
	game::self ().set (&qfields::ad_sight_sound, game::Str (QSTR(53652, "soldier/sight1.wav")));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_sight_sound.bits ());
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	game::self ().set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.health < 1) self.health = ad_HP_MONARMY;
	if (E(G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, G->IID_LAVA_NAILGUN_);
	}
	// self.ad_gibhealth = -35;    // Easy to gib
	game::self ().set (&qfields::ad_gibhealth, -35.0f);
	// self.ad_gibbed = ad_FALSE;    // Still together
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 20;    // Easy to pain
	game::self ().set (&qfields::ad_pain_flinch, 20.0f);
	// self.ad_pain_longanim = ad_TRUE;   // can be chopped with shadow axe
	game::self ().set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_steptype = ad_FS_TYPEMEDIUM;  // Average feet
	game::self ().set (&qfields::ad_steptype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_attack_offset = '12 8 12';  // End of Gun
	game::self ().set (&qfields::ad_attack_offset, glm::vec3(12.0f, 8.0f, 12.0f));
	// if (self.ad_deathstring == "")
	if (QCPP_SEQ(E(G->self)->ad_deathstring, QSTR(53425, "")))
	{
		// self.ad_deathstring = " was shot by a Grunt\n";
		game::self ().set (&qfields::ad_deathstring, game::Str (QSTR(56595, " was shot by a Grunt\n")));
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	game::self ().set (&qfields::ad_resist_nails, 0.0f);
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	game::self ().set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_SoldierCheckAttack;
	game::self ().set (&qfields::ad_th_checkattack, G->ad_SoldierCheckAttack);
	// self.ad_th_stand = ad_army_stand1;
	game::self ().set (&qfields::ad_th_stand, G->ad_army_stand1);
	// self.ad_th_walk = ad_army_walk1;
	game::self ().set (&qfields::ad_th_walk, G->ad_army_walk1);
	// self.ad_th_run = ad_army_run1;
	game::self ().set (&qfields::ad_th_run, G->ad_army_run1);
	// if (!self.ad_th_missile) self.ad_th_missile = ad_army_atk1;
	if (!E(G->self)->ad_th_missile)
	{
		game::self ().set (&qfields::ad_th_missile, G->ad_army_atk1);
	}
	// self.ad_th_pain = ad_army_pain;
	game::self ().set (&qfields::ad_th_pain, G->ad_army_pain);
	// self.ad_th_die = ad_army_die;
	game::self ().set (&qfields::ad_th_die, G->ad_army_die);
	// if (!self.ad_classtype) {
	if (!QI(E(G->self)->ad_classtype))
	{
		// self.ad_classtype = ad_CT_MONARMY;
		game::self ().set (&qfields::ad_classtype, G->VR_DUMMY_HEALTH_);
		// if (self.ammo_shells < 0) self.ammo_shells = 0;
		if (E(G->self)->ammo_shells < 0.0f)
		{
			game::self ().set (&qfields::ammo_shells, 0.0f);
			// else if (self.ammo_shells == 0) self.ammo_shells = 5;
		}
		else if (E(G->self)->ammo_shells == 0.0f)
		{
			game::self ().set (&qfields::ammo_shells, 5.0f);
		}
		// if (!self.ad_exactskin) self.ad_randomskin = 4;
		if (!QI(E(G->self)->ad_exactskin))
		{
			game::self ().set (&qfields::ad_randomskin, 4.0f);
		}
		// self.ad_classgroup = ad_CG_ARMY;
	}
	game::self ().set (&qfields::ad_classgroup, G->VR_TRAILER_CLEAN_RADIUS_);
	// self.ad_classmove = ad_MON_MOVEWALK;
	game::self ().set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
}

// ad/ad_mon_soldier.qc:444
void ad_monster_army_rocket ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_army_rocket, 1);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_ROCKET)) return; // AD support: an armed humanoid with its gun (vr_humrepl.qc; vr_agrunt_repl_variants)
	t0 = qc::VR_HUM_Replace(G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.ad_classtype = ad_CT_MONARMYROCKET;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONARMYROCKET);
	// precache_model (ad_MODEL_PROJ_ROCKET);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_ROCKET);
	// if (self.ad_poisonous) precache_model (ad_MODEL_PROJ_ROCKETGRN);
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_ROCKETGRN);
	}
	// if (self.health < 1) self.health = 45;
	if (E(G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, 45.0f);
	}
	// if (random() < 0.5) self.ad_exactskin = 4;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		game::self ().set (&qfields::ad_exactskin, 4.0f);
		// else self.ad_exactskin = 5;
	}
	else
	{
		game::self ().set (&qfields::ad_exactskin, 5.0f);
		// if (self.ammo_rockets < 0) self.ammo_rockets = 0;
	}
	if (E(G->self)->ammo_rockets < 0.0f)
	{
		game::self ().set (&qfields::ammo_rockets, 0.0f);
		// else if (self.ammo_rockets == 0) self.ammo_rockets = 1;
	}
	else if (E(G->self)->ammo_rockets == 0.0f)
	{
		game::self ().set (&qfields::ammo_rockets, 1.0f);
	}
	// self.ad_attack_explosive = ad_TRUE;   // Has explosive attack
	game::self ().set (&qfields::ad_attack_explosive, G->TRUE_);
	// precache_sound ("soldier/rocket_load.wav");
	QBUILTIN(qb::precache_sound, QSTR(68843, "soldier/rocket_load.wav"));
	// precache_sound ("soldier/rocket_fire.wav");
	QBUILTIN(qb::precache_sound, QSTR(68842, "soldier/rocket_fire.wav"));
	// precache_sound ("soldier/rocket_hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(67655, "soldier/rocket_hit.wav"));
	// self.ad_th_missile = ad_army_rocket_atk1;
	game::self ().set (&qfields::ad_th_missile, G->ad_army_rocket_atk1);
	// self.ad_th_melee = ad_army_runback1;
	game::self ().set (&qfields::ad_th_melee, G->ad_army_runback1);
	// self.ad_deathstring = " was blown up by a Rocketeer\n";
	game::self ().set (&qfields::ad_deathstring, game::Str (QSTR(68848, " was blown up by a Rocketeer\n")));
	// ad_monster_army();
	qc::ad_monster_army();
	// };
}

// ad/ad_mon_soldier.qc:475
void ad_monster_army_grenade ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_army_grenade, 1);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_GRENADE)) return; // AD support: an armed humanoid with its gun (vr_humrepl.qc; vr_agrunt_repl_variants)
	t0 = qc::VR_HUM_Replace(G->VR_ATT_DAGGER_) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.ad_classtype = ad_CT_MONARMYGRENADE;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONARMYGRENADE);
	// precache_model (ad_MODEL_PROJ_GRENADE);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GRENADE);
	// if (self.ad_poisonous) precache_model (ad_MODEL_PROJ_GRENADEGRN);
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GRENADEGRN);
	}
	// if (self.health < 1) self.health = 60;
	if (E(G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, 60.0f);
	}
	// if (random() < 0.5) self.ad_exactskin = 6;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		game::self ().set (&qfields::ad_exactskin, 6.0f);
		// else self.ad_exactskin = 7;
	}
	else
	{
		game::self ().set (&qfields::ad_exactskin, 7.0f);
		// if (self.ammo_rockets < 0) self.ammo_rockets = 0;
	}
	if (E(G->self)->ammo_rockets < 0.0f)
	{
		game::self ().set (&qfields::ammo_rockets, 0.0f);
		// else if (self.ammo_rockets == 0) self.ammo_rockets = 1;
	}
	else if (E(G->self)->ammo_rockets == 0.0f)
	{
		game::self ().set (&qfields::ammo_rockets, 1.0f);
	}
	// self.ad_attack_explosive = ad_TRUE;   // Has explosive attack
	game::self ().set (&qfields::ad_attack_explosive, G->TRUE_);
	// self.ad_th_missile = ad_army_grenade_atk1;
	game::self ().set (&qfields::ad_th_missile, G->ad_army_grenade_atk1);
	// self.ad_th_melee = ad_army_runback1;
	game::self ().set (&qfields::ad_th_melee, G->ad_army_runback1);
	// self.ad_bouncegrenade = ad_TRUE;
	game::self ().set (&qfields::ad_bouncegrenade, G->TRUE_);
	// self.ad_deathstring = " was pineappled by a Grenader\n";
	game::self ().set (&qfields::ad_deathstring, game::Str (QSTR(68849, " was pineappled by a Grenader\n")));
	// ad_monster_army();
	qc::ad_monster_army();
	// };
}

// ad/ad_mon_soldier.qc:503
void ad_monster_army_plasma ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_army_plasma, 1);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_PLASMA)) return; // AD support: an armed humanoid with its gun (vr_humrepl.qc; vr_agrunt_repl_variants)
	t0 = qc::VR_HUM_Replace(G->QVR_HS_LEFT_SHOULDER_HOLSTER_) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.ad_classtype = ad_CT_MONARMYPLASMA;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONARMYPLASMA);
	// precache_model (ad_MODEL_PROJ_PLASMA);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_PLASMA);
	// if (self.ad_poisonous) precache_model (ad_MODEL_PROJ_PLASMAGRN);
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_PLASMAGRN);
	}
	// if (self.health < 1) self.health = 75;
	if (E(G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, 75.0f);
	}
	// if (random() < 0.5) self.ad_exactskin = 8;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		game::self ().set (&qfields::ad_exactskin, 8.0f);
		// else self.ad_exactskin = 9;
	}
	else
	{
		game::self ().set (&qfields::ad_exactskin, 9.0f);
		// if (self.ammo_cells < 0) self.ammo_cells = 0;
	}
	if (E(G->self)->ammo_cells < 0.0f)
	{
		game::self ().set (&qfields::ammo_cells, 0.0f);
		// else if (self.ammo_cells == 0) self.ammo_cells = 2;
	}
	else if (E(G->self)->ammo_cells == 0.0f)
	{
		game::self ().set (&qfields::ammo_cells, 2.0f);
	}
	// precache_sound ("enforcer/elim_pg_load.wav");
	QBUILTIN(qb::precache_sound, QSTR(68759, "enforcer/elim_pg_load.wav"));
	// precache_sound (ad_SOUND_PLASMA_FIRE);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_PLASMA_FIRE);
	// precache_sound (ad_SOUND_PLASMA_HIT);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_PLASMA_HIT);
	// self.ad_th_missile = ad_army_plasma_atk1;
	game::self ().set (&qfields::ad_th_missile, G->ad_army_plasma_atk1);
	// self.ad_deathstring = " was fried by an Electrocutioner\n";
	game::self ().set (&qfields::ad_deathstring, game::Str (QSTR(68850, " was fried by an Electrocutioner\n")));
	// ad_monster_army();
	qc::ad_monster_army();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_army_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_stand1 ();
	QCPP_DONEG();
}
void ad_army_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_stand2 ();
	QCPP_DONEG();
}
void ad_army_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_stand3 ();
	QCPP_DONEG();
}
void ad_army_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_stand4 ();
	QCPP_DONEG();
}
void ad_army_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_stand5 ();
	QCPP_DONEG();
}
void ad_army_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_stand6 ();
	QCPP_DONEG();
}
void ad_army_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_stand7 ();
	QCPP_DONEG();
}
void ad_army_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_stand8 ();
	QCPP_DONEG();
}
void ad_army_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk1 ();
	QCPP_DONEG();
}
void ad_army_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk2 ();
	QCPP_DONEG();
}
void ad_army_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk3 ();
	QCPP_DONEG();
}
void ad_army_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk4 ();
	QCPP_DONEG();
}
void ad_army_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk5 ();
	QCPP_DONEG();
}
void ad_army_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk6 ();
	QCPP_DONEG();
}
void ad_army_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk7 ();
	QCPP_DONEG();
}
void ad_army_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk8 ();
	QCPP_DONEG();
}
void ad_army_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk9 ();
	QCPP_DONEG();
}
void ad_army_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk10 ();
	QCPP_DONEG();
}
void ad_army_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk11 ();
	QCPP_DONEG();
}
void ad_army_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk12 ();
	QCPP_DONEG();
}
void ad_army_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk13 ();
	QCPP_DONEG();
}
void ad_army_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk14 ();
	QCPP_DONEG();
}
void ad_army_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk15 ();
	QCPP_DONEG();
}
void ad_army_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk16 ();
	QCPP_DONEG();
}
void ad_army_walk17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk17 ();
	QCPP_DONEG();
}
void ad_army_walk18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk18 ();
	QCPP_DONEG();
}
void ad_army_walk19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk19 ();
	QCPP_DONEG();
}
void ad_army_walk20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk20 ();
	QCPP_DONEG();
}
void ad_army_walk21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk21 ();
	QCPP_DONEG();
}
void ad_army_walk22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk22 ();
	QCPP_DONEG();
}
void ad_army_walk23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk23 ();
	QCPP_DONEG();
}
void ad_army_walk24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_walk24 ();
	QCPP_DONEG();
}
void ad_army_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_run1 ();
	QCPP_DONEG();
}
void ad_army_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_run2 ();
	QCPP_DONEG();
}
void ad_army_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_run3 ();
	QCPP_DONEG();
}
void ad_army_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_run4 ();
	QCPP_DONEG();
}
void ad_army_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_run5 ();
	QCPP_DONEG();
}
void ad_army_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_run6 ();
	QCPP_DONEG();
}
void ad_army_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_run7 ();
	QCPP_DONEG();
}
void ad_army_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_run8 ();
	QCPP_DONEG();
}
void ad_army_runback1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_runback1 ();
	QCPP_DONEG();
}
void ad_army_runback2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_runback2 ();
	QCPP_DONEG();
}
void ad_army_runback3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_runback3 ();
	QCPP_DONEG();
}
void ad_army_runback4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_runback4 ();
	QCPP_DONEG();
}
void ad_army_runback5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_runback5 ();
	QCPP_DONEG();
}
void ad_army_runback6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_runback6 ();
	QCPP_DONEG();
}
void ad_army_runback7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_runback7 ();
	QCPP_DONEG();
}
void ad_army_runback8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_runback8 ();
	QCPP_DONEG();
}
void ad_army_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_fire ();
	QCPP_DONEG();
}
void ad_army_atk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_atk1 ();
	QCPP_DONEG();
}
void ad_army_atk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_atk2 ();
	QCPP_DONEG();
}
void ad_army_atk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_atk3 ();
	QCPP_DONEG();
}
void ad_army_atk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_atk4 ();
	QCPP_DONEG();
}
void ad_army_atk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_atk5 ();
	QCPP_DONEG();
}
void ad_army_atk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_atk6 ();
	QCPP_DONEG();
}
void ad_army_atk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_atk7 ();
	QCPP_DONEG();
}
void ad_army_atk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_atk8 ();
	QCPP_DONEG();
}
void ad_army_atk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_atk9 ();
	QCPP_DONEG();
}
void ad_army_fire_rocket ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_fire_rocket ();
	QCPP_DONEG();
}
void ad_army_rocket_atk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_rocket_atk1 ();
	QCPP_DONEG();
}
void ad_army_rocket_atk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_rocket_atk2 ();
	QCPP_DONEG();
}
void ad_army_rocket_atk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_rocket_atk3 ();
	QCPP_DONEG();
}
void ad_army_rocket_atk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_rocket_atk4 ();
	QCPP_DONEG();
}
void ad_army_rocket_atk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_rocket_atk5 ();
	QCPP_DONEG();
}
void ad_army_rocket_atk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_rocket_atk6 ();
	QCPP_DONEG();
}
void ad_army_rocket_atk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_rocket_atk7 ();
	QCPP_DONEG();
}
void ad_army_rocket_atk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_rocket_atk8 ();
	QCPP_DONEG();
}
void ad_army_rocket_atk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_rocket_atk9 ();
	QCPP_DONEG();
}
void ad_army_rocket_atk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_rocket_atk10 ();
	QCPP_DONEG();
}
void ad_army_rocket_atk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_rocket_atk11 ();
	QCPP_DONEG();
}
void ad_army_rocket_atk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_rocket_atk12 ();
	QCPP_DONEG();
}
void ad_army_grenade_atk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_grenade_atk1 ();
	QCPP_DONEG();
}
void ad_army_grenade_atk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_grenade_atk2 ();
	QCPP_DONEG();
}
void ad_army_grenade_atk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_grenade_atk3 ();
	QCPP_DONEG();
}
void ad_army_grenade_atk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_grenade_atk4 ();
	QCPP_DONEG();
}
void ad_army_grenade_atk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_grenade_atk5 ();
	QCPP_DONEG();
}
void ad_army_grenade_atk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_grenade_atk6 ();
	QCPP_DONEG();
}
void ad_army_grenade_atk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_grenade_atk7 ();
	QCPP_DONEG();
}
void ad_army_grenade_atk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_grenade_atk8 ();
	QCPP_DONEG();
}
void ad_army_grenade_atk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_grenade_atk9 ();
	QCPP_DONEG();
}
void ad_army_plasma_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_plasma_fire ();
	QCPP_DONEG();
}
void ad_army_plasma_atk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_plasma_atk1 ();
	QCPP_DONEG();
}
void ad_army_plasma_atk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_plasma_atk2 ();
	QCPP_DONEG();
}
void ad_army_plasma_atk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_plasma_atk3 ();
	QCPP_DONEG();
}
void ad_army_plasma_atk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_plasma_atk4 ();
	QCPP_DONEG();
}
void ad_army_plasma_atk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_plasma_atk5 ();
	QCPP_DONEG();
}
void ad_army_plasma_atk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_plasma_atk6 ();
	QCPP_DONEG();
}
void ad_army_plasma_atk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_plasma_atk7 ();
	QCPP_DONEG();
}
void ad_army_plasma_atk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_plasma_atk8 ();
	QCPP_DONEG();
}
void ad_army_plasma_atk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_plasma_atk9 ();
	QCPP_DONEG();
}
void ad_army_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_pain1 ();
	QCPP_DONEG();
}
void ad_army_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_pain2 ();
	QCPP_DONEG();
}
void ad_army_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_pain3 ();
	QCPP_DONEG();
}
void ad_army_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_pain4 ();
	QCPP_DONEG();
}
void ad_army_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_pain5 ();
	QCPP_DONEG();
}
void ad_army_pain6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_pain6 ();
	QCPP_DONEG();
}
void ad_army_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painb1 ();
	QCPP_DONEG();
}
void ad_army_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painb2 ();
	QCPP_DONEG();
}
void ad_army_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painb3 ();
	QCPP_DONEG();
}
void ad_army_painb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painb4 ();
	QCPP_DONEG();
}
void ad_army_painb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painb5 ();
	QCPP_DONEG();
}
void ad_army_painb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painb6 ();
	QCPP_DONEG();
}
void ad_army_painb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painb7 ();
	QCPP_DONEG();
}
void ad_army_painb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painb8 ();
	QCPP_DONEG();
}
void ad_army_painb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painb9 ();
	QCPP_DONEG();
}
void ad_army_painb10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painb10 ();
	QCPP_DONEG();
}
void ad_army_painb11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painb11 ();
	QCPP_DONEG();
}
void ad_army_painb12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painb12 ();
	QCPP_DONEG();
}
void ad_army_painb13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painb13 ();
	QCPP_DONEG();
}
void ad_army_painb14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painb14 ();
	QCPP_DONEG();
}
void ad_army_painc1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painc1 ();
	QCPP_DONEG();
}
void ad_army_painc2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painc2 ();
	QCPP_DONEG();
}
void ad_army_painc3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painc3 ();
	QCPP_DONEG();
}
void ad_army_painc4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painc4 ();
	QCPP_DONEG();
}
void ad_army_painc5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painc5 ();
	QCPP_DONEG();
}
void ad_army_painc6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painc6 ();
	QCPP_DONEG();
}
void ad_army_painc7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painc7 ();
	QCPP_DONEG();
}
void ad_army_painc8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painc8 ();
	QCPP_DONEG();
}
void ad_army_painc9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painc9 ();
	QCPP_DONEG();
}
void ad_army_painc10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painc10 ();
	QCPP_DONEG();
}
void ad_army_painc11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painc11 ();
	QCPP_DONEG();
}
void ad_army_painc12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painc12 ();
	QCPP_DONEG();
}
void ad_army_painc13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_painc13 ();
	QCPP_DONEG();
}
void ad_army_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_army_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_die1 ();
	QCPP_DONEG();
}
void ad_army_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_die2 ();
	QCPP_DONEG();
}
void ad_army_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_die3 ();
	QCPP_DONEG();
}
void ad_army_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_die4 ();
	QCPP_DONEG();
}
void ad_army_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_die5 ();
	QCPP_DONEG();
}
void ad_army_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_die6 ();
	QCPP_DONEG();
}
void ad_army_die7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_die7 ();
	QCPP_DONEG();
}
void ad_army_die8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_die8 ();
	QCPP_DONEG();
}
void ad_army_die9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_die9 ();
	QCPP_DONEG();
}
void ad_army_die10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_die10 ();
	QCPP_DONEG();
}
void ad_army_cdie1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_cdie1 ();
	QCPP_DONEG();
}
void ad_army_cdie2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_cdie2 ();
	QCPP_DONEG();
}
void ad_army_cdie3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_cdie3 ();
	QCPP_DONEG();
}
void ad_army_cdie4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_cdie4 ();
	QCPP_DONEG();
}
void ad_army_cdie5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_cdie5 ();
	QCPP_DONEG();
}
void ad_army_cdie6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_cdie6 ();
	QCPP_DONEG();
}
void ad_army_cdie7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_cdie7 ();
	QCPP_DONEG();
}
void ad_army_cdie8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_cdie8 ();
	QCPP_DONEG();
}
void ad_army_cdie9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_cdie9 ();
	QCPP_DONEG();
}
void ad_army_cdie10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_cdie10 ();
	QCPP_DONEG();
}
void ad_army_cdie11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_cdie11 ();
	QCPP_DONEG();
}
void ad_army_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_army_die ();
	QCPP_DONEG();
}
void ad_monster_army ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_army ();
	QCPP_DONEG();
}
void ad_monster_army_rocket ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_army_rocket ();
	QCPP_DONEG();
}
void ad_monster_army_grenade ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_army_grenade ();
	QCPP_DONEG();
}
void ad_monster_army_plasma ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_army_plasma ();
	QCPP_DONEG();
}
} // namespace qct
