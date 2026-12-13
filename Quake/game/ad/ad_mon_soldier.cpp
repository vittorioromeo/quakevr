// ad_mon_soldier.cpp -- the game code of QuakeC's ad/ad_mon_soldier.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "projectile_speeds.h"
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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm enforcer_elim_pg_load_wav {68759}; // "enforcer/elim_pg_load.wav"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_gib_soldfoot1_mdl {68443}; // "progs/gib_soldfoot1.mdl"
constexpr game::StrImm progs_gib_soldfoot2_mdl {68444}; // "progs/gib_soldfoot2.mdl"
constexpr game::StrImm progs_h_soldier_mdl {58023}; // "progs/h_soldier.mdl"
constexpr game::StrImm progs_mon_soldier_mdl {68844}; // "progs/mon_soldier.mdl"
constexpr game::StrImm progs_w_soldiergun_mdl {68446}; // "progs/w_soldiergun.mdl"
constexpr game::StrImm soldier_death1_wav {55582}; // "soldier/death1.wav"
constexpr game::StrImm soldier_idle_wav {55583}; // "soldier/idle.wav"
constexpr game::StrImm soldier_pain1_wav {55584}; // "soldier/pain1.wav"
constexpr game::StrImm soldier_pain2_wav {55585}; // "soldier/pain2.wav"
constexpr game::StrImm soldier_rocket_fire_wav {68842}; // "soldier/rocket_fire.wav"
constexpr game::StrImm soldier_rocket_hit_wav {67655}; // "soldier/rocket_hit.wav"
constexpr game::StrImm soldier_rocket_load_wav {68843}; // "soldier/rocket_load.wav"
constexpr game::StrImm soldier_sattck1_wav {55586}; // "soldier/sattck1.wav"
constexpr game::StrImm soldier_sight1_wav {53652}; // "soldier/sight1.wav"
constexpr game::StrImm was_blown_up_by_a_rocketeer {68848}; // " was blown up by a Rocketeer\n"
constexpr game::StrImm was_fried_by_an_electrocutioner_nl {68850}; // " was fried by an Electrocutioner\n"
constexpr game::StrImm was_pineappled_by_a_grenader_nl {68849}; // " was pineappled by a Grenader\n"
constexpr game::StrImm was_shot_by_a_grunt_nl {56595}; // " was shot by a Grunt\n"
constexpr game::StrImm weapons_plasma_fire_wav {66913}; // "weapons/plasma_fire.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_mon_soldier.qc:42
void ad_army_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_stand1);
	// void() ad_army_stand1 =[ $stand1, ad_army_stand2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	game::self ().state (0.0f, G->ad_army_stand2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_soldier.qc:43
void ad_army_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_stand2);
	// void() ad_army_stand2 =[ $stand2, ad_army_stand3 ] {ad_ai_stand();};
	game::self ().state (1.0f, G->ad_army_stand3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_soldier.qc:44
void ad_army_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_stand3);
	// void() ad_army_stand3 =[ $stand3, ad_army_stand4 ] {ad_ai_stand();};
	game::self ().state (2.0f, G->ad_army_stand4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_soldier.qc:45
void ad_army_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_stand4);
	// void() ad_army_stand4 =[ $stand4, ad_army_stand5 ] {ad_ai_stand();};
	game::self ().state (3.0f, G->ad_army_stand5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_soldier.qc:46
void ad_army_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_stand5);
	// void() ad_army_stand5 =[ $stand5, ad_army_stand6 ] {ad_ai_stand();};
	game::self ().state (4.0f, G->ad_army_stand6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_soldier.qc:47
void ad_army_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_stand6);
	// void() ad_army_stand6 =[ $stand6, ad_army_stand7 ] {ad_ai_stand();};
	game::self ().state (5.0f, G->ad_army_stand7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_soldier.qc:48
void ad_army_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_stand7);
	// void() ad_army_stand7 =[ $stand7, ad_army_stand8 ] {ad_ai_stand();};
	game::self ().state (6.0f, G->ad_army_stand8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_soldier.qc:49
void ad_army_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_stand8);
	// void() ad_army_stand8 =[ $stand8, ad_army_stand1 ] {ad_ai_stand();};
	game::self ().state (7.0f, G->ad_army_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_soldier.qc:52
void ad_army_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk1);
	// void() ad_army_walk1 =[ $walk_1, ad_army_walk2 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(1);};
	game::self ().state (90.0f, G->ad_army_walk2);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (1.0f);
}

// ad/ad_mon_soldier.qc:53
void ad_army_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk2);
	// void() ad_army_walk2 =[ $walk_2, ad_army_walk3 ] {ad_monster_idle_sound();ad_ai_walk(1);};
	game::self ().state (91.0f, G->ad_army_walk3);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (1.0f);
}

// ad/ad_mon_soldier.qc:54
void ad_army_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk3);
	// void() ad_army_walk3 =[ $walk_3, ad_army_walk4 ] {ad_ai_walk(1);};
	game::self ().state (92.0f, G->ad_army_walk4);
	qc::ad_ai_walk (1.0f);
}

// ad/ad_mon_soldier.qc:55
void ad_army_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk4);
	// void() ad_army_walk4 =[ $walk_4, ad_army_walk5 ] {ad_ai_walk(1);};
	game::self ().state (93.0f, G->ad_army_walk5);
	qc::ad_ai_walk (1.0f);
}

// ad/ad_mon_soldier.qc:56
void ad_army_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk5);
	// void() ad_army_walk5 =[ $walk_5, ad_army_walk6 ] {ad_ai_walk(2);};
	game::self ().state (94.0f, G->ad_army_walk6);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_soldier.qc:57
void ad_army_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk6);
	// void() ad_army_walk6 =[ $walk_6, ad_army_walk7 ] {ad_ai_walk(3);};
	game::self ().state (95.0f, G->ad_army_walk7);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_soldier.qc:58
void ad_army_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk7);
	// void() ad_army_walk7 =[ $walk_7, ad_army_walk8 ] {ad_ai_walk(4);};
	game::self ().state (96.0f, G->ad_army_walk8);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_soldier.qc:59
void ad_army_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk8);
	// void() ad_army_walk8 =[ $walk_8, ad_army_walk9 ] {ad_ai_walk(4);};
	game::self ().state (97.0f, G->ad_army_walk9);
	qc::ad_ai_walk (4.0f);
}

// ad/ad_mon_soldier.qc:60
void ad_army_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk9);
	// void() ad_army_walk9 =[ $walk_9, ad_army_walk10 ] {ad_ai_walk(2);};
	game::self ().state (98.0f, G->ad_army_walk10);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_soldier.qc:61
void ad_army_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk10);
	// void() ad_army_walk10 =[ $walk_10, ad_army_walk11 ] {ad_ai_walk(2);};
	game::self ().state (99.0f, G->ad_army_walk11);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_soldier.qc:62
void ad_army_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk11);
	// void() ad_army_walk11 =[ $walk_11, ad_army_walk12 ] {ad_ai_walk(2);};
	game::self ().state (100.0f, G->ad_army_walk12);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_soldier.qc:63
void ad_army_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk12);
	// void() ad_army_walk12 =[ $walk_12, ad_army_walk13 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(1);};
	game::self ().state (101.0f, G->ad_army_walk13);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (1.0f);
}

// ad/ad_mon_soldier.qc:64
void ad_army_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk13);
	// void() ad_army_walk13 =[ $walk_13, ad_army_walk14 ] {ad_ai_walk(0);};
	game::self ().state (102.0f, G->ad_army_walk14);
	qc::ad_ai_walk (0.0f);
}

// ad/ad_mon_soldier.qc:65
void ad_army_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk14);
	// void() ad_army_walk14 =[ $walk_14, ad_army_walk15 ] {ad_ai_walk(1);};
	game::self ().state (103.0f, G->ad_army_walk15);
	qc::ad_ai_walk (1.0f);
}

// ad/ad_mon_soldier.qc:66
void ad_army_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk15);
	// void() ad_army_walk15 =[ $walk_15, ad_army_walk16 ] {ad_ai_walk(1);};
	game::self ().state (104.0f, G->ad_army_walk16);
	qc::ad_ai_walk (1.0f);
}

// ad/ad_mon_soldier.qc:67
void ad_army_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk16);
	// void() ad_army_walk16 =[ $walk_16, ad_army_walk17 ] {ad_ai_walk(1);};
	game::self ().state (105.0f, G->ad_army_walk17);
	qc::ad_ai_walk (1.0f);
}

// ad/ad_mon_soldier.qc:68
void ad_army_walk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk17);
	// void() ad_army_walk17 =[ $walk_17, ad_army_walk18 ] {ad_ai_walk(3);};
	game::self ().state (106.0f, G->ad_army_walk18);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_soldier.qc:69
void ad_army_walk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk18);
	// void() ad_army_walk18 =[ $walk_18, ad_army_walk19 ] {ad_ai_walk(3);};
	game::self ().state (107.0f, G->ad_army_walk19);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_soldier.qc:70
void ad_army_walk19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk19);
	// void() ad_army_walk19 =[ $walk_19, ad_army_walk20 ] {ad_ai_walk(3);};
	game::self ().state (108.0f, G->ad_army_walk20);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_soldier.qc:71
void ad_army_walk20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk20);
	// void() ad_army_walk20 =[ $walk_20, ad_army_walk21 ] {ad_ai_walk(3);};
	game::self ().state (109.0f, G->ad_army_walk21);
	qc::ad_ai_walk (3.0f);
}

