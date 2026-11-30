// cu_m_oldone.cpp -- the game code of QuakeC's copper/cu_m_oldone.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu_m_oldone.h"
#include "decls/copper_cu.h"
#include "decls/copper_cu_t.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int cu_strength = 4341;
constexpr int think = 44;
constexpr int classname = 28;
constexpr int cu_buddy = 4340;
constexpr int frame = 30;
constexpr int nextthink = 46;
constexpr int enemy = 75;
constexpr int origin_x = 10;
constexpr int origin_y = 11;
constexpr int origin_z = 12;
constexpr int angles = 19;
constexpr int angles_y = 20;
constexpr int model = 29;
constexpr int deadflag = 61;
constexpr int health = 48;
constexpr int solid = 9;
constexpr int cu_type = 4339;
constexpr int map = 457;
constexpr int deathtype = 495;
constexpr int takedamage = 59;
constexpr int cu_th_pain = 4286;
constexpr int cu_th_die = 4287;
constexpr int use = 43;
constexpr int noise4 = 514;
constexpr int message = 99;
} // namespace fld
namespace qb
{
constexpr int lightstyle = 31;
constexpr int find = 17;
constexpr int error = 9;
constexpr int remove = 14;
constexpr int spawn = 13;
constexpr int makevectors = 2;
constexpr int setmodel = 4;
constexpr int setorigin = 3;
constexpr int findradius = 20;
constexpr int setsize = 5;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_m_oldone.qc:28
void cu_old_idle1 ()
{
	QCPP_ENTERF(24402, 2);
	// void() cu_old_idle1 =[ $old1,  cu_old_idle2 ] {}
	QCPP_STATE(0.0f, G->cu_old_idle2);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:29
void cu_old_idle2 ()
{
	QCPP_ENTERF(24403, 2);
	// void() cu_old_idle2 =[ $old2,  cu_old_idle3 ] {}
	QCPP_STATE(1.0f, G->cu_old_idle3);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:30
void cu_old_idle3 ()
{
	QCPP_ENTERF(24404, 2);
	// void() cu_old_idle3 =[ $old3,  cu_old_idle4 ] {}
	QCPP_STATE(2.0f, G->cu_old_idle4);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:31
void cu_old_idle4 ()
{
	QCPP_ENTERF(24405, 2);
	// void() cu_old_idle4 =[ $old4,  cu_old_idle5 ] {}
	QCPP_STATE(3.0f, G->cu_old_idle5);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:32
void cu_old_idle5 ()
{
	QCPP_ENTERF(24406, 2);
	// void() cu_old_idle5 =[ $old5,  cu_old_idle6 ] {}
	QCPP_STATE(4.0f, G->cu_old_idle6);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:33
void cu_old_idle6 ()
{
	QCPP_ENTERF(24407, 2);
	// void() cu_old_idle6 =[ $old6,  cu_old_idle7 ] {}
	QCPP_STATE(5.0f, G->cu_old_idle7);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:34
void cu_old_idle7 ()
{
	QCPP_ENTERF(24408, 2);
	// void() cu_old_idle7 =[ $old7,  cu_old_idle8 ] {}
	QCPP_STATE(6.0f, G->cu_old_idle8);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:35
void cu_old_idle8 ()
{
	QCPP_ENTERF(24409, 2);
	// void() cu_old_idle8 =[ $old8,  cu_old_idle9 ] {}
	QCPP_STATE(7.0f, G->cu_old_idle9);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:36
void cu_old_idle9 ()
{
	QCPP_ENTERF(24410, 2);
	// void() cu_old_idle9 =[ $old9,  cu_old_idle10 ] {}
	QCPP_STATE(8.0f, G->cu_old_idle10);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:37
void cu_old_idle10 ()
{
	QCPP_ENTERF(24411, 2);
	// void() cu_old_idle10 =[ $old10, cu_old_idle11 ] {}
	QCPP_STATE(9.0f, G->cu_old_idle11);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:38
void cu_old_idle11 ()
{
	QCPP_ENTERF(24412, 2);
	// void() cu_old_idle11 =[ $old11, cu_old_idle12 ] {}
	QCPP_STATE(10.0f, G->cu_old_idle12);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:39
void cu_old_idle12 ()
{
	QCPP_ENTERF(24413, 2);
	// void() cu_old_idle12 =[ $old12, cu_old_idle13 ] {}
	QCPP_STATE(11.0f, G->cu_old_idle13);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:40
void cu_old_idle13 ()
{
	QCPP_ENTERF(24414, 2);
	// void() cu_old_idle13 =[ $old13, cu_old_idle14 ] {}
	QCPP_STATE(12.0f, G->cu_old_idle14);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:41
void cu_old_idle14 ()
{
	QCPP_ENTERF(24415, 2);
	// void() cu_old_idle14 =[ $old14, cu_old_idle15 ] {}
	QCPP_STATE(13.0f, G->cu_old_idle15);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:42
void cu_old_idle15 ()
{
	QCPP_ENTERF(24416, 2);
	// void() cu_old_idle15 =[ $old15, cu_old_idle16 ] {}
	QCPP_STATE(14.0f, G->cu_old_idle16);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:43
void cu_old_idle16 ()
{
	QCPP_ENTERF(24417, 2);
	// void() cu_old_idle16 =[ $old16, cu_old_idle17 ] {}
	QCPP_STATE(15.0f, G->cu_old_idle17);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:44
void cu_old_idle17 ()
{
	QCPP_ENTERF(24418, 2);
	// void() cu_old_idle17 =[ $old17, cu_old_idle18 ] {}
	QCPP_STATE(16.0f, G->cu_old_idle18);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:45
void cu_old_idle18 ()
{
	QCPP_ENTERF(24419, 2);
	// void() cu_old_idle18 =[ $old18, cu_old_idle19 ] {}
	QCPP_STATE(17.0f, G->cu_old_idle19);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:46
void cu_old_idle19 ()
{
	QCPP_ENTERF(24420, 2);
	// void() cu_old_idle19 =[ $old19, cu_old_idle20 ] {}
	QCPP_STATE(18.0f, G->cu_old_idle20);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:47
void cu_old_idle20 ()
{
	QCPP_ENTERF(24421, 2);
	// void() cu_old_idle20 =[ $old20, cu_old_idle21 ] {}
	QCPP_STATE(19.0f, G->cu_old_idle21);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:48
void cu_old_idle21 ()
{
	QCPP_ENTERF(24422, 2);
	// void() cu_old_idle21 =[ $old21, cu_old_idle22 ] {}
	QCPP_STATE(20.0f, G->cu_old_idle22);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:49
void cu_old_idle22 ()
{
	QCPP_ENTERF(24423, 2);
	// void() cu_old_idle22 =[ $old22, cu_old_idle23 ] {}
	QCPP_STATE(21.0f, G->cu_old_idle23);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:50
void cu_old_idle23 ()
{
	QCPP_ENTERF(24424, 2);
	// void() cu_old_idle23 =[ $old23, cu_old_idle24 ] {}
	QCPP_STATE(22.0f, G->cu_old_idle24);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:51
void cu_old_idle24 ()
{
	QCPP_ENTERF(24425, 2);
	// void() cu_old_idle24 =[ $old24, cu_old_idle25 ] {}
	QCPP_STATE(23.0f, G->cu_old_idle25);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:52
void cu_old_idle25 ()
{
	QCPP_ENTERF(24426, 2);
	// void() cu_old_idle25 =[ $old25, cu_old_idle26 ] {}
	QCPP_STATE(24.0f, G->cu_old_idle26);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:53
void cu_old_idle26 ()
{
	QCPP_ENTERF(24427, 2);
	// void() cu_old_idle26 =[ $old26, cu_old_idle27 ] {}
	QCPP_STATE(25.0f, G->cu_old_idle27);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:54
void cu_old_idle27 ()
{
	QCPP_ENTERF(24428, 2);
	// void() cu_old_idle27 =[ $old27, cu_old_idle28 ] {}
	QCPP_STATE(26.0f, G->cu_old_idle28);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:55
void cu_old_idle28 ()
{
	QCPP_ENTERF(24429, 2);
	// void() cu_old_idle28 =[ $old28, cu_old_idle29 ] {}
	QCPP_STATE(27.0f, G->cu_old_idle29);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:56
void cu_old_idle29 ()
{
	QCPP_ENTERF(24430, 2);
	// void() cu_old_idle29 =[ $old29, cu_old_idle30 ] {}
	QCPP_STATE(28.0f, G->cu_old_idle30);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:57
void cu_old_idle30 ()
{
	QCPP_ENTERF(24431, 2);
	// void() cu_old_idle30 =[ $old30, cu_old_idle31 ] {}
	QCPP_STATE(29.0f, G->cu_old_idle31);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:58
void cu_old_idle31 ()
{
	QCPP_ENTERF(24432, 2);
	// void() cu_old_idle31 =[ $old31, cu_old_idle32 ] {}
	QCPP_STATE(30.0f, G->cu_old_idle32);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:59
void cu_old_idle32 ()
{
	QCPP_ENTERF(24433, 2);
	// void() cu_old_idle32 =[ $old32, cu_old_idle33 ] {}
	QCPP_STATE(31.0f, G->cu_old_idle33);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:60
void cu_old_idle33 ()
{
	QCPP_ENTERF(24434, 2);
	// void() cu_old_idle33 =[ $old33, cu_old_idle34 ] {}
	QCPP_STATE(32.0f, G->cu_old_idle34);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:61
void cu_old_idle34 ()
{
	QCPP_ENTERF(24435, 2);
	// void() cu_old_idle34 =[ $old34, cu_old_idle35 ] {}
	QCPP_STATE(33.0f, G->cu_old_idle35);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:62
void cu_old_idle35 ()
{
	QCPP_ENTERF(24436, 2);
	// void() cu_old_idle35 =[ $old35, cu_old_idle36 ] {}
	QCPP_STATE(34.0f, G->cu_old_idle36);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:63
void cu_old_idle36 ()
{
	QCPP_ENTERF(24437, 2);
	// void() cu_old_idle36 =[ $old36, cu_old_idle37 ] {}
	QCPP_STATE(35.0f, G->cu_old_idle37);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:64
void cu_old_idle37 ()
{
	QCPP_ENTERF(24438, 2);
	// void() cu_old_idle37 =[ $old37, cu_old_idle38 ] {}
	QCPP_STATE(36.0f, G->cu_old_idle38);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:65
void cu_old_idle38 ()
{
	QCPP_ENTERF(24439, 2);
	// void() cu_old_idle38 =[ $old38, cu_old_idle39 ] {}
	QCPP_STATE(37.0f, G->cu_old_idle39);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:66
void cu_old_idle39 ()
{
	QCPP_ENTERF(24440, 2);
	// void() cu_old_idle39 =[ $old39, cu_old_idle40 ] {}
	QCPP_STATE(38.0f, G->cu_old_idle40);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:67
void cu_old_idle40 ()
{
	QCPP_ENTERF(24441, 2);
	// void() cu_old_idle40 =[ $old40, cu_old_idle41 ] {}
	QCPP_STATE(39.0f, G->cu_old_idle41);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:68
void cu_old_idle41 ()
{
	QCPP_ENTERF(24442, 2);
	// void() cu_old_idle41 =[ $old41, cu_old_idle42 ] {}
	QCPP_STATE(40.0f, G->cu_old_idle42);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:69
void cu_old_idle42 ()
{
	QCPP_ENTERF(24443, 2);
	// void() cu_old_idle42 =[ $old42, cu_old_idle43 ] {}
	QCPP_STATE(41.0f, G->cu_old_idle43);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:70
void cu_old_idle43 ()
{
	QCPP_ENTERF(24444, 2);
	// void() cu_old_idle43 =[ $old43, cu_old_idle44 ] {}
	QCPP_STATE(42.0f, G->cu_old_idle44);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:71
void cu_old_idle44 ()
{
	QCPP_ENTERF(24445, 2);
	// void() cu_old_idle44 =[ $old44, cu_old_idle45 ] {}
	QCPP_STATE(43.0f, G->cu_old_idle45);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:72
void cu_old_idle45 ()
{
	QCPP_ENTERF(24446, 2);
	// void() cu_old_idle45 =[ $old45, cu_old_idle46 ] {}
	QCPP_STATE(44.0f, G->cu_old_idle46);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:73
void cu_old_idle46 ()
{
	QCPP_ENTERF(24447, 2);
	// void() cu_old_idle46 =[ $old46, cu_old_idle1 ] {}
	QCPP_STATE(45.0f, G->cu_old_idle1);
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:75
void cu_old_thrash1 ()
{
	QCPP_ENTERF(24448, 4);
	// void() cu_old_thrash1 =[ $shake1,  cu_old_thrash2 ] {lightstyle(0, "m");
	QCPP_STATE(46.0f, G->cu_old_thrash2);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55419, "m");
	QCPP_BUILTIN(826617, 2, 31); // lightstyle
	// sound (self, cu_CHAN_VOICE, "boss2/death.wav", 1, cu_ATTN_NONE);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(62008, "boss2/death.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->cVR_OffHand;
	QCPP_CALL(826623, 5, qct::sound);
	// cu_screenshake_oneshot(0.2, 0.8, 0.8, 1.5);
	F(OFS_PARM0) = 0.200000003f;
	F(OFS_PARM1) = 0.800000012f;
	F(OFS_PARM2) = 0.800000012f;
	F(OFS_PARM3) = 1.5f;
	QCPP_CALL(826628, 4, qct::cu_screenshake_oneshot);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:80
void cu_old_thrash2 ()
{
	QCPP_ENTERF(24449, 4);
	// void() cu_old_thrash2 =[ $shake2,  cu_old_thrash3 ] {lightstyle(0, "k");}
	QCPP_STATE(47.0f, G->cu_old_thrash3);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55417, "k");
	QCPP_BUILTIN(826633, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:81
void cu_old_thrash3 ()
{
	QCPP_ENTERF(24450, 4);
	// void() cu_old_thrash3 =[ $shake3,  cu_old_thrash4 ] {lightstyle(0, "j");}
	QCPP_STATE(48.0f, G->cu_old_thrash4);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55416, "j");
	QCPP_BUILTIN(826638, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:82
void cu_old_thrash4 ()
{
	QCPP_ENTERF(24451, 4);
	// void() cu_old_thrash4 =[ $shake4,  cu_old_thrash5 ] {lightstyle(0, "h");}
	QCPP_STATE(49.0f, G->cu_old_thrash5);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55414, "h");
	QCPP_BUILTIN(826643, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:83
void cu_old_thrash5 ()
{
	QCPP_ENTERF(24452, 4);
	// void() cu_old_thrash5 =[ $shake5,  cu_old_thrash6 ] {lightstyle(0, "g");}
	QCPP_STATE(50.0f, G->cu_old_thrash6);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55413, "g");
	QCPP_BUILTIN(826648, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:84
void cu_old_thrash6 ()
{
	QCPP_ENTERF(24453, 4);
	// void() cu_old_thrash6 =[ $shake6,  cu_old_thrash7 ] {lightstyle(0, "e");}
	QCPP_STATE(51.0f, G->cu_old_thrash7);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55411, "e");
	QCPP_BUILTIN(826653, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:85
void cu_old_thrash7 ()
{
	QCPP_ENTERF(24454, 4);
	// void() cu_old_thrash7 =[ $shake7,  cu_old_thrash8 ] {lightstyle(0, "c");}
	QCPP_STATE(52.0f, G->cu_old_thrash8);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55409, "c");
	QCPP_BUILTIN(826658, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:86
void cu_old_thrash8 ()
{
	QCPP_ENTERF(24455, 4);
	// void() cu_old_thrash8 =[ $shake8,  cu_old_thrash9 ] {lightstyle(0, "a");}
	QCPP_STATE(53.0f, G->cu_old_thrash9);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55407, "a");
	QCPP_BUILTIN(826663, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:87
void cu_old_thrash9 ()
{
	QCPP_ENTERF(24456, 4);
	// void() cu_old_thrash9 =[ $shake9,  cu_old_thrash10 ] {lightstyle(0, "b");}
	QCPP_STATE(54.0f, G->cu_old_thrash10);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55408, "b");
	QCPP_BUILTIN(826668, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:88
void cu_old_thrash10 ()
{
	QCPP_ENTERF(24457, 4);
	// void() cu_old_thrash10 =[ $shake10, cu_old_thrash11 ] {lightstyle(0, "e");}
	QCPP_STATE(55.0f, G->cu_old_thrash11);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55411, "e");
	QCPP_BUILTIN(826673, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:89
void cu_old_thrash11 ()
{
	QCPP_ENTERF(24458, 4);
	// void() cu_old_thrash11 =[ $shake11, cu_old_thrash12 ] {lightstyle(0, "f");}
	QCPP_STATE(56.0f, G->cu_old_thrash12);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55412, "f");
	QCPP_BUILTIN(826678, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:90
void cu_old_thrash12 ()
{
	QCPP_ENTERF(24459, 4);
	// void() cu_old_thrash12 =[ $shake12, cu_old_thrash13 ] {lightstyle(0, "g");}
	QCPP_STATE(57.0f, G->cu_old_thrash13);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55413, "g");
	QCPP_BUILTIN(826683, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:91
void cu_old_thrash13 ()
{
	QCPP_ENTERF(24460, 4);
	// void() cu_old_thrash13 =[ $shake13, cu_old_thrash14 ] {lightstyle(0, "i");}
	QCPP_STATE(58.0f, G->cu_old_thrash14);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55415, "i");
	QCPP_BUILTIN(826688, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:92
void cu_old_thrash14 ()
{
	QCPP_ENTERF(24461, 4);
	// void() cu_old_thrash14 =[ $shake14, cu_old_thrash15 ] {lightstyle(0, "j");}
	QCPP_STATE(59.0f, G->cu_old_thrash15);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55416, "j");
	QCPP_BUILTIN(826693, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:93
void cu_old_thrash15 ()
{
	QCPP_ENTERF(24462, 4);
	// void() cu_old_thrash15 =[ $shake15, cu_old_thrash16 ] {lightstyle(0, "h");}
	QCPP_STATE(60.0f, G->cu_old_thrash16);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55414, "h");
	QCPP_BUILTIN(826698, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:94
void cu_old_thrash16 ()
{
	QCPP_ENTERF(24463, 4);
	// void() cu_old_thrash16 =[ $shake16, cu_old_thrash17 ] {lightstyle(0, "e");}
	QCPP_STATE(61.0f, G->cu_old_thrash17);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55411, "e");
	QCPP_BUILTIN(826703, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:95
void cu_old_thrash17 ()
{
	QCPP_ENTERF(24464, 4);
	// void() cu_old_thrash17 =[ $shake17, cu_old_thrash18 ] {lightstyle(0, "g");}
	QCPP_STATE(62.0f, G->cu_old_thrash18);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55413, "g");
	QCPP_BUILTIN(826708, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:96
void cu_old_thrash18 ()
{
	QCPP_ENTERF(24465, 4);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float t0;
	// void() cu_old_thrash18 =[ $shake18, cu_old_thrash19 ] {lightstyle(0, "j");
	QCPP_STATE(63.0f, G->cu_old_thrash19);
	QBUILTIN(qb::lightstyle, 0.0f, QSTR(55416, "j"));
	// sound (self, cu_CHAN_VOICE, "misc/null.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(54326, "misc/null.wav"), 1.0f, G->TRUE_);
	// if (!(self.spawnflags & 1) && self.health <= 0)
	t0 = !(float)((int)E(G->self)->spawnflags & (int)1.0f);
	if (QI(t0))
	{
		t1 = E(G->self)->health <= 0.0f;
	}
	if (t0 && t1)
	{
		// if (self.cu_strength > 0)
		if (E(G->self)->cu_strength > 0.0f)
		{
			// self.cu_strength -= 1;
			QSETF(G->self, fld::cu_strength, 826733, E(G->self)->cu_strength - 1.0f);
			// self.think = cu_old_thrash1;
			QSETI(G->self, fld::think, 826735, G->cu_old_thrash1);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.cu_strength > 0)
	if (E(G->self)->cu_strength > 0.0f)
	{
		// lightstyle(0, "m");
		QBUILTIN(qb::lightstyle, 0.0f, QSTR(55419, "m"));
		// self.think = cu_old_idle1;
		QSETI(G->self, fld::think, 826744, G->cu_old_idle1);
		// return;
		QCPP_LEAVE(); return;
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:118
void cu_old_thrash19 ()
{
	QCPP_ENTERF(24466, 4);
	// void() cu_old_thrash19 =[ $shake19, cu_old_thrash20 ] {lightstyle(0, "k");}
	QCPP_STATE(64.0f, G->cu_old_thrash20);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55417, "k");
	QCPP_BUILTIN(826751, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:119
void cu_old_thrash20 ()
{
	QCPP_ENTERF(24467, 4);
	// void() cu_old_thrash20 =[ $shake20, cu_shub_finale_4 ] {lightstyle(0, "m");}
	QCPP_STATE(65.0f, G->cu_shub_finale_4);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55419, "m");
	QCPP_BUILTIN(826756, 2, 31); // lightstyle
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:126
void cu_shub_set_viewpoints ()
{
	QCPP_ENTERF(24468, 6);
	int cu_pos, cu_pl;
	// cu_intermission_exittime = time + cu_A_SHITLOAD; // no exit yet
	G->cu_intermission_exittime = G->time + G->cu_A_SHITLOAD;
	// cu_intermission = 1;
	G->cu_intermission = 1.0f;
	// cu_pos = find (world, classname, "info_intermission");
	cu_pos = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56502, "info_intermission"));
	// if (!cu_pos)
	if (!cu_pos)
	{
		// cu_pos = find (world, classname, "info_player_start");
		cu_pos = QBUILTINI(qb::find, G->world, fld::classname, QSTR(56503, "info_player_start"));
	}
	// if (!cu_pos)
	if (!cu_pos)
	{
		// error ("no info_intermission");
		QBUILTIN(qb::error, QSTR(62002, "no info_intermission"));
	}
	// self.cu_buddy = cu_pos;
	QSETI(G->self, fld::cu_buddy, 826774, cu_pos);
	// cu_pl = find (world, classname, "misc_teleporttrain");
	cu_pl = QBUILTINI(qb::find, G->world, fld::classname, QSTR(62003, "misc_teleporttrain"));
	// if (cu_pl) remove (cu_pl);
	if (cu_pl)
	{
		QBUILTIN(qb::remove, cu_pl);
	}
	// WriteByte (cu_MSG_ALL, cu_SVC_FINALE);
	qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
	// WriteString (cu_MSG_ALL, cu_string_null);
	qc::WriteString(G->VR_ATT_DAGGER_, G->cu_string_null);
	// cu_move_players_to_intermission();
	qc::cu_move_players_to_intermission();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:149
void cu_shub_dudecycle ()
{
	QCPP_ENTERF(24469, 6);
	// self.frame += 1;
	QSETF(G->self, fld::frame, 826794, E(G->self)->frame + 1.0f);
	// if (cu_skill > 2)
	if (G->cu_skill > 2.0f)
	{
		// if (self.frame > 28) self.frame = 17;
		if (E(G->self)->frame > 28.0f)
		{
			QSETF(G->self, fld::frame, 826801, 17.0f);
		}
		// else
		// if (self.frame > 16) self.frame = 12;
	}
	else if (E(G->self)->frame > 16.0f)
	{
		QSETF(G->self, fld::frame, 826807, 12.0f);
	}
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 826810, G->time + 0.100000001f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:163
void cu_shub_finale_1 ()
{
	QCPP_ENTERF(24470, 1);
	int cu_timer;
	// cu_shub_set_viewpoints();
	qc::cu_shub_set_viewpoints();
	// cu_timer = spawn();
	cu_timer = QBUILTINI(qb::spawn);
	// cu_timer.nextthink = time + 1;
	QSETF(cu_timer, fld::nextthink, 826817, G->time + 1.0f);
	// cu_timer.think = cu_shub_finale_2;
	QSETI(cu_timer, fld::think, 826819, G->cu_shub_finale_2);
	// cu_timer.enemy = self;
	QSETI(cu_timer, fld::enemy, 826821, G->self);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:176
void cu_shub_finale_2 ()
{
	QCPP_ENTERF(24471, 2);
	glm::vec3 cu_o;
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// cu_o = self.origin + 100 * v_forward;
	cu_o = E(G->self)->origin + (100.0f * G->v_forward);
	// WriteByte (cu_MSG_BROADCAST, cu_SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte (cu_MSG_BROADCAST, cu_TE_TELEPORT);
	qc::WriteByte(G->cVR_OffHand, G->IID_WETSUIT_);
	// WriteCoord (cu_MSG_BROADCAST, cu_o_x);
	qc::WriteCoord(G->cVR_OffHand, cu_o.x);
	// WriteCoord (cu_MSG_BROADCAST, cu_o_y);
	qc::WriteCoord(G->cVR_OffHand, cu_o.y);
	// WriteCoord (cu_MSG_BROADCAST, cu_o_z);
	qc::WriteCoord(G->cVR_OffHand, cu_o.z);
	// sound (self.enemy, cu_CHAN_VOICE, "misc/r_tele1.wav", 1, cu_ATTN_NORM);
	qc::sound(QI(QF(E(G->self)->enemy)), G->VR_ATT_DAGGER_, QSTR(56854, "misc/r_tele1.wav"), 1.0f, G->TRUE_);
	// self.nextthink = time + 2;
	QSETF(G->self, fld::nextthink, 826851, G->time + 2.0f);
	// self.think = cu_shub_finale_3;
	QSETI(G->self, fld::think, 826853, G->cu_shub_finale_3);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:196
void cu_shub_finale_3 ()
{
	QCPP_ENTERF(24472, 7);
	// self.enemy.cu_strength = 2;
	QSETF(E(G->self)->enemy, fld::cu_strength, 826857, 2.0f);
	// self.enemy.think = cu_old_thrash1;
	QSETI(E(G->self)->enemy, fld::think, 826860, G->cu_old_thrash1);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:203
void cu_shub_finale_4 ()
{
	QCPP_ENTERF(24473, 6);
	float x, y, z, cu_r, t3;
	int cu_n;
	glm::vec3 cu_org;
	// sound (self, cu_CHAN_VOICE, "boss2/pop2.wav", 1, cu_ATTN_NONE);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62010, "boss2/pop2.wav"), 1.0f, G->cVR_OffHand);
	// cu_org = self.origin;
	cu_org = E(G->self)->origin;
	// for (z = 16; z <= 144; z += 96)
	z = 16.0f;
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(z <= 144.0f)) break;
		// for (x = -64; x <= 64; x += 32)
		x = -64.0f;
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(x <= 64.0f)) break;
			// for (y = -64; y <= 64; y += 32)
			y = -64.0f;
			for (;;)
			{
				QCPP_LOOP(2);
				if (!(y <= 64.0f)) break;
				// self.origin_x = cu_org_x + x;
				QSETF(G->self, fld::origin_x, 826880, cu_org.x + x);
				// self.origin_y = cu_org_y + y;
				QSETF(G->self, fld::origin_y, 826883, cu_org.y + y);
				// self.origin_z = cu_org_z + z;
				QSETF(G->self, fld::origin_z, 826886, cu_org.z + z);
				// cu_r = random();
				cu_r = qbi::random();
				// if (cu_r < 0.3)
				if (cu_r < 0.300000012f)
				{
					// cu_ThrowGib ("progs/gib1.mdl", cu_GibVelocityForHealth(-150 - random() * 180));
					t3 = qbi::random() * 180.0f;
					QSETV(OFS_RETURN, qc::cu_GibVelocityForHealth(-150.0f - t3));
					qc::cu_ThrowGib(QSTR(53702, "progs/gib1.mdl"), QV(OFS_RETURN));
					// else if (cu_r < 0.6)
				}
				else if (cu_r < 0.600000024f)
				{
					// cu_ThrowGib ("progs/gib2.mdl", cu_GibVelocityForHealth(-150 - random() * 180));
					t3 = qbi::random() * 180.0f;
					QSETV(OFS_RETURN, qc::cu_GibVelocityForHealth(-150.0f - t3));
					qc::cu_ThrowGib(QSTR(53703, "progs/gib2.mdl"), QV(OFS_RETURN));
					// else
					// cu_ThrowGib ("progs/gib3.mdl", cu_GibVelocityForHealth(-150 - random() * 180));
				}
				else
				{
					t3 = qbi::random() * 180.0f;
					QSETV(OFS_RETURN, qc::cu_GibVelocityForHealth(-150.0f - t3));
					qc::cu_ThrowGib(QSTR(53704, "progs/gib3.mdl"), QV(OFS_RETURN));
					// }
				}
				y = y + 32.0f;
			}
			// }
			x = x + 32.0f;
		}
		// }
		z = z + 96.0f;
	}
	// lightstyle(0, "m");
	QBUILTIN(qb::lightstyle, 0.0f, QSTR(55419, "m"));
	// self.origin = cu_org;
	QSETV3(G->self, fld::origin_x, 826926, cu_org);
	// cu_killed_monster();
	qc::cu_killed_monster();
	// cu_activator = self.enemy;
	G->cu_activator = E(G->self)->enemy;
	// cu_monster_death_use();
	qc::cu_monster_death_use();
	// if (!(self.spawnflags & 1))
	if (!QI((float)((int)E(G->self)->spawnflags & (int)1.0f)))
	{
		// if (self.health >= 0)
		if (E(G->self)->health >= 0.0f)
		{
			// cu_shub_set_viewpoints();
			qc::cu_shub_set_viewpoints();
		}
		// makevectors(self.angles);
		QBUILTIN(qb::makevectors, E(G->self)->angles);
		// cu_n = spawn();
		cu_n = QBUILTINI(qb::spawn);
		// setmodel (cu_n, "progs/player.mdl");
		QBUILTIN(qb::setmodel, cu_n, QSTR(55482, "progs/player.mdl"));
		// cu_n.angles = self.angles;
		QSETV3(cu_n, fld::angles, 826946, E(G->self)->angles);
		// setorigin (cu_n, self.origin + v_forward * 128);
		QBUILTIN(qb::setorigin, cu_n, E(G->self)->origin + (G->v_forward * 128.0f));
		// if (cu_skill > 2) // axe on nightmare because you are very badass
		if (G->cu_skill > 2.0f)
		{
			// cu_n.angles_y -= 35;
			QSETF(cu_n, fld::angles_y, 826958, E(cu_n)->angles.y - 35.0f);
			// cu_n.frame = 17 + floor(random() * 9.9);
			t3 = 17.0f + qbi::floor(qbi::random() * 9.89999962f);
			QSETF(cu_n, fld::frame, 826964, t3);
			// else
			// cu_n.angles_y += 25;
		}
		else
		{
			QSETF(cu_n, fld::angles_y, 826969, E(cu_n)->angles.y + 25.0f);
			// cu_n.frame = 12 + floor(random() * 2.9);
			t3 = 12.0f + qbi::floor(qbi::random() * 2.9000001f);
			QSETF(cu_n, fld::frame, 826975, t3);
			// cu_n.think = cu_shub_dudecycle;
		}
		QSETI(cu_n, fld::think, 826977, G->cu_shub_dudecycle);
		// cu_n.nextthink = time + 0.1;
		QSETF(cu_n, fld::nextthink, 826980, G->time + 0.100000001f);
		// cu_shub_gibnearby();
		qc::cu_shub_gibnearby();
		// cu_Cheat_Genocide();
		qc::cu_Cheat_Genocide();
		// cu_nextmap = self.map;
		G->cu_nextmap = E(G->self)->map;
		// cu_intermission_exittime = time + 3;
		G->cu_intermission_exittime = G->time + 3.0f;
		// cu_intermission = 2;
		G->cu_intermission = 2.0f;
		// serverflags = 0; // clear all the runes and stuff
		G->serverflags = 0.0f;
		// WriteByte (cu_MSG_ALL, cu_SVC_FINALE);
		qc::WriteByte(G->VR_ATT_DAGGER_, G->IID_LAVA_SUPER_NAILGUN_);
		// WriteString (cu_MSG_ALL, self.noise4);
		qc::WriteString(G->VR_ATT_DAGGER_, QI(QF(E(G->self)->noise4)));
		// WriteByte (cu_MSG_ALL, cu_SVC_CDTRACK);
		qc::WriteByte(G->VR_ATT_DAGGER_, G->FL_MONSTER_);
		// WriteByte (cu_MSG_ALL, 2);
		qc::WriteByte(G->VR_ATT_DAGGER_, 2.0f);
		// WriteByte (cu_MSG_ALL, 2);
		qc::WriteByte(G->VR_ATT_DAGGER_, 2.0f);
	}
	// remove (self);
	QBUILTIN(qb::remove, G->self);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:334
void cu_shub_axefinale_1 ()
{
	QCPP_ENTERF(24474, 1);
	// cu_shub_set_viewpoints();
	QCPP_CALL(827006, 0, qct::cu_shub_set_viewpoints);
	// cu_shub_finale_4();
	QCPP_CALL(827007, 0, qct::cu_shub_finale_4);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:344
void cu_shub_gibnearby ()
{
	QCPP_ENTERF(24475, 3);
	int cu_head;
	// cu_head = findradius(self.origin, 272);
	cu_head = QBUILTINI(qb::findradius, E(G->self)->origin, 272.0f);
	// while (cu_head)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!cu_head) break;
		// if (cu_head.flags & cu_FL_MONSTER)
		if ((float)((int)E(cu_head)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// cu_monster_kill(cu_head);
			qc::cu_monster_kill(cu_head);
		}
		// cu_head = cu_head.chain;
		cu_head = E(cu_head)->chain;
	}
	// }
	// cu_head = cu_findradiusplus(self.origin, 272, model, "progs/backpack.mdl");
	cu_head = qc::cu_findradiusplus(E(G->self)->origin, 272.0f, fld::model, QSTR(54033, "progs/backpack.mdl"));
	// while (cu_head)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!cu_head) break;
		// remove(cu_head);
		QBUILTIN(qb::remove, cu_head);
		// cu_head = cu_head.chain;
		cu_head = E(cu_head)->chain;
	}
	// }
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:366
void cu_shub_die ()
{
	QCPP_ENTERF(24476, 6);
	// self.deadflag = cu_DEAD_DYING;
	QSETF(G->self, fld::deadflag, 827034, G->TRUE_);
	// if (self.spawnflags & 1)
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// cu_shub_finale_4();
		qc::cu_shub_finale_4();
		// }
		QCPP_LEAVE(); return;
	}
	// cu_shub_finale_1();
	qc::cu_shub_finale_1();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:377
void cu_shub_use ()
{
	QCPP_ENTERF(24477, 7);
	// self.cu_strength -= 1;
	QSETF(G->self, fld::cu_strength, 827046, E(G->self)->cu_strength - 1.0f);
	// self.enemy = cu_activator;
	QSETI(G->self, fld::enemy, 827048, G->cu_activator);
	// cu_old_thrash1();
	qc::cu_old_thrash1();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_oldone.qc:384
void cu_shub_pain (int, float cu_damage)
{
	QCPP_ENTERF(24478, 3);
	// if (self.deadflag) return;
	if (E(G->self)->deadflag != 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (cu_damage >= 10000)
	if (cu_damage >= 10000.0f)
	{
		// cu_shub_use();
		qc::cu_shub_use();
	}
	// if (self.health > 0)
	if (E(G->self)->health > 0.0f)
	{
		// self.health = 49999; // stay dead
		QSETF(G->self, fld::health, 827062, 49999.0f);
	}
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED monster_oldone (1 0 0) (-128 -128 -24) (128 128 256) NO_EXIT
shubby

explodes in gibs on death. can be killed by traditional telefrag or in several new ways:
- being triggered "strength" times
- being damaged for more than 10000 hp "strength" times
both of the above cause one thrashy roary anim that flickers the lights and causes a screenshake.

death will trigger the finale cutscene, unless NO_EXIT is checked, in which case Shub will just die like any other monster.

Keyvalues:
"strength" number of hits to take before exploding, defaults to 3
"map" level to exit to, defaults to the start map
"message" intermission text to show
*/
// copper/cu_m_oldone.qc:433
void cu_monster_oldone ()
{
	QCPP_ENTERF(24479, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_precache_model2_safe ("progs/oldone.mdl");
	qc::cu_precache_model2_safe(QSTR(62020, "progs/oldone.mdl"));
	// cu_precache_sound2_safe ("boss2/death.wav");
	qc::cu_precache_sound2_safe(QSTR(62008, "boss2/death.wav"));
	// cu_precache_sound2_safe ("boss2/idle.wav");
	qc::cu_precache_sound2_safe(QSTR(62021, "boss2/idle.wav"));
	// cu_precache_sound2_safe ("boss2/sight.wav");
	qc::cu_precache_sound2_safe(QSTR(53662, "boss2/sight.wav"));
	// cu_precache_sound2_safe ("boss2/pop2.wav");
	qc::cu_precache_sound2_safe(QSTR(62010, "boss2/pop2.wav"));
	// cu_precache_sound_safe ("misc/null.wav");
	qc::cu_precache_sound_safe(QSTR(54326, "misc/null.wav"));
	// self.solid = cu_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 827086, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.cu_type = "boss";
	QSETI(G->self, fld::cu_type, 827088, QSTR(61606, "boss"));
	// setmodel (self, "progs/oldone.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(62020, "progs/oldone.mdl"));
	// setsize (self, '-128 -128 -24', '128 128 256');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-128.0f, -128.0f, -24.0f), glm::vec3(128.0f, 128.0f, 256.0f));
	// if (!self.cu_strength)
	if (!QI(E(G->self)->cu_strength))
	{
		// self.cu_strength = 3;
		QSETF(G->self, fld::cu_strength, 827099, 3.0f);
	}
	// if (!self.map)
	if (QCPP_SNOT(E(G->self)->map))
	{
		// self.map = "start";
		QSETI(G->self, fld::map, 827104, QSTR(54065, "start"));
	}
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ(E(G->self)->deathtype, G->cu_string_null))
	{
		// self.deathtype = "became one with Shub-Niggurath";
		QSETI(G->self, fld::deathtype, 827109, QSTR(76139, "became one with Shub-Niggurath"));
	}
	// self.health = 49999;  // kill by telefrag
	QSETF(G->self, fld::health, 827111, 49999.0f);
	// self.think = cu_old_idle1;
	QSETI(G->self, fld::think, 827113, G->cu_old_idle1);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 827116, G->time + 0.100000001f);
	// self.takedamage = cu_DAMAGE_YES;
	QSETF(G->self, fld::takedamage, 827118, G->TRUE_);
	// self.cu_th_pain = cu_shub_pain;
	QSETI(G->self, fld::cu_th_pain, 827120, G->cu_shub_pain);
	// self.cu_th_die = cu_shub_die;
	QSETI(G->self, fld::cu_th_die, 827122, G->cu_shub_die);
	// self.use = cu_shub_use;
	QSETI(G->self, fld::use, 827124, G->cu_shub_use);
	// if (self.message != cu_string_null)
	if (QI(QCPP_SNE(E(G->self)->message, G->cu_string_null)))
	{
		// self.noise4 = self.message;
		QSETI(G->self, fld::noise4, 827130, E(G->self)->message);
		// self.message = cu_string_null;
		QSETI(G->self, fld::message, 827132, G->cu_string_null);
		// else
		// self.noise4 = "Congratulations, and well done! You have\nbeaten the hideous Shub-Niggurath and\nher hundreds of ugly changelings and\nmonsters. You have proven 
	}
	else
	{
		QSETI(G->self, fld::noise4, 827135, QSTR(76140, "Congratulations, and well done! You have\nbeaten the hideous ..."));
		// total_monsters = total_monsters + 1;
	}
	G->total_monsters = G->total_monsters + 1.0f;
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_old_idle1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle1 ();
	QCPP_DONEG();
}
void cu_old_idle2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle2 ();
	QCPP_DONEG();
}
void cu_old_idle3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle3 ();
	QCPP_DONEG();
}
void cu_old_idle4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle4 ();
	QCPP_DONEG();
}
void cu_old_idle5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle5 ();
	QCPP_DONEG();
}
void cu_old_idle6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle6 ();
	QCPP_DONEG();
}
void cu_old_idle7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle7 ();
	QCPP_DONEG();
}
void cu_old_idle8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle8 ();
	QCPP_DONEG();
}
void cu_old_idle9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle9 ();
	QCPP_DONEG();
}
void cu_old_idle10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle10 ();
	QCPP_DONEG();
}
void cu_old_idle11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle11 ();
	QCPP_DONEG();
}
void cu_old_idle12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle12 ();
	QCPP_DONEG();
}
void cu_old_idle13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle13 ();
	QCPP_DONEG();
}
void cu_old_idle14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle14 ();
	QCPP_DONEG();
}
void cu_old_idle15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle15 ();
	QCPP_DONEG();
}
void cu_old_idle16 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle16 ();
	QCPP_DONEG();
}
void cu_old_idle17 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle17 ();
	QCPP_DONEG();
}
void cu_old_idle18 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle18 ();
	QCPP_DONEG();
}
void cu_old_idle19 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle19 ();
	QCPP_DONEG();
}
void cu_old_idle20 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle20 ();
	QCPP_DONEG();
}
void cu_old_idle21 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle21 ();
	QCPP_DONEG();
}
void cu_old_idle22 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle22 ();
	QCPP_DONEG();
}
void cu_old_idle23 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle23 ();
	QCPP_DONEG();
}
void cu_old_idle24 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle24 ();
	QCPP_DONEG();
}
void cu_old_idle25 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle25 ();
	QCPP_DONEG();
}
void cu_old_idle26 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle26 ();
	QCPP_DONEG();
}
void cu_old_idle27 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle27 ();
	QCPP_DONEG();
}
void cu_old_idle28 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle28 ();
	QCPP_DONEG();
}
void cu_old_idle29 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle29 ();
	QCPP_DONEG();
}
void cu_old_idle30 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle30 ();
	QCPP_DONEG();
}
void cu_old_idle31 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle31 ();
	QCPP_DONEG();
}
void cu_old_idle32 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle32 ();
	QCPP_DONEG();
}
void cu_old_idle33 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle33 ();
	QCPP_DONEG();
}
void cu_old_idle34 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle34 ();
	QCPP_DONEG();
}
void cu_old_idle35 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle35 ();
	QCPP_DONEG();
}
void cu_old_idle36 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle36 ();
	QCPP_DONEG();
}
void cu_old_idle37 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle37 ();
	QCPP_DONEG();
}
void cu_old_idle38 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle38 ();
	QCPP_DONEG();
}
void cu_old_idle39 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle39 ();
	QCPP_DONEG();
}
void cu_old_idle40 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle40 ();
	QCPP_DONEG();
}
void cu_old_idle41 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle41 ();
	QCPP_DONEG();
}
void cu_old_idle42 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle42 ();
	QCPP_DONEG();
}
void cu_old_idle43 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle43 ();
	QCPP_DONEG();
}
void cu_old_idle44 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle44 ();
	QCPP_DONEG();
}
void cu_old_idle45 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle45 ();
	QCPP_DONEG();
}
void cu_old_idle46 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_idle46 ();
	QCPP_DONEG();
}
void cu_old_thrash1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_thrash1 ();
	QCPP_DONEG();
}
void cu_old_thrash2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_thrash2 ();
	QCPP_DONEG();
}
void cu_old_thrash3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_thrash3 ();
	QCPP_DONEG();
}
void cu_old_thrash4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_thrash4 ();
	QCPP_DONEG();
}
void cu_old_thrash5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_thrash5 ();
	QCPP_DONEG();
}
void cu_old_thrash6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_thrash6 ();
	QCPP_DONEG();
}
void cu_old_thrash7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_thrash7 ();
	QCPP_DONEG();
}
void cu_old_thrash8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_thrash8 ();
	QCPP_DONEG();
}
void cu_old_thrash9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_thrash9 ();
	QCPP_DONEG();
}
void cu_old_thrash10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_thrash10 ();
	QCPP_DONEG();
}
void cu_old_thrash11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_thrash11 ();
	QCPP_DONEG();
}
void cu_old_thrash12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_thrash12 ();
	QCPP_DONEG();
}
void cu_old_thrash13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_thrash13 ();
	QCPP_DONEG();
}
void cu_old_thrash14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_thrash14 ();
	QCPP_DONEG();
}
void cu_old_thrash15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_thrash15 ();
	QCPP_DONEG();
}
void cu_old_thrash16 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_thrash16 ();
	QCPP_DONEG();
}
void cu_old_thrash17 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_thrash17 ();
	QCPP_DONEG();
}
void cu_old_thrash18 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_thrash18 ();
	QCPP_DONEG();
}
void cu_old_thrash19 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_thrash19 ();
	QCPP_DONEG();
}
void cu_old_thrash20 ()
{
	float *const qg = qcvm->globals;
	qc::cu_old_thrash20 ();
	QCPP_DONEG();
}
void cu_shub_set_viewpoints ()
{
	float *const qg = qcvm->globals;
	qc::cu_shub_set_viewpoints ();
	QCPP_DONEG();
}
void cu_shub_dudecycle ()
{
	float *const qg = qcvm->globals;
	qc::cu_shub_dudecycle ();
	QCPP_DONEG();
}
void cu_shub_finale_1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shub_finale_1 ();
	QCPP_DONEG();
}
void cu_shub_finale_2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shub_finale_2 ();
	QCPP_DONEG();
}
void cu_shub_finale_3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shub_finale_3 ();
	QCPP_DONEG();
}
void cu_shub_finale_4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shub_finale_4 ();
	QCPP_DONEG();
}
void cu_shub_axefinale_1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shub_axefinale_1 ();
	QCPP_DONEG();
}
void cu_shub_gibnearby ()
{
	float *const qg = qcvm->globals;
	qc::cu_shub_gibnearby ();
	QCPP_DONEG();
}
void cu_shub_die ()
{
	float *const qg = qcvm->globals;
	qc::cu_shub_die ();
	QCPP_DONEG();
}
void cu_shub_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_shub_use ();
	QCPP_DONEG();
}
void cu_shub_pain ()
{
	float *const qg = qcvm->globals;
	qc::cu_shub_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_monster_oldone ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_oldone ();
	QCPP_DONEG();
}
} // namespace qct
