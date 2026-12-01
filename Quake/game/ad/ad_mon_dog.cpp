// ad_mon_dog.cpp -- the game code of QuakeC's ad/ad_mon_dog.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_dog.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_dog.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int origin_z = 12;
constexpr int ad_jumprange_x = 3540;
constexpr int ad_jumprange_y = 3541;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_dog_idlea1 = 11534;
constexpr int ad_dog_idlea2 = 11535;
constexpr int ad_dog_idlea3 = 11536;
constexpr int ad_dog_idlea4 = 11537;
constexpr int ad_dog_idlea5 = 11538;
constexpr int ad_dog_idlea6 = 11539;
constexpr int ad_dog_idlea7 = 11540;
constexpr int ad_dog_idlea8 = 11541;
constexpr int ad_dog_idlea9 = 11542;
constexpr int ad_dog_idlea10 = 11543;
constexpr int ad_dog_idlea11 = 11544;
constexpr int ad_dog_idlea12 = 11545;
constexpr int ad_dog_idlea13 = 11546;
constexpr int ad_dog_idlea14 = 11547;
constexpr int ad_dog_idlea15 = 11548;
constexpr int ad_dog_idlea16 = 11549;
constexpr int ad_dog_idlea17 = 11550;
constexpr int ad_dog_idlea18 = 11551;
constexpr int ad_dog_idleb1 = 11552;
constexpr int ad_dog_idleb2 = 11553;
constexpr int ad_dog_idleb3 = 11554;
constexpr int ad_dog_idleb4 = 11555;
constexpr int ad_dog_idleb5 = 11556;
constexpr int ad_dog_idleb6 = 11557;
constexpr int ad_dog_idleb7 = 11558;
constexpr int ad_dog_idleb8 = 11559;
constexpr int ad_dog_idleb9 = 11560;
constexpr int ad_dog_idleb10 = 11561;
constexpr int ad_dog_idleb11 = 11562;
constexpr int ad_dog_idleb12 = 11563;
constexpr int ad_dog_idleb13 = 11564;
constexpr int ad_dog_idleb14 = 11565;
constexpr int ad_dog_idlec1 = 11566;
constexpr int ad_dog_idlec2 = 11567;
constexpr int ad_dog_idlec3 = 11568;
constexpr int ad_dog_idlec4 = 11569;
constexpr int ad_dog_idlec5 = 11570;
constexpr int ad_dog_idlec6 = 11571;
constexpr int ad_dog_idlec7 = 11572;
constexpr int ad_dog_idlec8 = 11573;
constexpr int ad_dog_idlec9 = 11574;
constexpr int ad_dog_idlec10 = 11575;
constexpr int ad_dog_idlec11 = 11576;
constexpr int ad_dog_idlec12 = 11577;
constexpr int ad_dog_idlec13 = 11578;
constexpr int ad_dog_idlec14 = 11579;
constexpr int ad_dog_stand1 = 11580;
constexpr int ad_dog_stand2 = 11581;
constexpr int ad_dog_stand3 = 11582;
constexpr int ad_dog_stand4 = 11583;
constexpr int ad_dog_stand5 = 11584;
constexpr int ad_dog_stand6 = 11585;
constexpr int ad_dog_stand7 = 11586;
constexpr int ad_dog_stand8 = 11587;
constexpr int ad_dog_stand9 = 11588;
constexpr int ad_dog_walk1 = 11589;
constexpr int ad_dog_walk2 = 11590;
constexpr int ad_dog_walk3 = 11591;
constexpr int ad_dog_walk4 = 11592;
constexpr int ad_dog_walk5 = 11593;
constexpr int ad_dog_walk6 = 11594;
constexpr int ad_dog_walk7 = 11595;
constexpr int ad_dog_walk8 = 11596;
constexpr int ad_dog_walkb1 = 11597;
constexpr int ad_dog_walkb2 = 11598;
constexpr int ad_dog_walkb3 = 11599;
constexpr int ad_dog_walkb4 = 11600;
constexpr int ad_dog_walkb5 = 11601;
constexpr int ad_dog_walkb6 = 11602;
constexpr int ad_dog_walkb7 = 11603;
constexpr int ad_dog_walkb8 = 11604;
constexpr int ad_dog_run1 = 11605;
constexpr int ad_dog_run2 = 11606;
constexpr int ad_dog_run3 = 11607;
constexpr int ad_dog_run4 = 11608;
constexpr int ad_dog_run5 = 11609;
constexpr int ad_dog_run6 = 11610;
constexpr int ad_dog_run7 = 11611;
constexpr int ad_dog_run8 = 11612;
constexpr int ad_dog_run9 = 11613;
constexpr int ad_dog_run10 = 11614;
constexpr int ad_dog_run11 = 11615;
constexpr int ad_dog_run12 = 11616;
constexpr int ad_dog_bite = 11617;
constexpr int ad_dog_atta1 = 11618;
constexpr int ad_dog_atta2 = 11619;
constexpr int ad_dog_atta3 = 11620;
constexpr int ad_dog_atta4 = 11621;
constexpr int ad_dog_atta5 = 11622;
constexpr int ad_dog_atta6 = 11623;
constexpr int ad_dog_atta7 = 11624;
constexpr int ad_dog_atta8 = 11625;
constexpr int ad_Dog_JumpTouch = 11626;
constexpr int ad_dog_leap1 = 11627;
constexpr int ad_dog_leap2 = 11628;
constexpr int ad_dog_leap3 = 11629;
constexpr int ad_dog_leap4 = 11630;
constexpr int ad_dog_leap5 = 11631;
constexpr int ad_dog_leap6 = 11632;
constexpr int ad_dog_leap7 = 11633;
constexpr int ad_dog_leap8 = 11634;
constexpr int ad_dog_leap9 = 11635;
constexpr int ad_dog_pain1 = 11636;
constexpr int ad_dog_pain2 = 11637;
constexpr int ad_dog_pain3 = 11638;
constexpr int ad_dog_pain4 = 11639;
constexpr int ad_dog_pain5 = 11640;
constexpr int ad_dog_pain6 = 11641;
constexpr int ad_dog_painb1 = 11642;
constexpr int ad_dog_painb2 = 11643;
constexpr int ad_dog_painb3 = 11644;
constexpr int ad_dog_painb4 = 11645;
constexpr int ad_dog_painb5 = 11646;
constexpr int ad_dog_painb6 = 11647;
constexpr int ad_dog_painb7 = 11648;
constexpr int ad_dog_painb8 = 11649;
constexpr int ad_dog_painb9 = 11650;
constexpr int ad_dog_painb10 = 11651;
constexpr int ad_dog_painb11 = 11652;
constexpr int ad_dog_painb12 = 11653;
constexpr int ad_dog_painb13 = 11654;
constexpr int ad_dog_painb14 = 11655;
constexpr int ad_dog_painb15 = 11656;
constexpr int ad_dog_painb16 = 11657;
constexpr int ad_dog_pain = 11658;
constexpr int ad_dog_die1 = 11659;
constexpr int ad_dog_die2 = 11660;
constexpr int ad_dog_die3 = 11661;
constexpr int ad_dog_die4 = 11662;
constexpr int ad_dog_die5 = 11663;
constexpr int ad_dog_die6 = 11664;
constexpr int ad_dog_die7 = 11665;
constexpr int ad_dog_die8 = 11666;
constexpr int ad_dog_die9 = 11667;
constexpr int ad_dog_dieb1 = 11668;
constexpr int ad_dog_dieb2 = 11669;
constexpr int ad_dog_dieb3 = 11670;
constexpr int ad_dog_dieb4 = 11671;
constexpr int ad_dog_dieb5 = 11672;
constexpr int ad_dog_dieb6 = 11673;
constexpr int ad_dog_dieb7 = 11674;
constexpr int ad_dog_dieb8 = 11675;
constexpr int ad_dog_dieb9 = 11676;
constexpr int ad_dog_die = 11677;
constexpr int ad_monster_dog = 11678;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dog_dattack1_wav {55568}; // "dog/dattack1.wav"
constexpr game::StrImm dog_ddeath_wav {55569}; // "dog/ddeath.wav"
constexpr game::StrImm dog_dpain1_wav {55570}; // "dog/dpain1.wav"
constexpr game::StrImm dog_dsight_wav {53637}; // "dog/dsight.wav"
constexpr game::StrImm dog_idle_wav {55571}; // "dog/idle.wav"
constexpr game::StrImm progs_h_dog_mdl {53707}; // "progs/h_dog.mdl"
constexpr game::StrImm progs_mon_dog_mdl {68701}; // "progs/mon_dog.mdl"
constexpr game::StrImm was_mauled_by_a_rottweiler_nl {56658}; // " was mauled by a Rottweiler\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// ad/ad_mon_dog.qc:49
void ad_dog_idlea1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea1);
	// void() ad_dog_idlea1 =[ $idlea1, ad_dog_idlea2 ] {self.ad_idlebusy = ad_TRUE;
	game::self ().state (86.0f, G->ad_dog_idlea2);
	game::self ().set (&qfields::ad_idlebusy, G->TRUE_);
	// ad_monster_idle_sound(); ad_ai_stand();};
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:51
void ad_dog_idlea2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea2);
	// void() ad_dog_idlea2 =[ $idlea2, ad_dog_idlea3 ] {ad_ai_stand();};
	game::self ().state (87.0f, G->ad_dog_idlea3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:52
void ad_dog_idlea3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea3);
	// void() ad_dog_idlea3 =[ $idlea3, ad_dog_idlea4 ] {ad_ai_stand();};
	game::self ().state (88.0f, G->ad_dog_idlea4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:53
void ad_dog_idlea4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea4);
	// void() ad_dog_idlea4 =[ $idlea4, ad_dog_idlea5 ] {ad_ai_stand();};
	game::self ().state (89.0f, G->ad_dog_idlea5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:54
void ad_dog_idlea5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea5);
	// void() ad_dog_idlea5 =[ $idlea5, ad_dog_idlea6 ] {ad_ai_stand();};
	game::self ().state (90.0f, G->ad_dog_idlea6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:55
void ad_dog_idlea6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea6);
	// void() ad_dog_idlea6 =[ $idlea6, ad_dog_idlea7 ] {ad_ai_stand();};
	game::self ().state (91.0f, G->ad_dog_idlea7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:56
void ad_dog_idlea7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea7);
	// void() ad_dog_idlea7 =[ $idlea7, ad_dog_idlea8 ] {ad_ai_stand();};
	game::self ().state (92.0f, G->ad_dog_idlea8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:57
void ad_dog_idlea8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea8);
	// void() ad_dog_idlea8 =[ $idlea8, ad_dog_idlea9 ] {ad_ai_stand();};
	game::self ().state (93.0f, G->ad_dog_idlea9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:58
void ad_dog_idlea9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea9);
	// void() ad_dog_idlea9 =[ $idlea9, ad_dog_idlea10 ] {ad_ai_stand();};
	game::self ().state (94.0f, G->ad_dog_idlea10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:59
void ad_dog_idlea10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea10);
	// void() ad_dog_idlea10=[ $idlea10, ad_dog_idlea11 ] {ad_ai_stand();};
	game::self ().state (95.0f, G->ad_dog_idlea11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:60
void ad_dog_idlea11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea11);
	// void() ad_dog_idlea11=[ $idlea11, ad_dog_idlea12 ] {ad_ai_stand();};
	game::self ().state (96.0f, G->ad_dog_idlea12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:61
void ad_dog_idlea12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea12);
	// void() ad_dog_idlea12=[ $idlea12, ad_dog_idlea13 ] {ad_ai_stand();};
	game::self ().state (97.0f, G->ad_dog_idlea13);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:62