// ad/ad_mon_soldier.qc:72
void ad_army_walk21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk21);
	// void() ad_army_walk21 =[ $walk_21, ad_army_walk22 ] {ad_ai_walk(2);};
	game::self ().state (110.0f, G->ad_army_walk22);
	qc::ad_ai_walk (2.0f);
}

// ad/ad_mon_soldier.qc:73
void ad_army_walk22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk22);
	// void() ad_army_walk22 =[ $walk_22, ad_army_walk23 ] {ad_ai_walk(1);};
	game::self ().state (111.0f, G->ad_army_walk23);
	qc::ad_ai_walk (1.0f);
}

// ad/ad_mon_soldier.qc:74
void ad_army_walk23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk23);
	// void() ad_army_walk23 =[ $walk_23, ad_army_walk24 ] {ad_ai_walk(1);};
	game::self ().state (112.0f, G->ad_army_walk24);
	qc::ad_ai_walk (1.0f);
}

// ad/ad_mon_soldier.qc:75
void ad_army_walk24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_walk24);
	// void() ad_army_walk24 =[ $walk_24, ad_army_walk1 ] {ad_ai_walk(1);};
	game::self ().state (113.0f, G->ad_army_walk1);
	qc::ad_ai_walk (1.0f);
}

// ad/ad_mon_soldier.qc:78
void ad_army_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_run1);
	// void() ad_army_run1 =[ $run1,  ad_army_run2 ] {ad_monster_idle_sound();ad_ai_run(11);};
	game::self ().state (73.0f, G->ad_army_run2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_run (11.0f);
}

// ad/ad_mon_soldier.qc:79
void ad_army_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_run2);
	// void() ad_army_run2 =[ $run2,  ad_army_run3 ] {ad_monster_footstep(ad_FALSE);ad_ai_run(15);};
	game::self ().state (74.0f, G->ad_army_run3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (15.0f);
}

// ad/ad_mon_soldier.qc:80
void ad_army_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_run3);
	// void() ad_army_run3 =[ $run3,  ad_army_run4 ] {ad_ai_run(10);};
	game::self ().state (75.0f, G->ad_army_run4);
	qc::ad_ai_run (10.0f);
}

// ad/ad_mon_soldier.qc:81
void ad_army_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_run4);
	// void() ad_army_run4 =[ $run4,  ad_army_run5 ] {ad_ai_run(10);};
	game::self ().state (76.0f, G->ad_army_run5);
	qc::ad_ai_run (10.0f);
}

// ad/ad_mon_soldier.qc:82
void ad_army_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_run5);
	// void() ad_army_run5 =[ $run5,  ad_army_run6 ] {ad_ai_run(8);};
	game::self ().state (77.0f, G->ad_army_run6);
	qc::ad_ai_run (8.0f);
}

// ad/ad_mon_soldier.qc:83
void ad_army_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_run6);
	// void() ad_army_run6 =[ $run6,  ad_army_run7 ] {ad_monster_footstep(ad_FALSE);ad_ai_run(15);};
	game::self ().state (78.0f, G->ad_army_run7);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (15.0f);
}

// ad/ad_mon_soldier.qc:84
void ad_army_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_run7);
	// void() ad_army_run7 =[ $run7,  ad_army_run8 ] {ad_ai_run(10);};
	game::self ().state (79.0f, G->ad_army_run8);
	qc::ad_ai_run (10.0f);
}

// ad/ad_mon_soldier.qc:85
void ad_army_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_run8);
	// void() ad_army_run8 =[ $run8,  ad_army_run1 ] {ad_ai_run(8);};
	game::self ().state (80.0f, G->ad_army_run1);
	qc::ad_ai_run (8.0f);
}

// ad/ad_mon_soldier.qc:88
void ad_army_runback1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_runback1);
	// void() ad_army_runback1 =[ $run8, ad_army_runback2 ] {ad_ai_backface(8);};
	game::self ().state (80.0f, G->ad_army_runback2);
	qc::ad_ai_backface (game::self (), 8.0f);
}

// ad/ad_mon_soldier.qc:89
void ad_army_runback2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_runback2);
	// void() ad_army_runback2 =[ $run7, ad_army_runback3 ] {ad_ai_backface(10);};
	game::self ().state (79.0f, G->ad_army_runback3);
	qc::ad_ai_backface (game::self (), 10.0f);
}

// ad/ad_mon_soldier.qc:90
void ad_army_runback3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_runback3);
	// void() ad_army_runback3 =[ $run6, ad_army_runback4 ] {ad_monster_footstep(ad_FALSE);ad_ai_backface(15);};
	self.state (78.0f, G->ad_army_runback4);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_backface (self, 15.0f);
}

// ad/ad_mon_soldier.qc:91
void ad_army_runback4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_runback4);
	// void() ad_army_runback4 =[ $run5, ad_army_runback5 ] {ad_ai_backface(8);};
	game::self ().state (77.0f, G->ad_army_runback5);
	qc::ad_ai_backface (game::self (), 8.0f);
}

// ad/ad_mon_soldier.qc:92
void ad_army_runback5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_runback5);
	// void() ad_army_runback5 =[ $run4, ad_army_runback6 ] {ad_ai_backface(10);};
	game::self ().state (76.0f, G->ad_army_runback6);
	qc::ad_ai_backface (game::self (), 10.0f);
}

// ad/ad_mon_soldier.qc:93
void ad_army_runback6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_runback6);
	// void() ad_army_runback6 =[ $run3, ad_army_runback7 ] {ad_ai_backface(10);};
	game::self ().state (75.0f, G->ad_army_runback7);
	qc::ad_ai_backface (game::self (), 10.0f);
}

// ad/ad_mon_soldier.qc:94
void ad_army_runback7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_runback7);
	// void() ad_army_runback7 =[ $run2, ad_army_runback8 ] {ad_monster_footstep(ad_FALSE);ad_ai_backface(15);};
	self.state (74.0f, G->ad_army_runback8);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_backface (self, 15.0f);
}

// ad/ad_mon_soldier.qc:95
void ad_army_runback8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_runback8);
	// void() ad_army_runback8 =[ $run1, ad_army_run1 ] {ad_ai_backface(11);};
	game::self ().state (73.0f, G->ad_army_run1);
	qc::ad_ai_backface (game::self (), 11.0f);
}

// ad/ad_mon_soldier.qc:99
void ad_army_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_fire);
	float t0;
	// if (VR_AimCone_Wait(ad_army_fire, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (game::self (), G->ad_army_fire, G->TRUE_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (!self.enemy) return;
	if (!E (G->self)->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// ad_ai_face();
	qc::ad_ai_face (game::self ());
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E (G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "soldier/sattck1.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::soldier_sattck1_wav, 1.0f, G->TRUE_);
	// if (ad_query_configflag(ad_SVR_SHOTGPROJ))
	t0 = qc::ad_query_configflag (G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f;
	if (QI (t0))
	{
		// ad_FireBullets (ad_QUANTITY_GRUNT, ad_SPREAD_GRUNT);
		qc::ad_FireBullets (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->ad_SPREAD_GRUNT);
		// };
		return;
	}
	// ad_Launch_Shells(ad_QUANTITY_GRUNT, ad_SPREAD_GRUNT, ad_CT_PROJ_SG);
	qc::ad_Launch_Shells (game::self (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->ad_SPREAD_GRUNT, G->ad_CT_PROJ_SG);
	// ad_Launch_ShellCasing(1);
	qc::ad_Launch_ShellCasing (game::self (), 1.0f);
	// };
}

// ad/ad_mon_soldier.qc:119
void ad_army_atk1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_atk1);
	// void() ad_army_atk1 =[ $shoot1, ad_army_atk2 ] {ad_ai_face();};
	self.state (81.0f, G->ad_army_atk2);
	qc::ad_ai_face (self);
}

// ad/ad_mon_soldier.qc:120
void ad_army_atk2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_atk2);
	// void() ad_army_atk2 =[ $shoot2, ad_army_atk3 ] {ad_ai_face();};
	self.state (82.0f, G->ad_army_atk3);
	qc::ad_ai_face (self);
}

// ad/ad_mon_soldier.qc:121
void ad_army_atk3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_atk3);
	// void() ad_army_atk3 =[ $shoot3, ad_army_atk4 ] {ad_ai_face();};
	self.state (83.0f, G->ad_army_atk4);
	qc::ad_ai_face (self);
}

// ad/ad_mon_soldier.qc:122
void ad_army_atk4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_atk4);
	// void() ad_army_atk4 =[ $shoot4, ad_army_atk5 ] {ad_ai_face();};
	self.state (84.0f, G->ad_army_atk5);
	qc::ad_ai_face (self);
}

// ad/ad_mon_soldier.qc:123
void ad_army_atk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_atk5);
	// void() ad_army_atk5 =[ $shoot5, ad_army_atk6 ] {ad_ai_face();ad_army_fire();};
	game::self ().state (85.0f, G->ad_army_atk6);
	qc::ad_ai_face (game::self ());
	qc::ad_army_fire ();
}

// ad/ad_mon_soldier.qc:124
void ad_army_atk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_atk6);
	// void() ad_army_atk6 =[ $shoot6, ad_army_atk7 ] {};
	game::self ().state (86.0f, G->ad_army_atk7);
}

// ad/ad_mon_soldier.qc:125
void ad_army_atk7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_atk7);
	// void() ad_army_atk7 =[ $shoot7, ad_army_atk8 ] {ad_ai_face();ad_SUB_CheckRefire (ad_army_atk1);};
	self.state (87.0f, G->ad_army_atk8);
	qc::ad_ai_face (self);
	qc::ad_SUB_CheckRefire (self, G->ad_army_atk1);
}

