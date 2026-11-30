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
constexpr int lightstyle = 31;
constexpr int find = 17;
constexpr int error = 9;
constexpr int remove = 14;
constexpr int setorigin = 3;
constexpr int spawn = 13;
constexpr int WriteVec3 = 273;
constexpr int setmodel = 4;
constexpr int precache_model2 = 51;
constexpr int precache_sound2 = 52;
constexpr int setsize = 5;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// orig_mon_oldone.qc:28
void old_idle1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle1, 2);
	// void() old_idle1        =[      $old1,  old_idle2       ] {};
	QCPP_STATE(0.0f, G->old_idle2);
}

// orig_mon_oldone.qc:29
void old_idle2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle2, 2);
	// void() old_idle2        =[      $old2,  old_idle3       ] {};
	QCPP_STATE(1.0f, G->old_idle3);
}

// orig_mon_oldone.qc:30
void old_idle3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle3, 2);
	// void() old_idle3        =[      $old3,  old_idle4       ] {};
	QCPP_STATE(2.0f, G->old_idle4);
}

// orig_mon_oldone.qc:31
void old_idle4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle4, 2);
	// void() old_idle4        =[      $old4,  old_idle5       ] {};
	QCPP_STATE(3.0f, G->old_idle5);
}

// orig_mon_oldone.qc:32
void old_idle5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle5, 2);
	// void() old_idle5        =[      $old5,  old_idle6       ] {};
	QCPP_STATE(4.0f, G->old_idle6);
}

// orig_mon_oldone.qc:33
void old_idle6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle6, 2);
	// void() old_idle6        =[      $old6,  old_idle7       ] {};
	QCPP_STATE(5.0f, G->old_idle7);
}

// orig_mon_oldone.qc:34
void old_idle7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle7, 2);
	// void() old_idle7        =[      $old7,  old_idle8       ] {};
	QCPP_STATE(6.0f, G->old_idle8);
}

// orig_mon_oldone.qc:35
void old_idle8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle8, 2);
	// void() old_idle8        =[      $old8,  old_idle9       ] {};
	QCPP_STATE(7.0f, G->old_idle9);
}

// orig_mon_oldone.qc:36
void old_idle9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle9, 2);
	// void() old_idle9        =[      $old9,  old_idle10      ] {};
	QCPP_STATE(8.0f, G->old_idle10);
}

// orig_mon_oldone.qc:37
void old_idle10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle10, 2);
	// void() old_idle10       =[      $old10, old_idle11      ] {};
	QCPP_STATE(9.0f, G->old_idle11);
}

// orig_mon_oldone.qc:38
void old_idle11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle11, 2);
	// void() old_idle11       =[      $old11, old_idle12      ] {};
	QCPP_STATE(10.0f, G->old_idle12);
}

// orig_mon_oldone.qc:39
void old_idle12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle12, 2);
	// void() old_idle12       =[      $old12, old_idle13      ] {};
	QCPP_STATE(11.0f, G->old_idle13);
}

// orig_mon_oldone.qc:40
void old_idle13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle13, 2);
	// void() old_idle13       =[      $old13, old_idle14      ] {};
	QCPP_STATE(12.0f, G->old_idle14);
}

// orig_mon_oldone.qc:41
void old_idle14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle14, 2);
	// void() old_idle14       =[      $old14, old_idle15      ] {};
	QCPP_STATE(13.0f, G->old_idle15);
}

// orig_mon_oldone.qc:42
void old_idle15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle15, 2);
	// void() old_idle15       =[      $old15, old_idle16      ] {};
	QCPP_STATE(14.0f, G->old_idle16);
}

// orig_mon_oldone.qc:43
void old_idle16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle16, 2);
	// void() old_idle16       =[      $old16, old_idle17      ] {};
	QCPP_STATE(15.0f, G->old_idle17);
}

// orig_mon_oldone.qc:44
void old_idle17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle17, 2);
	// void() old_idle17       =[      $old17, old_idle18      ] {};
	QCPP_STATE(16.0f, G->old_idle18);
}

// orig_mon_oldone.qc:45
void old_idle18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle18, 2);
	// void() old_idle18       =[      $old18, old_idle19      ] {};
	QCPP_STATE(17.0f, G->old_idle19);
}

