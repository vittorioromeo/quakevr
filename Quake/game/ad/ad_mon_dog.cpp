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
constexpr int checkbottom = 35;
constexpr int makevectors = 2;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_dog.qc:49
void ad_dog_idlea1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea1, 4);
	// void() ad_dog_idlea1 =[ $idlea1, ad_dog_idlea2 ] {self.ad_idlebusy = ad_TRUE;
	QCPP_STATE(86.0f, G->ad_dog_idlea2);
	game::self ().set (&qfields::ad_idlebusy, G->TRUE_);
	// ad_monster_idle_sound(); ad_ai_stand();};
	qc::ad_monster_idle_sound();
	qc::ad_ai_stand();
}

// ad/ad_mon_dog.qc:51
void ad_dog_idlea2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea2, 2);
	// void() ad_dog_idlea2 =[ $idlea2, ad_dog_idlea3 ] {ad_ai_stand();};
	QCPP_STATE(87.0f, G->ad_dog_idlea3);
	QCPP_CALL(538144, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:52
void ad_dog_idlea3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea3, 2);
	// void() ad_dog_idlea3 =[ $idlea3, ad_dog_idlea4 ] {ad_ai_stand();};
	QCPP_STATE(88.0f, G->ad_dog_idlea4);
	QCPP_CALL(538147, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:53
void ad_dog_idlea4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea4, 2);
	// void() ad_dog_idlea4 =[ $idlea4, ad_dog_idlea5 ] {ad_ai_stand();};
	QCPP_STATE(89.0f, G->ad_dog_idlea5);
	QCPP_CALL(538150, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:54
void ad_dog_idlea5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea5, 2);
	// void() ad_dog_idlea5 =[ $idlea5, ad_dog_idlea6 ] {ad_ai_stand();};
	QCPP_STATE(90.0f, G->ad_dog_idlea6);
	QCPP_CALL(538153, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:55
void ad_dog_idlea6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea6, 2);
	// void() ad_dog_idlea6 =[ $idlea6, ad_dog_idlea7 ] {ad_ai_stand();};
	QCPP_STATE(91.0f, G->ad_dog_idlea7);
	QCPP_CALL(538156, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:56
void ad_dog_idlea7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea7, 2);
	// void() ad_dog_idlea7 =[ $idlea7, ad_dog_idlea8 ] {ad_ai_stand();};
	QCPP_STATE(92.0f, G->ad_dog_idlea8);
	QCPP_CALL(538159, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:57
void ad_dog_idlea8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea8, 2);
	// void() ad_dog_idlea8 =[ $idlea8, ad_dog_idlea9 ] {ad_ai_stand();};
	QCPP_STATE(93.0f, G->ad_dog_idlea9);
	QCPP_CALL(538162, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:58
void ad_dog_idlea9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea9, 2);
	// void() ad_dog_idlea9 =[ $idlea9, ad_dog_idlea10 ] {ad_ai_stand();};
	QCPP_STATE(94.0f, G->ad_dog_idlea10);
	QCPP_CALL(538165, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:59
void ad_dog_idlea10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea10, 2);
	// void() ad_dog_idlea10=[ $idlea10, ad_dog_idlea11 ] {ad_ai_stand();};
	QCPP_STATE(95.0f, G->ad_dog_idlea11);
	QCPP_CALL(538168, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:60
void ad_dog_idlea11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea11, 2);
	// void() ad_dog_idlea11=[ $idlea11, ad_dog_idlea12 ] {ad_ai_stand();};
	QCPP_STATE(96.0f, G->ad_dog_idlea12);
	QCPP_CALL(538171, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:61
void ad_dog_idlea12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea12, 2);
	// void() ad_dog_idlea12=[ $idlea12, ad_dog_idlea13 ] {ad_ai_stand();};
	QCPP_STATE(97.0f, G->ad_dog_idlea13);
	QCPP_CALL(538174, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:62
void ad_dog_idlea13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea13, 2);
	// void() ad_dog_idlea13=[ $idlea13, ad_dog_idlea14 ] {ad_ai_stand();};
	QCPP_STATE(98.0f, G->ad_dog_idlea14);
	QCPP_CALL(538177, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:63
void ad_dog_idlea14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea14, 2);
	// void() ad_dog_idlea14=[ $idlea14, ad_dog_idlea15 ] {ad_ai_stand();};
	QCPP_STATE(99.0f, G->ad_dog_idlea15);
	QCPP_CALL(538180, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:64
void ad_dog_idlea15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea15, 2);
	// void() ad_dog_idlea15=[ $idlea15, ad_dog_idlea16 ] {ad_ai_stand();};
	QCPP_STATE(100.0f, G->ad_dog_idlea16);
	QCPP_CALL(538183, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:65
void ad_dog_idlea16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea16, 2);
	// void() ad_dog_idlea16=[ $idlea16, ad_dog_idlea17 ] {ad_ai_stand();};
	QCPP_STATE(101.0f, G->ad_dog_idlea17);
	QCPP_CALL(538186, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:66
void ad_dog_idlea17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea17, 2);
	// void() ad_dog_idlea17=[ $idlea17, ad_dog_idlea18 ] {ad_ai_stand();};
	QCPP_STATE(102.0f, G->ad_dog_idlea18);
	QCPP_CALL(538189, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:67
void ad_dog_idlea18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlea18, 2);
	// void() ad_dog_idlea18=[ $idlea18, ad_dog_stand1 ] {ad_ai_stand();};
	QCPP_STATE(103.0f, G->ad_dog_stand1);
	QCPP_CALL(538192, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:70
void ad_dog_idleb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idleb1, 4);
	// void() ad_dog_idleb1 =[ $idleb1, ad_dog_idleb2 ] {self.ad_idlebusy = ad_TRUE;
	QCPP_STATE(104.0f, G->ad_dog_idleb2);
	game::self ().set (&qfields::ad_idlebusy, G->TRUE_);
	// ad_monster_idle_sound(); ad_ai_stand();};
	qc::ad_monster_idle_sound();
	qc::ad_ai_stand();
}