void ad_dog_idlea13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea13);
	// void() ad_dog_idlea13=[ $idlea13, ad_dog_idlea14 ] {ad_ai_stand();};
	game::self ().state (98.0f, G->ad_dog_idlea14);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:63
void ad_dog_idlea14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea14);
	// void() ad_dog_idlea14=[ $idlea14, ad_dog_idlea15 ] {ad_ai_stand();};
	game::self ().state (99.0f, G->ad_dog_idlea15);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:64
void ad_dog_idlea15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea15);
	// void() ad_dog_idlea15=[ $idlea15, ad_dog_idlea16 ] {ad_ai_stand();};
	game::self ().state (100.0f, G->ad_dog_idlea16);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:65
void ad_dog_idlea16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea16);
	// void() ad_dog_idlea16=[ $idlea16, ad_dog_idlea17 ] {ad_ai_stand();};
	game::self ().state (101.0f, G->ad_dog_idlea17);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:66
void ad_dog_idlea17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea17);
	// void() ad_dog_idlea17=[ $idlea17, ad_dog_idlea18 ] {ad_ai_stand();};
	game::self ().state (102.0f, G->ad_dog_idlea18);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:67
void ad_dog_idlea18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea18);
	// void() ad_dog_idlea18=[ $idlea18, ad_dog_stand1 ] {ad_ai_stand();};
	game::self ().state (103.0f, G->ad_dog_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:70
void ad_dog_idleb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idleb1);
	// void() ad_dog_idleb1 =[ $idleb1, ad_dog_idleb2 ] {self.ad_idlebusy = ad_TRUE;
	game::self ().state (104.0f, G->ad_dog_idleb2);
	game::self ().set (&qfields::ad_idlebusy, G->TRUE_);
	// ad_monster_idle_sound(); ad_ai_stand();};
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:72
void ad_dog_idleb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idleb2);
	// void() ad_dog_idleb2 =[ $idleb2, ad_dog_idleb3 ] {ad_ai_stand();};
	game::self ().state (105.0f, G->ad_dog_idleb3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:73
void ad_dog_idleb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idleb3);
	// void() ad_dog_idleb3 =[ $idleb3, ad_dog_idleb4 ] {ad_ai_stand();};
	game::self ().state (106.0f, G->ad_dog_idleb4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:74
void ad_dog_idleb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idleb4);
	// void() ad_dog_idleb4 =[ $idleb4, ad_dog_idleb5 ] {ad_ai_stand();};
	game::self ().state (107.0f, G->ad_dog_idleb5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:75
void ad_dog_idleb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idleb5);
	// void() ad_dog_idleb5 =[ $idleb5, ad_dog_idleb6 ] {ad_ai_stand();};
	game::self ().state (108.0f, G->ad_dog_idleb6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:76
void ad_dog_idleb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idleb6);
	// void() ad_dog_idleb6 =[ $idleb6, ad_dog_idleb7 ] {ad_ai_stand();};
	game::self ().state (109.0f, G->ad_dog_idleb7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:77
void ad_dog_idleb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idleb7);
	// void() ad_dog_idleb7 =[ $idleb7, ad_dog_idleb8 ] {ad_ai_stand();};
	game::self ().state (110.0f, G->ad_dog_idleb8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:78
void ad_dog_idleb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idleb8);
	// void() ad_dog_idleb8 =[ $idleb8, ad_dog_idleb9 ] {ad_ai_stand();};
	game::self ().state (111.0f, G->ad_dog_idleb9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:79
void ad_dog_idleb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idleb9);
	// void() ad_dog_idleb9 =[ $idleb9, ad_dog_idleb10 ] {ad_ai_stand();};
	game::self ().state (112.0f, G->ad_dog_idleb10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:80
void ad_dog_idleb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idleb10);
	// void() ad_dog_idleb10=[ $idleb10, ad_dog_idleb11 ] {ad_ai_stand();};
	game::self ().state (113.0f, G->ad_dog_idleb11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:81
void ad_dog_idleb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idleb11);
	// void() ad_dog_idleb11=[ $idleb11, ad_dog_idleb12 ] {ad_ai_stand();};
	game::self ().state (114.0f, G->ad_dog_idleb12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:82
void ad_dog_idleb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idleb12);
	// void() ad_dog_idleb12=[ $idleb12, ad_dog_idleb13 ] {ad_ai_stand();};
	game::self ().state (115.0f, G->ad_dog_idleb13);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:83
void ad_dog_idleb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idleb13);
	// void() ad_dog_idleb13=[ $idleb13, ad_dog_idleb14 ] {ad_ai_stand();};
	game::self ().state (116.0f, G->ad_dog_idleb14);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:84
void ad_dog_idleb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idleb14);
	// void() ad_dog_idleb14=[ $idleb14, ad_dog_stand1 ] {ad_ai_stand();};
	game::self ().state (117.0f, G->ad_dog_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:87
void ad_dog_idlec1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlec1);
	// void() ad_dog_idlec1 =[ $idlec1, ad_dog_idlec2 ] {self.ad_idlebusy = ad_TRUE;
	game::self ().state (126.0f, G->ad_dog_idlec2);
	game::self ().set (&qfields::ad_idlebusy, G->TRUE_);
	// ad_monster_idle_sound(); ad_ai_stand();};
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:89
void ad_dog_idlec2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlec2);
	// void() ad_dog_idlec2 =[ $idlec2, ad_dog_idlec3 ] {ad_ai_stand();};
	game::self ().state (127.0f, G->ad_dog_idlec3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:90
void ad_dog_idlec3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlec3);
	// void() ad_dog_idlec3 =[ $idlec3, ad_dog_idlec4 ] {ad_ai_stand();};
	game::self ().state (128.0f, G->ad_dog_idlec4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:91
void ad_dog_idlec4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlec4);
	// void() ad_dog_idlec4 =[ $idlec4, ad_dog_idlec5 ] {ad_ai_stand();};
	game::self ().state (129.0f, G->ad_dog_idlec5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:92
void ad_dog_idlec5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlec5);
	// void() ad_dog_idlec5 =[ $idlec5, ad_dog_idlec6 ] {ad_ai_stand();};
	game::self ().state (130.0f, G->ad_dog_idlec6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:93
void ad_dog_idlec6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlec6);
	// void() ad_dog_idlec6 =[ $idlec6, ad_dog_idlec7 ] {ad_ai_stand();};
	game::self ().state (131.0f, G->ad_dog_idlec7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:94
void ad_dog_idlec7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlec7);
	// void() ad_dog_idlec7 =[ $idlec7, ad_dog_idlec8 ] {ad_ai_stand();};
	game::self ().state (132.0f, G->ad_dog_idlec8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:95
void ad_dog_idlec8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlec8);
	// void() ad_dog_idlec8 =[ $idlec8, ad_dog_idlec9 ] {ad_ai_stand();};
	game::self ().state (133.0f, G->ad_dog_idlec9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:96
void ad_dog_idlec9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlec9);
	// void() ad_dog_idlec9 =[ $idlec9, ad_dog_idlec10 ] {ad_ai_stand();};
	game::self ().state (134.0f, G->ad_dog_idlec10);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:97