// ad/ad_mon_soldier.qc:126
void ad_army_atk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_atk8);
	// void() ad_army_atk8 =[ $shoot8, ad_army_atk9 ] {};
	game::self ().state (88.0f, G->ad_army_atk9);
}

// ad/ad_mon_soldier.qc:127
void ad_army_atk9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_atk9);
	// void() ad_army_atk9 =[ $shoot9, ad_army_run1 ] {ad_ai_face();};
	self.state (89.0f, G->ad_army_run1);
	qc::ad_ai_face (self);
}

// ad/ad_mon_soldier.qc:131
void ad_army_fire_rocket (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_fire_rocket);
	float t0;
	glm::vec3 ad_org, ad_dir, v0;
	// if (VR_AimCone_Wait(ad_army_fire_rocket, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_army_fire_rocket, G->TRUE_) != 0.0f;
	if (QI (t0))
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
	qc::sound (self, G->TRUE_, qstr::soldier_rocket_fire_wav, 1.0f, G->TRUE_);
	// weaponfired(self, QVR_FIRED_ROCKET); // AD support: its tube's flash, smoke and backblast (vr_weaponfx.cpp, vr_gunfx.cpp)
	bi::weaponfired (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_attack_speed = ad_SPEED_ARMYROCKPROJ + (ad_skill * ad_SPEED_ARMYROCKPROJSKILL);
	self.set (&qfields::ad_attack_speed, G->ad_SPEED_ARMYROCKPROJ + (G->ad_skill * G->VR_PROP_BREAK_HEALTH_));
	// ad_ai_trackenemy();
	qc::ad_ai_trackenemy (self);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// ad_dir = normalize(self.ad_attack_track - ad_org);
	ad_dir = qbi::normalize (self->ad_attack_track - ad_org);
	// ad_Launch_Missile (ad_org, ad_dir, '0 0 0', ad_CT_PROJ_ARMY, self.ad_attack_speed);
	qc::ad_Launch_Missile (self, ad_org, ad_dir, glm::vec3 (0.0f, 0.0f, 0.0f), G->ad_CT_PROJ_ARMY, self->ad_attack_speed);
	// };
}

// ad/ad_mon_soldier.qc:158
void ad_army_rocket_atk1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_rocket_atk1);
	glm::vec3 v0;
	// void() ad_army_rocket_atk1 =[ $load2, ad_army_rocket_atk2 ] {ad_ai_face();
	self.state (30.0f, G->ad_army_rocket_atk2);
	qc::ad_ai_face (self);
	// self.ad_pain_finished = time + 1;
	self.set (&qfields::ad_pain_finished, G->time + 1.0f);
	// self.ad_attack_track = self.enemy.origin;
	v0 = E (self->enemy)->origin;
	self.set (&qfields::ad_attack_track, v0);
	// sound (self, ad_CHAN_WEAPON, "soldier/rocket_load.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::soldier_rocket_load_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_soldier.qc:163
void ad_army_rocket_atk2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_rocket_atk2);
	// void() ad_army_rocket_atk2 =[ $load3, ad_army_rocket_atk3 ] {ad_ai_trackenemy();};
	self.state (31.0f, G->ad_army_rocket_atk3);
	qc::ad_ai_trackenemy (self);
}

// ad/ad_mon_soldier.qc:164
void ad_army_rocket_atk3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_rocket_atk3);
	// void() ad_army_rocket_atk3 =[ $load4, ad_army_rocket_atk4 ] {ad_ai_trackenemy();};
	self.state (32.0f, G->ad_army_rocket_atk4);
	qc::ad_ai_trackenemy (self);
}

// ad/ad_mon_soldier.qc:165
void ad_army_rocket_atk4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_rocket_atk4);
	// void() ad_army_rocket_atk4 =[ $load5, ad_army_rocket_atk5 ] {ad_ai_trackenemy();};
	self.state (33.0f, G->ad_army_rocket_atk5);
	qc::ad_ai_trackenemy (self);
}

// ad/ad_mon_soldier.qc:166
void ad_army_rocket_atk5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_rocket_atk5);
	// void() ad_army_rocket_atk5 =[ $load6, ad_army_rocket_atk6 ] {ad_ai_trackenemy();};
	self.state (34.0f, G->ad_army_rocket_atk6);
	qc::ad_ai_trackenemy (self);
}

// ad/ad_mon_soldier.qc:167
void ad_army_rocket_atk6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_rocket_atk6);
	// void() ad_army_rocket_atk6 =[ $load7, ad_army_rocket_atk7 ] {ad_ai_trackenemy();};
	self.state (35.0f, G->ad_army_rocket_atk7);
	qc::ad_ai_trackenemy (self);
}

// ad/ad_mon_soldier.qc:168
void ad_army_rocket_atk7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_rocket_atk7);
	// void() ad_army_rocket_atk7 =[ $load8, ad_army_rocket_atk8 ] {ad_ai_trackenemy();};
	self.state (36.0f, G->ad_army_rocket_atk8);
	qc::ad_ai_trackenemy (self);
}

// ad/ad_mon_soldier.qc:169
void ad_army_rocket_atk8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_rocket_atk8);
	// void() ad_army_rocket_atk8 =[ $load9, ad_army_rocket_atk9 ] {ad_ai_trackenemy();};
	self.state (37.0f, G->ad_army_rocket_atk9);
	qc::ad_ai_trackenemy (self);
}

// ad/ad_mon_soldier.qc:170
void ad_army_rocket_atk9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_rocket_atk9);
	// void() ad_army_rocket_atk9 =[ $shoot6, ad_army_rocket_atk10 ] {ad_army_fire_rocket();};
	self.state (86.0f, G->ad_army_rocket_atk10);
	qc::ad_army_fire_rocket (self);
}

// ad/ad_mon_soldier.qc:171
void ad_army_rocket_atk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_rocket_atk10);
	// void() ad_army_rocket_atk10 =[ $shoot7, ad_army_rocket_atk11 ] {};
	game::self ().state (87.0f, G->ad_army_rocket_atk11);
}

// ad/ad_mon_soldier.qc:172
void ad_army_rocket_atk11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_rocket_atk11);
	// void() ad_army_rocket_atk11 =[ $shoot8, ad_army_rocket_atk12 ] {ad_SUB_CheckRefire (ad_army_rocket_atk1);};
	self.state (88.0f, G->ad_army_rocket_atk12);
	qc::ad_SUB_CheckRefire (self, G->ad_army_rocket_atk1);
}

// ad/ad_mon_soldier.qc:173
void ad_army_rocket_atk12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_rocket_atk12);
	// void() ad_army_rocket_atk12 =[ $shoot9, ad_army_run1 ] {ad_ai_face();};
	self.state (89.0f, G->ad_army_run1);
	qc::ad_ai_face (self);
}

// ad/ad_mon_soldier.qc:176
void ad_army_grenade_atk1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_grenade_atk1);
	// void() ad_army_grenade_atk1 =[ $shoot1, ad_army_grenade_atk2 ] {ad_ai_face();
	self.state (81.0f, G->ad_army_grenade_atk2);
	qc::ad_ai_face (self);
	// self.ad_pain_finished = time + 1;
	self.set (&qfields::ad_pain_finished, G->time + 1.0f);
	// if (self.enemy.ad_bouncegrenade) ad_army_atk1();
	if (E (self->enemy)->ad_bouncegrenade != 0.0f)
	{
		qc::ad_army_atk1 (self);
	}
	// };
}

// ad/ad_mon_soldier.qc:181
void ad_army_grenade_atk2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_grenade_atk2);
	// void() ad_army_grenade_atk2 =[ $shoot2, ad_army_grenade_atk3 ] {ad_ai_face();
	self.state (82.0f, G->ad_army_grenade_atk3);
	qc::ad_ai_face (self);
	// ad_MonsterGrenadeSound(); self.ad_attack_speed = ad_MonsterGrenadeSpeed();
	qc::ad_MonsterGrenadeSound (self);
	self.set (&qfields::ad_attack_speed, qc::ad_MonsterGrenadeSpeed ());
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, self.ad_attack_speed);};
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, G->IID_LAVA_NAILGUN_, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_soldier.qc:184
void ad_army_grenade_atk3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_grenade_atk3);
	// void() ad_army_grenade_atk3 =[ $shoot3, ad_army_grenade_atk4 ] {ad_ai_face();
	self.state (83.0f, G->ad_army_grenade_atk4);
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed);};
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_soldier.qc:186
void ad_army_grenade_atk4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_grenade_atk4);
	// void() ad_army_grenade_atk4 =[ $shoot4, ad_army_grenade_atk5 ] {ad_ai_face();
	self.state (84.0f, G->ad_army_grenade_atk5);
	qc::ad_ai_face (self);
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed);};
	self.set (&qfields::ad_attack_elev,
	          qc::ad_SUB_Elevation (self, self->ad_attack_elev, self->origin, E (self->enemy)->origin, self->ad_attack_speed));
}

// ad/ad_mon_soldier.qc:188
void ad_army_grenade_atk5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_grenade_atk5);
	float t0;
	glm::vec3 v0;
	// void() ad_army_grenade_atk5 =[ $shoot5, ad_army_grenade_atk6 ] {
	self.state (85.0f, G->ad_army_grenade_atk6);
	// if (VR_AimCone_Wait(ad_army_grenade_atk5, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_army_grenade_atk5, G->VR_ATT_DAGGER_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// ad_ai_face();
	qc::ad_ai_face (self);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// self.pos1 = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	v0 = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	self.set (&qfields::pos1, v0);
	// ad_MonsterFireGrenade(self.pos1, self.enemy.origin);
	qc::ad_MonsterFireGrenade (self, self->pos1, E (self->enemy)->origin);
	// };
}

