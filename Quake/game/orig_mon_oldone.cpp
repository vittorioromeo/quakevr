// orig_mon_oldone.cpp -- the game code of QuakeC's orig_mon_oldone.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/orig_mon.h"
#include "decls/frikbot.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "gview/orig_mon_oldone.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_achieve.h"
#include "vr_to.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int origin_x = 10;
constexpr int origin_y = 11;
constexpr int origin_z = 12;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int old_idle1 = 5754;
constexpr int old_idle2 = 5755;
constexpr int old_idle3 = 5756;
constexpr int old_idle4 = 5757;
constexpr int old_idle5 = 5758;
constexpr int old_idle6 = 5759;
constexpr int old_idle7 = 5760;
constexpr int old_idle8 = 5761;
constexpr int old_idle9 = 5762;
constexpr int old_idle10 = 5763;
constexpr int old_idle11 = 5764;
constexpr int old_idle12 = 5765;
constexpr int old_idle13 = 5766;
constexpr int old_idle14 = 5767;
constexpr int old_idle15 = 5768;
constexpr int old_idle16 = 5769;
constexpr int old_idle17 = 5770;
constexpr int old_idle18 = 5771;
constexpr int old_idle19 = 5772;
constexpr int old_idle20 = 5773;
constexpr int old_idle21 = 5774;
constexpr int old_idle22 = 5775;
constexpr int old_idle23 = 5776;
constexpr int old_idle24 = 5777;
constexpr int old_idle25 = 5778;
constexpr int old_idle26 = 5779;
constexpr int old_idle27 = 5780;
constexpr int old_idle28 = 5781;
constexpr int old_idle29 = 5782;
constexpr int old_idle30 = 5783;
constexpr int old_idle31 = 5784;
constexpr int old_idle32 = 5785;
constexpr int old_idle33 = 5786;
constexpr int old_idle34 = 5787;
constexpr int old_idle35 = 5788;
constexpr int old_idle36 = 5789;
constexpr int old_idle37 = 5790;
constexpr int old_idle38 = 5791;
constexpr int old_idle39 = 5792;
constexpr int old_idle40 = 5793;
constexpr int old_idle41 = 5794;
constexpr int old_idle42 = 5795;
constexpr int old_idle43 = 5796;
constexpr int old_idle44 = 5797;
constexpr int old_idle45 = 5798;
constexpr int old_idle46 = 5799;
constexpr int old_thrash1 = 5800;
constexpr int old_thrash2 = 5801;
constexpr int old_thrash3 = 5802;
constexpr int old_thrash4 = 5803;
constexpr int old_thrash5 = 5804;
constexpr int old_thrash6 = 5805;
constexpr int old_thrash7 = 5806;
constexpr int old_thrash8 = 5807;
constexpr int old_thrash9 = 5808;
constexpr int old_thrash10 = 5809;
constexpr int old_thrash11 = 5810;
constexpr int old_thrash12 = 5811;
constexpr int old_thrash13 = 5812;
constexpr int old_thrash14 = 5813;
constexpr int old_thrash15 = 5814;
constexpr int old_thrash16 = 5815;
constexpr int old_thrash17 = 5816;
constexpr int old_thrash18 = 5817;
constexpr int old_thrash19 = 5818;
constexpr int old_thrash20 = 5819;
constexpr int finale_1 = 5820;
constexpr int finale_2 = 5821;
constexpr int finale_3 = 5822;
constexpr int finale_4 = 5823;
constexpr int nopain = 5824;
constexpr int monster_oldone = 5825;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a {55407}; // "a"
constexpr game::StrImm abcdefghijklmlkjihgfedcb {62009}; // "abcdefghijklmlkjihgfedcb"
constexpr game::StrImm b {55408}; // "b"
constexpr game::StrImm boss2_death_wav {62008}; // "boss2/death.wav"
constexpr game::StrImm boss2_idle_wav {62021}; // "boss2/idle.wav"
constexpr game::StrImm boss2_pop2_wav {62010}; // "boss2/pop2.wav"
constexpr game::StrImm boss2_sight_wav {53662}; // "boss2/sight.wav"
constexpr game::StrImm c {55409}; // "c"
constexpr game::StrImm congratulations_and_well_done_you_have {
    62012}; // "Congratulations and well done! You have\nbeaten the hideo..."
