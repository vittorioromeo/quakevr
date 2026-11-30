// orig_mon_oldone.cpp -- the game code of QuakeC's orig_mon_oldone.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/orig_mon.h"
#include "decls/frikbot.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int cnt = 519;
constexpr int think = 44;
constexpr int classname = 28;
constexpr int view_ofs = 62;
constexpr int v_angle = 70;
constexpr int angles = 19;
constexpr int fixangle = 69;
constexpr int map = 457;
constexpr int nextthink = 46;
constexpr int takedamage = 59;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int modelindex = 0;
constexpr int origin_x = 10;
constexpr int origin_y = 11;
constexpr int origin_z = 12;
constexpr int frame = 30;
constexpr int health = 48;
constexpr int th_pain = 467;
constexpr int th_die = 468;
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
} // namespace

namespace qc
{

// orig_mon_oldone.qc:28
void old_idle1 ()
{
	QCPP_ENTERF(5754, 2);
	// void() old_idle1        =[      $old1,  old_idle2       ] {};
	QCPP_STATE(0.0f, G->old_idle2);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:29
void old_idle2 ()
{
	QCPP_ENTERF(5755, 2);
	// void() old_idle2        =[      $old2,  old_idle3       ] {};
	QCPP_STATE(1.0f, G->old_idle3);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:30
void old_idle3 ()
{
	QCPP_ENTERF(5756, 2);
	// void() old_idle3        =[      $old3,  old_idle4       ] {};
	QCPP_STATE(2.0f, G->old_idle4);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:31
void old_idle4 ()
{
	QCPP_ENTERF(5757, 2);
	// void() old_idle4        =[      $old4,  old_idle5       ] {};
	QCPP_STATE(3.0f, G->old_idle5);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:32
void old_idle5 ()
{
	QCPP_ENTERF(5758, 2);
	// void() old_idle5        =[      $old5,  old_idle6       ] {};
	QCPP_STATE(4.0f, G->old_idle6);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:33
void old_idle6 ()
{
	QCPP_ENTERF(5759, 2);
	// void() old_idle6        =[      $old6,  old_idle7       ] {};
	QCPP_STATE(5.0f, G->old_idle7);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:34
void old_idle7 ()
{
	QCPP_ENTERF(5760, 2);
	// void() old_idle7        =[      $old7,  old_idle8       ] {};
	QCPP_STATE(6.0f, G->old_idle8);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:35
void old_idle8 ()
{
	QCPP_ENTERF(5761, 2);
	// void() old_idle8        =[      $old8,  old_idle9       ] {};
	QCPP_STATE(7.0f, G->old_idle9);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:36
void old_idle9 ()
{
	QCPP_ENTERF(5762, 2);
	// void() old_idle9        =[      $old9,  old_idle10      ] {};
	QCPP_STATE(8.0f, G->old_idle10);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:37
void old_idle10 ()
{
	QCPP_ENTERF(5763, 2);
	// void() old_idle10       =[      $old10, old_idle11      ] {};
	QCPP_STATE(9.0f, G->old_idle11);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:38
void old_idle11 ()
{
	QCPP_ENTERF(5764, 2);
	// void() old_idle11       =[      $old11, old_idle12      ] {};
	QCPP_STATE(10.0f, G->old_idle12);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:39
void old_idle12 ()
{
	QCPP_ENTERF(5765, 2);
	// void() old_idle12       =[      $old12, old_idle13      ] {};
	QCPP_STATE(11.0f, G->old_idle13);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:40
void old_idle13 ()
{
	QCPP_ENTERF(5766, 2);
	// void() old_idle13       =[      $old13, old_idle14      ] {};
	QCPP_STATE(12.0f, G->old_idle14);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:41
void old_idle14 ()
{
	QCPP_ENTERF(5767, 2);
	// void() old_idle14       =[      $old14, old_idle15      ] {};
	QCPP_STATE(13.0f, G->old_idle15);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:42
void old_idle15 ()
{
	QCPP_ENTERF(5768, 2);
	// void() old_idle15       =[      $old15, old_idle16      ] {};
	QCPP_STATE(14.0f, G->old_idle16);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:43
void old_idle16 ()
{
	QCPP_ENTERF(5769, 2);
	// void() old_idle16       =[      $old16, old_idle17      ] {};
	QCPP_STATE(15.0f, G->old_idle17);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:44
void old_idle17 ()
{
	QCPP_ENTERF(5770, 2);
	// void() old_idle17       =[      $old17, old_idle18      ] {};
	QCPP_STATE(16.0f, G->old_idle18);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:45
void old_idle18 ()
{
	QCPP_ENTERF(5771, 2);
	// void() old_idle18       =[      $old18, old_idle19      ] {};
	QCPP_STATE(17.0f, G->old_idle19);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:46
void old_idle19 ()
{
	QCPP_ENTERF(5772, 2);
	// void() old_idle19       =[      $old19, old_idle20      ] {};
	QCPP_STATE(18.0f, G->old_idle20);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:47
void old_idle20 ()
{
	QCPP_ENTERF(5773, 2);
	// void() old_idle20       =[      $old20, old_idle21      ] {};
	QCPP_STATE(19.0f, G->old_idle21);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:48
void old_idle21 ()
{
	QCPP_ENTERF(5774, 2);
	// void() old_idle21       =[      $old21, old_idle22      ] {};
	QCPP_STATE(20.0f, G->old_idle22);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:49
void old_idle22 ()
{
	QCPP_ENTERF(5775, 2);
	// void() old_idle22       =[      $old22, old_idle23      ] {};
	QCPP_STATE(21.0f, G->old_idle23);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:50
void old_idle23 ()
{
	QCPP_ENTERF(5776, 2);
	// void() old_idle23       =[      $old23, old_idle24      ] {};
	QCPP_STATE(22.0f, G->old_idle24);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:51
void old_idle24 ()
{
	QCPP_ENTERF(5777, 2);
	// void() old_idle24       =[      $old24, old_idle25      ] {};
	QCPP_STATE(23.0f, G->old_idle25);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:52
void old_idle25 ()
{
	QCPP_ENTERF(5778, 2);
	// void() old_idle25       =[      $old25, old_idle26      ] {};
	QCPP_STATE(24.0f, G->old_idle26);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:53
void old_idle26 ()
{
	QCPP_ENTERF(5779, 2);
	// void() old_idle26       =[      $old26, old_idle27      ] {};
	QCPP_STATE(25.0f, G->old_idle27);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:54
void old_idle27 ()
{
	QCPP_ENTERF(5780, 2);
	// void() old_idle27       =[      $old27, old_idle28      ] {};
	QCPP_STATE(26.0f, G->old_idle28);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:55
void old_idle28 ()
{
	QCPP_ENTERF(5781, 2);
	// void() old_idle28       =[      $old28, old_idle29      ] {};
	QCPP_STATE(27.0f, G->old_idle29);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:56
void old_idle29 ()
{
	QCPP_ENTERF(5782, 2);
	// void() old_idle29       =[      $old29, old_idle30      ] {};
	QCPP_STATE(28.0f, G->old_idle30);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:57
void old_idle30 ()
{
	QCPP_ENTERF(5783, 2);
	// void() old_idle30       =[      $old30, old_idle31      ] {};
	QCPP_STATE(29.0f, G->old_idle31);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:58
void old_idle31 ()
{
	QCPP_ENTERF(5784, 2);
	// void() old_idle31       =[      $old31, old_idle32      ] {};
	QCPP_STATE(30.0f, G->old_idle32);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:59
void old_idle32 ()
{
	QCPP_ENTERF(5785, 2);
	// void() old_idle32       =[      $old32, old_idle33      ] {};
	QCPP_STATE(31.0f, G->old_idle33);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:60
void old_idle33 ()
{
	QCPP_ENTERF(5786, 2);
	// void() old_idle33       =[      $old33, old_idle34      ] {};
	QCPP_STATE(32.0f, G->old_idle34);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:61
void old_idle34 ()
{
	QCPP_ENTERF(5787, 2);
	// void() old_idle34       =[      $old34, old_idle35      ] {};
	QCPP_STATE(33.0f, G->old_idle35);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:62
void old_idle35 ()
{
	QCPP_ENTERF(5788, 2);
	// void() old_idle35       =[      $old35, old_idle36      ] {};
	QCPP_STATE(34.0f, G->old_idle36);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:63
void old_idle36 ()
{
	QCPP_ENTERF(5789, 2);
	// void() old_idle36       =[      $old36, old_idle37      ] {};
	QCPP_STATE(35.0f, G->old_idle37);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:64
void old_idle37 ()
{
	QCPP_ENTERF(5790, 2);
	// void() old_idle37       =[      $old37, old_idle38      ] {};
	QCPP_STATE(36.0f, G->old_idle38);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:65
void old_idle38 ()
{
	QCPP_ENTERF(5791, 2);
	// void() old_idle38       =[      $old38, old_idle39      ] {};
	QCPP_STATE(37.0f, G->old_idle39);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:66
void old_idle39 ()
{
	QCPP_ENTERF(5792, 2);
	// void() old_idle39       =[      $old39, old_idle40      ] {};
	QCPP_STATE(38.0f, G->old_idle40);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:67
void old_idle40 ()
{
	QCPP_ENTERF(5793, 2);
	// void() old_idle40       =[      $old40, old_idle41      ] {};
	QCPP_STATE(39.0f, G->old_idle41);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:68
void old_idle41 ()
{
	QCPP_ENTERF(5794, 2);
	// void() old_idle41       =[      $old41, old_idle42      ] {};
	QCPP_STATE(40.0f, G->old_idle42);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:69
void old_idle42 ()
{
	QCPP_ENTERF(5795, 2);
	// void() old_idle42       =[      $old42, old_idle43      ] {};
	QCPP_STATE(41.0f, G->old_idle43);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:70
void old_idle43 ()
{
	QCPP_ENTERF(5796, 2);
	// void() old_idle43       =[      $old43, old_idle44      ] {};
	QCPP_STATE(42.0f, G->old_idle44);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:71
void old_idle44 ()
{
	QCPP_ENTERF(5797, 2);
	// void() old_idle44       =[      $old44, old_idle45      ] {};
	QCPP_STATE(43.0f, G->old_idle45);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:72
void old_idle45 ()
{
	QCPP_ENTERF(5798, 2);
	// void() old_idle45       =[      $old45, old_idle46      ] {};
	QCPP_STATE(44.0f, G->old_idle46);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:73
void old_idle46 ()
{
	QCPP_ENTERF(5799, 2);
	// void() old_idle46       =[      $old46, old_idle1       ] {};
	QCPP_STATE(45.0f, G->old_idle1);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:76
void old_thrash1 ()
{
	QCPP_ENTERF(5800, 4);
	// void() old_thrash1        =[ $shake1,  old_thrash2       ] {lightstyle(0, "m");};
	QCPP_STATE(46.0f, G->old_thrash2);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55419, "m");
	QCPP_BUILTIN(360404, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:77
void old_thrash2 ()
{
	QCPP_ENTERF(5801, 4);
	// void() old_thrash2        =[      $shake2,  old_thrash3       ] {lightstyle(0, "k");};
	QCPP_STATE(47.0f, G->old_thrash3);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55417, "k");
	QCPP_BUILTIN(360409, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:78
void old_thrash3 ()
{
	QCPP_ENTERF(5802, 4);
	// void() old_thrash3        =[      $shake3,  old_thrash4       ] {lightstyle(0, "k");};
	QCPP_STATE(48.0f, G->old_thrash4);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55417, "k");
	QCPP_BUILTIN(360414, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:79
void old_thrash4 ()
{
	QCPP_ENTERF(5803, 4);
	// void() old_thrash4        =[      $shake4,  old_thrash5       ] {lightstyle(0, "i");};
	QCPP_STATE(49.0f, G->old_thrash5);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55415, "i");
	QCPP_BUILTIN(360419, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:80
void old_thrash5 ()
{
	QCPP_ENTERF(5804, 4);
	// void() old_thrash5        =[      $shake5,  old_thrash6       ] {lightstyle(0, "g");};
	QCPP_STATE(50.0f, G->old_thrash6);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55413, "g");
	QCPP_BUILTIN(360424, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:81
void old_thrash6 ()
{
	QCPP_ENTERF(5805, 4);
	// void() old_thrash6        =[      $shake6,  old_thrash7       ] {lightstyle(0, "e");};
	QCPP_STATE(51.0f, G->old_thrash7);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55411, "e");
	QCPP_BUILTIN(360429, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:82
void old_thrash7 ()
{
	QCPP_ENTERF(5806, 4);
	// void() old_thrash7        =[      $shake7,  old_thrash8       ] {lightstyle(0, "c");};
	QCPP_STATE(52.0f, G->old_thrash8);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55409, "c");
	QCPP_BUILTIN(360434, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:83
void old_thrash8 ()
{
	QCPP_ENTERF(5807, 4);
	// void() old_thrash8        =[      $shake8,  old_thrash9       ] {lightstyle(0, "a");};
	QCPP_STATE(53.0f, G->old_thrash9);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55407, "a");
	QCPP_BUILTIN(360439, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:84
void old_thrash9 ()
{
	QCPP_ENTERF(5808, 4);
	// void() old_thrash9        =[      $shake9,  old_thrash10      ] {lightstyle(0, "c");};
	QCPP_STATE(54.0f, G->old_thrash10);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55409, "c");
	QCPP_BUILTIN(360444, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:85
void old_thrash10 ()
{
	QCPP_ENTERF(5809, 4);
	// void() old_thrash10       =[      $shake10, old_thrash11      ] {lightstyle(0, "e");};
	QCPP_STATE(55.0f, G->old_thrash11);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55411, "e");
	QCPP_BUILTIN(360449, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:86
void old_thrash11 ()
{
	QCPP_ENTERF(5810, 4);
	// void() old_thrash11       =[      $shake11, old_thrash12      ] {lightstyle(0, "g");};
	QCPP_STATE(56.0f, G->old_thrash12);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55413, "g");
	QCPP_BUILTIN(360454, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:87
void old_thrash12 ()
{
	QCPP_ENTERF(5811, 4);
	// void() old_thrash12       =[      $shake12, old_thrash13      ] {lightstyle(0, "i");};
	QCPP_STATE(57.0f, G->old_thrash13);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55415, "i");
	QCPP_BUILTIN(360459, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:88
void old_thrash13 ()
{
	QCPP_ENTERF(5812, 4);
	// void() old_thrash13       =[      $shake13, old_thrash14      ] {lightstyle(0, "k");};
	QCPP_STATE(58.0f, G->old_thrash14);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55417, "k");
	QCPP_BUILTIN(360464, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:89
void old_thrash14 ()
{
	QCPP_ENTERF(5813, 4);
	// void() old_thrash14       =[      $shake14, old_thrash15      ] {lightstyle(0, "m");};
	QCPP_STATE(59.0f, G->old_thrash15);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55419, "m");
	QCPP_BUILTIN(360469, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:90
void old_thrash15 ()
{
	QCPP_ENTERF(5814, 4);
	// void() old_thrash15       =[      $shake15, old_thrash16      ] {lightstyle(0, "m");
	QCPP_STATE(60.0f, G->old_thrash16);
	QBUILTIN(qb::lightstyle, 0.0f, QSTR(55419, "m"));
	// self.cnt = self.cnt + 1;
	QSETF(G->self, fld::cnt, 360477, E(G->self)->cnt + 1.0f);
	// if(self.cnt != 3)
	if (E(G->self)->cnt != 3.0f)
	{
		// self.think = old_thrash1;
		QSETI(G->self, fld::think, 360482, G->old_thrash1);
	}
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:95
void old_thrash16 ()
{
	QCPP_ENTERF(5815, 4);
	// void() old_thrash16       =[      $shake16, old_thrash17      ] {lightstyle(0, "g");};
	QCPP_STATE(61.0f, G->old_thrash17);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55413, "g");
	QCPP_BUILTIN(360488, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:96
void old_thrash17 ()
{
	QCPP_ENTERF(5816, 4);
	// void() old_thrash17       =[      $shake17, old_thrash18      ] {lightstyle(0, "c");};
	QCPP_STATE(62.0f, G->old_thrash18);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55409, "c");
	QCPP_BUILTIN(360493, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:97
void old_thrash18 ()
{
	QCPP_ENTERF(5817, 4);
	// void() old_thrash18       =[      $shake18, old_thrash19      ] {lightstyle(0, "b");};
	QCPP_STATE(63.0f, G->old_thrash19);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55408, "b");
	QCPP_BUILTIN(360498, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:98
void old_thrash19 ()
{
	QCPP_ENTERF(5818, 4);
	// void() old_thrash19       =[      $shake19, old_thrash20      ] {lightstyle(0, "a");};
	QCPP_STATE(64.0f, G->old_thrash20);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55407, "a");
	QCPP_BUILTIN(360503, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:99
void old_thrash20 ()
{
	QCPP_ENTERF(5819, 2);
	// void() old_thrash20       =[      $shake20, old_thrash20      ] {finale_4();};
	QCPP_STATE(65.0f, G->old_thrash20);
	QCPP_CALL(360506, 0, qct::finale_4);
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:104
void finale_1 ()
{
	QCPP_ENTERF(5820, 4);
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
		QCPP_LOOP(2);
		if (!(pl != G->world)) break;
		// pl.view_ofs = '0 0 0';
		QSETV3(pl, fld::view_ofs, 360545, glm::vec3(0.0f, 0.0f, 0.0f));
		// pl.angles = other.v_angle = pos.mangle;
		v0 = E(pos)->mangle;
		QSETV3(G->other, fld::v_angle, 360548, v0);
		QSETV3(pl, fld::angles, 360550, v0);
		// pl.fixangle = TRUE;        // turn this way immediately
		QSETF(pl, fld::fixangle, 360552, G->TRUE_);
		// pl.map = self.map;
		QSETI(pl, fld::map, 360555, E(G->self)->map);
		// pl.nextthink = time + 0.5;
		QSETF(pl, fld::nextthink, 360558, G->time + 0.5f);
		// pl.takedamage = DAMAGE_NO;
		QSETF(pl, fld::takedamage, 360560, 0.0f);
		// pl.solid = SOLID_NOT;
		QSETF(pl, fld::solid, 360562, 0.0f);
		// pl.movetype = MOVETYPE_NONE;
		QSETF(pl, fld::movetype, 360564, 0.0f);
		// pl.modelindex = 0;
		QSETF(pl, fld::modelindex, 360566, 0.0f);
		// setorigin(pl, pos.origin);
		QBUILTIN(qb::setorigin, pl, E(pos)->origin);
		// pl = VR_NextPlayer(pl);
		pl = QBUILTINI(qb::find, pl, fld::classname, QSTR(53483, "player"));
	}
	// }
	// timer = spawn();
	timer = QBUILTINI(qb::spawn);
	// timer.nextthink = time + 1;
	QSETF(timer, fld::nextthink, 360580, G->time + 1.0f);
	// timer.think = finale_2;
	QSETI(timer, fld::think, 360582, G->finale_2);
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:152
void finale_2 ()
{
	QCPP_ENTERF(5821, 5);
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
	qc::sound(G->shub, G->VR_ATT_DAGGER_, QSTR(56854, "misc/r_tele1.wav"), 1.0f, G->TRUE_);
	// self.nextthink = time + 2;
	QSETF(G->self, fld::nextthink, 360603, G->time + 2.0f);
	// self.think = finale_3;
	QSETI(G->self, fld::think, 360605, G->finale_3);
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:169
void finale_3 ()
{
	QCPP_ENTERF(5822, 8);
	// shub.think = old_thrash1;
	QSETI(G->shub, fld::think, 360608, G->old_thrash1);
	// sound(shub, CHAN_VOICE, "boss2/death.wav", 1, ATTN_NORM);
	qc::sound(G->shub, G->VR_ATT_DAGGER_, QSTR(62008, "boss2/death.wav"), 1.0f, G->TRUE_);
	// lightstyle(0, "abcdefghijklmlkjihgfedcb");
	QBUILTIN(qb::lightstyle, 0.0f, QSTR(62009, "abcdefghijklmlkjihgfedcb"));
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:177
void finale_4 ()
{
	QCPP_ENTERF(5823, 6);
	float x, y, z, r;
	int n;
	glm::vec3 oldo;
	// sound(self, CHAN_VOICE, "boss2/pop2.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62010, "boss2/pop2.wav"), 1.0f, G->TRUE_);
	// oldo = self.origin;
	oldo = E(G->self)->origin;
	// z = 16;
	z = 16.0f;
	// while(z <= 144)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(z <= 144.0f)) break;
		// x = -64;
		x = -64.0f;
		// while(x <= 64)
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(x <= 64.0f)) break;
			// y = -64;
			y = -64.0f;
			// while(y <= 64)
			for (;;)
			{
				QCPP_LOOP(2);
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
	QSETV3(n, fld::angles, 360683, glm::vec3(0.0f, 290.0f, 0.0f));
	// n.frame = 1;
	QSETF(n, fld::frame, 360685, 1.0f);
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
	QCPP_LEAVE(); return;
}

// orig_mon_oldone.qc:238
void nopain (int, float)
{
	QCPP_ENTERF(5824, 3);
	// self.health = 40000;
	QSETF(G->self, fld::health, 360702, 40000.0f);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED monster_oldone (1 0 0) (-16 -16 -24) (16 16 32)
*/
// orig_mon_oldone.qc:248
void monster_oldone ()
{
	QCPP_ENTERF(5825, 1);
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
	if (QI(t0))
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
	QSETF(G->self, fld::solid, 360724, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 360726, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/oldone.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(62020, "progs/oldone.mdl"));
	// setsize(self, '-160 -128 -24', '160 128 256');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-160.0f, -128.0f, -24.0f), glm::vec3(160.0f, 128.0f, 256.0f));
	// self.health = 40000;        // kill by telefrag
	QSETF(G->self, fld::health, 360735, 40000.0f);
	// self.think = old_idle1;
	QSETI(G->self, fld::think, 360737, G->old_idle1);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 360740, G->time + 0.100000001f);
	// self.takedamage = DAMAGE_YES;
	QSETF(G->self, fld::takedamage, 360742, G->TRUE_);
	// self.th_pain = nopain;
	QSETI(G->self, fld::th_pain, 360744, G->nopain);
	// self.th_die = finale_1;
	QSETI(G->self, fld::th_die, 360746, G->finale_1);
	// shub = self;
	G->shub = G->self;
	// total_monsters = total_monsters + 1;
	G->total_monsters = G->total_monsters + 1.0f;
	// };
	QCPP_LEAVE(); return;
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