void ad_dog_idlec10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlec10);
	// void() ad_dog_idlec10=[ $idlec10, ad_dog_idlec11 ] {ad_ai_stand();};
	game::self ().state (135.0f, G->ad_dog_idlec11);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:98
void ad_dog_idlec11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlec11);
	// void() ad_dog_idlec11=[ $idlec11, ad_dog_idlec12 ] {ad_ai_stand();};
	game::self ().state (136.0f, G->ad_dog_idlec12);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:99
void ad_dog_idlec12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlec12);
	// void() ad_dog_idlec12=[ $idlec12, ad_dog_idlec13 ] {ad_ai_stand();};
	game::self ().state (137.0f, G->ad_dog_idlec13);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:100
void ad_dog_idlec13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlec13);
	// void() ad_dog_idlec13=[ $idlec13, ad_dog_idlec14 ] {ad_ai_stand();};
	game::self ().state (138.0f, G->ad_dog_idlec14);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:101
void ad_dog_idlec14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlec14);
	// void() ad_dog_idlec14=[ $idlec14, ad_dog_stand1 ] {ad_ai_stand();};
	game::self ().state (139.0f, G->ad_dog_stand1);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:104
void ad_dog_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_stand1);
	// void() ad_dog_stand1 =[ $stand1, ad_dog_stand2 ] {self.ad_idlebusy = ad_FALSE; ad_ai_stand();};
	game::self ().state (69.0f, G->ad_dog_stand2);
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:105
void ad_dog_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_stand2);
	// void() ad_dog_stand2 =[ $stand2, ad_dog_stand3 ] {ad_ai_stand();};
	game::self ().state (70.0f, G->ad_dog_stand3);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:106
void ad_dog_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_stand3);
	// void() ad_dog_stand3 =[ $stand3, ad_dog_stand4 ] {ad_ai_stand();};
	game::self ().state (71.0f, G->ad_dog_stand4);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:107
void ad_dog_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_stand4);
	// void() ad_dog_stand4 =[ $stand4, ad_dog_stand5 ] {ad_ai_stand();};
	game::self ().state (72.0f, G->ad_dog_stand5);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:108
void ad_dog_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_stand5);
	// void() ad_dog_stand5 =[ $stand5, ad_dog_stand6 ] {ad_ai_stand();};
	game::self ().state (73.0f, G->ad_dog_stand6);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:109
void ad_dog_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_stand6);
	// void() ad_dog_stand6 =[ $stand6, ad_dog_stand7 ] {ad_ai_stand();};
	game::self ().state (74.0f, G->ad_dog_stand7);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:110
void ad_dog_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_stand7);
	// void() ad_dog_stand7 =[ $stand7, ad_dog_stand8 ] {ad_ai_stand();};
	game::self ().state (75.0f, G->ad_dog_stand8);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:111
void ad_dog_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_stand8);
	// void() ad_dog_stand8 =[ $stand8, ad_dog_stand9 ] {ad_ai_stand();};
	game::self ().state (76.0f, G->ad_dog_stand9);
	qc::ad_ai_stand ();
}

// ad/ad_mon_dog.qc:112
void ad_dog_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_stand9);
	// void() ad_dog_stand9 =[ $stand9, ad_dog_stand1 ] {
	game::self ().state (77.0f, G->ad_dog_stand1);
	// if (random() < ad_MON_IDLE_ANIMATION) {
	F (OFS_RETURN) = qbi::random ();
	if (F (OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_)
	{
		// self.lip = random();
		F (OFS_RETURN) = qbi::random ();
		game::self ().set (&qfields::lip, F (OFS_RETURN));
		// if (self.lip < 0.2) self.think = ad_dog_idlec1;   // Howling at moon
		if (E (G->self)->lip < 0.200000003f)
		{
			game::self ().set (&qfields::think, G->ad_dog_idlec1);
			// else if (self.lip < 0.4) self.think = ad_dog_idleb1; // sniff ground
		}
		else if (E (G->self)->lip < 0.400000006f)
		{
			game::self ().set (&qfields::think, G->ad_dog_idleb1);
			// else self.think = ad_dog_idlea1;           // Growling
		}
		else
		{
			game::self ().set (&qfields::think, G->ad_dog_idlea1);
			// ad_ai_stand();
		}
	}
	qc::ad_ai_stand ();
	// };
}

// ad/ad_mon_dog.qc:123
void ad_dog_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walk1);
	// void() ad_dog_walk1 =[ $walk1 , ad_dog_walk2 ] {ad_monster_idle_sound(); ad_ai_walk(8);};
	game::self ().state (78.0f, G->ad_dog_walk2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (8.0f);
}

// ad/ad_mon_dog.qc:124
void ad_dog_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walk2);
	// void() ad_dog_walk2 =[ $walk2 , ad_dog_walk3 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(8);};
	game::self ().state (79.0f, G->ad_dog_walk3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (8.0f);
}

// ad/ad_mon_dog.qc:125
void ad_dog_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walk3);
	// void() ad_dog_walk3 =[ $walk3 , ad_dog_walk4 ] {ad_ai_walk(8);};
	game::self ().state (80.0f, G->ad_dog_walk4);
	qc::ad_ai_walk (8.0f);
}

// ad/ad_mon_dog.qc:126
void ad_dog_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walk4);
	// void() ad_dog_walk4 =[ $walk4 , ad_dog_walk5 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(8);};
	game::self ().state (81.0f, G->ad_dog_walk5);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (8.0f);
}

// ad/ad_mon_dog.qc:127
void ad_dog_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walk5);
	// void() ad_dog_walk5 =[ $walk5 , ad_dog_walk6 ] {ad_ai_walk(8);};
	game::self ().state (82.0f, G->ad_dog_walk6);
	qc::ad_ai_walk (8.0f);
}

// ad/ad_mon_dog.qc:128
void ad_dog_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walk6);
	// void() ad_dog_walk6 =[ $walk6 , ad_dog_walk7 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(8);};
	game::self ().state (83.0f, G->ad_dog_walk7);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (8.0f);
}

// ad/ad_mon_dog.qc:129
void ad_dog_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walk7);
	// void() ad_dog_walk7 =[ $walk7 , ad_dog_walk8 ] {ad_ai_walk(8);};
	game::self ().state (84.0f, G->ad_dog_walk8);
	qc::ad_ai_walk (8.0f);
}

// ad/ad_mon_dog.qc:130
void ad_dog_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walk8);
	// void() ad_dog_walk8 =[ $walk8 , ad_dog_walk1 ] {
	game::self ().state (85.0f, G->ad_dog_walk1);
	// if (random() < ad_MON_IDLE_ANIMATION) self.think = ad_dog_walkb1;
	F (OFS_RETURN) = qbi::random ();
	if (F (OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_)
	{
		game::self ().set (&qfields::think, G->ad_dog_walkb1);
	}
	// ad_monster_footstep(ad_FALSE); ad_ai_walk(8);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (8.0f);
	// };
}

// ad/ad_mon_dog.qc:137
void ad_dog_walkb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walkb1);
	// void() ad_dog_walkb1 =[ $walkb1 , ad_dog_walkb2 ] {self.ad_idlebusy = ad_TRUE; ad_monster_idle_sound();ad_ai_walk(8);};
	game::self ().state (118.0f, G->ad_dog_walkb2);
	game::self ().set (&qfields::ad_idlebusy, G->TRUE_);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_walk (8.0f);
}

// ad/ad_mon_dog.qc:138
void ad_dog_walkb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walkb2);
	// void() ad_dog_walkb2 =[ $walkb2 , ad_dog_walkb3 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(8);};
	game::self ().state (119.0f, G->ad_dog_walkb3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (8.0f);
}

// ad/ad_mon_dog.qc:139
void ad_dog_walkb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walkb3);
	// void() ad_dog_walkb3 =[ $walkb3 , ad_dog_walkb4 ] {ad_ai_walk(8);};
	game::self ().state (120.0f, G->ad_dog_walkb4);
	qc::ad_ai_walk (8.0f);
}

// ad/ad_mon_dog.qc:140
void ad_dog_walkb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walkb4);
	// void() ad_dog_walkb4 =[ $walkb4 , ad_dog_walkb5 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(8);};
	game::self ().state (121.0f, G->ad_dog_walkb5);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (8.0f);
}

// ad/ad_mon_dog.qc:141
void ad_dog_walkb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walkb5);
	// void() ad_dog_walkb5 =[ $walkb5 , ad_dog_walkb6 ] {ad_ai_walk(8);};
	game::self ().state (122.0f, G->ad_dog_walkb6);
	qc::ad_ai_walk (8.0f);
}