constexpr game::StrImm e {55411}; // "e"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm g {55413}; // "g"
constexpr game::StrImm i {55415}; // "i"
constexpr game::StrImm info_intermission {56502}; // "info_intermission"
constexpr game::StrImm k {55417}; // "k"
constexpr game::StrImm m {55419}; // "m"
constexpr game::StrImm misc_r_tele1_wav {56854}; // "misc/r_tele1.wav"
constexpr game::StrImm misc_teleporttrain {62003}; // "misc_teleporttrain"
constexpr game::StrImm no_info_intermission {62002}; // "no info_intermission"
constexpr game::StrImm no_teleporttrain {62004}; // "no teleporttrain"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_oldone_mdl {62020}; // "progs/oldone.mdl"
constexpr game::StrImm progs_player_mdl {55482}; // "progs/player.mdl"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// orig_mon_oldone.qc:28
void old_idle1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle1);
	// void() old_idle1        =[      $old1,  old_idle2       ] {};
	game::self ().state (0.0f, G->old_idle2);
}

// orig_mon_oldone.qc:29
void old_idle2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle2);
	// void() old_idle2        =[      $old2,  old_idle3       ] {};
	game::self ().state (1.0f, G->old_idle3);
}

// orig_mon_oldone.qc:30
void old_idle3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle3);
	// void() old_idle3        =[      $old3,  old_idle4       ] {};
	game::self ().state (2.0f, G->old_idle4);
}

// orig_mon_oldone.qc:31
void old_idle4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle4);
	// void() old_idle4        =[      $old4,  old_idle5       ] {};
	game::self ().state (3.0f, G->old_idle5);
}

// orig_mon_oldone.qc:32
void old_idle5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle5);
	// void() old_idle5        =[      $old5,  old_idle6       ] {};
	game::self ().state (4.0f, G->old_idle6);
}

// orig_mon_oldone.qc:33
void old_idle6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle6);
	// void() old_idle6        =[      $old6,  old_idle7       ] {};
	game::self ().state (5.0f, G->old_idle7);
}

// orig_mon_oldone.qc:34
void old_idle7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle7);
	// void() old_idle7        =[      $old7,  old_idle8       ] {};
	game::self ().state (6.0f, G->old_idle8);
}

// orig_mon_oldone.qc:35
void old_idle8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle8);
	// void() old_idle8        =[      $old8,  old_idle9       ] {};
	game::self ().state (7.0f, G->old_idle9);
}

// orig_mon_oldone.qc:36
void old_idle9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle9);
	// void() old_idle9        =[      $old9,  old_idle10      ] {};
	game::self ().state (8.0f, G->old_idle10);
}

// orig_mon_oldone.qc:37
void old_idle10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle10);
	// void() old_idle10       =[      $old10, old_idle11      ] {};
	game::self ().state (9.0f, G->old_idle11);
}

// orig_mon_oldone.qc:38
void old_idle11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle11);
	// void() old_idle11       =[      $old11, old_idle12      ] {};
	game::self ().state (10.0f, G->old_idle12);
}

// orig_mon_oldone.qc:39
void old_idle12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle12);
	// void() old_idle12       =[      $old12, old_idle13      ] {};
	game::self ().state (11.0f, G->old_idle13);
}

// orig_mon_oldone.qc:40
void old_idle13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle13);
	// void() old_idle13       =[      $old13, old_idle14      ] {};
	game::self ().state (12.0f, G->old_idle14);
}

// orig_mon_oldone.qc:41
void old_idle14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle14);
	// void() old_idle14       =[      $old14, old_idle15      ] {};
	game::self ().state (13.0f, G->old_idle15);
}

// orig_mon_oldone.qc:42
void old_idle15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle15);
	// void() old_idle15       =[      $old15, old_idle16      ] {};
	game::self ().state (14.0f, G->old_idle16);
}

// orig_mon_oldone.qc:43
void old_idle16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle16);
	// void() old_idle16       =[      $old16, old_idle17      ] {};
	game::self ().state (15.0f, G->old_idle17);
}

// orig_mon_oldone.qc:44
void old_idle17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle17);
	// void() old_idle17       =[      $old17, old_idle18      ] {};
	game::self ().state (16.0f, G->old_idle18);
}

// orig_mon_oldone.qc:45
void old_idle18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle18);
	// void() old_idle18       =[      $old18, old_idle19      ] {};
	game::self ().state (17.0f, G->old_idle19);
}

// orig_mon_oldone.qc:46
void old_idle19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle19);
	// void() old_idle19       =[      $old19, old_idle20      ] {};
	game::self ().state (18.0f, G->old_idle20);
}

// orig_mon_oldone.qc:47
void old_idle20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle20);
	// void() old_idle20       =[      $old20, old_idle21      ] {};
	game::self ().state (19.0f, G->old_idle21);
}

// orig_mon_oldone.qc:48
void old_idle21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle21);
	// void() old_idle21       =[      $old21, old_idle22      ] {};
	game::self ().state (20.0f, G->old_idle22);
}

// orig_mon_oldone.qc:49
void old_idle22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle22);
	// void() old_idle22       =[      $old22, old_idle23      ] {};
	game::self ().state (21.0f, G->old_idle23);
}