// ad/ad_mon_dog.qc:72
void ad_dog_idleb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idleb2, 2);
	// void() ad_dog_idleb2 =[ $idleb2, ad_dog_idleb3 ] {ad_ai_stand();};
	QCPP_STATE(105.0f, G->ad_dog_idleb3);
	QCPP_CALL(538201, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:73
void ad_dog_idleb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idleb3, 2);
	// void() ad_dog_idleb3 =[ $idleb3, ad_dog_idleb4 ] {ad_ai_stand();};
	QCPP_STATE(106.0f, G->ad_dog_idleb4);
	QCPP_CALL(538204, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:74
void ad_dog_idleb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idleb4, 2);
	// void() ad_dog_idleb4 =[ $idleb4, ad_dog_idleb5 ] {ad_ai_stand();};
	QCPP_STATE(107.0f, G->ad_dog_idleb5);
	QCPP_CALL(538207, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:75
void ad_dog_idleb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idleb5, 2);
	// void() ad_dog_idleb5 =[ $idleb5, ad_dog_idleb6 ] {ad_ai_stand();};
	QCPP_STATE(108.0f, G->ad_dog_idleb6);
	QCPP_CALL(538210, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:76
void ad_dog_idleb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idleb6, 2);
	// void() ad_dog_idleb6 =[ $idleb6, ad_dog_idleb7 ] {ad_ai_stand();};
	QCPP_STATE(109.0f, G->ad_dog_idleb7);
	QCPP_CALL(538213, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:77
void ad_dog_idleb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idleb7, 2);
	// void() ad_dog_idleb7 =[ $idleb7, ad_dog_idleb8 ] {ad_ai_stand();};
	QCPP_STATE(110.0f, G->ad_dog_idleb8);
	QCPP_CALL(538216, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:78
void ad_dog_idleb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idleb8, 2);
	// void() ad_dog_idleb8 =[ $idleb8, ad_dog_idleb9 ] {ad_ai_stand();};
	QCPP_STATE(111.0f, G->ad_dog_idleb9);
	QCPP_CALL(538219, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:79
void ad_dog_idleb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idleb9, 2);
	// void() ad_dog_idleb9 =[ $idleb9, ad_dog_idleb10 ] {ad_ai_stand();};
	QCPP_STATE(112.0f, G->ad_dog_idleb10);
	QCPP_CALL(538222, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:80
void ad_dog_idleb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idleb10, 2);
	// void() ad_dog_idleb10=[ $idleb10, ad_dog_idleb11 ] {ad_ai_stand();};
	QCPP_STATE(113.0f, G->ad_dog_idleb11);
	QCPP_CALL(538225, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:81
void ad_dog_idleb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idleb11, 2);
	// void() ad_dog_idleb11=[ $idleb11, ad_dog_idleb12 ] {ad_ai_stand();};
	QCPP_STATE(114.0f, G->ad_dog_idleb12);
	QCPP_CALL(538228, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:82
void ad_dog_idleb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idleb12, 2);
	// void() ad_dog_idleb12=[ $idleb12, ad_dog_idleb13 ] {ad_ai_stand();};
	QCPP_STATE(115.0f, G->ad_dog_idleb13);
	QCPP_CALL(538231, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:83
void ad_dog_idleb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idleb13, 2);
	// void() ad_dog_idleb13=[ $idleb13, ad_dog_idleb14 ] {ad_ai_stand();};
	QCPP_STATE(116.0f, G->ad_dog_idleb14);
	QCPP_CALL(538234, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:84
void ad_dog_idleb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idleb14, 2);
	// void() ad_dog_idleb14=[ $idleb14, ad_dog_stand1 ] {ad_ai_stand();};
	QCPP_STATE(117.0f, G->ad_dog_stand1);
	QCPP_CALL(538237, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:87
void ad_dog_idlec1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlec1, 4);
	// void() ad_dog_idlec1 =[ $idlec1, ad_dog_idlec2 ] {self.ad_idlebusy = ad_TRUE;
	QCPP_STATE(126.0f, G->ad_dog_idlec2);
	game::self ().set (&qfields::ad_idlebusy, G->TRUE_);
	// ad_monster_idle_sound(); ad_ai_stand();};
	qc::ad_monster_idle_sound();
	qc::ad_ai_stand();
}

// ad/ad_mon_dog.qc:89
void ad_dog_idlec2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlec2, 2);
	// void() ad_dog_idlec2 =[ $idlec2, ad_dog_idlec3 ] {ad_ai_stand();};
	QCPP_STATE(127.0f, G->ad_dog_idlec3);
	QCPP_CALL(538246, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:90
void ad_dog_idlec3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlec3, 2);
	// void() ad_dog_idlec3 =[ $idlec3, ad_dog_idlec4 ] {ad_ai_stand();};
	QCPP_STATE(128.0f, G->ad_dog_idlec4);
	QCPP_CALL(538249, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:91
void ad_dog_idlec4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlec4, 2);
	// void() ad_dog_idlec4 =[ $idlec4, ad_dog_idlec5 ] {ad_ai_stand();};
	QCPP_STATE(129.0f, G->ad_dog_idlec5);
	QCPP_CALL(538252, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:92
void ad_dog_idlec5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlec5, 2);
	// void() ad_dog_idlec5 =[ $idlec5, ad_dog_idlec6 ] {ad_ai_stand();};
	QCPP_STATE(130.0f, G->ad_dog_idlec6);
	QCPP_CALL(538255, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:93
void ad_dog_idlec6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlec6, 2);
	// void() ad_dog_idlec6 =[ $idlec6, ad_dog_idlec7 ] {ad_ai_stand();};
	QCPP_STATE(131.0f, G->ad_dog_idlec7);
	QCPP_CALL(538258, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:94
void ad_dog_idlec7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlec7, 2);
	// void() ad_dog_idlec7 =[ $idlec7, ad_dog_idlec8 ] {ad_ai_stand();};
	QCPP_STATE(132.0f, G->ad_dog_idlec8);
	QCPP_CALL(538261, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:95
void ad_dog_idlec8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlec8, 2);
	// void() ad_dog_idlec8 =[ $idlec8, ad_dog_idlec9 ] {ad_ai_stand();};
	QCPP_STATE(133.0f, G->ad_dog_idlec9);
	QCPP_CALL(538264, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:96
void ad_dog_idlec9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlec9, 2);
	// void() ad_dog_idlec9 =[ $idlec9, ad_dog_idlec10 ] {ad_ai_stand();};
	QCPP_STATE(134.0f, G->ad_dog_idlec10);
	QCPP_CALL(538267, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:97
void ad_dog_idlec10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlec10, 2);
	// void() ad_dog_idlec10=[ $idlec10, ad_dog_idlec11 ] {ad_ai_stand();};
	QCPP_STATE(135.0f, G->ad_dog_idlec11);
	QCPP_CALL(538270, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:98
void ad_dog_idlec11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlec11, 2);
	// void() ad_dog_idlec11=[ $idlec11, ad_dog_idlec12 ] {ad_ai_stand();};
	QCPP_STATE(136.0f, G->ad_dog_idlec12);
	QCPP_CALL(538273, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:99
void ad_dog_idlec12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlec12, 2);
	// void() ad_dog_idlec12=[ $idlec12, ad_dog_idlec13 ] {ad_ai_stand();};
	QCPP_STATE(137.0f, G->ad_dog_idlec13);
	QCPP_CALL(538276, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:100
void ad_dog_idlec13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlec13, 2);
	// void() ad_dog_idlec13=[ $idlec13, ad_dog_idlec14 ] {ad_ai_stand();};
	QCPP_STATE(138.0f, G->ad_dog_idlec14);
	QCPP_CALL(538279, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:101
void ad_dog_idlec14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_idlec14, 2);
	// void() ad_dog_idlec14=[ $idlec14, ad_dog_stand1 ] {ad_ai_stand();};
	QCPP_STATE(139.0f, G->ad_dog_stand1);
	QCPP_CALL(538282, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:104
void ad_dog_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_stand1, 4);
	// void() ad_dog_stand1 =[ $stand1, ad_dog_stand2 ] {self.ad_idlebusy = ad_FALSE; ad_ai_stand();};
	QCPP_STATE(69.0f, G->ad_dog_stand2);
	game::self ().set (&qfields::ad_idlebusy, 0.0f);
	qc::ad_ai_stand();
}

// ad/ad_mon_dog.qc:105
void ad_dog_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_stand2, 2);
	// void() ad_dog_stand2 =[ $stand2, ad_dog_stand3 ] {ad_ai_stand();};
	QCPP_STATE(70.0f, G->ad_dog_stand3);
	QCPP_CALL(538290, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:106
void ad_dog_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_stand3, 2);
	// void() ad_dog_stand3 =[ $stand3, ad_dog_stand4 ] {ad_ai_stand();};
	QCPP_STATE(71.0f, G->ad_dog_stand4);
	QCPP_CALL(538293, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:107
void ad_dog_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_stand4, 2);
	// void() ad_dog_stand4 =[ $stand4, ad_dog_stand5 ] {ad_ai_stand();};
	QCPP_STATE(72.0f, G->ad_dog_stand5);
	QCPP_CALL(538296, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:108
void ad_dog_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_stand5, 2);
	// void() ad_dog_stand5 =[ $stand5, ad_dog_stand6 ] {ad_ai_stand();};
	QCPP_STATE(73.0f, G->ad_dog_stand6);
	QCPP_CALL(538299, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:109
void ad_dog_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_stand6, 2);
	// void() ad_dog_stand6 =[ $stand6, ad_dog_stand7 ] {ad_ai_stand();};
	QCPP_STATE(74.0f, G->ad_dog_stand7);
	QCPP_CALL(538302, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:110
void ad_dog_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_stand7, 2);
	// void() ad_dog_stand7 =[ $stand7, ad_dog_stand8 ] {ad_ai_stand();};
	QCPP_STATE(75.0f, G->ad_dog_stand8);
	QCPP_CALL(538305, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:111
void ad_dog_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_stand8, 2);
	// void() ad_dog_stand8 =[ $stand8, ad_dog_stand9 ] {ad_ai_stand();};
	QCPP_STATE(76.0f, G->ad_dog_stand9);
	QCPP_CALL(538308, 0, qct::ad_ai_stand);
}