// orig_mon_oldone.qc:46
void old_idle19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle19, 2);
	// void() old_idle19       =[      $old19, old_idle20      ] {};
	QCPP_STATE(18.0f, G->old_idle20);
}

// orig_mon_oldone.qc:47
void old_idle20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle20, 2);
	// void() old_idle20       =[      $old20, old_idle21      ] {};
	QCPP_STATE(19.0f, G->old_idle21);
}

// orig_mon_oldone.qc:48
void old_idle21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle21, 2);
	// void() old_idle21       =[      $old21, old_idle22      ] {};
	QCPP_STATE(20.0f, G->old_idle22);
}

// orig_mon_oldone.qc:49
void old_idle22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle22, 2);
	// void() old_idle22       =[      $old22, old_idle23      ] {};
	QCPP_STATE(21.0f, G->old_idle23);
}

// orig_mon_oldone.qc:50
void old_idle23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle23, 2);
	// void() old_idle23       =[      $old23, old_idle24      ] {};
	QCPP_STATE(22.0f, G->old_idle24);
}

// orig_mon_oldone.qc:51
void old_idle24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle24, 2);
	// void() old_idle24       =[      $old24, old_idle25      ] {};
	QCPP_STATE(23.0f, G->old_idle25);
}

// orig_mon_oldone.qc:52
void old_idle25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle25, 2);
	// void() old_idle25       =[      $old25, old_idle26      ] {};
	QCPP_STATE(24.0f, G->old_idle26);
}

// orig_mon_oldone.qc:53
void old_idle26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle26, 2);
	// void() old_idle26       =[      $old26, old_idle27      ] {};
	QCPP_STATE(25.0f, G->old_idle27);
}

// orig_mon_oldone.qc:54
void old_idle27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle27, 2);
	// void() old_idle27       =[      $old27, old_idle28      ] {};
	QCPP_STATE(26.0f, G->old_idle28);
}

// orig_mon_oldone.qc:55
void old_idle28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle28, 2);
	// void() old_idle28       =[      $old28, old_idle29      ] {};
	QCPP_STATE(27.0f, G->old_idle29);
}

// orig_mon_oldone.qc:56
void old_idle29 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle29, 2);
	// void() old_idle29       =[      $old29, old_idle30      ] {};
	QCPP_STATE(28.0f, G->old_idle30);
}

// orig_mon_oldone.qc:57
void old_idle30 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle30, 2);
	// void() old_idle30       =[      $old30, old_idle31      ] {};
	QCPP_STATE(29.0f, G->old_idle31);
}

// orig_mon_oldone.qc:58
void old_idle31 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle31, 2);
	// void() old_idle31       =[      $old31, old_idle32      ] {};
	QCPP_STATE(30.0f, G->old_idle32);
}

// orig_mon_oldone.qc:59
void old_idle32 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle32, 2);
	// void() old_idle32       =[      $old32, old_idle33      ] {};
	QCPP_STATE(31.0f, G->old_idle33);
}

// orig_mon_oldone.qc:60
void old_idle33 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle33, 2);
	// void() old_idle33       =[      $old33, old_idle34      ] {};
	QCPP_STATE(32.0f, G->old_idle34);
}

// orig_mon_oldone.qc:61
void old_idle34 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle34, 2);
	// void() old_idle34       =[      $old34, old_idle35      ] {};
	QCPP_STATE(33.0f, G->old_idle35);
}

// orig_mon_oldone.qc:62
void old_idle35 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle35, 2);
	// void() old_idle35       =[      $old35, old_idle36      ] {};
	QCPP_STATE(34.0f, G->old_idle36);
}

// orig_mon_oldone.qc:63
void old_idle36 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle36, 2);
	// void() old_idle36       =[      $old36, old_idle37      ] {};
	QCPP_STATE(35.0f, G->old_idle37);
}

// orig_mon_oldone.qc:64
void old_idle37 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle37, 2);
	// void() old_idle37       =[      $old37, old_idle38      ] {};
	QCPP_STATE(36.0f, G->old_idle38);
}