// orig_mon_oldone.qc:50
void old_idle23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle23);
	// void() old_idle23       =[      $old23, old_idle24      ] {};
	game::self ().state (22.0f, G->old_idle24);
}

// orig_mon_oldone.qc:51
void old_idle24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle24);
	// void() old_idle24       =[      $old24, old_idle25      ] {};
	game::self ().state (23.0f, G->old_idle25);
}

// orig_mon_oldone.qc:52
void old_idle25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle25);
	// void() old_idle25       =[      $old25, old_idle26      ] {};
	game::self ().state (24.0f, G->old_idle26);
}

// orig_mon_oldone.qc:53
void old_idle26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle26);
	// void() old_idle26       =[      $old26, old_idle27      ] {};
	game::self ().state (25.0f, G->old_idle27);
}

// orig_mon_oldone.qc:54
void old_idle27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle27);
	// void() old_idle27       =[      $old27, old_idle28      ] {};
	game::self ().state (26.0f, G->old_idle28);
}

// orig_mon_oldone.qc:55
void old_idle28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle28);
	// void() old_idle28       =[      $old28, old_idle29      ] {};
	game::self ().state (27.0f, G->old_idle29);
}

// orig_mon_oldone.qc:56
void old_idle29 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle29);
	// void() old_idle29       =[      $old29, old_idle30      ] {};
	game::self ().state (28.0f, G->old_idle30);
}

// orig_mon_oldone.qc:57
void old_idle30 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle30);
	// void() old_idle30       =[      $old30, old_idle31      ] {};
	game::self ().state (29.0f, G->old_idle31);
}

// orig_mon_oldone.qc:58
void old_idle31 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle31);
	// void() old_idle31       =[      $old31, old_idle32      ] {};
	game::self ().state (30.0f, G->old_idle32);
}

// orig_mon_oldone.qc:59
void old_idle32 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle32);
	// void() old_idle32       =[      $old32, old_idle33      ] {};
	game::self ().state (31.0f, G->old_idle33);
}

// orig_mon_oldone.qc:60
void old_idle33 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle33);
	// void() old_idle33       =[      $old33, old_idle34      ] {};
	game::self ().state (32.0f, G->old_idle34);
}

// orig_mon_oldone.qc:61
void old_idle34 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle34);
	// void() old_idle34       =[      $old34, old_idle35      ] {};
	game::self ().state (33.0f, G->old_idle35);
}

// orig_mon_oldone.qc:62
void old_idle35 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle35);
	// void() old_idle35       =[      $old35, old_idle36      ] {};
	game::self ().state (34.0f, G->old_idle36);
}

// orig_mon_oldone.qc:63
void old_idle36 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle36);
	// void() old_idle36       =[      $old36, old_idle37      ] {};
	game::self ().state (35.0f, G->old_idle37);
}

// orig_mon_oldone.qc:64
void old_idle37 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle37);
	// void() old_idle37       =[      $old37, old_idle38      ] {};
	game::self ().state (36.0f, G->old_idle38);
}

// orig_mon_oldone.qc:65
void old_idle38 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle38);
	// void() old_idle38       =[      $old38, old_idle39      ] {};
	game::self ().state (37.0f, G->old_idle39);
}

// orig_mon_oldone.qc:66
void old_idle39 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle39);
	// void() old_idle39       =[      $old39, old_idle40      ] {};
	game::self ().state (38.0f, G->old_idle40);
}

// orig_mon_oldone.qc:67
void old_idle40 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle40);
	// void() old_idle40       =[      $old40, old_idle41      ] {};
	game::self ().state (39.0f, G->old_idle41);
}

// orig_mon_oldone.qc:68
void old_idle41 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle41);
	// void() old_idle41       =[      $old41, old_idle42      ] {};
	game::self ().state (40.0f, G->old_idle42);
}

// orig_mon_oldone.qc:69
void old_idle42 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle42);
	// void() old_idle42       =[      $old42, old_idle43      ] {};
	game::self ().state (41.0f, G->old_idle43);
}

// orig_mon_oldone.qc:70
void old_idle43 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle43);
	// void() old_idle43       =[      $old43, old_idle44      ] {};
	game::self ().state (42.0f, G->old_idle44);
}

// orig_mon_oldone.qc:71
void old_idle44 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle44);
	// void() old_idle44       =[      $old44, old_idle45      ] {};
	game::self ().state (43.0f, G->old_idle45);
}

// orig_mon_oldone.qc:72
void old_idle45 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle45);
	// void() old_idle45       =[      $old45, old_idle46      ] {};
	game::self ().state (44.0f, G->old_idle46);
}

// orig_mon_oldone.qc:73
void old_idle46 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle46);
	// void() old_idle46       =[      $old46, old_idle1       ] {};
	game::self ().state (45.0f, G->old_idle1);
}