// ad/ad_mon_dog.qc:112
void ad_dog_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_stand9, 2);
	// void() ad_dog_stand9 =[ $stand9, ad_dog_stand1 ] {
	QCPP_STATE(77.0f, G->ad_dog_stand1);
	// if (random() < ad_MON_IDLE_ANIMATION) {
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_)
	{
		// self.lip = random();
		F(OFS_RETURN) = qbi::random();
		game::self ().set (&qfields::lip, F(OFS_RETURN));
		// if (self.lip < 0.2) self.think = ad_dog_idlec1;   // Howling at moon
		if (E(G->self)->lip < 0.200000003f)
		{
			game::self ().set (&qfields::think, G->ad_dog_idlec1);
			// else if (self.lip < 0.4) self.think = ad_dog_idleb1; // sniff ground
		}
		else if (E(G->self)->lip < 0.400000006f)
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
	qc::ad_ai_stand();
	// };
}

// ad/ad_mon_dog.qc:123
void ad_dog_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walk1, 2);
	// void() ad_dog_walk1 =[ $walk1 , ad_dog_walk2 ] {ad_monster_idle_sound(); ad_ai_walk(8);};
	QCPP_STATE(78.0f, G->ad_dog_walk2);
	QCPP_CALL(538334, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(538336, 1, qct::ad_ai_walk);
}

// ad/ad_mon_dog.qc:124
void ad_dog_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walk2, 3);
	// void() ad_dog_walk2 =[ $walk2 , ad_dog_walk3 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(8);};
	QCPP_STATE(79.0f, G->ad_dog_walk3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538340, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(538342, 1, qct::ad_ai_walk);
}

// ad/ad_mon_dog.qc:125
void ad_dog_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walk3, 3);
	// void() ad_dog_walk3 =[ $walk3 , ad_dog_walk4 ] {ad_ai_walk(8);};
	QCPP_STATE(80.0f, G->ad_dog_walk4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(538346, 1, qct::ad_ai_walk);
}

// ad/ad_mon_dog.qc:126
void ad_dog_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walk4, 3);
	// void() ad_dog_walk4 =[ $walk4 , ad_dog_walk5 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(8);};
	QCPP_STATE(81.0f, G->ad_dog_walk5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538350, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(538352, 1, qct::ad_ai_walk);
}

// ad/ad_mon_dog.qc:127
void ad_dog_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walk5, 3);
	// void() ad_dog_walk5 =[ $walk5 , ad_dog_walk6 ] {ad_ai_walk(8);};
	QCPP_STATE(82.0f, G->ad_dog_walk6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(538356, 1, qct::ad_ai_walk);
}

// ad/ad_mon_dog.qc:128
void ad_dog_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walk6, 3);
	// void() ad_dog_walk6 =[ $walk6 , ad_dog_walk7 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(8);};
	QCPP_STATE(83.0f, G->ad_dog_walk7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538360, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(538362, 1, qct::ad_ai_walk);
}

// ad/ad_mon_dog.qc:129
void ad_dog_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walk7, 3);
	// void() ad_dog_walk7 =[ $walk7 , ad_dog_walk8 ] {ad_ai_walk(8);};
	QCPP_STATE(84.0f, G->ad_dog_walk8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(538366, 1, qct::ad_ai_walk);
}

// ad/ad_mon_dog.qc:130
void ad_dog_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walk8, 2);
	// void() ad_dog_walk8 =[ $walk8 , ad_dog_walk1 ] {
	QCPP_STATE(85.0f, G->ad_dog_walk1);
	// if (random() < ad_MON_IDLE_ANIMATION) self.think = ad_dog_walkb1;
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_)
	{
		game::self ().set (&qfields::think, G->ad_dog_walkb1);
	}
	// ad_monster_footstep(ad_FALSE); ad_ai_walk(8);
	qc::ad_monster_footstep(G->cVR_OffHand);
	qc::ad_ai_walk(8.0f);
	// };
}

// ad/ad_mon_dog.qc:137
void ad_dog_walkb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walkb1, 4);
	// void() ad_dog_walkb1 =[ $walkb1 , ad_dog_walkb2 ] {self.ad_idlebusy = ad_TRUE; ad_monster_idle_sound();ad_ai_walk(8);};
	QCPP_STATE(118.0f, G->ad_dog_walkb2);
	game::self ().set (&qfields::ad_idlebusy, G->TRUE_);
	qc::ad_monster_idle_sound();
	qc::ad_ai_walk(8.0f);
}

// ad/ad_mon_dog.qc:138
void ad_dog_walkb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walkb2, 3);
	// void() ad_dog_walkb2 =[ $walkb2 , ad_dog_walkb3 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(8);};
	QCPP_STATE(119.0f, G->ad_dog_walkb3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538388, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(538390, 1, qct::ad_ai_walk);
}

// ad/ad_mon_dog.qc:139
void ad_dog_walkb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walkb3, 3);
	// void() ad_dog_walkb3 =[ $walkb3 , ad_dog_walkb4 ] {ad_ai_walk(8);};
	QCPP_STATE(120.0f, G->ad_dog_walkb4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(538394, 1, qct::ad_ai_walk);
}

// ad/ad_mon_dog.qc:140
void ad_dog_walkb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walkb4, 3);
	// void() ad_dog_walkb4 =[ $walkb4 , ad_dog_walkb5 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(8);};
	QCPP_STATE(121.0f, G->ad_dog_walkb5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538398, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(538400, 1, qct::ad_ai_walk);
}

// ad/ad_mon_dog.qc:141
void ad_dog_walkb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walkb5, 3);
	// void() ad_dog_walkb5 =[ $walkb5 , ad_dog_walkb6 ] {ad_ai_walk(8);};
	QCPP_STATE(122.0f, G->ad_dog_walkb6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(538404, 1, qct::ad_ai_walk);
}

// ad/ad_mon_dog.qc:142
void ad_dog_walkb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walkb6, 3);
	// void() ad_dog_walkb6 =[ $walkb6 , ad_dog_walkb7 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(8);};
	QCPP_STATE(123.0f, G->ad_dog_walkb7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538408, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(538410, 1, qct::ad_ai_walk);
}

// ad/ad_mon_dog.qc:143
void ad_dog_walkb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walkb7, 3);
	// void() ad_dog_walkb7 =[ $walkb7 , ad_dog_walkb8 ] {ad_ai_walk(8);};
	QCPP_STATE(124.0f, G->ad_dog_walkb8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(538414, 1, qct::ad_ai_walk);
}

// ad/ad_mon_dog.qc:144
void ad_dog_walkb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_walkb8, 3);
	// void() ad_dog_walkb8 =[ $walkb8 , ad_dog_walk1 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(8);};
	QCPP_STATE(125.0f, G->ad_dog_walk1);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538418, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(538420, 1, qct::ad_ai_walk);
}

// ad/ad_mon_dog.qc:147
void ad_dog_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_run1, 2);
	// void() ad_dog_run1  =[ $run1  , ad_dog_run2 ] {ad_monster_idle_sound(); ad_ai_run(16);};
	QCPP_STATE(48.0f, G->ad_dog_run2);
	QCPP_CALL(538423, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(538425, 1, qct::ad_ai_run);
}

// ad/ad_mon_dog.qc:148
void ad_dog_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_run2, 3);
	// void() ad_dog_run2  =[ $run2  , ad_dog_run3 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(32);};
	QCPP_STATE(49.0f, G->ad_dog_run3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538429, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 32.0f;
	QCPP_CALL(538431, 1, qct::ad_ai_run);
}

// ad/ad_mon_dog.qc:149
void ad_dog_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_run3, 3);
	// void() ad_dog_run3  =[ $run3  , ad_dog_run4 ] {ad_ai_run(32);};
	QCPP_STATE(50.0f, G->ad_dog_run4);
	F(OFS_PARM0) = 32.0f;
	QCPP_CALL(538435, 1, qct::ad_ai_run);
}