// ad/ad_mon_soldier.qc:195
void ad_army_grenade_atk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_grenade_atk6);
	// void() ad_army_grenade_atk6 =[ $shoot6, ad_army_grenade_atk7 ] {};
	game::self ().state (86.0f, G->ad_army_grenade_atk7);
}

// ad/ad_mon_soldier.qc:196
void ad_army_grenade_atk7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_grenade_atk7);
	// void() ad_army_grenade_atk7 =[ $shoot7, ad_army_grenade_atk8 ] {ad_ai_face();};
	self.state (87.0f, G->ad_army_grenade_atk8);
	qc::ad_ai_face (self);
}

// ad/ad_mon_soldier.qc:197
void ad_army_grenade_atk8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_grenade_atk8);
	// void() ad_army_grenade_atk8 =[ $shoot8, ad_army_grenade_atk9 ] {ad_SUB_CheckRefire (ad_army_grenade_atk1);};
	self.state (88.0f, G->ad_army_grenade_atk9);
	qc::ad_SUB_CheckRefire (self, G->ad_army_grenade_atk1);
}

// ad/ad_mon_soldier.qc:198
void ad_army_grenade_atk9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_grenade_atk9);
	// void() ad_army_grenade_atk9 =[ $shoot9, ad_army_run1 ] {ad_ai_face();};
	self.state (89.0f, G->ad_army_run1);
	qc::ad_ai_face (self);
}

// ad/ad_mon_soldier.qc:202
void ad_army_plasma_fire (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_plasma_fire);
	float t0;
	glm::vec3 ad_org, ad_vec, v0;
	// if (VR_AimCone_Wait(ad_army_plasma_fire, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->ad_army_plasma_fire, G->TRUE_) != 0.0f;
	if (QI (t0))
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
	qc::sound (self, G->TRUE_, qstr::weapons_plasma_fire_wav, 1.0f, G->TRUE_);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector (self->ad_attack_offset);
	// ad_vec = normalize(self.enemy.origin - self.origin);
	ad_vec = qbi::normalize (E (self->enemy)->origin - self->origin);
	// ad_launch_plasma(ad_org, ad_vec, ad_CT_MONARMYPLASMA, ad_SPEED_PLASMA);
	qc::ad_launch_plasma (self, ad_org, ad_vec, G->ad_CT_MONARMYPLASMA, projectile::rifleSpeed);
	// };
}

// ad/ad_mon_soldier.qc:221
void ad_army_plasma_atk1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_plasma_atk1);
	// void() ad_army_plasma_atk1 =[ $shoot1, ad_army_plasma_atk2 ] {ad_ai_face();
	self.state (81.0f, G->ad_army_plasma_atk2);
	qc::ad_ai_face (self);
	// self.ad_pain_finished = time + 1;
	self.set (&qfields::ad_pain_finished, G->time + 1.0f);
	// sound (self, ad_CHAN_WEAPON, "enforcer/elim_pg_load.wav", 1, ad_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::enforcer_elim_pg_load_wav, 1.0f, G->TRUE_);
	// };
}

// ad/ad_mon_soldier.qc:225
void ad_army_plasma_atk2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_plasma_atk2);
	// void() ad_army_plasma_atk2 =[ $shoot2, ad_army_plasma_atk3 ] {ad_ai_face();};
	self.state (82.0f, G->ad_army_plasma_atk3);
	qc::ad_ai_face (self);
}

// ad/ad_mon_soldier.qc:226
void ad_army_plasma_atk3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_plasma_atk3);
	// void() ad_army_plasma_atk3 =[ $shoot3, ad_army_plasma_atk4 ] {ad_ai_face();};
	self.state (83.0f, G->ad_army_plasma_atk4);
	qc::ad_ai_face (self);
}

// ad/ad_mon_soldier.qc:227
void ad_army_plasma_atk4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_plasma_atk4);
	// void() ad_army_plasma_atk4 =[ $shoot4, ad_army_plasma_atk5 ] {ad_ai_face();};
	self.state (84.0f, G->ad_army_plasma_atk5);
	qc::ad_ai_face (self);
}

// ad/ad_mon_soldier.qc:228
void ad_army_plasma_atk5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_plasma_atk5);
	// void() ad_army_plasma_atk5 =[ $shoot5, ad_army_plasma_atk6 ] {ad_ai_face();ad_army_plasma_fire();};
	self.state (85.0f, G->ad_army_plasma_atk6);
	qc::ad_ai_face (self);
	qc::ad_army_plasma_fire (self);
}

// ad/ad_mon_soldier.qc:229
void ad_army_plasma_atk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_plasma_atk6);
	// void() ad_army_plasma_atk6 =[ $shoot6, ad_army_plasma_atk7 ] {};
	game::self ().state (86.0f, G->ad_army_plasma_atk7);
}

// ad/ad_mon_soldier.qc:230
void ad_army_plasma_atk7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_plasma_atk7);
	// void() ad_army_plasma_atk7 =[ $shoot7, ad_army_plasma_atk8 ] {ad_ai_face();};
	self.state (87.0f, G->ad_army_plasma_atk8);
	qc::ad_ai_face (self);
}

// ad/ad_mon_soldier.qc:231
void ad_army_plasma_atk8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_plasma_atk8);
	// void() ad_army_plasma_atk8 =[ $shoot8, ad_army_plasma_atk9 ] {ad_SUB_CheckRefire (ad_army_plasma_atk1);};
	self.state (88.0f, G->ad_army_plasma_atk9);
	qc::ad_SUB_CheckRefire (self, G->ad_army_plasma_atk1);
}

// ad/ad_mon_soldier.qc:232
void ad_army_plasma_atk9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_plasma_atk9);
	// void() ad_army_plasma_atk9 =[ $shoot9, ad_army_run1 ] {ad_ai_face();};
	self.state (89.0f, G->ad_army_run1);
	qc::ad_ai_face (self);
}

// ad/ad_mon_soldier.qc:235
void ad_army_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_pain1);
	// void() ad_army_pain1 =[ $pain1,  ad_army_pain2 ] {};
	game::self ().state (40.0f, G->ad_army_pain2);
}

// ad/ad_mon_soldier.qc:236
void ad_army_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_pain2);
	// void() ad_army_pain2 =[ $pain2,  ad_army_pain3 ] {};
	game::self ().state (41.0f, G->ad_army_pain3);
}

// ad/ad_mon_soldier.qc:237
void ad_army_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_pain3);
	// void() ad_army_pain3 =[ $pain3,  ad_army_pain4 ] {};
	game::self ().state (42.0f, G->ad_army_pain4);
}

// ad/ad_mon_soldier.qc:238
void ad_army_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_pain4);
	// void() ad_army_pain4 =[ $pain4,  ad_army_pain5 ] {};
	game::self ().state (43.0f, G->ad_army_pain5);
}

// ad/ad_mon_soldier.qc:239
void ad_army_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_pain5);
	// void() ad_army_pain5 =[ $pain5,  ad_army_pain6 ] {};
	game::self ().state (44.0f, G->ad_army_pain6);
}

// ad/ad_mon_soldier.qc:240
void ad_army_pain6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_pain6);
	// void() ad_army_pain6 =[ $pain6,  ad_army_run1 ] {ad_ai_pain(1);};
	game::self ().state (45.0f, G->ad_army_run1);
	qc::ad_ai_pain (game::self (), 1.0f);
}

// ad/ad_mon_soldier.qc:243
void ad_army_painb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painb1);
	// void() ad_army_painb1 =[ $painb1, ad_army_painb2 ] {};
	game::self ().state (46.0f, G->ad_army_painb2);
}

// ad/ad_mon_soldier.qc:244
void ad_army_painb2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painb2);
	// void() ad_army_painb2 =[ $painb2, ad_army_painb3 ] {ad_ai_painforward(13);};
	self.state (47.0f, G->ad_army_painb3);
	qc::ad_ai_painforward (self, 13.0f);
}

// ad/ad_mon_soldier.qc:245
void ad_army_painb3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painb3);
	// void() ad_army_painb3 =[ $painb3, ad_army_painb4 ] {ad_ai_painforward(9);};
	self.state (48.0f, G->ad_army_painb4);
	qc::ad_ai_painforward (self, 9.0f);
}

// ad/ad_mon_soldier.qc:246
void ad_army_painb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painb4);
	// void() ad_army_painb4 =[ $painb4, ad_army_painb5 ] {};
	game::self ().state (49.0f, G->ad_army_painb5);
}

// ad/ad_mon_soldier.qc:247
void ad_army_painb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painb5);
	// void() ad_army_painb5 =[ $painb5, ad_army_painb6 ] {};
	game::self ().state (50.0f, G->ad_army_painb6);
}

// ad/ad_mon_soldier.qc:248
void ad_army_painb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painb6);
	// void() ad_army_painb6 =[ $painb6, ad_army_painb7 ] {};
	game::self ().state (51.0f, G->ad_army_painb7);
}

// ad/ad_mon_soldier.qc:249
void ad_army_painb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painb7);
	// void() ad_army_painb7 =[ $painb7, ad_army_painb8 ] {};
	game::self ().state (52.0f, G->ad_army_painb8);
}

// ad/ad_mon_soldier.qc:250
void ad_army_painb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painb8);
	// void() ad_army_painb8 =[ $painb8, ad_army_painb9 ] {};
	game::self ().state (53.0f, G->ad_army_painb9);
}

// ad/ad_mon_soldier.qc:251
void ad_army_painb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painb9);
	// void() ad_army_painb9 =[ $painb9, ad_army_painb10] {};
	game::self ().state (54.0f, G->ad_army_painb10);
}