// orig_mon_oldone.qc:65
void old_idle38 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle38, 2);
	// void() old_idle38       =[      $old38, old_idle39      ] {};
	QCPP_STATE(37.0f, G->old_idle39);
}

// orig_mon_oldone.qc:66
void old_idle39 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle39, 2);
	// void() old_idle39       =[      $old39, old_idle40      ] {};
	QCPP_STATE(38.0f, G->old_idle40);
}

// orig_mon_oldone.qc:67
void old_idle40 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle40, 2);
	// void() old_idle40       =[      $old40, old_idle41      ] {};
	QCPP_STATE(39.0f, G->old_idle41);
}

// orig_mon_oldone.qc:68
void old_idle41 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle41, 2);
	// void() old_idle41       =[      $old41, old_idle42      ] {};
	QCPP_STATE(40.0f, G->old_idle42);
}

// orig_mon_oldone.qc:69
void old_idle42 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle42, 2);
	// void() old_idle42       =[      $old42, old_idle43      ] {};
	QCPP_STATE(41.0f, G->old_idle43);
}

// orig_mon_oldone.qc:70
void old_idle43 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle43, 2);
	// void() old_idle43       =[      $old43, old_idle44      ] {};
	QCPP_STATE(42.0f, G->old_idle44);
}

// orig_mon_oldone.qc:71
void old_idle44 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle44, 2);
	// void() old_idle44       =[      $old44, old_idle45      ] {};
	QCPP_STATE(43.0f, G->old_idle45);
}

// orig_mon_oldone.qc:72
void old_idle45 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle45, 2);
	// void() old_idle45       =[      $old45, old_idle46      ] {};
	QCPP_STATE(44.0f, G->old_idle46);
}

// orig_mon_oldone.qc:73
void old_idle46 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_idle46, 2);
	// void() old_idle46       =[      $old46, old_idle1       ] {};
	QCPP_STATE(45.0f, G->old_idle1);
}

// orig_mon_oldone.qc:76
void old_thrash1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash1, 4);
	// void() old_thrash1        =[ $shake1,  old_thrash2       ] {lightstyle(0, "m");};
	QCPP_STATE(46.0f, G->old_thrash2);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55419, "m");
	QCPP_BUILTIN(360404, 2, 31); // lightstyle
}

// orig_mon_oldone.qc:77
void old_thrash2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash2, 4);
	// void() old_thrash2        =[      $shake2,  old_thrash3       ] {lightstyle(0, "k");};
	QCPP_STATE(47.0f, G->old_thrash3);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55417, "k");
	QCPP_BUILTIN(360409, 2, 31); // lightstyle
}

// orig_mon_oldone.qc:78
void old_thrash3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash3, 4);
	// void() old_thrash3        =[      $shake3,  old_thrash4       ] {lightstyle(0, "k");};
	QCPP_STATE(48.0f, G->old_thrash4);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55417, "k");
	QCPP_BUILTIN(360414, 2, 31); // lightstyle
}

// orig_mon_oldone.qc:79
void old_thrash4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash4, 4);
	// void() old_thrash4        =[      $shake4,  old_thrash5       ] {lightstyle(0, "i");};
	QCPP_STATE(49.0f, G->old_thrash5);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55415, "i");
	QCPP_BUILTIN(360419, 2, 31); // lightstyle
}

// orig_mon_oldone.qc:80
void old_thrash5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash5, 4);
	// void() old_thrash5        =[      $shake5,  old_thrash6       ] {lightstyle(0, "g");};
	QCPP_STATE(50.0f, G->old_thrash6);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55413, "g");
	QCPP_BUILTIN(360424, 2, 31); // lightstyle
}

// orig_mon_oldone.qc:81
void old_thrash6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash6, 4);
	// void() old_thrash6        =[      $shake6,  old_thrash7       ] {lightstyle(0, "e");};
	QCPP_STATE(51.0f, G->old_thrash7);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55411, "e");
	QCPP_BUILTIN(360429, 2, 31); // lightstyle
}