// ad/ad_mon_dog.qc:150
void ad_dog_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_run4, 3);
	// void() ad_dog_run4  =[ $run4  , ad_dog_run5 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(20);};
	QCPP_STATE(51.0f, G->ad_dog_run5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538439, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(538441, 1, qct::ad_ai_run);
}

// ad/ad_mon_dog.qc:151
void ad_dog_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_run5, 3);
	// void() ad_dog_run5  =[ $run5  , ad_dog_run6 ] {ad_ai_run(64);};
	QCPP_STATE(52.0f, G->ad_dog_run6);
	F(OFS_PARM0) = 64.0f;
	QCPP_CALL(538445, 1, qct::ad_ai_run);
}

// ad/ad_mon_dog.qc:152
void ad_dog_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_run6, 3);
	// void() ad_dog_run6  =[ $run6  , ad_dog_run7 ] {ad_ai_run(32);};
	QCPP_STATE(53.0f, G->ad_dog_run7);
	F(OFS_PARM0) = 32.0f;
	QCPP_CALL(538449, 1, qct::ad_ai_run);
}

// ad/ad_mon_dog.qc:153
void ad_dog_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_run7, 3);
	// void() ad_dog_run7  =[ $run7  , ad_dog_run8 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(16);};
	QCPP_STATE(54.0f, G->ad_dog_run8);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538453, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(538455, 1, qct::ad_ai_run);
}

// ad/ad_mon_dog.qc:154
void ad_dog_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_run8, 3);
	// void() ad_dog_run8  =[ $run8  , ad_dog_run9 ] {ad_ai_run(32);};
	QCPP_STATE(55.0f, G->ad_dog_run9);
	F(OFS_PARM0) = 32.0f;
	QCPP_CALL(538459, 1, qct::ad_ai_run);
}

// ad/ad_mon_dog.qc:155
void ad_dog_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_run9, 3);
	// void() ad_dog_run9  =[ $run9  , ad_dog_run10 ] {ad_ai_run(32);};
	QCPP_STATE(56.0f, G->ad_dog_run10);
	F(OFS_PARM0) = 32.0f;
	QCPP_CALL(538463, 1, qct::ad_ai_run);
}

// ad/ad_mon_dog.qc:156
void ad_dog_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_run10, 3);
	// void() ad_dog_run10 =[ $run10  , ad_dog_run11 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(20);};
	QCPP_STATE(57.0f, G->ad_dog_run11);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538467, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(538469, 1, qct::ad_ai_run);
}

// ad/ad_mon_dog.qc:157
void ad_dog_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_run11, 3);
	// void() ad_dog_run11 =[ $run11  , ad_dog_run12 ] {ad_ai_run(64);};
	QCPP_STATE(58.0f, G->ad_dog_run12);
	F(OFS_PARM0) = 64.0f;
	QCPP_CALL(538473, 1, qct::ad_ai_run);
}

// ad/ad_mon_dog.qc:158
void ad_dog_run12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_run12, 3);
	// void() ad_dog_run12 =[ $run12  , ad_dog_run1 ] {ad_ai_run(32);};
	QCPP_STATE(59.0f, G->ad_dog_run1);
	F(OFS_PARM0) = 32.0f;
	QCPP_CALL(538477, 1, qct::ad_ai_run);
}

// ad/ad_mon_dog.qc:168
void ad_dog_bite ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_bite, 2);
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
	// ad_ai_charge(10);        // Get closer for extra bite
	qc::ad_ai_charge(10.0f);
	// ad_ai_damagebreakable(10);      // Damage any breakables
	qc::ad_ai_damagebreakable(10.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEEDOG,ad_FALSE), ad_FALSE, ad_FALSE)) return; // Too far away // AD support: reach and melee arc (fight.qc VR_Mel
	F(OFS_PARM0) = qc::ad_ai_checkmelee(G->VR_TD_FROM_, G->cVR_OffHand);
	F(OFS_PARM1) = G->cVR_OffHand;
	F(OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL(538496, 3, qct::VR_MeleeBlow);
	if (!QI(F(OFS_RETURN)))
	{
		return;
	}
	// if (!self.enemy.takedamage) return;
	if (!QI(E(E(G->self)->enemy)->takedamage))
	{
		return;
	}
	// ad_ldmg = (random() + random() + random()) * 8;
	t0 = QI(qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	ad_ldmg = QF(t0) * 8.0f;
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage(QI(E(G->self)->enemy.bits ()), G->self.ofs (), G->self.ofs (), ad_ldmg, G->TRUE_);
	// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff(QI(E(G->self)->enemy.bits ()));
	}
	// ad_spawn_touchblood (self, self.enemy, ad_ldmg*3);
	qc::ad_spawn_touchblood(G->self.ofs (), QI(E(G->self)->enemy.bits ()), ad_ldmg * 3.0f);
	// };
}

// ad/ad_mon_dog.qc:194
void ad_dog_atta1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_atta1, 3);
	// void() ad_dog_atta1 =[ $attack1, ad_dog_atta2 ] {ad_ai_charge(10);};
	QCPP_STATE(0.0f, G->ad_dog_atta2);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(538533, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dog.qc:195
void ad_dog_atta2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_atta2, 3);
	// void() ad_dog_atta2 =[ $attack2, ad_dog_atta3 ] {ad_ai_charge(10);};
	QCPP_STATE(1.0f, G->ad_dog_atta3);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(538537, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dog.qc:196
void ad_dog_atta3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_atta3, 3);
	// void() ad_dog_atta3 =[ $attack3, ad_dog_atta4 ] {ad_ai_charge(10);};
	QCPP_STATE(2.0f, G->ad_dog_atta4);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(538541, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dog.qc:197
void ad_dog_atta4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_atta4, 7);
	// void() ad_dog_atta4 =[ $attack4, ad_dog_atta5 ] {
	QCPP_STATE(3.0f, G->ad_dog_atta5);
	// sound (self, ad_CHAN_VOICE, "dog/dattack1.wav", 1, ad_ATTN_NORM);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55568, "dog/dattack1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(538549, 5, qct::sound);
	// ad_dog_bite();};
	QCPP_CALL(538550, 0, qct::ad_dog_bite);
}

// ad/ad_mon_dog.qc:200
void ad_dog_atta5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_atta5, 3);
	// void() ad_dog_atta5 =[ $attack5, ad_dog_atta6 ] {ad_ai_charge(10);};
	QCPP_STATE(4.0f, G->ad_dog_atta6);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(538554, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dog.qc:201
void ad_dog_atta6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_atta6, 3);
	// void() ad_dog_atta6 =[ $attack6, ad_dog_atta7 ] {ad_ai_charge(10);};
	QCPP_STATE(5.0f, G->ad_dog_atta7);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(538558, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dog.qc:202
void ad_dog_atta7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_atta7, 3);
	// void() ad_dog_atta7 =[ $attack7, ad_dog_atta8 ] {ad_monster_footstep(ad_FALSE);ad_ai_charge(10);};
	QCPP_STATE(6.0f, G->ad_dog_atta8);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538562, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(538564, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dog.qc:203
void ad_dog_atta8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_atta8, 3);
	// void() ad_dog_atta8 =[ $attack8, ad_dog_run1 ] {ad_ai_charge(10);};
	QCPP_STATE(7.0f, G->ad_dog_run1);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(538568, 1, qct::ad_ai_charge);
}