// ad/ad_mon_soldier.qc:252
void ad_army_painb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painb10);
	// void() ad_army_painb10=[ $painb10, ad_army_painb11] {};
	game::self ().state (55.0f, G->ad_army_painb11);
}

// ad/ad_mon_soldier.qc:253
void ad_army_painb11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painb11);
	// void() ad_army_painb11=[ $painb11, ad_army_painb12] {ad_monster_footstep(ad_FALSE);};
	self.state (56.0f, G->ad_army_painb12);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_soldier.qc:254
void ad_army_painb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painb12);
	// void() ad_army_painb12=[ $painb12, ad_army_painb13] {ad_ai_pain(2);};
	game::self ().state (57.0f, G->ad_army_painb13);
	qc::ad_ai_pain (game::self (), 2.0f);
}

// ad/ad_mon_soldier.qc:255
void ad_army_painb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painb13);
	// void() ad_army_painb13=[ $painb13, ad_army_painb14] {};
	game::self ().state (58.0f, G->ad_army_painb14);
}

// ad/ad_mon_soldier.qc:256
void ad_army_painb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painb14);
	// void() ad_army_painb14=[ $painb14, ad_army_run1 ] {};
	game::self ().state (59.0f, G->ad_army_run1);
}

// ad/ad_mon_soldier.qc:259
void ad_army_painc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painc1);
	// void() ad_army_painc1 =[ $painc1, ad_army_painc2 ] {};
	game::self ().state (60.0f, G->ad_army_painc2);
}

// ad/ad_mon_soldier.qc:260
void ad_army_painc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painc2);
	// void() ad_army_painc2 =[ $painc2, ad_army_painc3 ] {ad_ai_pain(1);};
	game::self ().state (61.0f, G->ad_army_painc3);
	qc::ad_ai_pain (game::self (), 1.0f);
}

// ad/ad_mon_soldier.qc:261
void ad_army_painc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painc3);
	// void() ad_army_painc3 =[ $painc3, ad_army_painc4 ] {};
	game::self ().state (62.0f, G->ad_army_painc4);
}

// ad/ad_mon_soldier.qc:262
void ad_army_painc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painc4);
	// void() ad_army_painc4 =[ $painc4, ad_army_painc5 ] {};
	game::self ().state (63.0f, G->ad_army_painc5);
}

// ad/ad_mon_soldier.qc:263
void ad_army_painc5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painc5);
	// void() ad_army_painc5 =[ $painc5, ad_army_painc6 ] {ad_ai_painforward(1);};
	self.state (64.0f, G->ad_army_painc6);
	qc::ad_ai_painforward (self, 1.0f);
}

// ad/ad_mon_soldier.qc:264
void ad_army_painc6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painc6);
	// void() ad_army_painc6 =[ $painc6, ad_army_painc7 ] {ad_ai_painforward(1);};
	self.state (65.0f, G->ad_army_painc7);
	qc::ad_ai_painforward (self, 1.0f);
}

// ad/ad_mon_soldier.qc:265
void ad_army_painc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painc7);
	// void() ad_army_painc7 =[ $painc7, ad_army_painc8 ] {};
	game::self ().state (66.0f, G->ad_army_painc8);
}

// ad/ad_mon_soldier.qc:266
void ad_army_painc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painc8);
	// void() ad_army_painc8 =[ $painc8, ad_army_painc9 ] {ad_ai_pain(1);};
	game::self ().state (67.0f, G->ad_army_painc9);
	qc::ad_ai_pain (game::self (), 1.0f);
}

// ad/ad_mon_soldier.qc:267
void ad_army_painc9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painc9);
	// void() ad_army_painc9 =[ $painc9, ad_army_painc10] {ad_monster_footstep(ad_FALSE); ad_ai_painforward(4);};
	self.state (68.0f, G->ad_army_painc10);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_painforward (self, 4.0f);
}

// ad/ad_mon_soldier.qc:268
void ad_army_painc10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painc10);
	// void() ad_army_painc10=[ $painc10, ad_army_painc11] {ad_ai_painforward(3);};
	self.state (69.0f, G->ad_army_painc11);
	qc::ad_ai_painforward (self, 3.0f);
}

// ad/ad_mon_soldier.qc:269
void ad_army_painc11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painc11);
	// void() ad_army_painc11=[ $painc11, ad_army_painc12] {ad_ai_painforward(6);};
	self.state (70.0f, G->ad_army_painc12);
	qc::ad_ai_painforward (self, 6.0f);
}

// ad/ad_mon_soldier.qc:270
void ad_army_painc12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painc12);
	// void() ad_army_painc12=[ $painc12, ad_army_painc13] {ad_ai_painforward(8);};
	self.state (71.0f, G->ad_army_painc13);
	qc::ad_ai_painforward (self, 8.0f);
}

// ad/ad_mon_soldier.qc:271
void ad_army_painc13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_painc13);
	// void() ad_army_painc13=[ $painc13, ad_army_run1] {};
	game::self ().state (72.0f, G->ad_army_run1);
}

// ad/ad_mon_soldier.qc:275
void ad_army_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_pain);
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// if (self.ad_pain_check == 1) {
		if (self->ad_pain_check == 1.0f)
		{
			// self.lip = random();
			self.set (&qfields::lip, qbi::random ());
			// if (self.lip < 0.2) {
			if (self->lip < 0.200000003f)
			{
				// self.ad_pain_finished = time + 0.6;
				self.set (&qfields::ad_pain_finished, G->time + 0.600000024f);
				// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
				qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
				// ad_army_pain1();
				qc::ad_army_pain1 ();
				// else if (self.lip < 0.6) {
				return;
			}
			if (self->lip < 0.600000024f)
			{
				// self.ad_pain_finished = time + 1.1;
				self.set (&qfields::ad_pain_finished, G->time + 1.10000002f);
				// sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
				qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound2, 1.0f, G->TRUE_);
				// ad_army_painb1();
				qc::ad_army_painb1 ();
				// else {
				return;
			}
			// self.ad_pain_finished = time + 1.1;
			self.set (&qfields::ad_pain_finished, G->time + 1.10000002f);
			// sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
			qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound2, 1.0f, G->TRUE_);
			// ad_army_painc1();
			qc::ad_army_painc1 ();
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
			t0 = qbi::random () < 0.5f;
			if (QI (t0))
			{
				qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
				// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
			}
			else
			{
				qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound2, 1.0f, G->TRUE_);
				// if (random() < 0.5) ad_army_painb1();
			}
			t0 = qbi::random () < 0.5f;
			if (QI (t0))
			{
				qc::ad_army_painb1 ();
				// };
				return;
			}
			// else ad_army_painc1();
			qc::ad_army_painc1 ();
		}
		// };
	}
}

// ad/ad_mon_soldier.qc:315
void ad_army_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_die1);
	// void() ad_army_die1 =[ $death1, ad_army_die2 ] {};
	game::self ().state (8.0f, G->ad_army_die2);
}

// ad/ad_mon_soldier.qc:316
void ad_army_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_die2);
	// void() ad_army_die2 =[ $death2, ad_army_die3 ] {ad_monster_check_gib();};
	game::self ().state (9.0f, G->ad_army_die3);
	qc::ad_monster_check_gib ();
}

// ad/ad_mon_soldier.qc:317
void ad_army_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_die3);
	// void() ad_army_die3 =[ $death3, ad_army_die4 ] {ad_monster_check_gib();
	game::self ().state (10.0f, G->ad_army_die4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();};
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
}

// ad/ad_mon_soldier.qc:319
void ad_army_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_die4);
	// void() ad_army_die4 =[ $death4, ad_army_die5 ] {};
	game::self ().state (11.0f, G->ad_army_die5);
}

// ad/ad_mon_soldier.qc:320
void ad_army_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_die5);
	// void() ad_army_die5 =[ $death5, ad_army_die6 ] {};
	game::self ().state (12.0f, G->ad_army_die6);
}

// ad/ad_mon_soldier.qc:321
void ad_army_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_die6);
	// void() ad_army_die6 =[ $death6, ad_army_die7 ] {};
	game::self ().state (13.0f, G->ad_army_die7);
}

// ad/ad_mon_soldier.qc:322
void ad_army_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_die7);
	// void() ad_army_die7 =[ $death7, ad_army_die8 ] {};
	game::self ().state (14.0f, G->ad_army_die8);
}

// ad/ad_mon_soldier.qc:323
void ad_army_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_die8);
	// void() ad_army_die8 =[ $death8, ad_army_die9 ] {};
	game::self ().state (15.0f, G->ad_army_die9);
}

// ad/ad_mon_soldier.qc:324
void ad_army_die9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_die9);
	// void() ad_army_die9 =[ $death9, ad_army_die10 ] {ad_monster_death_postcheck();};
	self.state (16.0f, G->ad_army_die10);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_soldier.qc:325
void ad_army_die10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_die10);
	// void() ad_army_die10 =[ $death10, ad_army_die10 ] {ad_monster_deadbody_check();};
	self.state (17.0f, G->ad_army_die10);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_soldier.qc:328
void ad_army_cdie1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_cdie1);
	// void() ad_army_cdie1 =[ $deathc1, ad_army_cdie2 ] {};
	game::self ().state (18.0f, G->ad_army_cdie2);
}

// ad/ad_mon_soldier.qc:329
void ad_army_cdie2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_cdie2);
	// void() ad_army_cdie2 =[ $deathc2, ad_army_cdie3 ] {ad_monster_check_gib();ad_ai_back(5);};
	game::self ().state (19.0f, G->ad_army_cdie3);
	qc::ad_monster_check_gib ();
	qc::ad_ai_back (game::self (), 5.0f);
}