// orig_mon_oldone.qc:82
void old_thrash7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash7, 4);
	// void() old_thrash7        =[      $shake7,  old_thrash8       ] {lightstyle(0, "c");};
	QCPP_STATE(52.0f, G->old_thrash8);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55409, "c");
	QCPP_BUILTIN(360434, 2, 31); // lightstyle
}

// orig_mon_oldone.qc:83
void old_thrash8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash8, 4);
	// void() old_thrash8        =[      $shake8,  old_thrash9       ] {lightstyle(0, "a");};
	QCPP_STATE(53.0f, G->old_thrash9);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55407, "a");
	QCPP_BUILTIN(360439, 2, 31); // lightstyle
}

// orig_mon_oldone.qc:84
void old_thrash9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash9, 4);
	// void() old_thrash9        =[      $shake9,  old_thrash10      ] {lightstyle(0, "c");};
	QCPP_STATE(54.0f, G->old_thrash10);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55409, "c");
	QCPP_BUILTIN(360444, 2, 31); // lightstyle
}

// orig_mon_oldone.qc:85
void old_thrash10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash10, 4);
	// void() old_thrash10       =[      $shake10, old_thrash11      ] {lightstyle(0, "e");};
	QCPP_STATE(55.0f, G->old_thrash11);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55411, "e");
	QCPP_BUILTIN(360449, 2, 31); // lightstyle
}

// orig_mon_oldone.qc:86
void old_thrash11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash11, 4);
	// void() old_thrash11       =[      $shake11, old_thrash12      ] {lightstyle(0, "g");};
	QCPP_STATE(56.0f, G->old_thrash12);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55413, "g");
	QCPP_BUILTIN(360454, 2, 31); // lightstyle
}

// orig_mon_oldone.qc:87
void old_thrash12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash12, 4);
	// void() old_thrash12       =[      $shake12, old_thrash13      ] {lightstyle(0, "i");};
	QCPP_STATE(57.0f, G->old_thrash13);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55415, "i");
	QCPP_BUILTIN(360459, 2, 31); // lightstyle
}

// orig_mon_oldone.qc:88
void old_thrash13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash13, 4);
	// void() old_thrash13       =[      $shake13, old_thrash14      ] {lightstyle(0, "k");};
	QCPP_STATE(58.0f, G->old_thrash14);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55417, "k");
	QCPP_BUILTIN(360464, 2, 31); // lightstyle
}

// orig_mon_oldone.qc:89
void old_thrash14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash14, 4);
	// void() old_thrash14       =[      $shake14, old_thrash15      ] {lightstyle(0, "m");};
	QCPP_STATE(59.0f, G->old_thrash15);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55419, "m");
	QCPP_BUILTIN(360469, 2, 31); // lightstyle
}

// orig_mon_oldone.qc:90
void old_thrash15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash15, 4);
	const Ent self = game::self ();
	// void() old_thrash15       =[      $shake15, old_thrash16      ] {lightstyle(0, "m");
	QCPP_STATE(60.0f, G->old_thrash16);
	QBUILTIN(qb::lightstyle, 0.0f, QSTR(55419, "m"));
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
	const FnFrame frame (fnum::old_thrash16, 4);
	// void() old_thrash16       =[      $shake16, old_thrash17      ] {lightstyle(0, "g");};
	QCPP_STATE(61.0f, G->old_thrash17);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55413, "g");
	QCPP_BUILTIN(360488, 2, 31); // lightstyle
}

// orig_mon_oldone.qc:96
void old_thrash17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash17, 4);
	// void() old_thrash17       =[      $shake17, old_thrash18      ] {lightstyle(0, "c");};
	QCPP_STATE(62.0f, G->old_thrash18);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55409, "c");
	QCPP_BUILTIN(360493, 2, 31); // lightstyle
}

// orig_mon_oldone.qc:97
void old_thrash18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash18, 4);
	// void() old_thrash18       =[      $shake18, old_thrash19      ] {lightstyle(0, "b");};
	QCPP_STATE(63.0f, G->old_thrash19);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55408, "b");
	QCPP_BUILTIN(360498, 2, 31); // lightstyle
}