// ad/ad_mon_dog.qc:209
void ad_Dog_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Dog_JumpTouch, 3);
	float ad_ldmg, t0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		return;
	}
	// ad_ai_jumpbreakable(20);   // Damage any breakables
	qc::ad_ai_jumpbreakable(20.0f);
	// self.touch = ad_SUB_Null;   // No more touching
	game::self ().set (&qfields::touch, G->ad_SUB_Null);
	// self.count = self.count + 1; // Total amount of touch jumps
	game::self ().set (&qfields::count, E(G->self)->count + 1.0f);
	// self.think = self.ad_th_jumpexit; // Exit frame
	game::self ().set (&qfields::think, E(G->self)->ad_th_jumpexit);
	// if (self.ad_jumptouch == other) self.jump_flag = time + ad_MONAI_JUMPTIMEOUT;
	if (E(G->self)->ad_jumptouch == G->other)
	{
		game::self ().set (&qfields::jump_flag, G->time + G->VR_ATT_DAGGER_);
	}
	// self.ad_jumptouch = other;   // Keep track of touch target
	game::self ().set (&qfields::ad_jumptouch, G->other);
	// if (self.ad_classtype != other.ad_classtype && other.takedamage) {
	t0 = E(G->self)->ad_classtype != E(G->other)->ad_classtype;
	if (t0 && E(G->other)->takedamage)
	{
		// if ( vlen(self.velocity) > 300 ) {
		t0 = qbi::vlen(E(G->self)->velocity) > 300.0f;
		if (QI(t0))
		{
			// ad_ldmg = 10 + 10*random();
			t0 = 10.0f * qbi::random();
			ad_ldmg = 10.0f + t0;
			// ad_T_Damage (other, self, self, ad_ldmg, ad_DAMARMOR);
			qc::ad_T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), ad_ldmg, G->TRUE_);
			// ad_spawn_touchblood (self.enemy, self.enemy, ad_ldmg*3);
			qc::ad_spawn_touchblood(QI(E(G->self)->enemy.bits ()), QI(E(G->self)->enemy.bits ()), ad_ldmg * 3.0f);
			// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
			if (E(G->self)->ad_poisonous != 0.0f)
			{
				qc::ad_PoisonDeBuff(QI(E(G->self)->enemy.bits ()));
			}
			// if (self.health < 1) return; // QVR: dead of its own blow (a barrel's blast): its death's frames stand (VR_Leap_BlowEnded)
		}
	}
	if (E(G->self)->health < 1.0f)
	{
		return;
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

// ad/ad_mon_dog.qc:251
void ad_dog_leap1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_leap1, 2);
	// void() ad_dog_leap1 =[ $leap1,  ad_dog_leap2 ] {ad_ai_face();};
	QCPP_STATE(60.0f, G->ad_dog_leap2);
	QCPP_CALL(538645, 0, qct::ad_ai_face);
}

// ad/ad_mon_dog.qc:252
void ad_dog_leap2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_leap2, 2);
	const Ent self = game::self ();
	int t0;
	glm::vec3 v0;
	// void() ad_dog_leap2 =[ $leap2,  ad_dog_leap3 ] {
	QCPP_STATE(61.0f, G->ad_dog_leap3);
	// ad_ai_face();
	qc::ad_ai_face();
	// self.jump_flag = time; // No jump time limits
	self.set (&qfields::jump_flag, G->time);
	// self.touch = ad_Dog_JumpTouch;
	self.set (&qfields::touch, G->ad_Dog_JumpTouch);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// self.velocity = (v_forward*self.ad_jumpdist_x) + ('0 0 1'*self.ad_jumpdist_z);
	v0 = G->v_forward * self->ad_jumpdist.x;
	v0 = v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * self->ad_jumpdist.z);
	self.set (&qfields::velocity, v0);
	// self.origin_z = self.origin_z + 4;
	QSETF(G->self, fld::origin_z, 538664, self->origin.z + 4.0f);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = QI(self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_));
	self.set (&qfields::flags, QF(t0));
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_dog.qc:264
void ad_dog_leap3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_leap3, 2);
	// void() ad_dog_leap3 =[ $leap3,  ad_dog_leap4 ] {};
	QCPP_STATE(62.0f, G->ad_dog_leap4);
}

// ad/ad_mon_dog.qc:265
void ad_dog_leap4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_leap4, 2);
	// void() ad_dog_leap4 =[ $leap4,  ad_dog_leap5 ] {};
	QCPP_STATE(63.0f, G->ad_dog_leap5);
}

// ad/ad_mon_dog.qc:266
void ad_dog_leap5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_leap5, 2);
	// void() ad_dog_leap5 =[ $leap5,  ad_dog_leap6 ] {};
	QCPP_STATE(64.0f, G->ad_dog_leap6);
}

// ad/ad_mon_dog.qc:267
void ad_dog_leap6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_leap6, 3);
	const Ent self = game::self ();
	float t0, t1;
	// void() ad_dog_leap6 =[ $leap6,  ad_dog_leap6 ] {
	QCPP_STATE(65.0f, G->ad_dog_leap6);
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
		// self.think = ad_dog_leap2;
		self.set (&qfields::think, G->ad_dog_leap2);
	}
	// self.oldorigin = self.origin;
	self.set (&qfields::oldorigin, self->origin);
	// };
}

// ad/ad_mon_dog.qc:275
void ad_dog_leap7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_leap7, 3);
	// void() ad_dog_leap7 =[ $leap7,  ad_dog_leap8 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(66.0f, G->ad_dog_leap8);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538705, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_dog.qc:276
void ad_dog_leap8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_leap8, 3);
	// void() ad_dog_leap8 =[ $leap8,  ad_dog_leap9 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(67.0f, G->ad_dog_leap9);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538709, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_dog.qc:277
void ad_dog_leap9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_leap9, 2);
	// void() ad_dog_leap9 =[ $leap9,  ad_dog_run1 ] {ad_ai_resetangles();};
	QCPP_STATE(68.0f, G->ad_dog_run1);
	QCPP_CALL(538712, 0, qct::ad_ai_resetangles);
}

// ad/ad_mon_dog.qc:282
void ad_dog_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_pain1, 2);
	// void() ad_dog_pain1 =[ $pain1 , ad_dog_pain2 ] {};
	QCPP_STATE(26.0f, G->ad_dog_pain2);
}

// ad/ad_mon_dog.qc:283
void ad_dog_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_pain2, 2);
	// void() ad_dog_pain2 =[ $pain2 , ad_dog_pain3 ] {};
	QCPP_STATE(27.0f, G->ad_dog_pain3);
}

// ad/ad_mon_dog.qc:284
void ad_dog_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_pain3, 2);
	// void() ad_dog_pain3 =[ $pain3 , ad_dog_pain4 ] {};
	QCPP_STATE(28.0f, G->ad_dog_pain4);
}

// ad/ad_mon_dog.qc:285
void ad_dog_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_pain4, 2);
	// void() ad_dog_pain4 =[ $pain4 , ad_dog_pain5 ] {};
	QCPP_STATE(29.0f, G->ad_dog_pain5);
}

// ad/ad_mon_dog.qc:286
void ad_dog_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_pain5, 2);
	// void() ad_dog_pain5 =[ $pain5 , ad_dog_pain6 ] {};
	QCPP_STATE(30.0f, G->ad_dog_pain6);
}

// ad/ad_mon_dog.qc:287
void ad_dog_pain6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_pain6, 3);
	// void() ad_dog_pain6 =[ $pain6 , ad_dog_run1 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(31.0f, G->ad_dog_run1);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538726, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_dog.qc:290
void ad_dog_painb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb1, 2);
	// void() ad_dog_painb1 =[ $painb1 , ad_dog_painb2 ] {};
	QCPP_STATE(32.0f, G->ad_dog_painb2);
}

// ad/ad_mon_dog.qc:291
void ad_dog_painb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb2, 2);
	// void() ad_dog_painb2 =[ $painb2 , ad_dog_painb3 ] {};
	QCPP_STATE(33.0f, G->ad_dog_painb3);
}

// ad/ad_mon_dog.qc:292
void ad_dog_painb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb3, 3);
	// void() ad_dog_painb3 =[ $painb3 , ad_dog_painb4 ] {ad_ai_pain(4);};
	QCPP_STATE(34.0f, G->ad_dog_painb4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(538734, 1, qct::ad_ai_pain);
}

// ad/ad_mon_dog.qc:293
void ad_dog_painb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb4, 3);
	// void() ad_dog_painb4 =[ $painb4 , ad_dog_painb5 ] {ad_ai_pain(12);};
	QCPP_STATE(35.0f, G->ad_dog_painb5);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(538738, 1, qct::ad_ai_pain);
}