// ad/ad_mon_dog.qc:142
void ad_dog_walkb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walkb6);
	// void() ad_dog_walkb6 =[ $walkb6 , ad_dog_walkb7 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(8);};
	game::self ().state (123.0f, G->ad_dog_walkb7);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (8.0f);
}

// ad/ad_mon_dog.qc:143
void ad_dog_walkb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walkb7);
	// void() ad_dog_walkb7 =[ $walkb7 , ad_dog_walkb8 ] {ad_ai_walk(8);};
	game::self ().state (124.0f, G->ad_dog_walkb8);
	qc::ad_ai_walk (8.0f);
}

// ad/ad_mon_dog.qc:144
void ad_dog_walkb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walkb8);
	// void() ad_dog_walkb8 =[ $walkb8 , ad_dog_walk1 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(8);};
	game::self ().state (125.0f, G->ad_dog_walk1);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_walk (8.0f);
}

// ad/ad_mon_dog.qc:147
void ad_dog_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_run1);
	// void() ad_dog_run1  =[ $run1  , ad_dog_run2 ] {ad_monster_idle_sound(); ad_ai_run(16);};
	game::self ().state (48.0f, G->ad_dog_run2);
	qc::ad_monster_idle_sound (game::self ());
	qc::ad_ai_run (16.0f);
}

// ad/ad_mon_dog.qc:148
void ad_dog_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_run2);
	// void() ad_dog_run2  =[ $run2  , ad_dog_run3 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(32);};
	game::self ().state (49.0f, G->ad_dog_run3);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (32.0f);
}

// ad/ad_mon_dog.qc:149
void ad_dog_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_run3);
	// void() ad_dog_run3  =[ $run3  , ad_dog_run4 ] {ad_ai_run(32);};
	game::self ().state (50.0f, G->ad_dog_run4);
	qc::ad_ai_run (32.0f);
}

// ad/ad_mon_dog.qc:150
void ad_dog_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_run4);
	// void() ad_dog_run4  =[ $run4  , ad_dog_run5 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(20);};
	game::self ().state (51.0f, G->ad_dog_run5);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (20.0f);
}

// ad/ad_mon_dog.qc:151
void ad_dog_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_run5);
	// void() ad_dog_run5  =[ $run5  , ad_dog_run6 ] {ad_ai_run(64);};
	game::self ().state (52.0f, G->ad_dog_run6);
	qc::ad_ai_run (64.0f);
}

// ad/ad_mon_dog.qc:152
void ad_dog_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_run6);
	// void() ad_dog_run6  =[ $run6  , ad_dog_run7 ] {ad_ai_run(32);};
	game::self ().state (53.0f, G->ad_dog_run7);
	qc::ad_ai_run (32.0f);
}

// ad/ad_mon_dog.qc:153
void ad_dog_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_run7);
	// void() ad_dog_run7  =[ $run7  , ad_dog_run8 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(16);};
	game::self ().state (54.0f, G->ad_dog_run8);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (16.0f);
}

// ad/ad_mon_dog.qc:154
void ad_dog_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_run8);
	// void() ad_dog_run8  =[ $run8  , ad_dog_run9 ] {ad_ai_run(32);};
	game::self ().state (55.0f, G->ad_dog_run9);
	qc::ad_ai_run (32.0f);
}

// ad/ad_mon_dog.qc:155
void ad_dog_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_run9);
	// void() ad_dog_run9  =[ $run9  , ad_dog_run10 ] {ad_ai_run(32);};
	game::self ().state (56.0f, G->ad_dog_run10);
	qc::ad_ai_run (32.0f);
}

// ad/ad_mon_dog.qc:156
void ad_dog_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_run10);
	// void() ad_dog_run10 =[ $run10  , ad_dog_run11 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(20);};
	game::self ().state (57.0f, G->ad_dog_run11);
	qc::ad_monster_footstep (game::self (), G->cVR_OffHand);
	qc::ad_ai_run (20.0f);
}

// ad/ad_mon_dog.qc:157
void ad_dog_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_run11);
	// void() ad_dog_run11 =[ $run11  , ad_dog_run12 ] {ad_ai_run(64);};
	game::self ().state (58.0f, G->ad_dog_run12);
	qc::ad_ai_run (64.0f);
}

// ad/ad_mon_dog.qc:158
void ad_dog_run12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_run12);
	// void() ad_dog_run12 =[ $run12  , ad_dog_run1 ] {ad_ai_run(32);};
	game::self ().state (59.0f, G->ad_dog_run1);
	qc::ad_ai_run (32.0f);
}

// ad/ad_mon_dog.qc:168
void ad_dog_bite ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_bite);
	float ad_ldmg;
	int t0;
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
	// ad_ai_charge(10);        // Get closer for extra bite
	qc::ad_ai_charge (game::self (), 10.0f);
	// ad_ai_damagebreakable(10);      // Damage any breakables
	qc::ad_ai_damagebreakable (10.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEEDOG,ad_FALSE), ad_FALSE, ad_FALSE)) return; // Too far away // AD support: reach and melee arc (fight.qc VR_Mel
	F (OFS_PARM0) = qc::ad_ai_checkmelee (game::self (), G->VR_TD_FROM_, G->cVR_OffHand);
	F (OFS_PARM1) = G->cVR_OffHand;
	F (OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL (538496, 3, qct::VR_MeleeBlow);
	if (!QI (F (OFS_RETURN)))
	{
		return;
	}
	// if (!self.enemy.takedamage) return;
	if (!QI (E (E (G->self)->enemy)->takedamage))
	{
		return;
	}
	// ad_ldmg = (random() + random() + random()) * 8;
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	ad_ldmg = QF (t0) * 8.0f;
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ad_ldmg, G->TRUE_);
	// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
	if (E (G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff (Ent (QI (E (G->self)->enemy.bits ())));
	}
	// ad_spawn_touchblood (self, self.enemy, ad_ldmg*3);
	qc::ad_spawn_touchblood (G->self, Ent (QI (E (G->self)->enemy.bits ())), ad_ldmg * 3.0f);
	// };
}

// ad/ad_mon_dog.qc:194
void ad_dog_atta1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_atta1);
	// void() ad_dog_atta1 =[ $attack1, ad_dog_atta2 ] {ad_ai_charge(10);};
	self.state (0.0f, G->ad_dog_atta2);
	qc::ad_ai_charge (self, 10.0f);
}

// ad/ad_mon_dog.qc:195
void ad_dog_atta2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_atta2);
	// void() ad_dog_atta2 =[ $attack2, ad_dog_atta3 ] {ad_ai_charge(10);};
	self.state (1.0f, G->ad_dog_atta3);
	qc::ad_ai_charge (self, 10.0f);
}

// ad/ad_mon_dog.qc:196
void ad_dog_atta3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_atta3);
	// void() ad_dog_atta3 =[ $attack3, ad_dog_atta4 ] {ad_ai_charge(10);};
	self.state (2.0f, G->ad_dog_atta4);
	qc::ad_ai_charge (self, 10.0f);
}

// ad/ad_mon_dog.qc:197
void ad_dog_atta4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_atta4);
	// void() ad_dog_atta4 =[ $attack4, ad_dog_atta5 ] {
	game::self ().state (3.0f, G->ad_dog_atta5);
	// sound (self, ad_CHAN_VOICE, "dog/dattack1.wav", 1, ad_ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::dog_dattack1_wav, 1.0f, G->TRUE_);
	// ad_dog_bite();};
	qc::ad_dog_bite ();
}

// ad/ad_mon_dog.qc:200
void ad_dog_atta5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_atta5);
	// void() ad_dog_atta5 =[ $attack5, ad_dog_atta6 ] {ad_ai_charge(10);};
	self.state (4.0f, G->ad_dog_atta6);
	qc::ad_ai_charge (self, 10.0f);
}

// ad/ad_mon_dog.qc:201
void ad_dog_atta6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_atta6);
	// void() ad_dog_atta6 =[ $attack6, ad_dog_atta7 ] {ad_ai_charge(10);};
	self.state (5.0f, G->ad_dog_atta7);
	qc::ad_ai_charge (self, 10.0f);
}

// ad/ad_mon_dog.qc:202
void ad_dog_atta7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_atta7);
	// void() ad_dog_atta7 =[ $attack7, ad_dog_atta8 ] {ad_monster_footstep(ad_FALSE);ad_ai_charge(10);};
	self.state (6.0f, G->ad_dog_atta8);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
	qc::ad_ai_charge (self, 10.0f);
}

// ad/ad_mon_dog.qc:203
void ad_dog_atta8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_atta8);
	// void() ad_dog_atta8 =[ $attack8, ad_dog_run1 ] {ad_ai_charge(10);};
	self.state (7.0f, G->ad_dog_run1);
	qc::ad_ai_charge (self, 10.0f);
}