// orig_mon_oldone.qc:98
void old_thrash19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash19, 4);
	// void() old_thrash19       =[      $shake19, old_thrash20      ] {lightstyle(0, "a");};
	QCPP_STATE(64.0f, G->old_thrash20);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55407, "a");
	QCPP_BUILTIN(360503, 2, 31); // lightstyle
}

// orig_mon_oldone.qc:99
void old_thrash20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::old_thrash20, 2);
	// void() old_thrash20       =[      $shake20, old_thrash20      ] {finale_4();};
	QCPP_STATE(65.0f, G->old_thrash20);
	QCPP_CALL(360506, 0, qct::finale_4);
}

// orig_mon_oldone.qc:104
void finale_1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::finale_1, 4);
	const Ent self = game::self ();
	int pos, pl, timer;
	glm::vec3 v0;
	// killed_monsters = killed_monsters + 1;
	G->killed_monsters = G->killed_monsters + 1.0f;
	// WriteByte(MSG_ALL, SVC_KILLEDMONSTER);    // FIXME: reliable broadcast
	qc::WriteByte(G->VR_ATT_DAGGER_, G->SVC_KILLEDMONSTER_);
	// intermission_exittime = time + 10000000;    // never allow exit
	G->intermission_exittime = G->time + 10000000.0f;
	// intermission_running = 1;
	G->intermission_running = 1.0f;
	// pos = find(world, classname, "info_intermission");
	pos = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56502, "info_intermission"));
	// if(!pos)
	if (!pos)
	{
		// error ("no info_intermission");
		QBUILTIN(qb::error, QSTR(62002, "no info_intermission"));
	}
	// pl = find(world, classname, "misc_teleporttrain");
	pl = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62003, "misc_teleporttrain"));
	// if(!pl)
	if (!pl)
	{
		// error ("no teleporttrain");
		QBUILTIN(qb::error, QSTR(62004, "no teleporttrain"));
	}
	// remove(pl);
	QBUILTIN(qb::remove, pl);
	// WriteByte(MSG_ALL, SVC_FINALE);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
	// WriteString (MSG_ALL, "");
	qc::WriteString(G->VR_ATT_DAGGER_, QSTR(53425, ""));
	// pl = VR_Player();
	pl = QBUILTINI(qb::find, G->world, fld::classname, QSTR(53483, "player"));
	// while(pl != world)
	for (;;)
	{
		frame.loop (2);
		if (!(pl != G->world.ofs ())) break;
		// pl.view_ofs = '0 0 0';
		Ent (pl).set (&qfields::view_ofs, glm::vec3(0.0f, 0.0f, 0.0f));
		// pl.angles = other.v_angle = pos.mangle;
		v0 = E(pos)->mangle;
		Ent (G->other).set (&qfields::v_angle, v0);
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
		QBUILTIN(qb::setorigin, pl, E(pos)->origin);
		// pl = VR_NextPlayer(pl);
		pl = QBUILTINI(qb::find, pl, fld::classname, QSTR(53483, "player"));
	}
	// }
	// timer = spawn();
	timer = QBUILTINI(qb::spawn);
	// timer.nextthink = time + 1;
	Ent (timer).set (&qfields::nextthink, G->time + 1.0f);
	// timer.think = finale_2;
	Ent (timer).set (&qfields::think, G->finale_2);
	// };
}

// orig_mon_oldone.qc:152
void finale_2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::finale_2, 5);
	const Ent self = game::self ();
	glm::vec3 o;
	// o = shub.origin - '0 100 0';
	o = E(G->shub)->origin - glm::vec3(0.0f, 100.0f, 0.0f);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_TELEPORT);
	qc::WriteByte(G->cVR_OffHand, G->IID_WETSUIT_);
	// WriteVec3(MSG_BROADCAST, o);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, o);
	// sound(shub, CHAN_VOICE, "misc/r_tele1.wav", 1, ATTN_NORM);
	qc::sound(G->shub.ofs (), G->VR_ATT_DAGGER_, QSTR(56854, "misc/r_tele1.wav"), 1.0f, G->TRUE_);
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
	const FnFrame frame (fnum::finale_3, 8);
	// shub.think = old_thrash1;
	Ent (G->shub).set (&qfields::think, G->old_thrash1);
	// sound(shub, CHAN_VOICE, "boss2/death.wav", 1, ATTN_NORM);
	qc::sound(G->shub.ofs (), G->VR_ATT_DAGGER_, QSTR(62008, "boss2/death.wav"), 1.0f, G->TRUE_);
	// lightstyle(0, "abcdefghijklmlkjihgfedcb");
	QBUILTIN(qb::lightstyle, 0.0f, QSTR(62009, "abcdefghijklmlkjihgfedcb"));
	// };
}