// orig_mon_oldone.qc:76
void old_thrash1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash1);
	// void() old_thrash1        =[ $shake1,  old_thrash2       ] {lightstyle(0, "m");};
	game::self ().state (46.0f, G->old_thrash2);
	bi::lightstyle (0.0f, qstr::m);
}

// orig_mon_oldone.qc:77
void old_thrash2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash2);
	// void() old_thrash2        =[      $shake2,  old_thrash3       ] {lightstyle(0, "k");};
	game::self ().state (47.0f, G->old_thrash3);
	bi::lightstyle (0.0f, qstr::k);
}

// orig_mon_oldone.qc:78
void old_thrash3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash3);
	// void() old_thrash3        =[      $shake3,  old_thrash4       ] {lightstyle(0, "k");};
	game::self ().state (48.0f, G->old_thrash4);
	bi::lightstyle (0.0f, qstr::k);
}

// orig_mon_oldone.qc:79
void old_thrash4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash4);
	// void() old_thrash4        =[      $shake4,  old_thrash5       ] {lightstyle(0, "i");};
	game::self ().state (49.0f, G->old_thrash5);
	bi::lightstyle (0.0f, qstr::i);
}

// orig_mon_oldone.qc:80
void old_thrash5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash5);
	// void() old_thrash5        =[      $shake5,  old_thrash6       ] {lightstyle(0, "g");};
	game::self ().state (50.0f, G->old_thrash6);
	bi::lightstyle (0.0f, qstr::g);
}

// orig_mon_oldone.qc:81
void old_thrash6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash6);
	// void() old_thrash6        =[      $shake6,  old_thrash7       ] {lightstyle(0, "e");};
	game::self ().state (51.0f, G->old_thrash7);
	bi::lightstyle (0.0f, qstr::e);
}

// orig_mon_oldone.qc:82
void old_thrash7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash7);
	// void() old_thrash7        =[      $shake7,  old_thrash8       ] {lightstyle(0, "c");};
	game::self ().state (52.0f, G->old_thrash8);
	bi::lightstyle (0.0f, qstr::c);
}

// orig_mon_oldone.qc:83
void old_thrash8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash8);
	// void() old_thrash8        =[      $shake8,  old_thrash9       ] {lightstyle(0, "a");};
	game::self ().state (53.0f, G->old_thrash9);
	bi::lightstyle (0.0f, qstr::a);
}

// orig_mon_oldone.qc:84
void old_thrash9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash9);
	// void() old_thrash9        =[      $shake9,  old_thrash10      ] {lightstyle(0, "c");};
	game::self ().state (54.0f, G->old_thrash10);
	bi::lightstyle (0.0f, qstr::c);
}

// orig_mon_oldone.qc:85
void old_thrash10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash10);
	// void() old_thrash10       =[      $shake10, old_thrash11      ] {lightstyle(0, "e");};
	game::self ().state (55.0f, G->old_thrash11);
	bi::lightstyle (0.0f, qstr::e);
}

// orig_mon_oldone.qc:86
void old_thrash11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash11);
	// void() old_thrash11       =[      $shake11, old_thrash12      ] {lightstyle(0, "g");};
	game::self ().state (56.0f, G->old_thrash12);
	bi::lightstyle (0.0f, qstr::g);
}

// orig_mon_oldone.qc:87
void old_thrash12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash12);
	// void() old_thrash12       =[      $shake12, old_thrash13      ] {lightstyle(0, "i");};
	game::self ().state (57.0f, G->old_thrash13);
	bi::lightstyle (0.0f, qstr::i);
}

// orig_mon_oldone.qc:88
void old_thrash13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash13);
	// void() old_thrash13       =[      $shake13, old_thrash14      ] {lightstyle(0, "k");};
	game::self ().state (58.0f, G->old_thrash14);
	bi::lightstyle (0.0f, qstr::k);
}

// orig_mon_oldone.qc:89
void old_thrash14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash14);
	// void() old_thrash14       =[      $shake14, old_thrash15      ] {lightstyle(0, "m");};
	game::self ().state (59.0f, G->old_thrash15);
	bi::lightstyle (0.0f, qstr::m);
}

// orig_mon_oldone.qc:90
void old_thrash15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash15);
	// void() old_thrash15       =[      $shake15, old_thrash16      ] {lightstyle(0, "m");
	self.state (60.0f, G->old_thrash16);
	bi::lightstyle (0.0f, qstr::m);
	// self.cnt = self.cnt + 1;
	self.set (&qfields::cnt, self->cnt + 1.0f);
	// if(self.cnt != 3)
	if (self->cnt != 3.0f)
	{
		// self.think = old_thrash1;
		self.set (&qfields::think, G->old_thrash1);
	}
	// };
}