// ad/ad_mon_dog.qc:209
void ad_Dog_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Dog_JumpTouch);
	float ad_ldmg, t0;
	// if (self.health < 1) return;
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// ad_ai_jumpbreakable(20);   // Damage any breakables
	qc::ad_ai_jumpbreakable (20.0f);
	// self.touch = ad_SUB_Null;   // No more touching
	game::self ().set (&qfields::touch, G->ad_SUB_Null);
	// self.count = self.count + 1; // Total amount of touch jumps
	game::self ().set (&qfields::count, E (G->self)->count + 1.0f);
	// self.think = self.ad_th_jumpexit; // Exit frame
	game::self ().set (&qfields::think, E (G->self)->ad_th_jumpexit);
	// if (self.ad_jumptouch == other) self.jump_flag = time + ad_MONAI_JUMPTIMEOUT;
	if (E (G->self)->ad_jumptouch == G->other)
	{
		game::self ().set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
	}
	// self.ad_jumptouch = other;   // Keep track of touch target
	game::self ().set (&qfields::ad_jumptouch, G->other);
	// if (self.ad_classtype != other.ad_classtype && other.takedamage) {
	t0 = E (G->self)->ad_classtype != E (G->other)->ad_classtype;
	if (t0 && E (G->other)->takedamage)
	{
		// if ( vlen(self.velocity) > 300 ) {
		t0 = qbi::vlen (E (G->self)->velocity) > 300.0f;
		if (QI (t0))
		{
			// ad_ldmg = 10 + 10*random();
			t0 = 10.0f * qbi::random ();
			ad_ldmg = 10.0f + t0;
			// ad_T_Damage (other, self, self, ad_ldmg, ad_DAMARMOR);
			qc::ad_T_Damage (G->other, G->self, G->self, ad_ldmg, G->TRUE_);
			// ad_spawn_touchblood (self.enemy, self.enemy, ad_ldmg*3);
			qc::ad_spawn_touchblood (Ent (QI (E (G->self)->enemy.bits ())),
			                         Ent (QI (E (G->self)->enemy.bits ())),
			                         ad_ldmg * 3.0f);
			// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
			if (E (G->self)->ad_poisonous != 0.0f)
			{
				qc::ad_PoisonDeBuff (Ent (QI (E (G->self)->enemy.bits ())));
			}
			// if (self.health < 1) return; // QVR: dead of its own blow (a barrel's blast): its death's frames stand (VR_Leap_BlowEnded)
		}
	}
	if (E (G->self)->health < 1.0f)
	{
		return;
	}
	// if (!checkbottom(self)) {
	t0 = bi::checkbottom (G->self);
	if (!QI (t0))
	{
		// if (self.flags & ad_FL_ONGROUND) {
		if ((float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// if (self.count < 2)  self.think = self.ad_th_jump;
			if (E (G->self)->count < 2.0f)
			{
				game::self ().set (&qfields::think, E (G->self)->ad_th_jump);
			}
			// self.nextthink = time + 0.1;
		}
	}
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// ad/ad_mon_dog.qc:251
void ad_dog_leap1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_leap1);
	// void() ad_dog_leap1 =[ $leap1,  ad_dog_leap2 ] {ad_ai_face();};
	self.state (60.0f, G->ad_dog_leap2);
	qc::ad_ai_face (self);
}

// ad/ad_mon_dog.qc:252
void ad_dog_leap2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_leap2);
	int t0;
	glm::vec3 v0;
	// void() ad_dog_leap2 =[ $leap2,  ad_dog_leap3 ] {
	self.state (61.0f, G->ad_dog_leap3);
	// ad_ai_face();
	qc::ad_ai_face (self);
	// self.jump_flag = time; // No jump time limits
	self.set (&qfields::jump_flag, G->time);
	// self.touch = ad_Dog_JumpTouch;
	self.set (&qfields::touch, G->ad_Dog_JumpTouch);
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// self.velocity = (v_forward*self.ad_jumpdist_x) + ('0 0 1'*self.ad_jumpdist_z);
	v0 = G->v_forward * self->ad_jumpdist.x;
	v0 = v0 + (glm::vec3 (0.0f, 0.0f, 1.0f) * self->ad_jumpdist.z);
	self.set (&qfields::velocity, v0);
	// self.origin_z = self.origin_z + 4;
	QSETF (self, fld::origin_z, 538664, self->origin.z + 4.0f);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = QI (self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_));
	self.set (&qfields::flags, QF (t0));
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_dog.qc:264
void ad_dog_leap3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_leap3);
	// void() ad_dog_leap3 =[ $leap3,  ad_dog_leap4 ] {};
	game::self ().state (62.0f, G->ad_dog_leap4);
}

// ad/ad_mon_dog.qc:265
void ad_dog_leap4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_leap4);
	// void() ad_dog_leap4 =[ $leap4,  ad_dog_leap5 ] {};
	game::self ().state (63.0f, G->ad_dog_leap5);
}

// ad/ad_mon_dog.qc:266
void ad_dog_leap5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_leap5);
	// void() ad_dog_leap5 =[ $leap5,  ad_dog_leap6 ] {};
	game::self ().state (64.0f, G->ad_dog_leap6);
}

// ad/ad_mon_dog.qc:267
void ad_dog_leap6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_leap6);
	float t0, t1;
	// void() ad_dog_leap6 =[ $leap6,  ad_dog_leap6 ] {
	self.state (65.0f, G->ad_dog_leap6);
	// if (ad_CheckZeroVector(self.velocity) || self.oldorigin == self.origin) {
	t0 = qc::ad_CheckZeroVector (self->velocity);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = qveq (self->oldorigin, self->origin);
	}
	if (t0 || t1)
	{
		// self.ideal_yaw = random() * 360; //random jump angle
		t0 = qbi::random () * 360.0f;
		self.set (&qfields::ideal_yaw, t0);
		// self.think = ad_dog_leap2;
		self.set (&qfields::think, G->ad_dog_leap2);
	}
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_dog.qc:275
void ad_dog_leap7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_leap7);
	// void() ad_dog_leap7 =[ $leap7,  ad_dog_leap8 ] {ad_monster_footstep(ad_FALSE);};
	self.state (66.0f, G->ad_dog_leap8);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_dog.qc:276
void ad_dog_leap8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_leap8);
	// void() ad_dog_leap8 =[ $leap8,  ad_dog_leap9 ] {ad_monster_footstep(ad_FALSE);};
	self.state (67.0f, G->ad_dog_leap9);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_dog.qc:277
void ad_dog_leap9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_leap9);
	// void() ad_dog_leap9 =[ $leap9,  ad_dog_run1 ] {ad_ai_resetangles();};
	self.state (68.0f, G->ad_dog_run1);
	qc::ad_ai_resetangles (self);
}

// ad/ad_mon_dog.qc:282
void ad_dog_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_pain1);
	// void() ad_dog_pain1 =[ $pain1 , ad_dog_pain2 ] {};
	game::self ().state (26.0f, G->ad_dog_pain2);
}

// ad/ad_mon_dog.qc:283
void ad_dog_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_pain2);
	// void() ad_dog_pain2 =[ $pain2 , ad_dog_pain3 ] {};
	game::self ().state (27.0f, G->ad_dog_pain3);
}

// ad/ad_mon_dog.qc:284
void ad_dog_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_pain3);
	// void() ad_dog_pain3 =[ $pain3 , ad_dog_pain4 ] {};
	game::self ().state (28.0f, G->ad_dog_pain4);
}

// ad/ad_mon_dog.qc:285
void ad_dog_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_pain4);
	// void() ad_dog_pain4 =[ $pain4 , ad_dog_pain5 ] {};
	game::self ().state (29.0f, G->ad_dog_pain5);
}

// ad/ad_mon_dog.qc:286
void ad_dog_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_pain5);
	// void() ad_dog_pain5 =[ $pain5 , ad_dog_pain6 ] {};
	game::self ().state (30.0f, G->ad_dog_pain6);
}

// ad/ad_mon_dog.qc:287
void ad_dog_pain6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_pain6);
	// void() ad_dog_pain6 =[ $pain6 , ad_dog_run1 ] {ad_monster_footstep(ad_FALSE);};
	self.state (31.0f, G->ad_dog_run1);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_dog.qc:290
void ad_dog_painb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb1);
	// void() ad_dog_painb1 =[ $painb1 , ad_dog_painb2 ] {};
	game::self ().state (32.0f, G->ad_dog_painb2);
}

// ad/ad_mon_dog.qc:291
void ad_dog_painb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb2);
	// void() ad_dog_painb2 =[ $painb2 , ad_dog_painb3 ] {};
	game::self ().state (33.0f, G->ad_dog_painb3);
}

// ad/ad_mon_dog.qc:292
void ad_dog_painb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb3);
	// void() ad_dog_painb3 =[ $painb3 , ad_dog_painb4 ] {ad_ai_pain(4);};
	game::self ().state (34.0f, G->ad_dog_painb4);
	qc::ad_ai_pain (game::self (), 4.0f);
}

// ad/ad_mon_dog.qc:293
void ad_dog_painb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb4);
	// void() ad_dog_painb4 =[ $painb4 , ad_dog_painb5 ] {ad_ai_pain(12);};
	game::self ().state (35.0f, G->ad_dog_painb5);
	qc::ad_ai_pain (game::self (), 12.0f);
}

// ad/ad_mon_dog.qc:294
void ad_dog_painb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb5);
	// void() ad_dog_painb5 =[ $painb5 , ad_dog_painb6 ] {ad_ai_pain(12);};
	game::self ().state (36.0f, G->ad_dog_painb6);
	qc::ad_ai_pain (game::self (), 12.0f);
}