// ad/ad_mon_dog.qc:294
void ad_dog_painb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb5, 3);
	// void() ad_dog_painb5 =[ $painb5 , ad_dog_painb6 ] {ad_ai_pain(12);};
	QCPP_STATE(36.0f, G->ad_dog_painb6);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(538742, 1, qct::ad_ai_pain);
}

// ad/ad_mon_dog.qc:295
void ad_dog_painb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb6, 3);
	// void() ad_dog_painb6 =[ $painb6 , ad_dog_painb7 ] {ad_ai_pain(2);};
	QCPP_STATE(37.0f, G->ad_dog_painb7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(538746, 1, qct::ad_ai_pain);
}

// ad/ad_mon_dog.qc:296
void ad_dog_painb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb7, 2);
	// void() ad_dog_painb7 =[ $painb7 , ad_dog_painb8 ] {};
	QCPP_STATE(38.0f, G->ad_dog_painb8);
}

// ad/ad_mon_dog.qc:297
void ad_dog_painb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb8, 3);
	// void() ad_dog_painb8 =[ $painb8 , ad_dog_painb9 ] {ad_ai_pain(4);};
	QCPP_STATE(39.0f, G->ad_dog_painb9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(538752, 1, qct::ad_ai_pain);
}

// ad/ad_mon_dog.qc:298
void ad_dog_painb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb9, 2);
	// void() ad_dog_painb9 =[ $painb9 , ad_dog_painb10 ] {};
	QCPP_STATE(40.0f, G->ad_dog_painb10);
}

// ad/ad_mon_dog.qc:299
void ad_dog_painb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb10, 3);
	// void() ad_dog_painb10 =[ $painb10 , ad_dog_painb11 ] {ad_ai_pain(10);};
	QCPP_STATE(41.0f, G->ad_dog_painb11);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(538758, 1, qct::ad_ai_pain);
}

// ad/ad_mon_dog.qc:300
void ad_dog_painb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb11, 3);
	// void() ad_dog_painb11 =[ $painb11 , ad_dog_painb12 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(42.0f, G->ad_dog_painb12);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538762, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_dog.qc:301
void ad_dog_painb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb12, 3);
	// void() ad_dog_painb12 =[ $painb12 , ad_dog_painb13 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(43.0f, G->ad_dog_painb13);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(538766, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_dog.qc:302
void ad_dog_painb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb13, 2);
	// void() ad_dog_painb13 =[ $painb13 , ad_dog_painb14 ] {};
	QCPP_STATE(44.0f, G->ad_dog_painb14);
}

// ad/ad_mon_dog.qc:303
void ad_dog_painb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb14, 2);
	// void() ad_dog_painb14 =[ $painb14 , ad_dog_painb15 ] {};
	QCPP_STATE(45.0f, G->ad_dog_painb15);
}

// ad/ad_mon_dog.qc:304
void ad_dog_painb15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb15, 2);
	// void() ad_dog_painb15 =[ $painb15 , ad_dog_painb16 ] {};
	QCPP_STATE(46.0f, G->ad_dog_painb16);
}

// ad/ad_mon_dog.qc:305
void ad_dog_painb16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_painb16, 2);
	// void() ad_dog_painb16 =[ $painb16 , ad_dog_run1 ] {};
	QCPP_STATE(47.0f, G->ad_dog_run1);
}

// ad/ad_mon_dog.qc:309
void ad_dog_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_pain, 3);
	const Ent self = game::self ();
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) {
		t0 = self->ad_pain_check == 1.0f;
		if (!QI(t0))
		{
			t1 = self->ad_pain_check == 2.0f;
		}
		if (t0 || t1)
		{
			// if (random() > 0.5) ad_dog_pain1 ();
			t0 = qbi::random() > 0.5f;
			if (QI(t0))
			{
				qc::ad_dog_pain1();
				// };
				return;
			}
			// ad_dog_painb1 ();      // roll over
			qc::ad_dog_painb1();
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
	const FnFrame frame (fnum::ad_dog_die1, 2);
	// void() ad_dog_die1  =[ $death1, ad_dog_die2 ] {};
	QCPP_STATE(8.0f, G->ad_dog_die2);
}

// ad/ad_mon_dog.qc:329
void ad_dog_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_die2, 2);
	// void() ad_dog_die2  =[ $death2, ad_dog_die3 ] {ad_monster_check_gib();};
	QCPP_STATE(9.0f, G->ad_dog_die3);
	QCPP_CALL(538808, 0, qct::ad_monster_check_gib);
}

// ad/ad_mon_dog.qc:330
void ad_dog_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_die3, 2);
	// void() ad_dog_die3  =[ $death3, ad_dog_die4 ] {ad_monster_check_gib();
	QCPP_STATE(10.0f, G->ad_dog_die4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_dog.qc:332
void ad_dog_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_die4, 2);
	// void() ad_dog_die4  =[ $death4, ad_dog_die5 ] {};
	QCPP_STATE(11.0f, G->ad_dog_die5);
}

// ad/ad_mon_dog.qc:333
void ad_dog_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_die5, 2);
	// void() ad_dog_die5  =[ $death5, ad_dog_die6 ] {};
	QCPP_STATE(12.0f, G->ad_dog_die6);
}

// ad/ad_mon_dog.qc:334
void ad_dog_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_die6, 2);
	// void() ad_dog_die6  =[ $death6, ad_dog_die7 ] {};
	QCPP_STATE(13.0f, G->ad_dog_die7);
}

// ad/ad_mon_dog.qc:335
void ad_dog_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_die7, 2);
	// void() ad_dog_die7  =[ $death7, ad_dog_die8 ] {};
	QCPP_STATE(14.0f, G->ad_dog_die8);
}

// ad/ad_mon_dog.qc:336
void ad_dog_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_die8, 2);
	// void() ad_dog_die8  =[ $death8, ad_dog_die9 ] {ad_monster_death_postcheck();};
	QCPP_STATE(15.0f, G->ad_dog_die9);
	QCPP_CALL(538824, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_dog.qc:337
void ad_dog_die9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_die9, 2);
	// void() ad_dog_die9  =[ $death9, ad_dog_die9 ] {ad_monster_deadbody_check();};
	QCPP_STATE(16.0f, G->ad_dog_die9);
	QCPP_CALL(538827, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_dog.qc:340
void ad_dog_dieb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_dieb1, 2);
	// void() ad_dog_dieb1  =[ $deathb1, ad_dog_dieb2 ] {};
	QCPP_STATE(17.0f, G->ad_dog_dieb2);
}

// ad/ad_mon_dog.qc:341
void ad_dog_dieb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_dieb2, 2);
	// void() ad_dog_dieb2  =[ $deathb2, ad_dog_dieb3 ] {ad_monster_check_gib();};
	QCPP_STATE(18.0f, G->ad_dog_dieb3);
	QCPP_CALL(538832, 0, qct::ad_monster_check_gib);
}

// ad/ad_mon_dog.qc:342
void ad_dog_dieb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_dieb3, 2);
	// void() ad_dog_dieb3  =[ $deathb3, ad_dog_dieb4 ] {ad_monster_check_gib();
	QCPP_STATE(19.0f, G->ad_dog_dieb4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	game::self ().set (&qfields::solid, 0.0f);
}

// ad/ad_mon_dog.qc:344
void ad_dog_dieb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_dieb4, 2);
	// void() ad_dog_dieb4  =[ $deathb4, ad_dog_dieb5 ] {};
	QCPP_STATE(20.0f, G->ad_dog_dieb5);
}

// ad/ad_mon_dog.qc:345
void ad_dog_dieb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_dieb5, 2);
	// void() ad_dog_dieb5  =[ $deathb5, ad_dog_dieb6 ] {};
	QCPP_STATE(21.0f, G->ad_dog_dieb6);
}

// ad/ad_mon_dog.qc:346
void ad_dog_dieb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_dieb6, 2);
	// void() ad_dog_dieb6  =[ $deathb6, ad_dog_dieb7 ] {};
	QCPP_STATE(22.0f, G->ad_dog_dieb7);
}