// orig_mon_oldone.qc:95
void old_thrash16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash16);
	// void() old_thrash16       =[      $shake16, old_thrash17      ] {lightstyle(0, "g");};
	game::self ().state (61.0f, G->old_thrash17);
	bi::lightstyle (0.0f, qstr::g);
}

// orig_mon_oldone.qc:96
void old_thrash17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash17);
	// void() old_thrash17       =[      $shake17, old_thrash18      ] {lightstyle(0, "c");};
	game::self ().state (62.0f, G->old_thrash18);
	bi::lightstyle (0.0f, qstr::c);
}

// orig_mon_oldone.qc:97
void old_thrash18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash18);
	// void() old_thrash18       =[      $shake18, old_thrash19      ] {lightstyle(0, "b");};
	game::self ().state (63.0f, G->old_thrash19);
	bi::lightstyle (0.0f, qstr::b);
}

// orig_mon_oldone.qc:98
void old_thrash19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash19);
	// void() old_thrash19       =[      $shake19, old_thrash20      ] {lightstyle(0, "a");};
	game::self ().state (64.0f, G->old_thrash20);
	bi::lightstyle (0.0f, qstr::a);
}

// orig_mon_oldone.qc:99
void old_thrash20 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash20);
	// void() old_thrash20       =[      $shake20, old_thrash20      ] {finale_4();};
	self.state (65.0f, G->old_thrash20);
	qc::finale_4 (self);
}

// orig_mon_oldone.qc:104
void finale_1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::finale_1);
	int pos, pl, timer;
	glm::vec3 v0;
	// killed_monsters = killed_monsters + 1;
	G->killed_monsters = G->killed_monsters + 1.0f;
	// WriteByte(MSG_ALL, SVC_KILLEDMONSTER);    // FIXME: reliable broadcast
	qc::WriteByte (to::everyone (), G->SVC_KILLEDMONSTER_);
	// intermission_exittime = time + 10000000;    // never allow exit
	G->intermission_exittime = G->time + 10000000.0f;
	// intermission_running = 1;
	G->intermission_running = 1.0f;
	// pos = find(world, classname, "info_intermission");
	pos = bi::find (G->world, fld::classname, qstr::info_intermission).ofs ();
	// if(!pos)
	if (!pos)
	{
		// error ("no info_intermission");
		bi::error (qstr::no_info_intermission);
	}
	// pl = find(world, classname, "misc_teleporttrain");
	pl = bi::find (G->world, fld::classname, qstr::misc_teleporttrain).ofs ();
	// if(!pl)
	if (!pl)
	{
		// error ("no teleporttrain");
		bi::error (qstr::no_teleporttrain);
	}
	// remove(pl);
	bi::remove (Ent (pl));
	// WriteByte(MSG_ALL, SVC_FINALE);
	qc::WriteByte (to::everyone (), G->IID_LAVA_SUPER_NAILGUN_);
	// WriteString (MSG_ALL, "");
	qc::WriteString (to::everyone (), qstr::empty);
	// pl = VR_Player();
	pl = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while(pl != world)
	for (;;)
	{
		frame.loop ();
		if (!(pl != G->world.ofs ()))
			break;
		// pl.view_ofs = '0 0 0';
		Ent (pl).set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
		// pl.angles = other.v_angle = pos.mangle;
		v0 = E (pos)->mangle;
		G->other.set (&qfields::v_angle, v0);
		Ent (pl).set (&qfields::angles, v0);
		// pl.fixangle = TRUE;        // turn this way immediately
		Ent (pl).set (&qfields::fixangle, G->TRUE_);
		// pl.map = self.map;
		Ent (pl).set (&qfields::map, self->map);
		// pl.nextthink = time + 0.5;
		Ent (pl).set (&qfields::nextthink, G->time + 0.5f);
		// pl.takedamage = DAMAGE_NO;
		Ent (pl).set (&qfields::takedamage, 0.0f);
		// pl.solid = SOLID_NOT;
		Ent (pl).set (&qfields::solid, 0.0f);
		// pl.movetype = MOVETYPE_NONE;
		Ent (pl).set (&qfields::movetype, 0.0f);
		// pl.modelindex = 0;
		Ent (pl).set (&qfields::modelindex, 0.0f);
		// setorigin(pl, pos.origin);
		bi::setorigin (Ent (pl), E (pos)->origin);
		// pl = VR_NextPlayer(pl);
		pl = bi::find (Ent (pl), fld::classname, qstr::player).ofs ();
	}
	// }
	// timer = spawn();
	timer = bi::spawn ().ofs ();
	// timer.nextthink = time + 1;
	Ent (timer).set (&qfields::nextthink, G->time + 1.0f);
	// timer.think = finale_2;
	Ent (timer).set (&qfields::think, G->finale_2);
	achieve::finale ("end", "ACH_DEFEAT_SHUB", "ACH_DEFEAT_SHUB_NIGHTMARE");
	// };
}