// ad/ad_mon_soldier.qc:330
void ad_army_cdie3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_cdie3);
	// void() ad_army_cdie3 =[ $deathc3, ad_army_cdie4 ] {ad_monster_check_gib();
	game::self ().state (20.0f, G->ad_army_cdie4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack(); ad_ai_back(4);};
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI (E (G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack ();
	}
	qc::ad_ai_back (game::self (), 4.0f);
}

// ad/ad_mon_soldier.qc:332
void ad_army_cdie4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_cdie4);
	// void() ad_army_cdie4 =[ $deathc4, ad_army_cdie5 ] {ad_ai_back(13);};
	self.state (21.0f, G->ad_army_cdie5);
	qc::ad_ai_back (self, 13.0f);
}

// ad/ad_mon_soldier.qc:333
void ad_army_cdie5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_cdie5);
	// void() ad_army_cdie5 =[ $deathc5, ad_army_cdie6 ] {ad_ai_back(3);};
	self.state (22.0f, G->ad_army_cdie6);
	qc::ad_ai_back (self, 3.0f);
}

// ad/ad_mon_soldier.qc:334
void ad_army_cdie6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_cdie6);
	// void() ad_army_cdie6 =[ $deathc6, ad_army_cdie7 ] {ad_ai_back(4);};
	self.state (23.0f, G->ad_army_cdie7);
	qc::ad_ai_back (self, 4.0f);
}

// ad/ad_mon_soldier.qc:335
void ad_army_cdie7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_cdie7);
	// void() ad_army_cdie7 =[ $deathc7, ad_army_cdie8 ] {};
	game::self ().state (24.0f, G->ad_army_cdie8);
}

// ad/ad_mon_soldier.qc:336
void ad_army_cdie8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_cdie8);
	// void() ad_army_cdie8 =[ $deathc8, ad_army_cdie9 ] {};
	game::self ().state (25.0f, G->ad_army_cdie9);
}

// ad/ad_mon_soldier.qc:337
void ad_army_cdie9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_cdie9);
	// void() ad_army_cdie9 =[ $deathc9, ad_army_cdie10 ] {};
	game::self ().state (26.0f, G->ad_army_cdie10);
}

// ad/ad_mon_soldier.qc:338
void ad_army_cdie10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_cdie10);
	// void() ad_army_cdie10 =[ $deathc10, ad_army_cdie11 ] {ad_monster_death_postcheck();};
	self.state (27.0f, G->ad_army_cdie11);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_soldier.qc:339
void ad_army_cdie11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_cdie11);
	// void() ad_army_cdie11 =[ $deathc11, ad_army_cdie11 ] {ad_monster_deadbody_check();};
	self.state (28.0f, G->ad_army_cdie11);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_soldier.qc:343
void ad_army_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_army_die);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "soldier/death1.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::soldier_death1_wav, 1.0f, G->TRUE_);
		// if (random() < 0.5) ad_army_die1 ();  // Forward
		t0 = qbi::random () < 0.5f;
		if (QI (t0))
		{
			qc::ad_army_die1 ();
			// };
			return;
		}
		// else ad_army_cdie1 ();         // Backward/side
		qc::ad_army_cdie1 ();
	}
	// };
}

// ad/ad_mon_soldier.qc:359
void ad_monster_army ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_army);
	float t0;
	// if (ad_monster_checkrandomizer() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkrandomizer ();
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (game::self ());
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_soldier.mdl";
	game::self ().set (&qfields::mdl, qstr::progs_mon_soldier_mdl);
	// self.ad_headmdl = "progs/h_soldier.mdl";
	game::self ().set (&qfields::ad_headmdl, qstr::progs_h_soldier_mdl);
	// self.ad_gib1mdl = "progs/w_soldiergun.mdl"; // Unique weapon
	game::self ().set (&qfields::ad_gib1mdl, qstr::progs_w_soldiergun_mdl);
	// self.ad_gib2mdl = "progs/gib_soldfoot1.mdl"; // Upright foot
	game::self ().set (&qfields::ad_gib2mdl, qstr::progs_gib_soldfoot1_mdl);
	// self.ad_gib3mdl = "progs/gib_soldfoot2.mdl"; // Fallen down foot
	game::self ().set (&qfields::ad_gib3mdl, qstr::progs_gib_soldfoot2_mdl);
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (E (G->self)->ad_headmdl);
	// precache_model (self.ad_gib1mdl);
	bi::precache_model (E (G->self)->ad_gib1mdl);
	// precache_model (self.ad_gib2mdl);
	bi::precache_model (E (G->self)->ad_gib2mdl);
	// precache_model (self.ad_gib3mdl);
	bi::precache_model (E (G->self)->ad_gib3mdl);
	// self.ad_gib1sound = ad_GIB_IMPACT_WOOD;
	game::self ().set (&qfields::ad_gib1sound, G->VR_MELEE_JUMP_);
	// if (random() < 0.5) self.ad_gib1skin = 1;  // Bloody weapon
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		game::self ().set (&qfields::ad_gib1skin, 1.0f);
	}
	// if (random() < 0.5) self.ad_gib2mdl = ad_string_null;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		game::self ().set (&qfields::ad_gib2mdl, G->ad_string_null);
	}
	// if (random() < 0.5) self.ad_gib3mdl = ad_string_null;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		game::self ().set (&qfields::ad_gib3mdl, G->ad_string_null);
	}
	// self.ad_idle_sound = "soldier/idle.wav";
	game::self ().set (&qfields::ad_idle_sound, qstr::soldier_idle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (E (G->self)->ad_idle_sound);
	// precache_sound ("soldier/death1.wav");
	bi::precache_sound (qstr::soldier_death1_wav);
	// self.ad_pain_sound = "soldier/pain1.wav";
	game::self ().set (&qfields::ad_pain_sound, qstr::soldier_pain1_wav);
	// self.ad_pain_sound2 = "soldier/pain2.wav";
	game::self ().set (&qfields::ad_pain_sound2, qstr::soldier_pain2_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (E (G->self)->ad_pain_sound);
	// precache_sound (self.ad_pain_sound2);
	bi::precache_sound (E (G->self)->ad_pain_sound2);
	// precache_sound ("player/udeath.wav"); // gib death
	bi::precache_sound (qstr::player_udeath_wav);
	// precache_sound ("soldier/sattck1.wav"); // Shotgun sound
	bi::precache_sound (qstr::soldier_sattck1_wav);
	// self.ad_sight_sound = "soldier/sight1.wav";
	game::self ().set (&qfields::ad_sight_sound, qstr::soldier_sight1_wav);
	// precache_sound (self.ad_sight_sound);
	bi::precache_sound (E (G->self)->ad_sight_sound);
	// if (self.ad_poisonous) {
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs ();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	game::self ().set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	game::self ().set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (E (G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.health < 1) self.health = ad_HP_MONARMY;
	if (E (G->self)->health < 1.0f)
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
	game::self ().set (&qfields::ad_attack_offset, glm::vec3 (12.0f, 8.0f, 12.0f));
	// if (self.ad_deathstring == "")
	if (QCPP_SEQ (E (G->self)->ad_deathstring, qstr::empty))
	{
		// self.ad_deathstring = " was shot by a Grunt\n";
		game::self ().set (&qfields::ad_deathstring, qstr::was_shot_by_a_grunt_nl);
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
	if (!E (G->self)->ad_th_missile)
	{
		game::self ().set (&qfields::ad_th_missile, G->ad_army_atk1);
	}
	// self.ad_th_pain = ad_army_pain;
	game::self ().set (&qfields::ad_th_pain, G->ad_army_pain);
	// self.ad_th_die = ad_army_die;
	game::self ().set (&qfields::ad_th_die, G->ad_army_die);
	// if (!self.ad_classtype) {
	if (!QI (E (G->self)->ad_classtype))
	{
		// self.ad_classtype = ad_CT_MONARMY;
		game::self ().set (&qfields::ad_classtype, G->VR_DUMMY_HEALTH_);
		// if (self.ammo_shells < 0) self.ammo_shells = 0;
		if (E (G->self)->ammo_shells < 0.0f)
		{
			game::self ().set (&qfields::ammo_shells, 0.0f);
			// else if (self.ammo_shells == 0) self.ammo_shells = 5;
		}
		else if (E (G->self)->ammo_shells == 0.0f)
		{
			game::self ().set (&qfields::ammo_shells, 5.0f);
		}
		// if (!self.ad_exactskin) self.ad_randomskin = 4;
		if (!QI (E (G->self)->ad_exactskin))
		{
			game::self ().set (&qfields::ad_randomskin, 4.0f);
		}
		// self.ad_classgroup = ad_CG_ARMY;
	}
	game::self ().set (&qfields::ad_classgroup, G->VR_TRAILER_CLEAN_RADIUS_);
	// self.ad_classmove = ad_MON_MOVEWALK;
	game::self ().set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}

// ad/ad_mon_soldier.qc:444
void ad_monster_army_rocket ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_army_rocket);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (game::self ());
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_ROCKET)) return; // AD support: an armed humanoid with its gun (vr_humrepl.qc; vr_agrunt_repl_variants)
	t0 = qc::VR_HUM_Replace (G->TRUE_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.ad_classtype = ad_CT_MONARMYROCKET;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONARMYROCKET);
	// precache_model (ad_MODEL_PROJ_ROCKET);
	bi::precache_model (Str (G->ad_MODEL_PROJ_ROCKET));
	// if (self.ad_poisonous) precache_model (ad_MODEL_PROJ_ROCKETGRN);
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		bi::precache_model (Str (G->ad_MODEL_PROJ_ROCKETGRN));
	}
	// if (self.health < 1) self.health = 45;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, 45.0f);
	}
	// if (random() < 0.5) self.ad_exactskin = 4;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		game::self ().set (&qfields::ad_exactskin, 4.0f);
		// else self.ad_exactskin = 5;
	}
	else
	{
		game::self ().set (&qfields::ad_exactskin, 5.0f);
		// if (self.ammo_rockets < 0) self.ammo_rockets = 0;
	}
	if (E (G->self)->ammo_rockets < 0.0f)
	{
		game::self ().set (&qfields::ammo_rockets, 0.0f);
		// else if (self.ammo_rockets == 0) self.ammo_rockets = 1;
	}
	else if (E (G->self)->ammo_rockets == 0.0f)
	{
		game::self ().set (&qfields::ammo_rockets, 1.0f);
	}
	// self.ad_attack_explosive = ad_TRUE;   // Has explosive attack
	game::self ().set (&qfields::ad_attack_explosive, G->TRUE_);
	// precache_sound ("soldier/rocket_load.wav");
	bi::precache_sound (qstr::soldier_rocket_load_wav);
	// precache_sound ("soldier/rocket_fire.wav");
	bi::precache_sound (qstr::soldier_rocket_fire_wav);
	// precache_sound ("soldier/rocket_hit.wav");
	bi::precache_sound (qstr::soldier_rocket_hit_wav);
	// self.ad_th_missile = ad_army_rocket_atk1;
	game::self ().set (&qfields::ad_th_missile, G->ad_army_rocket_atk1);
	// self.ad_th_melee = ad_army_runback1;
	game::self ().set (&qfields::ad_th_melee, G->ad_army_runback1);
	// self.ad_deathstring = " was blown up by a Rocketeer\n";
	game::self ().set (&qfields::ad_deathstring, qstr::was_blown_up_by_a_rocketeer);
	// ad_monster_army();
	qc::ad_monster_army ();
	// };
}