// ad/ad_mon_dog.qc:347
void ad_dog_dieb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_dieb7, 2);
	// void() ad_dog_dieb7  =[ $deathb7, ad_dog_dieb8 ] {};
	QCPP_STATE(23.0f, G->ad_dog_dieb8);
}

// ad/ad_mon_dog.qc:348
void ad_dog_dieb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_dieb8, 2);
	// void() ad_dog_dieb8  =[ $deathb8, ad_dog_dieb9 ] {ad_monster_death_postcheck();};
	QCPP_STATE(24.0f, G->ad_dog_dieb9);
	QCPP_CALL(538848, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_dog.qc:349
void ad_dog_dieb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_dieb9, 2);
	// void() ad_dog_dieb9  =[ $deathb9, ad_dog_dieb9 ] {ad_monster_deadbody_check();};
	QCPP_STATE(25.0f, G->ad_dog_dieb9);
	QCPP_CALL(538851, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_dog.qc:353
void ad_dog_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_dog_die, 1);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "dog/ddeath.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55569, "dog/ddeath.wav"), 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_dog_die1 ();
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			qc::ad_dog_die1();
			// };
			return;
		}
		// else ad_dog_dieb1 ();
		qc::ad_dog_dieb1();
	}
	// };
}

// ad/ad_mon_dog.qc:370
void ad_monster_dog ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_dog, 1);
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
	// self.mdl = "progs/mon_dog.mdl";
	game::self ().set (&qfields::mdl, game::Str (QSTR(68701, "progs/mon_dog.mdl")));
	// self.ad_headmdl = "progs/h_dog.mdl";
	game::self ().set (&qfields::ad_headmdl, game::Str (QSTR(53707, "progs/h_dog.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, E(G->self)->mdl.bits ());
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, E(G->self)->ad_headmdl.bits ());
	// self.ad_idle_sound = "dog/idle.wav";
	game::self ().set (&qfields::ad_idle_sound, game::Str (QSTR(55571, "dog/idle.wav")));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_idle_sound.bits ());
	// precache_sound ("dog/dattack1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55568, "dog/dattack1.wav"));
	// precache_sound ("dog/ddeath.wav");
	QBUILTIN(qb::precache_sound, QSTR(55569, "dog/ddeath.wav"));
	// self.ad_pain_sound = "dog/dpain1.wav";
	game::self ().set (&qfields::ad_pain_sound, game::Str (QSTR(55570, "dog/dpain1.wav")));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_pain_sound.bits ());
	// self.ad_sight_sound = "dog/dsight.wav";
	game::self ().set (&qfields::ad_sight_sound, game::Str (QSTR(53637, "dog/dsight.wav")));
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
	// self.ad_idmins = '-32 -32 -24';  // Original mega large bbox
	game::self ().set (&qfields::ad_idmins, glm::vec3(-32.0f, -32.0f, -24.0f));
	// self.ad_idmaxs = '32 32 40';
	game::self ().set (&qfields::ad_idmaxs, glm::vec3(32.0f, 32.0f, 40.0f));
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_DOG;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		game::self ().set (&qfields::ad_bboxtype, G->VR_MELEE_JUMP_);
	}
	// if (self.health < 1) self.health = ad_HP_MONDOG;
	if (E(G->self)->health < 1.0f)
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
	game::self ().set (&qfields::ad_meleeoffset, glm::vec3(24.0f, 0.0f, 10.0f));
	// self.ad_deathstring = " was mauled by a Rottweiler\n";
	game::self ().set (&qfields::ad_deathstring, game::Str (QSTR(56658, " was mauled by a Rottweiler\n")));
	// if (ad_CheckZeroVector(self.ad_jumpdist)) self.ad_jumpdist = '300 0 200';
	t0 = qc::ad_CheckZeroVector(E(G->self)->ad_jumpdist) != 0.0f;
	if (QI(t0))
	{
		game::self ().set (&qfields::ad_jumpdist, glm::vec3(300.0f, 0.0f, 200.0f));
	}
	// if (self.ad_jumprange_x <= 0) self.ad_jumprange_x = ad_MONAI_JUMPDOGNEAR;
	if (E(G->self)->ad_jumprange.x <= 0.0f)
	{
		QSETF(G->self, fld::ad_jumprange_x, 538948, G->VR_TD_FROM_);
	}
	// if (self.ad_jumprange_y <= self.ad_jumprange_x) self.ad_jumprange_y = ad_MONAI_JUMPDOGFAR;
	if (E(G->self)->ad_jumprange.y <= E(G->self)->ad_jumprange.x)
	{
		QSETF(G->self, fld::ad_jumprange_y, 538954, G->MIN_CHARMER_DISTANCE_);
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
	qc::ad_monster_start();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_dog_idlea1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea1 ();
	QCPP_DONEG();
}
void ad_dog_idlea2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea2 ();
	QCPP_DONEG();
}
void ad_dog_idlea3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea3 ();
	QCPP_DONEG();
}
void ad_dog_idlea4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea4 ();
	QCPP_DONEG();
}
void ad_dog_idlea5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea5 ();
	QCPP_DONEG();
}
void ad_dog_idlea6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea6 ();
	QCPP_DONEG();
}
void ad_dog_idlea7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea7 ();
	QCPP_DONEG();
}
void ad_dog_idlea8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea8 ();
	QCPP_DONEG();
}
void ad_dog_idlea9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea9 ();
	QCPP_DONEG();
}
void ad_dog_idlea10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea10 ();
	QCPP_DONEG();
}
void ad_dog_idlea11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea11 ();
	QCPP_DONEG();
}
void ad_dog_idlea12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea12 ();
	QCPP_DONEG();
}
void ad_dog_idlea13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea13 ();
	QCPP_DONEG();
}
void ad_dog_idlea14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea14 ();
	QCPP_DONEG();
}
void ad_dog_idlea15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea15 ();
	QCPP_DONEG();
}
void ad_dog_idlea16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea16 ();
	QCPP_DONEG();
}
void ad_dog_idlea17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea17 ();
	QCPP_DONEG();
}
void ad_dog_idlea18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlea18 ();
	QCPP_DONEG();
}
void ad_dog_idleb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idleb1 ();
	QCPP_DONEG();
}
void ad_dog_idleb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idleb2 ();
	QCPP_DONEG();
}
void ad_dog_idleb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idleb3 ();
	QCPP_DONEG();
}
void ad_dog_idleb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idleb4 ();
	QCPP_DONEG();
}
void ad_dog_idleb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idleb5 ();
	QCPP_DONEG();
}
void ad_dog_idleb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idleb6 ();
	QCPP_DONEG();
}
void ad_dog_idleb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idleb7 ();
	QCPP_DONEG();
}
void ad_dog_idleb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idleb8 ();
	QCPP_DONEG();
}
void ad_dog_idleb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idleb9 ();
	QCPP_DONEG();
}
void ad_dog_idleb10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idleb10 ();
	QCPP_DONEG();
}
void ad_dog_idleb11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idleb11 ();
	QCPP_DONEG();
}
void ad_dog_idleb12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idleb12 ();
	QCPP_DONEG();
}
void ad_dog_idleb13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idleb13 ();
	QCPP_DONEG();
}
void ad_dog_idleb14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idleb14 ();
	QCPP_DONEG();
}
void ad_dog_idlec1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlec1 ();
	QCPP_DONEG();
}
void ad_dog_idlec2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlec2 ();
	QCPP_DONEG();
}
void ad_dog_idlec3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlec3 ();
	QCPP_DONEG();
}
void ad_dog_idlec4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlec4 ();
	QCPP_DONEG();
}
void ad_dog_idlec5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlec5 ();
	QCPP_DONEG();
}
void ad_dog_idlec6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlec6 ();
	QCPP_DONEG();
}
void ad_dog_idlec7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlec7 ();
	QCPP_DONEG();
}
void ad_dog_idlec8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlec8 ();
	QCPP_DONEG();
}
void ad_dog_idlec9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlec9 ();
	QCPP_DONEG();
}
void ad_dog_idlec10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlec10 ();
	QCPP_DONEG();
}
void ad_dog_idlec11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlec11 ();
	QCPP_DONEG();
}
void ad_dog_idlec12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlec12 ();
	QCPP_DONEG();
}
void ad_dog_idlec13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlec13 ();
	QCPP_DONEG();
}
void ad_dog_idlec14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_idlec14 ();
	QCPP_DONEG();
}
void ad_dog_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_stand1 ();
	QCPP_DONEG();
}
void ad_dog_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_stand2 ();
	QCPP_DONEG();
}
void ad_dog_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_stand3 ();
	QCPP_DONEG();
}
void ad_dog_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_stand4 ();
	QCPP_DONEG();
}
void ad_dog_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_stand5 ();
	QCPP_DONEG();
}
void ad_dog_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_stand6 ();
	QCPP_DONEG();
}
void ad_dog_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_stand7 ();
	QCPP_DONEG();
}
void ad_dog_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_stand8 ();
	QCPP_DONEG();
}
void ad_dog_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_stand9 ();
	QCPP_DONEG();
}
void ad_dog_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walk1 ();
	QCPP_DONEG();
}
void ad_dog_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walk2 ();
	QCPP_DONEG();
}
void ad_dog_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walk3 ();
	QCPP_DONEG();
}
void ad_dog_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walk4 ();
	QCPP_DONEG();
}
void ad_dog_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walk5 ();
	QCPP_DONEG();
}
void ad_dog_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walk6 ();
	QCPP_DONEG();
}
void ad_dog_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walk7 ();
	QCPP_DONEG();
}
void ad_dog_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walk8 ();
	QCPP_DONEG();
}
void ad_dog_walkb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walkb1 ();
	QCPP_DONEG();
}
void ad_dog_walkb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walkb2 ();
	QCPP_DONEG();
}
void ad_dog_walkb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walkb3 ();
	QCPP_DONEG();
}
void ad_dog_walkb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walkb4 ();
	QCPP_DONEG();
}
void ad_dog_walkb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walkb5 ();
	QCPP_DONEG();
}
void ad_dog_walkb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walkb6 ();
	QCPP_DONEG();
}
void ad_dog_walkb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walkb7 ();
	QCPP_DONEG();
}
void ad_dog_walkb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_walkb8 ();
	QCPP_DONEG();
}
void ad_dog_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_run1 ();
	QCPP_DONEG();
}
void ad_dog_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_run2 ();
	QCPP_DONEG();
}
void ad_dog_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_run3 ();
	QCPP_DONEG();
}
void ad_dog_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_run4 ();
	QCPP_DONEG();
}
void ad_dog_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_run5 ();
	QCPP_DONEG();
}
void ad_dog_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_run6 ();
	QCPP_DONEG();
}
void ad_dog_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_run7 ();
	QCPP_DONEG();
}
void ad_dog_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_run8 ();
	QCPP_DONEG();
}
void ad_dog_run9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_run9 ();
	QCPP_DONEG();
}
void ad_dog_run10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_run10 ();
	QCPP_DONEG();
}
void ad_dog_run11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_run11 ();
	QCPP_DONEG();
}
void ad_dog_run12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_run12 ();
	QCPP_DONEG();
}
void ad_dog_bite ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_bite ();
	QCPP_DONEG();
}
void ad_dog_atta1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_atta1 ();
	QCPP_DONEG();
}
void ad_dog_atta2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_atta2 ();
	QCPP_DONEG();
}
void ad_dog_atta3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_atta3 ();
	QCPP_DONEG();
}
void ad_dog_atta4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_atta4 ();
	QCPP_DONEG();
}
void ad_dog_atta5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_atta5 ();
	QCPP_DONEG();
}
void ad_dog_atta6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_atta6 ();
	QCPP_DONEG();
}
void ad_dog_atta7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_atta7 ();
	QCPP_DONEG();
}
void ad_dog_atta8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_atta8 ();
	QCPP_DONEG();
}
void ad_Dog_JumpTouch ()
{
	float *const qg = qcvm->globals;
	qc::ad_Dog_JumpTouch ();
	QCPP_DONEG();
}
void ad_dog_leap1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_leap1 ();
	QCPP_DONEG();
}
void ad_dog_leap2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_leap2 ();
	QCPP_DONEG();
}
void ad_dog_leap3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_leap3 ();
	QCPP_DONEG();
}
void ad_dog_leap4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_leap4 ();
	QCPP_DONEG();
}
void ad_dog_leap5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_leap5 ();
	QCPP_DONEG();
}
void ad_dog_leap6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_leap6 ();
	QCPP_DONEG();
}
void ad_dog_leap7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_leap7 ();
	QCPP_DONEG();
}
void ad_dog_leap8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_leap8 ();
	QCPP_DONEG();
}
void ad_dog_leap9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_leap9 ();
	QCPP_DONEG();
}
void ad_dog_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_pain1 ();
	QCPP_DONEG();
}
void ad_dog_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_pain2 ();
	QCPP_DONEG();
}
void ad_dog_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_pain3 ();
	QCPP_DONEG();
}
void ad_dog_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_pain4 ();
	QCPP_DONEG();
}
void ad_dog_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_pain5 ();
	QCPP_DONEG();
}
void ad_dog_pain6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_pain6 ();
	QCPP_DONEG();
}
void ad_dog_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb1 ();
	QCPP_DONEG();
}
void ad_dog_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb2 ();
	QCPP_DONEG();
}
void ad_dog_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb3 ();
	QCPP_DONEG();
}
void ad_dog_painb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb4 ();
	QCPP_DONEG();
}
void ad_dog_painb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb5 ();
	QCPP_DONEG();
}
void ad_dog_painb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb6 ();
	QCPP_DONEG();
}
void ad_dog_painb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb7 ();
	QCPP_DONEG();
}
void ad_dog_painb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb8 ();
	QCPP_DONEG();
}
void ad_dog_painb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb9 ();
	QCPP_DONEG();
}
void ad_dog_painb10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb10 ();
	QCPP_DONEG();
}
void ad_dog_painb11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb11 ();
	QCPP_DONEG();
}
void ad_dog_painb12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb12 ();
	QCPP_DONEG();
}
void ad_dog_painb13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb13 ();
	QCPP_DONEG();
}
void ad_dog_painb14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb14 ();
	QCPP_DONEG();
}
void ad_dog_painb15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb15 ();
	QCPP_DONEG();
}
void ad_dog_painb16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_painb16 ();
	QCPP_DONEG();
}
void ad_dog_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_dog_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_die1 ();
	QCPP_DONEG();
}
void ad_dog_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_die2 ();
	QCPP_DONEG();
}
void ad_dog_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_die3 ();
	QCPP_DONEG();
}
void ad_dog_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_die4 ();
	QCPP_DONEG();
}
void ad_dog_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_die5 ();
	QCPP_DONEG();
}
void ad_dog_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_die6 ();
	QCPP_DONEG();
}
void ad_dog_die7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_die7 ();
	QCPP_DONEG();
}
void ad_dog_die8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_die8 ();
	QCPP_DONEG();
}
void ad_dog_die9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_die9 ();
	QCPP_DONEG();
}
void ad_dog_dieb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_dieb1 ();
	QCPP_DONEG();
}
void ad_dog_dieb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_dieb2 ();
	QCPP_DONEG();
}
void ad_dog_dieb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_dieb3 ();
	QCPP_DONEG();
}
void ad_dog_dieb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_dieb4 ();
	QCPP_DONEG();
}
void ad_dog_dieb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_dieb5 ();
	QCPP_DONEG();
}
void ad_dog_dieb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_dieb6 ();
	QCPP_DONEG();
}
void ad_dog_dieb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_dieb7 ();
	QCPP_DONEG();
}
void ad_dog_dieb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_dieb8 ();
	QCPP_DONEG();
}
void ad_dog_dieb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_dieb9 ();
	QCPP_DONEG();
}
void ad_dog_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_dog_die ();
	QCPP_DONEG();
}
void ad_monster_dog ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_dog ();
	QCPP_DONEG();
}
} // namespace qct