// orig_mon_oldone.qc:152
void finale_2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::finale_2);
	glm::vec3 o;
	// o = shub.origin - '0 100 0';
	o = E (G->shub)->origin - glm::vec3 (0.0f, 100.0f, 0.0f);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte (to::everyoneLossy (), G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_TELEPORT);
	qc::WriteByte (to::everyoneLossy (), G->IID_WETSUIT_);
	// WriteVec3(MSG_BROADCAST, o);
	qc::WriteVec3 (to::everyoneLossy (), o);
	// sound(shub, CHAN_VOICE, "misc/r_tele1.wav", 1, ATTN_NORM);
	qc::sound (G->shub, G->VR_ATT_DAGGER_, qstr::misc_r_tele1_wav, 1.0f, G->TRUE_);
	// self.nextthink = time + 2;
	self.set (&qfields::nextthink, G->time + 2.0f);
	// self.think = finale_3;
	self.set (&qfields::think, G->finale_3);
	// };
}

// orig_mon_oldone.qc:169
void finale_3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::finale_3);
	// shub.think = old_thrash1;
	G->shub.set (&qfields::think, G->old_thrash1);
	// sound(shub, CHAN_VOICE, "boss2/death.wav", 1, ATTN_NORM);
	qc::sound (G->shub, G->VR_ATT_DAGGER_, qstr::boss2_death_wav, 1.0f, G->TRUE_);
	// lightstyle(0, "abcdefghijklmlkjihgfedcb");
	bi::lightstyle (0.0f, qstr::abcdefghijklmlkjihgfedcb);
	// };
}

// orig_mon_oldone.qc:177
void finale_4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::finale_4);
	float x, y, z, r;
	int n;
	glm::vec3 oldo;
	// sound(self, CHAN_VOICE, "boss2/pop2.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::boss2_pop2_wav, 1.0f, G->TRUE_);
	// oldo = self.origin;
	oldo = self->origin;
	// z = 16;
	z = 16.0f;
	// while(z <= 144)
	for (;;)
	{
		frame.loop ();
		if (!(z <= 144.0f))
			break;
		// x = -64;
		x = -64.0f;
		// while(x <= 64)
		for (;;)
		{
			frame.loop ();
			if (!(x <= 64.0f))
				break;
			// y = -64;
			y = -64.0f;
			// while(y <= 64)
			for (;;)
			{
				frame.loop ();
				if (!(y <= 64.0f))
					break;
				// self.origin_x = oldo_x + x;
				QSETF (self, fld::origin_x, 360637, oldo.x + x);
				// self.origin_y = oldo_y + y;
				QSETF (self, fld::origin_y, 360640, oldo.y + y);
				// self.origin_z = oldo_z + z;
				QSETF (self, fld::origin_z, 360643, oldo.z + z);
				// r = random();
				r = qbi::random ();
				// if(r < 0.3)
				if (r < 0.300000012f)
				{
					// ThrowGib("progs/gib1.mdl", -999);
					qc::ThrowGib (self, qstr::progs_gib1_mdl, -999.0f);
					// else if(r < 0.6)
				}
				else if (r < 0.600000024f)
				{
					// ThrowGib("progs/gib2.mdl", -999);
					qc::ThrowGib (self, qstr::progs_gib2_mdl, -999.0f);
					// else
					// ThrowGib("progs/gib3.mdl", -999);
				}
				else
				{
					qc::ThrowGib (self, qstr::progs_gib3_mdl, -999.0f);
					// y = y + 32;
				}
				y = y + 32.0f;
			}
			// }
			// x = x + 32;
			x = x + 32.0f;
		}
		// }
		// z = z + 96;
		z = z + 96.0f;
	}
	// }
	// WriteByte(MSG_ALL, SVC_FINALE);
	qc::WriteByte (to::everyone (), G->IID_LAVA_SUPER_NAILGUN_);
	// WriteString (MSG_ALL, "Congratulations and well done! You have\nbeaten the hideous Shub-Niggurath, and\nher hundreds of ugly changelings and\nmonsters. You have
	qc::WriteString (to::everyone (), qstr::congratulations_and_well_done_you_have);
	// n = spawn();
	n = bi::spawn ().ofs ();
	// setmodel(n, "progs/player.mdl");
	bi::setmodel (Ent (n), qstr::progs_player_mdl);
	// oldo = oldo - '32 264 0';
	oldo = oldo - glm::vec3 (32.0f, 264.0f, 0.0f);
	// setorigin(n, oldo);
	bi::setorigin (Ent (n), oldo);
	// n.angles = '0 290 0';
	Ent (n).set (&qfields::angles, glm::vec3 (0.0f, 290.0f, 0.0f));
	// n.frame = 1;
	Ent (n).set (&qfields::frame, 1.0f);
	// remove(self);
	bi::remove (self);
	// WriteByte(MSG_ALL, SVC_CDTRACK);
	qc::WriteByte (to::everyone (), G->FL_MONSTER_);
	// WriteByte(MSG_ALL, 3);
	qc::WriteByte (to::everyone (), 3.0f);
	// WriteByte(MSG_ALL, 3);
	qc::WriteByte (to::everyone (), 3.0f);
	// lightstyle(0, "m");
	bi::lightstyle (0.0f, qstr::m);
	// };
}