// ad/ad_mon_soldier.qc:475
void ad_monster_army_grenade ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_army_grenade);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (game::self ());
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_GRENADE)) return; // AD support: an armed humanoid with its gun (vr_humrepl.qc; vr_agrunt_repl_variants)
	t0 = qc::VR_HUM_Replace (G->VR_ATT_DAGGER_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.ad_classtype = ad_CT_MONARMYGRENADE;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONARMYGRENADE);
	// precache_model (ad_MODEL_PROJ_GRENADE);
	bi::precache_model (Str (G->ad_MODEL_PROJ_GRENADE));
	// if (self.ad_poisonous) precache_model (ad_MODEL_PROJ_GRENADEGRN);
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		bi::precache_model (Str (G->ad_MODEL_PROJ_GRENADEGRN));
	}
	// if (self.health < 1) self.health = 60;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, 60.0f);
	}
	// if (random() < 0.5) self.ad_exactskin = 6;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		game::self ().set (&qfields::ad_exactskin, 6.0f);
		// else self.ad_exactskin = 7;
	}
	else
	{
		game::self ().set (&qfields::ad_exactskin, 7.0f);
		// if (self.ammo_rockets < 0) self.ammo_rockets = 0;
	}
	if (E (G->self)->ammo_rockets < 0.0f)
	{
		game::self ().set (&qfields::ammo_rockets, 0.0f);
		// else if (self.ammo_rockets == 0) self.ammo_rockets = 1;
	}
	else if (E (G->self)->ammo_rockets == 0.0f)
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
	game::self ().set (&qfields::ad_deathstring, qstr::was_pineappled_by_a_grenader_nl);
	// ad_monster_army();
	qc::ad_monster_army ();
	// };
}