// ad/ad_mon_dog.qc:295
void ad_dog_painb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb6);
	// void() ad_dog_painb6 =[ $painb6 , ad_dog_painb7 ] {ad_ai_pain(2);};
	game::self ().state (37.0f, G->ad_dog_painb7);
	qc::ad_ai_pain (game::self (), 2.0f);
}

// ad/ad_mon_dog.qc:296
void ad_dog_painb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb7);
	// void() ad_dog_painb7 =[ $painb7 , ad_dog_painb8 ] {};
	game::self ().state (38.0f, G->ad_dog_painb8);
}

// ad/ad_mon_dog.qc:297
void ad_dog_painb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb8);
	// void() ad_dog_painb8 =[ $painb8 , ad_dog_painb9 ] {ad_ai_pain(4);};
	game::self ().state (39.0f, G->ad_dog_painb9);
	qc::ad_ai_pain (game::self (), 4.0f);
}

// ad/ad_mon_dog.qc:298
void ad_dog_painb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb9);
	// void() ad_dog_painb9 =[ $painb9 , ad_dog_painb10 ] {};
	game::self ().state (40.0f, G->ad_dog_painb10);
}

// ad/ad_mon_dog.qc:299
void ad_dog_painb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb10);
	// void() ad_dog_painb10 =[ $painb10 , ad_dog_painb11 ] {ad_ai_pain(10);};
	game::self ().state (41.0f, G->ad_dog_painb11);
	qc::ad_ai_pain (game::self (), 10.0f);
}

// ad/ad_mon_dog.qc:300
void ad_dog_painb11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb11);
	// void() ad_dog_painb11 =[ $painb11 , ad_dog_painb12 ] {ad_monster_footstep(ad_FALSE);};
	self.state (42.0f, G->ad_dog_painb12);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_dog.qc:301
void ad_dog_painb12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb12);
	// void() ad_dog_painb12 =[ $painb12 , ad_dog_painb13 ] {ad_monster_footstep(ad_FALSE);};
	self.state (43.0f, G->ad_dog_painb13);
	qc::ad_monster_footstep (self, G->cVR_OffHand);
}

// ad/ad_mon_dog.qc:302
void ad_dog_painb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb13);
	// void() ad_dog_painb13 =[ $painb13 , ad_dog_painb14 ] {};
	game::self ().state (44.0f, G->ad_dog_painb14);
}

// ad/ad_mon_dog.qc:303
void ad_dog_painb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb14);
	// void() ad_dog_painb14 =[ $painb14 , ad_dog_painb15 ] {};
	game::self ().state (45.0f, G->ad_dog_painb15);
}

// ad/ad_mon_dog.qc:304
void ad_dog_painb15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb15);
	// void() ad_dog_painb15 =[ $painb15 , ad_dog_painb16 ] {};
	game::self ().state (46.0f, G->ad_dog_painb16);
}

// ad/ad_mon_dog.qc:305
void ad_dog_painb16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb16);
	// void() ad_dog_painb16 =[ $painb16 , ad_dog_run1 ] {};
	game::self ().state (47.0f, G->ad_dog_run1);
}

// ad/ad_mon_dog.qc:309
void ad_dog_pain (Ent self, Ent, Ent ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_pain);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check (self, ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, self->ad_pain_sound, 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) {
		t0 = self->ad_pain_check == 1.0f;
		if (!QI (t0))
		{
			t1 = self->ad_pain_check == 2.0f;
		}
		if (t0 || t1)
		{
			// if (random() > 0.5) ad_dog_pain1 ();
			t0 = qbi::random () > 0.5f;
			if (QI (t0))
			{
				qc::ad_dog_pain1 ();
				// };
				return;
			}
			// ad_dog_painb1 ();      // roll over
			qc::ad_dog_painb1 ();
			// self.ad_pain_finished = time + 2;  // long animation
			self.set (&qfields::ad_pain_finished, G->time + 2.0f);
		}
		// };
	}
}

// ad/ad_mon_dog.qc:328
void ad_dog_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_die1);
	// void() ad_dog_die1  =[ $death1, ad_dog_die2 ] {};
	game::self ().state (8.0f, G->ad_dog_die2);
}

// ad/ad_mon_dog.qc:329
void ad_dog_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_die2);
	// void() ad_dog_die2  =[ $death2, ad_dog_die3 ] {ad_monster_check_gib();};
	game::self ().state (9.0f, G->ad_dog_die3);
	qc::ad_monster_check_gib ();
}

// ad/ad_mon_dog.qc:330
void ad_dog_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_die3);
	// void() ad_dog_die3  =[ $death3, ad_dog_die4 ] {ad_monster_check_gib();
	game::self ().state (10.0f, G->ad_dog_die4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_dog.qc:332
void ad_dog_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_die4);
	// void() ad_dog_die4  =[ $death4, ad_dog_die5 ] {};
	game::self ().state (11.0f, G->ad_dog_die5);
}

// ad/ad_mon_dog.qc:333
void ad_dog_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_die5);
	// void() ad_dog_die5  =[ $death5, ad_dog_die6 ] {};
	game::self ().state (12.0f, G->ad_dog_die6);
}

// ad/ad_mon_dog.qc:334
void ad_dog_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_die6);
	// void() ad_dog_die6  =[ $death6, ad_dog_die7 ] {};
	game::self ().state (13.0f, G->ad_dog_die7);
}

// ad/ad_mon_dog.qc:335
void ad_dog_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_die7);
	// void() ad_dog_die7  =[ $death7, ad_dog_die8 ] {};
	game::self ().state (14.0f, G->ad_dog_die8);
}

// ad/ad_mon_dog.qc:336
void ad_dog_die8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_die8);
	// void() ad_dog_die8  =[ $death8, ad_dog_die9 ] {ad_monster_death_postcheck();};
	self.state (15.0f, G->ad_dog_die9);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_dog.qc:337
void ad_dog_die9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_die9);
	// void() ad_dog_die9  =[ $death9, ad_dog_die9 ] {ad_monster_deadbody_check();};
	self.state (16.0f, G->ad_dog_die9);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_dog.qc:340
void ad_dog_dieb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_dieb1);
	// void() ad_dog_dieb1  =[ $deathb1, ad_dog_dieb2 ] {};
	game::self ().state (17.0f, G->ad_dog_dieb2);
}

// ad/ad_mon_dog.qc:341
void ad_dog_dieb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_dieb2);
	// void() ad_dog_dieb2  =[ $deathb2, ad_dog_dieb3 ] {ad_monster_check_gib();};
	game::self ().state (18.0f, G->ad_dog_dieb3);
	qc::ad_monster_check_gib ();
}

// ad/ad_mon_dog.qc:342
void ad_dog_dieb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_dieb3);
	// void() ad_dog_dieb3  =[ $deathb3, ad_dog_dieb4 ] {ad_monster_check_gib();
	game::self ().state (19.0f, G->ad_dog_dieb4);
	qc::ad_monster_check_gib ();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_dog.qc:344
void ad_dog_dieb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_dieb4);
	// void() ad_dog_dieb4  =[ $deathb4, ad_dog_dieb5 ] {};
	game::self ().state (20.0f, G->ad_dog_dieb5);
}

// ad/ad_mon_dog.qc:345
void ad_dog_dieb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_dieb5);
	// void() ad_dog_dieb5  =[ $deathb5, ad_dog_dieb6 ] {};
	game::self ().state (21.0f, G->ad_dog_dieb6);
}

// ad/ad_mon_dog.qc:346
void ad_dog_dieb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_dieb6);
	// void() ad_dog_dieb6  =[ $deathb6, ad_dog_dieb7 ] {};
	game::self ().state (22.0f, G->ad_dog_dieb7);
}

// ad/ad_mon_dog.qc:347
void ad_dog_dieb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_dieb7);
	// void() ad_dog_dieb7  =[ $deathb7, ad_dog_dieb8 ] {};
	game::self ().state (23.0f, G->ad_dog_dieb8);
}

// ad/ad_mon_dog.qc:348
void ad_dog_dieb8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_dieb8);
	// void() ad_dog_dieb8  =[ $deathb8, ad_dog_dieb9 ] {ad_monster_death_postcheck();};
	self.state (24.0f, G->ad_dog_dieb9);
	qc::ad_monster_death_postcheck (self);
}

// ad/ad_mon_dog.qc:349
void ad_dog_dieb9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_dieb9);
	// void() ad_dog_dieb9  =[ $deathb9, ad_dog_dieb9 ] {ad_monster_deadbody_check();};
	self.state (25.0f, G->ad_dog_dieb9);
	qc::ad_monster_deadbody_check (self);
}