// orig_mon_oldone.qc:238
void nopain (Ent self, Ent, float)
{
	const FnFrame frame (fnum::nopain);
	// self.health = 40000;
	self.set (&qfields::health, 40000.0f);
	// };
}

/*QUAKED monster_oldone (1 0 0) (-16 -16 -24) (16 16 32)
*/
// orig_mon_oldone.qc:248
void monster_oldone (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_oldone);
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (self) != 0.0f;
	if (QI (t0))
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
	// precache_model2("progs/oldone.mdl");
	bi::precache_model2 (qstr::progs_oldone_mdl);
	// precache_sound2("boss2/death.wav");
	bi::precache_sound2 (qstr::boss2_death_wav);
	// precache_sound2("boss2/idle.wav");
	bi::precache_sound2 (qstr::boss2_idle_wav);
	// precache_sound2("boss2/sight.wav");
	bi::precache_sound2 (qstr::boss2_sight_wav);
	// precache_sound2("boss2/pop2.wav");
	bi::precache_sound2 (qstr::boss2_pop2_wav);
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/oldone.mdl");
	bi::setmodel (self, qstr::progs_oldone_mdl);
	// setsize(self, '-160 -128 -24', '160 128 256');
	bi::setsize (self, glm::vec3 (-160.0f, -128.0f, -24.0f), glm::vec3 (160.0f, 128.0f, 256.0f));
	// self.health = 40000;        // kill by telefrag
	self.set (&qfields::health, 40000.0f);
	// self.think = old_idle1;
	self.set (&qfields::think, G->old_idle1);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.takedamage = DAMAGE_YES;
	self.set (&qfields::takedamage, G->TRUE_);
	// self.th_pain = nopain;
	self.set (&qfields::th_pain, G->nopain);
	// self.th_die = finale_1;
	self.set (&qfields::th_die, G->finale_1);
	// shub = self;
	G->shub = self;
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void old_idle1 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle1 ();
	QCPP_DONEG ();
}
void old_idle2 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle2 ();
	QCPP_DONEG ();
}
void old_idle3 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle3 ();
	QCPP_DONEG ();
}
void old_idle4 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle4 ();
	QCPP_DONEG ();
}
void old_idle5 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle5 ();
	QCPP_DONEG ();
}
void old_idle6 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle6 ();
	QCPP_DONEG ();
}
void old_idle7 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle7 ();
	QCPP_DONEG ();
}
void old_idle8 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle8 ();
	QCPP_DONEG ();
}
void old_idle9 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle9 ();
	QCPP_DONEG ();
}
void old_idle10 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle10 ();
	QCPP_DONEG ();
}
void old_idle11 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle11 ();
	QCPP_DONEG ();
}
void old_idle12 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle12 ();
	QCPP_DONEG ();
}
void old_idle13 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle13 ();
	QCPP_DONEG ();
}
void old_idle14 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle14 ();
	QCPP_DONEG ();
}
void old_idle15 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle15 ();
	QCPP_DONEG ();
}
void old_idle16 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle16 ();
	QCPP_DONEG ();
}
void old_idle17 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle17 ();
	QCPP_DONEG ();
}
void old_idle18 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle18 ();
	QCPP_DONEG ();
}
void old_idle19 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle19 ();
	QCPP_DONEG ();
}
void old_idle20 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle20 ();
	QCPP_DONEG ();
}
void old_idle21 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle21 ();
	QCPP_DONEG ();
}
void old_idle22 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle22 ();
	QCPP_DONEG ();
}
void old_idle23 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle23 ();
	QCPP_DONEG ();
}
void old_idle24 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle24 ();
	QCPP_DONEG ();
}
void old_idle25 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle25 ();
	QCPP_DONEG ();
}
void old_idle26 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle26 ();
	QCPP_DONEG ();
}
void old_idle27 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle27 ();
	QCPP_DONEG ();
}
void old_idle28 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle28 ();
	QCPP_DONEG ();
}
void old_idle29 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle29 ();
	QCPP_DONEG ();
}
void old_idle30 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle30 ();
	QCPP_DONEG ();
}
void old_idle31 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle31 ();
	QCPP_DONEG ();
}
void old_idle32 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle32 ();
	QCPP_DONEG ();
}
void old_idle33 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle33 ();
	QCPP_DONEG ();
}
void old_idle34 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle34 ();
	QCPP_DONEG ();
}
void old_idle35 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle35 ();
	QCPP_DONEG ();
}
void old_idle36 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle36 ();
	QCPP_DONEG ();
}
void old_idle37 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle37 ();
	QCPP_DONEG ();
}
void old_idle38 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle38 ();
	QCPP_DONEG ();
}
void old_idle39 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle39 ();
	QCPP_DONEG ();
}
void old_idle40 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle40 ();
	QCPP_DONEG ();
}
void old_idle41 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle41 ();
	QCPP_DONEG ();
}
void old_idle42 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle42 ();
	QCPP_DONEG ();
}
void old_idle43 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle43 ();
	QCPP_DONEG ();
}
void old_idle44 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle44 ();
	QCPP_DONEG ();
}
void old_idle45 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle45 ();
	QCPP_DONEG ();
}
void old_idle46 ()
{
	float* const qg = qcvm->globals;
	qc::old_idle46 ();
	QCPP_DONEG ();
}
void old_thrash1 ()
{
	float* const qg = qcvm->globals;
	qc::old_thrash1 ();
	QCPP_DONEG ();
}
void old_thrash2 ()
{
	float* const qg = qcvm->globals;
	qc::old_thrash2 ();
	QCPP_DONEG ();
}
void old_thrash3 ()
{
	float* const qg = qcvm->globals;
	qc::old_thrash3 ();
	QCPP_DONEG ();
}
void old_thrash4 ()
{
	float* const qg = qcvm->globals;
	qc::old_thrash4 ();
	QCPP_DONEG ();
}
void old_thrash5 ()
{
	float* const qg = qcvm->globals;
	qc::old_thrash5 ();
	QCPP_DONEG ();
}
void old_thrash6 ()
{
	float* const qg = qcvm->globals;
	qc::old_thrash6 ();
	QCPP_DONEG ();
}
void old_thrash7 ()
{
	float* const qg = qcvm->globals;
	qc::old_thrash7 ();
	QCPP_DONEG ();
}
void old_thrash8 ()
{
	float* const qg = qcvm->globals;
	qc::old_thrash8 ();
	QCPP_DONEG ();
}
void old_thrash9 ()
{
	float* const qg = qcvm->globals;
	qc::old_thrash9 ();
	QCPP_DONEG ();
}
void old_thrash10 ()
{
	float* const qg = qcvm->globals;
	qc::old_thrash10 ();
	QCPP_DONEG ();
}
void old_thrash11 ()
{
	float* const qg = qcvm->globals;
	qc::old_thrash11 ();
	QCPP_DONEG ();
}
void old_thrash12 ()
{
	float* const qg = qcvm->globals;
	qc::old_thrash12 ();
	QCPP_DONEG ();
}
void old_thrash13 ()
{
	float* const qg = qcvm->globals;
	qc::old_thrash13 ();
	QCPP_DONEG ();
}
void old_thrash14 ()
{
	float* const qg = qcvm->globals;
	qc::old_thrash14 ();
	QCPP_DONEG ();
}
void old_thrash15 ()
{
	float* const qg = qcvm->globals;
	qc::old_thrash15 (game::self ());
	QCPP_DONEG ();
}
void old_thrash16 ()
{
	float* const qg = qcvm->globals;
	qc::old_thrash16 ();
	QCPP_DONEG ();
}
void old_thrash17 ()
{
	float* const qg = qcvm->globals;
	qc::old_thrash17 ();
	QCPP_DONEG ();
}
void old_thrash18 ()
{
	float* const qg = qcvm->globals;
	qc::old_thrash18 ();
	QCPP_DONEG ();
}
void old_thrash19 ()
{
	float* const qg = qcvm->globals;
	qc::old_thrash19 ();
	QCPP_DONEG ();
}
void old_thrash20 ()
{
	float* const qg = qcvm->globals;
	qc::old_thrash20 (game::self ());
	QCPP_DONEG ();
}
void finale_1 ()
{
	float* const qg = qcvm->globals;
	qc::finale_1 (game::self ());
	QCPP_DONEG ();
}
void finale_2 ()
{
	float* const qg = qcvm->globals;
	qc::finale_2 (game::self ());
	QCPP_DONEG ();
}
void finale_3 ()
{
	float* const qg = qcvm->globals;
	qc::finale_3 ();
	QCPP_DONEG ();
}
void finale_4 ()
{
	float* const qg = qcvm->globals;
	qc::finale_4 (game::self ());
	QCPP_DONEG ();
}
void nopain ()
{
	float* const qg = qcvm->globals;
	qc::nopain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void monster_oldone ()
{
	float* const qg = qcvm->globals;
	qc::monster_oldone (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