// ad/ad_mon_soldier.qc:503
void ad_monster_army_plasma ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_army_plasma);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_monster_checkspawn (game::self ());
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_PLASMA)) return; // AD support: an armed humanoid with its gun (vr_humrepl.qc; vr_agrunt_repl_variants)
	t0 = qc::VR_HUM_Replace (G->QVR_HS_LEFT_SHOULDER_HOLSTER_) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.ad_classtype = ad_CT_MONARMYPLASMA;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONARMYPLASMA);
	// precache_model (ad_MODEL_PROJ_PLASMA);
	bi::precache_model (Str (G->ad_MODEL_PROJ_PLASMA));
	// if (self.ad_poisonous) precache_model (ad_MODEL_PROJ_PLASMAGRN);
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		bi::precache_model (Str (G->ad_MODEL_PROJ_PLASMAGRN));
	}
	// if (self.health < 1) self.health = 75;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, 75.0f);
	}
	// if (random() < 0.5) self.ad_exactskin = 8;
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		game::self ().set (&qfields::ad_exactskin, 8.0f);
		// else self.ad_exactskin = 9;
	}
	else
	{
		game::self ().set (&qfields::ad_exactskin, 9.0f);
		// if (self.ammo_cells < 0) self.ammo_cells = 0;
	}
	if (E (G->self)->ammo_cells < 0.0f)
	{
		game::self ().set (&qfields::ammo_cells, 0.0f);
		// else if (self.ammo_cells == 0) self.ammo_cells = 2;
	}
	else if (E (G->self)->ammo_cells == 0.0f)
	{
		game::self ().set (&qfields::ammo_cells, 2.0f);
	}
	// precache_sound ("enforcer/elim_pg_load.wav");
	bi::precache_sound (qstr::enforcer_elim_pg_load_wav);
	// precache_sound (ad_SOUND_PLASMA_FIRE);
	bi::precache_sound (Str (G->ad_SOUND_PLASMA_FIRE));
	// precache_sound (ad_SOUND_PLASMA_HIT);
	bi::precache_sound (Str (G->ad_SOUND_PLASMA_HIT));
	// self.ad_th_missile = ad_army_plasma_atk1;
	game::self ().set (&qfields::ad_th_missile, G->ad_army_plasma_atk1);
	// self.ad_deathstring = " was fried by an Electrocutioner\n";
	game::self ().set (&qfields::ad_deathstring, qstr::was_fried_by_an_electrocutioner_nl);
	// ad_monster_army();
	qc::ad_monster_army ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_army_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_stand1 ();
	QCPP_DONEG ();
}
void ad_army_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_stand2 ();
	QCPP_DONEG ();
}
void ad_army_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_stand3 ();
	QCPP_DONEG ();
}
void ad_army_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_stand4 ();
	QCPP_DONEG ();
}
void ad_army_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_stand5 ();
	QCPP_DONEG ();
}
void ad_army_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_stand6 ();
	QCPP_DONEG ();
}
void ad_army_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_stand7 ();
	QCPP_DONEG ();
}
void ad_army_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_stand8 ();
	QCPP_DONEG ();
}
void ad_army_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_walk1 ();
	QCPP_DONEG ();
}
void ad_army_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_walk2 ();
	QCPP_DONEG ();
}
void ad_army_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_walk3 ();
	QCPP_DONEG ();
}
void ad_army_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_walk4 ();
	QCPP_DONEG ();
}
void ad_army_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_walk5 ();
	QCPP_DONEG ();
}
void ad_army_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_walk6 ();
	QCPP_DONEG ();
}
void ad_army_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_walk7 ();
	QCPP_DONEG ();
}
void ad_army_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_walk8 ();
	QCPP_DONEG ();
}
void ad_army_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_walk9 ();
	QCPP_DONEG ();
}
void ad_army_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_walk10 ();
	QCPP_DONEG ();
}
void ad_army_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_walk11 ();
	QCPP_DONEG ();
}
void ad_army_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_walk12 ();
	QCPP_DONEG ();
}
void ad_army_walk13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_walk13 ();
	QCPP_DONEG ();
}
void ad_army_walk14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_walk14 ();
	QCPP_DONEG ();
}
void ad_army_walk15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_walk15 ();
	QCPP_DONEG ();
}
void ad_army_walk16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_walk16 ();
	QCPP_DONEG ();
}
void ad_army_walk17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_walk17 ();
	QCPP_DONEG ();
}
void ad_army_walk18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_walk18 ();
	QCPP_DONEG ();
}
void ad_army_walk19 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_walk19 ();
	QCPP_DONEG ();
}
void ad_army_walk20 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_walk20 ();
	QCPP_DONEG ();
}
void ad_army_walk21 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_walk21 ();
	QCPP_DONEG ();
}
void ad_army_walk22 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_walk22 ();
	QCPP_DONEG ();
}
void ad_army_walk23 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_walk23 ();
	QCPP_DONEG ();
}
void ad_army_walk24 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_walk24 ();
	QCPP_DONEG ();
}
void ad_army_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_run1 ();
	QCPP_DONEG ();
}
void ad_army_run2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_run2 ();
	QCPP_DONEG ();
}
void ad_army_run3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_run3 ();
	QCPP_DONEG ();
}
void ad_army_run4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_run4 ();
	QCPP_DONEG ();
}
void ad_army_run5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_run5 ();
	QCPP_DONEG ();
}
void ad_army_run6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_run6 ();
	QCPP_DONEG ();
}
void ad_army_run7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_run7 ();
	QCPP_DONEG ();
}
void ad_army_run8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_run8 ();
	QCPP_DONEG ();
}
void ad_army_runback1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_runback1 ();
	QCPP_DONEG ();
}
void ad_army_runback2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_runback2 ();
	QCPP_DONEG ();
}
void ad_army_runback3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_runback3 (game::self ());
	QCPP_DONEG ();
}
void ad_army_runback4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_runback4 ();
	QCPP_DONEG ();
}
void ad_army_runback5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_runback5 ();
	QCPP_DONEG ();
}
void ad_army_runback6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_runback6 ();
	QCPP_DONEG ();
}
void ad_army_runback7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_runback7 (game::self ());
	QCPP_DONEG ();
}
void ad_army_runback8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_runback8 ();
	QCPP_DONEG ();
}
void ad_army_fire ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_fire ();
	QCPP_DONEG ();
}
void ad_army_atk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_atk1 (game::self ());
	QCPP_DONEG ();
}
void ad_army_atk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_atk2 (game::self ());
	QCPP_DONEG ();
}
void ad_army_atk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_atk3 (game::self ());
	QCPP_DONEG ();
}
void ad_army_atk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_atk4 (game::self ());
	QCPP_DONEG ();
}
void ad_army_atk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_atk5 ();
	QCPP_DONEG ();
}
void ad_army_atk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_atk6 ();
	QCPP_DONEG ();
}
void ad_army_atk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_atk7 (game::self ());
	QCPP_DONEG ();
}
void ad_army_atk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_atk8 ();
	QCPP_DONEG ();
}
void ad_army_atk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_atk9 (game::self ());
	QCPP_DONEG ();
}
void ad_army_fire_rocket ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_fire_rocket (game::self ());
	QCPP_DONEG ();
}
void ad_army_rocket_atk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_rocket_atk1 (game::self ());
	QCPP_DONEG ();
}
void ad_army_rocket_atk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_rocket_atk2 (game::self ());
	QCPP_DONEG ();
}
void ad_army_rocket_atk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_rocket_atk3 (game::self ());
	QCPP_DONEG ();
}
void ad_army_rocket_atk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_rocket_atk4 (game::self ());
	QCPP_DONEG ();
}
void ad_army_rocket_atk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_rocket_atk5 (game::self ());
	QCPP_DONEG ();
}
void ad_army_rocket_atk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_rocket_atk6 (game::self ());
	QCPP_DONEG ();
}
void ad_army_rocket_atk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_rocket_atk7 (game::self ());
	QCPP_DONEG ();
}
void ad_army_rocket_atk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_rocket_atk8 (game::self ());
	QCPP_DONEG ();
}
void ad_army_rocket_atk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_rocket_atk9 (game::self ());
	QCPP_DONEG ();
}
void ad_army_rocket_atk10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_rocket_atk10 ();
	QCPP_DONEG ();
}
void ad_army_rocket_atk11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_rocket_atk11 (game::self ());
	QCPP_DONEG ();
}
void ad_army_rocket_atk12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_rocket_atk12 (game::self ());
	QCPP_DONEG ();
}
void ad_army_grenade_atk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_grenade_atk1 (game::self ());
	QCPP_DONEG ();
}
void ad_army_grenade_atk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_grenade_atk2 (game::self ());
	QCPP_DONEG ();
}
void ad_army_grenade_atk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_grenade_atk3 (game::self ());
	QCPP_DONEG ();
}
void ad_army_grenade_atk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_grenade_atk4 (game::self ());
	QCPP_DONEG ();
}
void ad_army_grenade_atk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_grenade_atk5 (game::self ());
	QCPP_DONEG ();
}
void ad_army_grenade_atk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_grenade_atk6 ();
	QCPP_DONEG ();
}
void ad_army_grenade_atk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_grenade_atk7 (game::self ());
	QCPP_DONEG ();
}
void ad_army_grenade_atk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_grenade_atk8 (game::self ());
	QCPP_DONEG ();
}
void ad_army_grenade_atk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_grenade_atk9 (game::self ());
	QCPP_DONEG ();
}
void ad_army_plasma_fire ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_plasma_fire (game::self ());
	QCPP_DONEG ();
}
void ad_army_plasma_atk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_plasma_atk1 (game::self ());
	QCPP_DONEG ();
}
void ad_army_plasma_atk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_plasma_atk2 (game::self ());
	QCPP_DONEG ();
}
void ad_army_plasma_atk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_plasma_atk3 (game::self ());
	QCPP_DONEG ();
}
void ad_army_plasma_atk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_plasma_atk4 (game::self ());
	QCPP_DONEG ();
}
void ad_army_plasma_atk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_plasma_atk5 (game::self ());
	QCPP_DONEG ();
}
void ad_army_plasma_atk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_plasma_atk6 ();
	QCPP_DONEG ();
}
void ad_army_plasma_atk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_plasma_atk7 (game::self ());
	QCPP_DONEG ();
}
void ad_army_plasma_atk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_plasma_atk8 (game::self ());
	QCPP_DONEG ();
}
void ad_army_plasma_atk9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_plasma_atk9 (game::self ());
	QCPP_DONEG ();
}
void ad_army_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_pain1 ();
	QCPP_DONEG ();
}
void ad_army_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_pain2 ();
	QCPP_DONEG ();
}
void ad_army_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_pain3 ();
	QCPP_DONEG ();
}
void ad_army_pain4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_pain4 ();
	QCPP_DONEG ();
}
void ad_army_pain5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_pain5 ();
	QCPP_DONEG ();
}
void ad_army_pain6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_pain6 ();
	QCPP_DONEG ();
}
void ad_army_painb1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_painb1 ();
	QCPP_DONEG ();
}
void ad_army_painb2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_painb2 (game::self ());
	QCPP_DONEG ();
}
void ad_army_painb3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_painb3 (game::self ());
	QCPP_DONEG ();
}
void ad_army_painb4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_painb4 ();
	QCPP_DONEG ();
}
void ad_army_painb5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_painb5 ();
	QCPP_DONEG ();
}
void ad_army_painb6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_painb6 ();
	QCPP_DONEG ();
}
void ad_army_painb7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_painb7 ();
	QCPP_DONEG ();
}
void ad_army_painb8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_painb8 ();
	QCPP_DONEG ();
}
void ad_army_painb9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_painb9 ();
	QCPP_DONEG ();
}
void ad_army_painb10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_painb10 ();
	QCPP_DONEG ();
}
void ad_army_painb11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_painb11 (game::self ());
	QCPP_DONEG ();
}
void ad_army_painb12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_painb12 ();
	QCPP_DONEG ();
}
void ad_army_painb13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_painb13 ();
	QCPP_DONEG ();
}
void ad_army_painb14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_painb14 ();
	QCPP_DONEG ();
}
void ad_army_painc1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_painc1 ();
	QCPP_DONEG ();
}
void ad_army_painc2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_painc2 ();
	QCPP_DONEG ();
}
void ad_army_painc3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_painc3 ();
	QCPP_DONEG ();
}
void ad_army_painc4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_painc4 ();
	QCPP_DONEG ();
}
void ad_army_painc5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_painc5 (game::self ());
	QCPP_DONEG ();
}
void ad_army_painc6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_painc6 (game::self ());
	QCPP_DONEG ();
}
void ad_army_painc7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_painc7 ();
	QCPP_DONEG ();
}
void ad_army_painc8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_painc8 ();
	QCPP_DONEG ();
}
void ad_army_painc9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_painc9 (game::self ());
	QCPP_DONEG ();
}
void ad_army_painc10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_painc10 (game::self ());
	QCPP_DONEG ();
}
void ad_army_painc11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_painc11 (game::self ());
	QCPP_DONEG ();
}
void ad_army_painc12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_painc12 (game::self ());
	QCPP_DONEG ();
}
void ad_army_painc13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_painc13 ();
	QCPP_DONEG ();
}
void ad_army_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_army_die1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_die1 ();
	QCPP_DONEG ();
}
void ad_army_die2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_die2 ();
	QCPP_DONEG ();
}
void ad_army_die3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_die3 ();
	QCPP_DONEG ();
}
void ad_army_die4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_die4 ();
	QCPP_DONEG ();
}
void ad_army_die5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_die5 ();
	QCPP_DONEG ();
}
void ad_army_die6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_die6 ();
	QCPP_DONEG ();
}
void ad_army_die7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_die7 ();
	QCPP_DONEG ();
}
void ad_army_die8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_die8 ();
	QCPP_DONEG ();
}
void ad_army_die9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_die9 (game::self ());
	QCPP_DONEG ();
}
void ad_army_die10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_die10 (game::self ());
	QCPP_DONEG ();
}
void ad_army_cdie1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_cdie1 ();
	QCPP_DONEG ();
}
void ad_army_cdie2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_cdie2 ();
	QCPP_DONEG ();
}
void ad_army_cdie3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_cdie3 ();
	QCPP_DONEG ();
}
void ad_army_cdie4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_cdie4 (game::self ());
	QCPP_DONEG ();
}
void ad_army_cdie5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_cdie5 (game::self ());
	QCPP_DONEG ();
}
void ad_army_cdie6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_cdie6 (game::self ());
	QCPP_DONEG ();
}
void ad_army_cdie7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_cdie7 ();
	QCPP_DONEG ();
}
void ad_army_cdie8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_cdie8 ();
	QCPP_DONEG ();
}
void ad_army_cdie9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_cdie9 ();
	QCPP_DONEG ();
}
void ad_army_cdie10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_cdie10 (game::self ());
	QCPP_DONEG ();
}
void ad_army_cdie11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_cdie11 (game::self ());
	QCPP_DONEG ();
}
void ad_army_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_army_die ();
	QCPP_DONEG ();
}
void ad_monster_army ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_army ();
	QCPP_DONEG ();
}
void ad_monster_army_rocket ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_army_rocket ();
	QCPP_DONEG ();
}
void ad_monster_army_grenade ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_army_grenade ();
	QCPP_DONEG ();
}
void ad_monster_army_plasma ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_army_plasma ();
	QCPP_DONEG ();
}
} // namespace qct