// ad/ad_mon_dog.qc:353
void ad_dog_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_die);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck ();
	// if (!self.ad_gibbed) {
	if (!QI (E (G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "dog/ddeath.wav", 1, ad_ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::dog_ddeath_wav, 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_dog_die1 ();
		t0 = qbi::random () > 0.5f;
		if (QI (t0))
		{
			qc::ad_dog_die1 ();
			// };
			return;
		}
		// else ad_dog_dieb1 ();
		qc::ad_dog_dieb1 ();
	}
	// };
}

// ad/ad_mon_dog.qc:370
void ad_monster_dog ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_dog);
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
	// self.mdl = "progs/mon_dog.mdl";
	game::self ().set (&qfields::mdl, qstr::progs_mon_dog_mdl);
	// self.ad_headmdl = "progs/h_dog.mdl";
	game::self ().set (&qfields::ad_headmdl, qstr::progs_h_dog_mdl);
	// precache_model (self.mdl);
	bi::precache_model (E (G->self)->mdl);
	// precache_model (self.ad_headmdl);
	bi::precache_model (E (G->self)->ad_headmdl);
	// self.ad_idle_sound = "dog/idle.wav";
	game::self ().set (&qfields::ad_idle_sound, qstr::dog_idle_wav);
	// precache_sound (self.ad_idle_sound);
	bi::precache_sound (E (G->self)->ad_idle_sound);
	// precache_sound ("dog/dattack1.wav");
	bi::precache_sound (qstr::dog_dattack1_wav);
	// precache_sound ("dog/ddeath.wav");
	bi::precache_sound (qstr::dog_ddeath_wav);
	// self.ad_pain_sound = "dog/dpain1.wav";
	game::self ().set (&qfields::ad_pain_sound, qstr::dog_dpain1_wav);
	// precache_sound (self.ad_pain_sound);
	bi::precache_sound (E (G->self)->ad_pain_sound);
	// self.ad_sight_sound = "dog/dsight.wav";
	game::self ().set (&qfields::ad_sight_sound, qstr::dog_dsight_wav);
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
	// self.ad_idmins = '-32 -32 -24';  // Original mega large bbox
	game::self ().set (&qfields::ad_idmins, glm::vec3 (-32.0f, -32.0f, -24.0f));
	// self.ad_idmaxs = '32 32 40';
	game::self ().set (&qfields::ad_idmaxs, glm::vec3 (32.0f, 32.0f, 40.0f));
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_DOG;
	if (E (G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, G->VR_MELEE_JUMP_);
	}
	// if (self.health < 1) self.health = ad_HP_MONDOG;
	if (E (G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, G->IID_ROCKETS_);
	}
	// self.ad_gibhealth = -35;
	game::self ().set (&qfields::ad_gibhealth, -35.0f);
	// self.ad_gibbed = ad_FALSE;
	game::self ().set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 10;    // Easy response to pain
	game::self ().set (&qfields::ad_pain_flinch, 10.0f);
	// self.ad_steptype = ad_FS_TYPESLOW;  // Tiny feet
	game::self ().set (&qfields::ad_steptype, G->TRUE_);
	// self.ad_blockudeath = ad_TRUE;   // No humanoid death sound
	game::self ().set (&qfields::ad_blockudeath, G->TRUE_);
	// self.ad_meleeoffset = '24 0 10';  // Bite attack offset
	game::self ().set (&qfields::ad_meleeoffset, glm::vec3 (24.0f, 0.0f, 10.0f));
	// self.ad_deathstring = " was mauled by a Rottweiler\n";
	game::self ().set (&qfields::ad_deathstring, qstr::was_mauled_by_a_rottweiler_nl);
	// if (ad_CheckZeroVector(self.ad_jumpdist)) self.ad_jumpdist = '300 0 200';
	t0 = qc::ad_CheckZeroVector (E (G->self)->ad_jumpdist) != 0.0f;
	if (QI (t0))
	{
		game::self ().set (&qfields::ad_jumpdist, glm::vec3 (300.0f, 0.0f, 200.0f));
	}
	// if (self.ad_jumprange_x <= 0) self.ad_jumprange_x = ad_MONAI_JUMPDOGNEAR;
	if (E (G->self)->ad_jumprange.x <= 0.0f)
	{
		QSETF (G->self, fld::ad_jumprange_x, 538948, G->VR_TD_FROM_);
	}
	// if (self.ad_jumprange_y <= self.ad_jumprange_x) self.ad_jumprange_y = ad_MONAI_JUMPDOGFAR;
	if (E (G->self)->ad_jumprange.y <= E (G->self)->ad_jumprange.x)
	{
		QSETF (G->self, fld::ad_jumprange_y, 538954, G->MIN_CHARMER_DISTANCE_);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	game::self ().set (&qfields::ad_resist_nails, 0.0f);
	game::self ().set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	game::self ().set (&qfields::ad_resist_cells, 0.0f);
	game::self ().set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_DogCheckAttack;
	game::self ().set (&qfields::ad_th_checkattack, G->ad_DogCheckAttack);
	// self.ad_th_stand = ad_dog_stand1;
	game::self ().set (&qfields::ad_th_stand, G->ad_dog_stand1);
	// self.ad_th_walk = ad_dog_walk1;
	game::self ().set (&qfields::ad_th_walk, G->ad_dog_walk1);
	// self.ad_th_run = ad_dog_run1;
	game::self ().set (&qfields::ad_th_run, G->ad_dog_run1);
	// self.ad_th_pain = ad_dog_pain;
	game::self ().set (&qfields::ad_th_pain, G->ad_dog_pain);
	// self.ad_th_die = ad_dog_die;
	game::self ().set (&qfields::ad_th_die, G->ad_dog_die);
	// self.ad_th_melee = ad_dog_atta1;
	game::self ().set (&qfields::ad_th_melee, G->ad_dog_atta1);
	// self.ad_th_jump = ad_dog_leap1;
	game::self ().set (&qfields::ad_th_jump, G->ad_dog_leap1);
	// self.ad_th_jumpexit = ad_dog_leap8;
	game::self ().set (&qfields::ad_th_jumpexit, G->ad_dog_leap8);
	// self.ad_classtype = ad_CT_MONDOG;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONDOG);
	// self.ad_classgroup = ad_CG_DOG;
	game::self ().set (&qfields::ad_classgroup, G->ad_CT_STORYBOOK);
	// self.ad_classmove = ad_MON_MOVEWALK;
	game::self ().set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start ();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_dog_idlea1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlea1 ();
	QCPP_DONEG ();
}
void ad_dog_idlea2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlea2 ();
	QCPP_DONEG ();
}
void ad_dog_idlea3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlea3 ();
	QCPP_DONEG ();
}
void ad_dog_idlea4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlea4 ();
	QCPP_DONEG ();
}
void ad_dog_idlea5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlea5 ();
	QCPP_DONEG ();
}
void ad_dog_idlea6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlea6 ();
	QCPP_DONEG ();
}
void ad_dog_idlea7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlea7 ();
	QCPP_DONEG ();
}
void ad_dog_idlea8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlea8 ();
	QCPP_DONEG ();
}
void ad_dog_idlea9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlea9 ();
	QCPP_DONEG ();
}
void ad_dog_idlea10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlea10 ();
	QCPP_DONEG ();
}
void ad_dog_idlea11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlea11 ();
	QCPP_DONEG ();
}
void ad_dog_idlea12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlea12 ();
	QCPP_DONEG ();
}
void ad_dog_idlea13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlea13 ();
	QCPP_DONEG ();
}
void ad_dog_idlea14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlea14 ();
	QCPP_DONEG ();
}
void ad_dog_idlea15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlea15 ();
	QCPP_DONEG ();
}
void ad_dog_idlea16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlea16 ();
	QCPP_DONEG ();
}
void ad_dog_idlea17 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlea17 ();
	QCPP_DONEG ();
}
void ad_dog_idlea18 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlea18 ();
	QCPP_DONEG ();
}
void ad_dog_idleb1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idleb1 ();
	QCPP_DONEG ();
}
void ad_dog_idleb2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idleb2 ();
	QCPP_DONEG ();
}
void ad_dog_idleb3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idleb3 ();
	QCPP_DONEG ();
}
void ad_dog_idleb4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idleb4 ();
	QCPP_DONEG ();
}
void ad_dog_idleb5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idleb5 ();
	QCPP_DONEG ();
}
void ad_dog_idleb6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idleb6 ();
	QCPP_DONEG ();
}
void ad_dog_idleb7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idleb7 ();
	QCPP_DONEG ();
}
void ad_dog_idleb8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idleb8 ();
	QCPP_DONEG ();
}
void ad_dog_idleb9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idleb9 ();
	QCPP_DONEG ();
}
void ad_dog_idleb10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idleb10 ();
	QCPP_DONEG ();
}
void ad_dog_idleb11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idleb11 ();
	QCPP_DONEG ();
}
void ad_dog_idleb12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idleb12 ();
	QCPP_DONEG ();
}
void ad_dog_idleb13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idleb13 ();
	QCPP_DONEG ();
}
void ad_dog_idleb14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idleb14 ();
	QCPP_DONEG ();
}
void ad_dog_idlec1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlec1 ();
	QCPP_DONEG ();
}
void ad_dog_idlec2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlec2 ();
	QCPP_DONEG ();
}
void ad_dog_idlec3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlec3 ();
	QCPP_DONEG ();
}
void ad_dog_idlec4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlec4 ();
	QCPP_DONEG ();
}
void ad_dog_idlec5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlec5 ();
	QCPP_DONEG ();
}
void ad_dog_idlec6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlec6 ();
	QCPP_DONEG ();
}
void ad_dog_idlec7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlec7 ();
	QCPP_DONEG ();
}
void ad_dog_idlec8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlec8 ();
	QCPP_DONEG ();
}
void ad_dog_idlec9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlec9 ();
	QCPP_DONEG ();
}
void ad_dog_idlec10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlec10 ();
	QCPP_DONEG ();
}
void ad_dog_idlec11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlec11 ();
	QCPP_DONEG ();
}
void ad_dog_idlec12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlec12 ();
	QCPP_DONEG ();
}
void ad_dog_idlec13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlec13 ();
	QCPP_DONEG ();
}
void ad_dog_idlec14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_idlec14 ();
	QCPP_DONEG ();
}
void ad_dog_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_stand1 ();
	QCPP_DONEG ();
}
void ad_dog_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_stand2 ();
	QCPP_DONEG ();
}
void ad_dog_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_stand3 ();
	QCPP_DONEG ();
}
void ad_dog_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_stand4 ();
	QCPP_DONEG ();
}
void ad_dog_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_stand5 ();
	QCPP_DONEG ();
}
void ad_dog_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_stand6 ();
	QCPP_DONEG ();
}
void ad_dog_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_stand7 ();
	QCPP_DONEG ();
}
void ad_dog_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_stand8 ();
	QCPP_DONEG ();
}
void ad_dog_stand9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_stand9 ();
	QCPP_DONEG ();
}
void ad_dog_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_walk1 ();
	QCPP_DONEG ();
}
void ad_dog_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_walk2 ();
	QCPP_DONEG ();
}
void ad_dog_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_walk3 ();
	QCPP_DONEG ();
}
void ad_dog_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_walk4 ();
	QCPP_DONEG ();
}
void ad_dog_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_walk5 ();
	QCPP_DONEG ();
}
void ad_dog_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_walk6 ();
	QCPP_DONEG ();
}
void ad_dog_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_walk7 ();
	QCPP_DONEG ();
}
void ad_dog_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_walk8 ();
	QCPP_DONEG ();
}
void ad_dog_walkb1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_walkb1 ();
	QCPP_DONEG ();
}
void ad_dog_walkb2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_walkb2 ();
	QCPP_DONEG ();
}
void ad_dog_walkb3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_walkb3 ();
	QCPP_DONEG ();
}
void ad_dog_walkb4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_walkb4 ();
	QCPP_DONEG ();
}
void ad_dog_walkb5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_walkb5 ();
	QCPP_DONEG ();
}
void ad_dog_walkb6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_walkb6 ();
	QCPP_DONEG ();
}
void ad_dog_walkb7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_walkb7 ();
	QCPP_DONEG ();
}
void ad_dog_walkb8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_walkb8 ();
	QCPP_DONEG ();
}
void ad_dog_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_run1 ();
	QCPP_DONEG ();
}
void ad_dog_run2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_run2 ();
	QCPP_DONEG ();
}
void ad_dog_run3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_run3 ();
	QCPP_DONEG ();
}
void ad_dog_run4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_run4 ();
	QCPP_DONEG ();
}
void ad_dog_run5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_run5 ();
	QCPP_DONEG ();
}
void ad_dog_run6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_run6 ();
	QCPP_DONEG ();
}
void ad_dog_run7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_run7 ();
	QCPP_DONEG ();
}
void ad_dog_run8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_run8 ();
	QCPP_DONEG ();
}
void ad_dog_run9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_run9 ();
	QCPP_DONEG ();
}
void ad_dog_run10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_run10 ();
	QCPP_DONEG ();
}
void ad_dog_run11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_run11 ();
	QCPP_DONEG ();
}
void ad_dog_run12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_run12 ();
	QCPP_DONEG ();
}
void ad_dog_bite ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_bite ();
	QCPP_DONEG ();
}
void ad_dog_atta1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_atta1 (game::self ());
	QCPP_DONEG ();
}
void ad_dog_atta2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_atta2 (game::self ());
	QCPP_DONEG ();
}
void ad_dog_atta3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_atta3 (game::self ());
	QCPP_DONEG ();
}
void ad_dog_atta4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_atta4 ();
	QCPP_DONEG ();
}
void ad_dog_atta5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_atta5 (game::self ());
	QCPP_DONEG ();
}
void ad_dog_atta6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_atta6 (game::self ());
	QCPP_DONEG ();
}
void ad_dog_atta7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_atta7 (game::self ());
	QCPP_DONEG ();
}
void ad_dog_atta8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_atta8 (game::self ());
	QCPP_DONEG ();
}
void ad_Dog_JumpTouch ()
{
	float* const qg = qcvm->globals;
	qc::ad_Dog_JumpTouch ();
	QCPP_DONEG ();
}
void ad_dog_leap1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_leap1 (game::self ());
	QCPP_DONEG ();
}
void ad_dog_leap2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_leap2 (game::self ());
	QCPP_DONEG ();
}
void ad_dog_leap3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_leap3 ();
	QCPP_DONEG ();
}
void ad_dog_leap4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_leap4 ();
	QCPP_DONEG ();
}
void ad_dog_leap5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_leap5 ();
	QCPP_DONEG ();
}
void ad_dog_leap6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_leap6 (game::self ());
	QCPP_DONEG ();
}
void ad_dog_leap7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_leap7 (game::self ());
	QCPP_DONEG ();
}
void ad_dog_leap8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_leap8 (game::self ());
	QCPP_DONEG ();
}
void ad_dog_leap9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_leap9 (game::self ());
	QCPP_DONEG ();
}
void ad_dog_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_pain1 ();
	QCPP_DONEG ();
}
void ad_dog_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_pain2 ();
	QCPP_DONEG ();
}
void ad_dog_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_pain3 ();
	QCPP_DONEG ();
}
void ad_dog_pain4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_pain4 ();
	QCPP_DONEG ();
}
void ad_dog_pain5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_pain5 ();
	QCPP_DONEG ();
}
void ad_dog_pain6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_pain6 (game::self ());
	QCPP_DONEG ();
}
void ad_dog_painb1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_painb1 ();
	QCPP_DONEG ();
}
void ad_dog_painb2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_painb2 ();
	QCPP_DONEG ();
}
void ad_dog_painb3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_painb3 ();
	QCPP_DONEG ();
}
void ad_dog_painb4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_painb4 ();
	QCPP_DONEG ();
}
void ad_dog_painb5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_painb5 ();
	QCPP_DONEG ();
}
void ad_dog_painb6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_painb6 ();
	QCPP_DONEG ();
}
void ad_dog_painb7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_painb7 ();
	QCPP_DONEG ();
}
void ad_dog_painb8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_painb8 ();
	QCPP_DONEG ();
}
void ad_dog_painb9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_painb9 ();
	QCPP_DONEG ();
}
void ad_dog_painb10 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_painb10 ();
	QCPP_DONEG ();
}
void ad_dog_painb11 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_painb11 (game::self ());
	QCPP_DONEG ();
}
void ad_dog_painb12 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_painb12 (game::self ());
	QCPP_DONEG ();
}
void ad_dog_painb13 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_painb13 ();
	QCPP_DONEG ();
}
void ad_dog_painb14 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_painb14 ();
	QCPP_DONEG ();
}
void ad_dog_painb15 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_painb15 ();
	QCPP_DONEG ();
}
void ad_dog_painb16 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_painb16 ();
	QCPP_DONEG ();
}
void ad_dog_pain ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_pain (game::self (), Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)), F (OFS_PARM2));
	QCPP_DONEG ();
}
void ad_dog_die1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_die1 ();
	QCPP_DONEG ();
}
void ad_dog_die2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_die2 ();
	QCPP_DONEG ();
}
void ad_dog_die3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_die3 ();
	QCPP_DONEG ();
}
void ad_dog_die4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_die4 ();
	QCPP_DONEG ();
}
void ad_dog_die5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_die5 ();
	QCPP_DONEG ();
}
void ad_dog_die6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_die6 ();
	QCPP_DONEG ();
}
void ad_dog_die7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_die7 ();
	QCPP_DONEG ();
}
void ad_dog_die8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_die8 (game::self ());
	QCPP_DONEG ();
}
void ad_dog_die9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_die9 (game::self ());
	QCPP_DONEG ();
}
void ad_dog_dieb1 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_dieb1 ();
	QCPP_DONEG ();
}
void ad_dog_dieb2 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_dieb2 ();
	QCPP_DONEG ();
}
void ad_dog_dieb3 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_dieb3 ();
	QCPP_DONEG ();
}
void ad_dog_dieb4 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_dieb4 ();
	QCPP_DONEG ();
}
void ad_dog_dieb5 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_dieb5 ();
	QCPP_DONEG ();
}
void ad_dog_dieb6 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_dieb6 ();
	QCPP_DONEG ();
}
void ad_dog_dieb7 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_dieb7 ();
	QCPP_DONEG ();
}
void ad_dog_dieb8 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_dieb8 (game::self ());
	QCPP_DONEG ();
}
void ad_dog_dieb9 ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_dieb9 (game::self ());
	QCPP_DONEG ();
}
void ad_dog_die ()
{
	float* const qg = qcvm->globals;
	qc::ad_dog_die ();
	QCPP_DONEG ();
}
void ad_monster_dog ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_dog ();
	QCPP_DONEG ();
}
} // namespace qct