// orig_mon_oldone.qc:177
void finale_4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::finale_4, 6);
	const Ent self = game::self ();
	float x, y, z, r;
	int n;
	glm::vec3 oldo;
	// sound(self, CHAN_VOICE, "boss2/pop2.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(62010, "boss2/pop2.wav"), 1.0f, G->TRUE_);
	// oldo = self.origin;
	oldo = self->origin;
	// z = 16;
	z = 16.0f;
	// while(z <= 144)
	for (;;)
	{
		frame.loop (2);
		if (!(z <= 144.0f)) break;
		// x = -64;
		x = -64.0f;
		// while(x <= 64)
		for (;;)
		{
			frame.loop (2);
			if (!(x <= 64.0f)) break;
			// y = -64;
			y = -64.0f;
			// while(y <= 64)
			for (;;)
			{
				frame.loop (2);
				if (!(y <= 64.0f)) break;
				// self.origin_x = oldo_x + x;
				QSETF(G->self, fld::origin_x, 360637, oldo.x + x);
				// self.origin_y = oldo_y + y;
				QSETF(G->self, fld::origin_y, 360640, oldo.y + y);
				// self.origin_z = oldo_z + z;
				QSETF(G->self, fld::origin_z, 360643, oldo.z + z);
				// r = random();
				r = qbi::random();
				// if(r < 0.3)
				if (r < 0.300000012f)
				{
					// ThrowGib("progs/gib1.mdl", -999);
					qc::ThrowGib(QSTR(53702, "progs/gib1.mdl"), -999.0f);
					// else if(r < 0.6)
				}
				else if (r < 0.600000024f)
				{
					// ThrowGib("progs/gib2.mdl", -999);
					qc::ThrowGib(QSTR(53703, "progs/gib2.mdl"), -999.0f);
					// else
					// ThrowGib("progs/gib3.mdl", -999);
				}
				else
				{
					qc::ThrowGib(QSTR(53704, "progs/gib3.mdl"), -999.0f);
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
	qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
	// WriteString (MSG_ALL, "Congratulations and well done! You have\nbeaten the hideous Shub-Niggurath, and\nher hundreds of ugly changelings and\nmonsters. You have
	qc::WriteString(G->VR_ATT_DAGGER_, QSTR(62012, "Congratulations and well done! You have\nbeaten the hideous S..."));
	// n = spawn();
	n = QBUILTINI(qb::spawn);
	// setmodel(n, "progs/player.mdl");
	QBUILTIN(qb::setmodel, n, QSTR(55482, "progs/player.mdl"));
	// oldo = oldo - '32 264 0';
	oldo = oldo - glm::vec3(32.0f, 264.0f, 0.0f);
	// setorigin(n, oldo);
	QBUILTIN(qb::setorigin, n, oldo);
	// n.angles = '0 290 0';
	Ent (n).set (&qfields::angles, glm::vec3(0.0f, 290.0f, 0.0f));
	// n.frame = 1;
	Ent (n).set (&qfields::frame, 1.0f);
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// WriteByte(MSG_ALL, SVC_CDTRACK);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->FL_MONSTER_);
	// WriteByte(MSG_ALL, 3);
	qc::WriteByte(G->VR_ATT_DAGGER_, 3.0f);
	// WriteByte(MSG_ALL, 3);
	qc::WriteByte(G->VR_ATT_DAGGER_, 3.0f);
	// lightstyle(0, "m");
	QBUILTIN(qb::lightstyle, 0.0f, QSTR(55419, "m"));
	// };
}

// orig_mon_oldone.qc:238
void nopain (int, float)
{
	const FnFrame frame (fnum::nopain, 3);
	const Ent self = game::self ();
	// self.health = 40000;
	self.set (&qfields::health, 40000.0f);
	// };
}

/*QUAKED monster_oldone (1 0 0) (-16 -16 -24) (16 16 32)
*/
// orig_mon_oldone.qc:248
void monster_oldone ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_oldone, 1);
	const Ent self = game::self ();
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
	if (QI(t0))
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
	// precache_model2("progs/oldone.mdl");
	QBUILTIN(qb::precache_model2, QSTR(62020, "progs/oldone.mdl"));
	// precache_sound2("boss2/death.wav");
	QBUILTIN(qb::precache_sound2, QSTR(62008, "boss2/death.wav"));
	// precache_sound2("boss2/idle.wav");
	QBUILTIN(qb::precache_sound2, QSTR(62021, "boss2/idle.wav"));
	// precache_sound2("boss2/sight.wav");
	QBUILTIN(qb::precache_sound2, QSTR(53662, "boss2/sight.wav"));
	// precache_sound2("boss2/pop2.wav");
	QBUILTIN(qb::precache_sound2, QSTR(62010, "boss2/pop2.wav"));
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/oldone.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(62020, "progs/oldone.mdl"));
	// setsize(self, '-160 -128 -24', '160 128 256');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-160.0f, -128.0f, -24.0f), glm::vec3(160.0f, 128.0f, 256.0f));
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
	G->shub = G->self;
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
	float *const qg = qcvm->globals;
	qc::old_idle1 ();
	QCPP_DONEG();
}
void old_idle2 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle2 ();
	QCPP_DONEG();
}
void old_idle3 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle3 ();
	QCPP_DONEG();
}
void old_idle4 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle4 ();
	QCPP_DONEG();
}
void old_idle5 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle5 ();
	QCPP_DONEG();
}
void old_idle6 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle6 ();
	QCPP_DONEG();
}
void old_idle7 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle7 ();
	QCPP_DONEG();
}
void old_idle8 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle8 ();
	QCPP_DONEG();
}
void old_idle9 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle9 ();
	QCPP_DONEG();
}
void old_idle10 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle10 ();
	QCPP_DONEG();
}
void old_idle11 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle11 ();
	QCPP_DONEG();
}
void old_idle12 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle12 ();
	QCPP_DONEG();
}
void old_idle13 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle13 ();
	QCPP_DONEG();
}
void old_idle14 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle14 ();
	QCPP_DONEG();
}
void old_idle15 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle15 ();
	QCPP_DONEG();
}
void old_idle16 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle16 ();
	QCPP_DONEG();
}
void old_idle17 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle17 ();
	QCPP_DONEG();
}
void old_idle18 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle18 ();
	QCPP_DONEG();
}
void old_idle19 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle19 ();
	QCPP_DONEG();
}
void old_idle20 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle20 ();
	QCPP_DONEG();
}
void old_idle21 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle21 ();
	QCPP_DONEG();
}
void old_idle22 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle22 ();
	QCPP_DONEG();
}
void old_idle23 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle23 ();
	QCPP_DONEG();
}
void old_idle24 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle24 ();
	QCPP_DONEG();
}
void old_idle25 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle25 ();
	QCPP_DONEG();
}
void old_idle26 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle26 ();
	QCPP_DONEG();
}
void old_idle27 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle27 ();
	QCPP_DONEG();
}
void old_idle28 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle28 ();
	QCPP_DONEG();
}
void old_idle29 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle29 ();
	QCPP_DONEG();
}
void old_idle30 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle30 ();
	QCPP_DONEG();
}
void old_idle31 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle31 ();
	QCPP_DONEG();
}
void old_idle32 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle32 ();
	QCPP_DONEG();
}
void old_idle33 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle33 ();
	QCPP_DONEG();
}
void old_idle34 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle34 ();
	QCPP_DONEG();
}
void old_idle35 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle35 ();
	QCPP_DONEG();
}
void old_idle36 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle36 ();
	QCPP_DONEG();
}
void old_idle37 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle37 ();
	QCPP_DONEG();
}
void old_idle38 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle38 ();
	QCPP_DONEG();
}
void old_idle39 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle39 ();
	QCPP_DONEG();
}
void old_idle40 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle40 ();
	QCPP_DONEG();
}
void old_idle41 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle41 ();
	QCPP_DONEG();
}
void old_idle42 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle42 ();
	QCPP_DONEG();
}
void old_idle43 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle43 ();
	QCPP_DONEG();
}
void old_idle44 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle44 ();
	QCPP_DONEG();
}
void old_idle45 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle45 ();
	QCPP_DONEG();
}
void old_idle46 ()
{
	float *const qg = qcvm->globals;
	qc::old_idle46 ();
	QCPP_DONEG();
}
void old_thrash1 ()
{
	float *const qg = qcvm->globals;
	qc::old_thrash1 ();
	QCPP_DONEG();
}
void old_thrash2 ()
{
	float *const qg = qcvm->globals;
	qc::old_thrash2 ();
	QCPP_DONEG();
}
void old_thrash3 ()
{
	float *const qg = qcvm->globals;
	qc::old_thrash3 ();
	QCPP_DONEG();
}
void old_thrash4 ()
{
	float *const qg = qcvm->globals;
	qc::old_thrash4 ();
	QCPP_DONEG();
}
void old_thrash5 ()
{
	float *const qg = qcvm->globals;
	qc::old_thrash5 ();
	QCPP_DONEG();
}
void old_thrash6 ()
{
	float *const qg = qcvm->globals;
	qc::old_thrash6 ();
	QCPP_DONEG();
}
void old_thrash7 ()
{
	float *const qg = qcvm->globals;
	qc::old_thrash7 ();
	QCPP_DONEG();
}
void old_thrash8 ()
{
	float *const qg = qcvm->globals;
	qc::old_thrash8 ();
	QCPP_DONEG();
}
void old_thrash9 ()
{
	float *const qg = qcvm->globals;
	qc::old_thrash9 ();
	QCPP_DONEG();
}
void old_thrash10 ()
{
	float *const qg = qcvm->globals;
	qc::old_thrash10 ();
	QCPP_DONEG();
}
void old_thrash11 ()
{
	float *const qg = qcvm->globals;
	qc::old_thrash11 ();
	QCPP_DONEG();
}
void old_thrash12 ()
{
	float *const qg = qcvm->globals;
	qc::old_thrash12 ();
	QCPP_DONEG();
}
void old_thrash13 ()
{
	float *const qg = qcvm->globals;
	qc::old_thrash13 ();
	QCPP_DONEG();
}
void old_thrash14 ()
{
	float *const qg = qcvm->globals;
	qc::old_thrash14 ();
	QCPP_DONEG();
}
void old_thrash15 ()
{
	float *const qg = qcvm->globals;
	qc::old_thrash15 ();
	QCPP_DONEG();
}
void old_thrash16 ()
{
	float *const qg = qcvm->globals;
	qc::old_thrash16 ();
	QCPP_DONEG();
}
void old_thrash17 ()
{
	float *const qg = qcvm->globals;
	qc::old_thrash17 ();
	QCPP_DONEG();
}
void old_thrash18 ()
{
	float *const qg = qcvm->globals;
	qc::old_thrash18 ();
	QCPP_DONEG();
}
void old_thrash19 ()
{
	float *const qg = qcvm->globals;
	qc::old_thrash19 ();
	QCPP_DONEG();
}
void old_thrash20 ()
{
	float *const qg = qcvm->globals;
	qc::old_thrash20 ();
	QCPP_DONEG();
}
void finale_1 ()
{
	float *const qg = qcvm->globals;
	qc::finale_1 ();
	QCPP_DONEG();
}
void finale_2 ()
{
	float *const qg = qcvm->globals;
	qc::finale_2 ();
	QCPP_DONEG();
}
void finale_3 ()
{
	float *const qg = qcvm->globals;
	qc::finale_3 ();
	QCPP_DONEG();
}
void finale_4 ()
{
	float *const qg = qcvm->globals;
	qc::finale_4 ();
	QCPP_DONEG();
}
void nopain ()
{
	float *const qg = qcvm->globals;
	qc::nopain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void monster_oldone ()
{
	float *const qg = qcvm->globals;
	qc::monster_oldone ();
	QCPP_DONEG();
}
} // namespace qct
