// cu_m_oldone.cpp -- the game code of QuakeC's copper/cu_m_oldone.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu_m_oldone.h"
#include "decls/copper_cu.h"
#include "decls/copper_cu_t.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_m_oldone.h"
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
constexpr int angles_y = 20;
constexpr int model = 29;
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
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_old_idle1 = 24402;
constexpr int cu_old_idle2 = 24403;
constexpr int cu_old_idle3 = 24404;
constexpr int cu_old_idle4 = 24405;
constexpr int cu_old_idle5 = 24406;
constexpr int cu_old_idle6 = 24407;
constexpr int cu_old_idle7 = 24408;
constexpr int cu_old_idle8 = 24409;
constexpr int cu_old_idle9 = 24410;
constexpr int cu_old_idle10 = 24411;
constexpr int cu_old_idle11 = 24412;
constexpr int cu_old_idle12 = 24413;
constexpr int cu_old_idle13 = 24414;
constexpr int cu_old_idle14 = 24415;
constexpr int cu_old_idle15 = 24416;
constexpr int cu_old_idle16 = 24417;
constexpr int cu_old_idle17 = 24418;
constexpr int cu_old_idle18 = 24419;
constexpr int cu_old_idle19 = 24420;
constexpr int cu_old_idle20 = 24421;
constexpr int cu_old_idle21 = 24422;
constexpr int cu_old_idle22 = 24423;
constexpr int cu_old_idle23 = 24424;
constexpr int cu_old_idle24 = 24425;
constexpr int cu_old_idle25 = 24426;
constexpr int cu_old_idle26 = 24427;
constexpr int cu_old_idle27 = 24428;
constexpr int cu_old_idle28 = 24429;
constexpr int cu_old_idle29 = 24430;
constexpr int cu_old_idle30 = 24431;
constexpr int cu_old_idle31 = 24432;
constexpr int cu_old_idle32 = 24433;
constexpr int cu_old_idle33 = 24434;
constexpr int cu_old_idle34 = 24435;
constexpr int cu_old_idle35 = 24436;
constexpr int cu_old_idle36 = 24437;
constexpr int cu_old_idle37 = 24438;
constexpr int cu_old_idle38 = 24439;
constexpr int cu_old_idle39 = 24440;
constexpr int cu_old_idle40 = 24441;
constexpr int cu_old_idle41 = 24442;
constexpr int cu_old_idle42 = 24443;
constexpr int cu_old_idle43 = 24444;
constexpr int cu_old_idle44 = 24445;
constexpr int cu_old_idle45 = 24446;
constexpr int cu_old_idle46 = 24447;
constexpr int cu_old_thrash1 = 24448;
constexpr int cu_old_thrash2 = 24449;
constexpr int cu_old_thrash3 = 24450;
constexpr int cu_old_thrash4 = 24451;
constexpr int cu_old_thrash5 = 24452;
constexpr int cu_old_thrash6 = 24453;
constexpr int cu_old_thrash7 = 24454;
constexpr int cu_old_thrash8 = 24455;
constexpr int cu_old_thrash9 = 24456;
constexpr int cu_old_thrash10 = 24457;
constexpr int cu_old_thrash11 = 24458;
constexpr int cu_old_thrash12 = 24459;
constexpr int cu_old_thrash13 = 24460;
constexpr int cu_old_thrash14 = 24461;
constexpr int cu_old_thrash15 = 24462;
constexpr int cu_old_thrash16 = 24463;
constexpr int cu_old_thrash17 = 24464;
constexpr int cu_old_thrash18 = 24465;
constexpr int cu_old_thrash19 = 24466;
constexpr int cu_old_thrash20 = 24467;
constexpr int cu_shub_set_viewpoints = 24468;
constexpr int cu_shub_dudecycle = 24469;
constexpr int cu_shub_finale_1 = 24470;
constexpr int cu_shub_finale_2 = 24471;
constexpr int cu_shub_finale_3 = 24472;
constexpr int cu_shub_finale_4 = 24473;
constexpr int cu_shub_axefinale_1 = 24474;
constexpr int cu_shub_gibnearby = 24475;
constexpr int cu_shub_die = 24476;
constexpr int cu_shub_use = 24477;
constexpr int cu_shub_pain = 24478;
constexpr int cu_monster_oldone = 24479;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// copper/cu_m_oldone.qc:28
void cu_old_idle1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle1, 2);
	// void() cu_old_idle1 =[ $old1,  cu_old_idle2 ] {}
	QCPP_STATE(0.0f, G->cu_old_idle2);
}

// copper/cu_m_oldone.qc:29
void cu_old_idle2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle2, 2);
	// void() cu_old_idle2 =[ $old2,  cu_old_idle3 ] {}
	QCPP_STATE(1.0f, G->cu_old_idle3);
}

// copper/cu_m_oldone.qc:30
void cu_old_idle3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle3, 2);
	// void() cu_old_idle3 =[ $old3,  cu_old_idle4 ] {}
	QCPP_STATE(2.0f, G->cu_old_idle4);
}

// copper/cu_m_oldone.qc:31
void cu_old_idle4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle4, 2);
	// void() cu_old_idle4 =[ $old4,  cu_old_idle5 ] {}
	QCPP_STATE(3.0f, G->cu_old_idle5);
}

// copper/cu_m_oldone.qc:32
void cu_old_idle5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle5, 2);
	// void() cu_old_idle5 =[ $old5,  cu_old_idle6 ] {}
	QCPP_STATE(4.0f, G->cu_old_idle6);
}

// copper/cu_m_oldone.qc:33
void cu_old_idle6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle6, 2);
	// void() cu_old_idle6 =[ $old6,  cu_old_idle7 ] {}
	QCPP_STATE(5.0f, G->cu_old_idle7);
}

// copper/cu_m_oldone.qc:34
void cu_old_idle7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle7, 2);
	// void() cu_old_idle7 =[ $old7,  cu_old_idle8 ] {}
	QCPP_STATE(6.0f, G->cu_old_idle8);
}

// copper/cu_m_oldone.qc:35
void cu_old_idle8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle8, 2);
	// void() cu_old_idle8 =[ $old8,  cu_old_idle9 ] {}
	QCPP_STATE(7.0f, G->cu_old_idle9);
}

// copper/cu_m_oldone.qc:36
void cu_old_idle9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle9, 2);
	// void() cu_old_idle9 =[ $old9,  cu_old_idle10 ] {}
	QCPP_STATE(8.0f, G->cu_old_idle10);
}

// copper/cu_m_oldone.qc:37
void cu_old_idle10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle10, 2);
	// void() cu_old_idle10 =[ $old10, cu_old_idle11 ] {}
	QCPP_STATE(9.0f, G->cu_old_idle11);
}

// copper/cu_m_oldone.qc:38
void cu_old_idle11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle11, 2);
	// void() cu_old_idle11 =[ $old11, cu_old_idle12 ] {}
	QCPP_STATE(10.0f, G->cu_old_idle12);
}

// copper/cu_m_oldone.qc:39
void cu_old_idle12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle12, 2);
	// void() cu_old_idle12 =[ $old12, cu_old_idle13 ] {}
	QCPP_STATE(11.0f, G->cu_old_idle13);
}

// copper/cu_m_oldone.qc:40
void cu_old_idle13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle13, 2);
	// void() cu_old_idle13 =[ $old13, cu_old_idle14 ] {}
	QCPP_STATE(12.0f, G->cu_old_idle14);
}

// copper/cu_m_oldone.qc:41
void cu_old_idle14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle14, 2);
	// void() cu_old_idle14 =[ $old14, cu_old_idle15 ] {}
	QCPP_STATE(13.0f, G->cu_old_idle15);
}

// copper/cu_m_oldone.qc:42
void cu_old_idle15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle15, 2);
	// void() cu_old_idle15 =[ $old15, cu_old_idle16 ] {}
	QCPP_STATE(14.0f, G->cu_old_idle16);
}

// copper/cu_m_oldone.qc:43
void cu_old_idle16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle16, 2);
	// void() cu_old_idle16 =[ $old16, cu_old_idle17 ] {}
	QCPP_STATE(15.0f, G->cu_old_idle17);
}

// copper/cu_m_oldone.qc:44
void cu_old_idle17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle17, 2);
	// void() cu_old_idle17 =[ $old17, cu_old_idle18 ] {}
	QCPP_STATE(16.0f, G->cu_old_idle18);
}

// copper/cu_m_oldone.qc:45
void cu_old_idle18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle18, 2);
	// void() cu_old_idle18 =[ $old18, cu_old_idle19 ] {}
	QCPP_STATE(17.0f, G->cu_old_idle19);
}

// copper/cu_m_oldone.qc:46
void cu_old_idle19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle19, 2);
	// void() cu_old_idle19 =[ $old19, cu_old_idle20 ] {}
	QCPP_STATE(18.0f, G->cu_old_idle20);
}

// copper/cu_m_oldone.qc:47
void cu_old_idle20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle20, 2);
	// void() cu_old_idle20 =[ $old20, cu_old_idle21 ] {}
	QCPP_STATE(19.0f, G->cu_old_idle21);
}

// copper/cu_m_oldone.qc:48
void cu_old_idle21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle21, 2);
	// void() cu_old_idle21 =[ $old21, cu_old_idle22 ] {}
	QCPP_STATE(20.0f, G->cu_old_idle22);
}

// copper/cu_m_oldone.qc:49
void cu_old_idle22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle22, 2);
	// void() cu_old_idle22 =[ $old22, cu_old_idle23 ] {}
	QCPP_STATE(21.0f, G->cu_old_idle23);
}

// copper/cu_m_oldone.qc:50
void cu_old_idle23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle23, 2);
	// void() cu_old_idle23 =[ $old23, cu_old_idle24 ] {}
	QCPP_STATE(22.0f, G->cu_old_idle24);
}

// copper/cu_m_oldone.qc:51
void cu_old_idle24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle24, 2);
	// void() cu_old_idle24 =[ $old24, cu_old_idle25 ] {}
	QCPP_STATE(23.0f, G->cu_old_idle25);
}

// copper/cu_m_oldone.qc:52
void cu_old_idle25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle25, 2);
	// void() cu_old_idle25 =[ $old25, cu_old_idle26 ] {}
	QCPP_STATE(24.0f, G->cu_old_idle26);
}

// copper/cu_m_oldone.qc:53
void cu_old_idle26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle26, 2);
	// void() cu_old_idle26 =[ $old26, cu_old_idle27 ] {}
	QCPP_STATE(25.0f, G->cu_old_idle27);
}

// copper/cu_m_oldone.qc:54
void cu_old_idle27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle27, 2);
	// void() cu_old_idle27 =[ $old27, cu_old_idle28 ] {}
	QCPP_STATE(26.0f, G->cu_old_idle28);
}

// copper/cu_m_oldone.qc:55
void cu_old_idle28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle28, 2);
	// void() cu_old_idle28 =[ $old28, cu_old_idle29 ] {}
	QCPP_STATE(27.0f, G->cu_old_idle29);
}

// copper/cu_m_oldone.qc:56
void cu_old_idle29 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle29, 2);
	// void() cu_old_idle29 =[ $old29, cu_old_idle30 ] {}
	QCPP_STATE(28.0f, G->cu_old_idle30);
}

// copper/cu_m_oldone.qc:57
void cu_old_idle30 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle30, 2);
	// void() cu_old_idle30 =[ $old30, cu_old_idle31 ] {}
	QCPP_STATE(29.0f, G->cu_old_idle31);
}

// copper/cu_m_oldone.qc:58
void cu_old_idle31 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle31, 2);
	// void() cu_old_idle31 =[ $old31, cu_old_idle32 ] {}
	QCPP_STATE(30.0f, G->cu_old_idle32);
}

// copper/cu_m_oldone.qc:59
void cu_old_idle32 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle32, 2);
	// void() cu_old_idle32 =[ $old32, cu_old_idle33 ] {}
	QCPP_STATE(31.0f, G->cu_old_idle33);
}

// copper/cu_m_oldone.qc:60
void cu_old_idle33 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle33, 2);
	// void() cu_old_idle33 =[ $old33, cu_old_idle34 ] {}
	QCPP_STATE(32.0f, G->cu_old_idle34);
}

// copper/cu_m_oldone.qc:61
void cu_old_idle34 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle34, 2);
	// void() cu_old_idle34 =[ $old34, cu_old_idle35 ] {}
	QCPP_STATE(33.0f, G->cu_old_idle35);
}

// copper/cu_m_oldone.qc:62
void cu_old_idle35 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle35, 2);
	// void() cu_old_idle35 =[ $old35, cu_old_idle36 ] {}
	QCPP_STATE(34.0f, G->cu_old_idle36);
}

// copper/cu_m_oldone.qc:63
void cu_old_idle36 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle36, 2);
	// void() cu_old_idle36 =[ $old36, cu_old_idle37 ] {}
	QCPP_STATE(35.0f, G->cu_old_idle37);
}

// copper/cu_m_oldone.qc:64
void cu_old_idle37 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle37, 2);
	// void() cu_old_idle37 =[ $old37, cu_old_idle38 ] {}
	QCPP_STATE(36.0f, G->cu_old_idle38);
}

// copper/cu_m_oldone.qc:65
void cu_old_idle38 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle38, 2);
	// void() cu_old_idle38 =[ $old38, cu_old_idle39 ] {}
	QCPP_STATE(37.0f, G->cu_old_idle39);
}

// copper/cu_m_oldone.qc:66
void cu_old_idle39 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle39, 2);
	// void() cu_old_idle39 =[ $old39, cu_old_idle40 ] {}
	QCPP_STATE(38.0f, G->cu_old_idle40);
}

// copper/cu_m_oldone.qc:67
void cu_old_idle40 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle40, 2);
	// void() cu_old_idle40 =[ $old40, cu_old_idle41 ] {}
	QCPP_STATE(39.0f, G->cu_old_idle41);
}

// copper/cu_m_oldone.qc:68
void cu_old_idle41 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle41, 2);
	// void() cu_old_idle41 =[ $old41, cu_old_idle42 ] {}
	QCPP_STATE(40.0f, G->cu_old_idle42);
}

// copper/cu_m_oldone.qc:69
void cu_old_idle42 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle42, 2);
	// void() cu_old_idle42 =[ $old42, cu_old_idle43 ] {}
	QCPP_STATE(41.0f, G->cu_old_idle43);
}

// copper/cu_m_oldone.qc:70
void cu_old_idle43 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle43, 2);
	// void() cu_old_idle43 =[ $old43, cu_old_idle44 ] {}
	QCPP_STATE(42.0f, G->cu_old_idle44);
}

// copper/cu_m_oldone.qc:71
void cu_old_idle44 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle44, 2);
	// void() cu_old_idle44 =[ $old44, cu_old_idle45 ] {}
	QCPP_STATE(43.0f, G->cu_old_idle45);
}

// copper/cu_m_oldone.qc:72
void cu_old_idle45 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle45, 2);
	// void() cu_old_idle45 =[ $old45, cu_old_idle46 ] {}
	QCPP_STATE(44.0f, G->cu_old_idle46);
}

// copper/cu_m_oldone.qc:73
void cu_old_idle46 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_idle46, 2);
	// void() cu_old_idle46 =[ $old46, cu_old_idle1 ] {}
	QCPP_STATE(45.0f, G->cu_old_idle1);
}

// copper/cu_m_oldone.qc:75
void cu_old_thrash1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_thrash1, 4);
	// void() cu_old_thrash1 =[ $shake1,  cu_old_thrash2 ] {lightstyle(0, "m");
	QCPP_STATE(46.0f, G->cu_old_thrash2);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55419, "m");
	QCPP_BUILTIN(826617, 2, 31); // lightstyle
	// sound (self, cu_CHAN_VOICE, "boss2/death.wav", 1, cu_ATTN_NONE);
	I(OFS_PARM0) = G->self.ofs ();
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
}

// copper/cu_m_oldone.qc:80
void cu_old_thrash2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_thrash2, 4);
	// void() cu_old_thrash2 =[ $shake2,  cu_old_thrash3 ] {lightstyle(0, "k");}
	QCPP_STATE(47.0f, G->cu_old_thrash3);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55417, "k");
	QCPP_BUILTIN(826633, 2, 31); // lightstyle
}

// copper/cu_m_oldone.qc:81
void cu_old_thrash3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_thrash3, 4);
	// void() cu_old_thrash3 =[ $shake3,  cu_old_thrash4 ] {lightstyle(0, "j");}
	QCPP_STATE(48.0f, G->cu_old_thrash4);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55416, "j");
	QCPP_BUILTIN(826638, 2, 31); // lightstyle
}

// copper/cu_m_oldone.qc:82
void cu_old_thrash4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_thrash4, 4);
	// void() cu_old_thrash4 =[ $shake4,  cu_old_thrash5 ] {lightstyle(0, "h");}
	QCPP_STATE(49.0f, G->cu_old_thrash5);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55414, "h");
	QCPP_BUILTIN(826643, 2, 31); // lightstyle
}

// copper/cu_m_oldone.qc:83
void cu_old_thrash5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_thrash5, 4);
	// void() cu_old_thrash5 =[ $shake5,  cu_old_thrash6 ] {lightstyle(0, "g");}
	QCPP_STATE(50.0f, G->cu_old_thrash6);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55413, "g");
	QCPP_BUILTIN(826648, 2, 31); // lightstyle
}

// copper/cu_m_oldone.qc:84
void cu_old_thrash6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_thrash6, 4);
	// void() cu_old_thrash6 =[ $shake6,  cu_old_thrash7 ] {lightstyle(0, "e");}
	QCPP_STATE(51.0f, G->cu_old_thrash7);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55411, "e");
	QCPP_BUILTIN(826653, 2, 31); // lightstyle
}

// copper/cu_m_oldone.qc:85
void cu_old_thrash7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_thrash7, 4);
	// void() cu_old_thrash7 =[ $shake7,  cu_old_thrash8 ] {lightstyle(0, "c");}
	QCPP_STATE(52.0f, G->cu_old_thrash8);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55409, "c");
	QCPP_BUILTIN(826658, 2, 31); // lightstyle
}

// copper/cu_m_oldone.qc:86
void cu_old_thrash8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_thrash8, 4);
	// void() cu_old_thrash8 =[ $shake8,  cu_old_thrash9 ] {lightstyle(0, "a");}
	QCPP_STATE(53.0f, G->cu_old_thrash9);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55407, "a");
	QCPP_BUILTIN(826663, 2, 31); // lightstyle
}

// copper/cu_m_oldone.qc:87
void cu_old_thrash9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_thrash9, 4);
	// void() cu_old_thrash9 =[ $shake9,  cu_old_thrash10 ] {lightstyle(0, "b");}
	QCPP_STATE(54.0f, G->cu_old_thrash10);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55408, "b");
	QCPP_BUILTIN(826668, 2, 31); // lightstyle
}

// copper/cu_m_oldone.qc:88
void cu_old_thrash10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_thrash10, 4);
	// void() cu_old_thrash10 =[ $shake10, cu_old_thrash11 ] {lightstyle(0, "e");}
	QCPP_STATE(55.0f, G->cu_old_thrash11);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55411, "e");
	QCPP_BUILTIN(826673, 2, 31); // lightstyle
}

// copper/cu_m_oldone.qc:89
void cu_old_thrash11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_thrash11, 4);
	// void() cu_old_thrash11 =[ $shake11, cu_old_thrash12 ] {lightstyle(0, "f");}
	QCPP_STATE(56.0f, G->cu_old_thrash12);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55412, "f");
	QCPP_BUILTIN(826678, 2, 31); // lightstyle
}

// copper/cu_m_oldone.qc:90
void cu_old_thrash12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_thrash12, 4);
	// void() cu_old_thrash12 =[ $shake12, cu_old_thrash13 ] {lightstyle(0, "g");}
	QCPP_STATE(57.0f, G->cu_old_thrash13);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55413, "g");
	QCPP_BUILTIN(826683, 2, 31); // lightstyle
}

// copper/cu_m_oldone.qc:91
void cu_old_thrash13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_thrash13, 4);
	// void() cu_old_thrash13 =[ $shake13, cu_old_thrash14 ] {lightstyle(0, "i");}
	QCPP_STATE(58.0f, G->cu_old_thrash14);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55415, "i");
	QCPP_BUILTIN(826688, 2, 31); // lightstyle
}

// copper/cu_m_oldone.qc:92
void cu_old_thrash14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_thrash14, 4);
	// void() cu_old_thrash14 =[ $shake14, cu_old_thrash15 ] {lightstyle(0, "j");}
	QCPP_STATE(59.0f, G->cu_old_thrash15);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55416, "j");
	QCPP_BUILTIN(826693, 2, 31); // lightstyle
}

// copper/cu_m_oldone.qc:93
void cu_old_thrash15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_thrash15, 4);
	// void() cu_old_thrash15 =[ $shake15, cu_old_thrash16 ] {lightstyle(0, "h");}
	QCPP_STATE(60.0f, G->cu_old_thrash16);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55414, "h");
	QCPP_BUILTIN(826698, 2, 31); // lightstyle
}

// copper/cu_m_oldone.qc:94
void cu_old_thrash16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_thrash16, 4);
	// void() cu_old_thrash16 =[ $shake16, cu_old_thrash17 ] {lightstyle(0, "e");}
	QCPP_STATE(61.0f, G->cu_old_thrash17);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55411, "e");
	QCPP_BUILTIN(826703, 2, 31); // lightstyle
}

// copper/cu_m_oldone.qc:95
void cu_old_thrash17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_thrash17, 4);
	// void() cu_old_thrash17 =[ $shake17, cu_old_thrash18 ] {lightstyle(0, "g");}
	QCPP_STATE(62.0f, G->cu_old_thrash18);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55413, "g");
	QCPP_BUILTIN(826708, 2, 31); // lightstyle
}

// copper/cu_m_oldone.qc:96
void cu_old_thrash18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_thrash18, 4);
	const Ent self = game::self ();
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float t0;
	// void() cu_old_thrash18 =[ $shake18, cu_old_thrash19 ] {lightstyle(0, "j");
	QCPP_STATE(63.0f, G->cu_old_thrash19);
	QBUILTIN(qb::lightstyle, 0.0f, QSTR(55416, "j"));
	// sound (self, cu_CHAN_VOICE, "misc/null.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(54326, "misc/null.wav"), 1.0f, G->TRUE_);
	// if (!(self.spawnflags & 1) && self.health <= 0)
	t0 = !(float)((int)self->spawnflags & (int)1.0f);
	if (QI(t0))
	{
		t1 = self->health <= 0.0f;
	}
	if (t0 && t1)
	{
		// if (self.cu_strength > 0)
		if (self->cu_strength > 0.0f)
		{
			// self.cu_strength -= 1;
			self.set (&qfields::cu_strength, self->cu_strength - 1.0f);
			// self.think = cu_old_thrash1;
			self.set (&qfields::think, G->cu_old_thrash1);
		}
		// return;
		return;
	}
	// if (self.cu_strength > 0)
	if (self->cu_strength > 0.0f)
	{
		// lightstyle(0, "m");
		QBUILTIN(qb::lightstyle, 0.0f, QSTR(55419, "m"));
		// self.think = cu_old_idle1;
		self.set (&qfields::think, G->cu_old_idle1);
		// return;
		return;
	}
	// }
}

// copper/cu_m_oldone.qc:118
void cu_old_thrash19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_thrash19, 4);
	// void() cu_old_thrash19 =[ $shake19, cu_old_thrash20 ] {lightstyle(0, "k");}
	QCPP_STATE(64.0f, G->cu_old_thrash20);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55417, "k");
	QCPP_BUILTIN(826751, 2, 31); // lightstyle
}

// copper/cu_m_oldone.qc:119
void cu_old_thrash20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_old_thrash20, 4);
	// void() cu_old_thrash20 =[ $shake20, cu_shub_finale_4 ] {lightstyle(0, "m");}
	QCPP_STATE(65.0f, G->cu_shub_finale_4);
	F(OFS_PARM0) = 0.0f;
	I(OFS_PARM1) = QSTR(55419, "m");
	QCPP_BUILTIN(826756, 2, 31); // lightstyle
}

// copper/cu_m_oldone.qc:126
void cu_shub_set_viewpoints ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shub_set_viewpoints, 6);
	const Ent self = game::self ();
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
	self.set (&qfields::cu_buddy, Ent (cu_pos));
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
	qc::WriteString(G->VR_ATT_DAGGER_, G->cu_string_null.id ());
	// cu_move_players_to_intermission();
	qc::cu_move_players_to_intermission();
	// }
}

// copper/cu_m_oldone.qc:149
void cu_shub_dudecycle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shub_dudecycle, 6);
	const Ent self = game::self ();
	// self.frame += 1;
	self.set (&qfields::frame, self->frame + 1.0f);
	// if (cu_skill > 2)
	if (G->cu_skill > 2.0f)
	{
		// if (self.frame > 28) self.frame = 17;
		if (self->frame > 28.0f)
		{
			self.set (&qfields::frame, 17.0f);
		}
		// else
		// if (self.frame > 16) self.frame = 12;
	}
	else if (self->frame > 16.0f)
	{
		self.set (&qfields::frame, 12.0f);
	}
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// }
}

// copper/cu_m_oldone.qc:163
void cu_shub_finale_1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shub_finale_1, 1);
	int cu_timer;
	// cu_shub_set_viewpoints();
	qc::cu_shub_set_viewpoints();
	// cu_timer = spawn();
	cu_timer = QBUILTINI(qb::spawn);
	// cu_timer.nextthink = time + 1;
	Ent (cu_timer).set (&qfields::nextthink, G->time + 1.0f);
	// cu_timer.think = cu_shub_finale_2;
	Ent (cu_timer).set (&qfields::think, G->cu_shub_finale_2);
	// cu_timer.enemy = self;
	Ent (cu_timer).set (&qfields::enemy, G->self);
	// }
}

// copper/cu_m_oldone.qc:176
void cu_shub_finale_2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shub_finale_2, 2);
	const Ent self = game::self ();
	glm::vec3 cu_o;
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// cu_o = self.origin + 100 * v_forward;
	cu_o = self->origin + (100.0f * G->v_forward);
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
	qc::sound(QI(self->enemy.bits ()), G->VR_ATT_DAGGER_, QSTR(56854, "misc/r_tele1.wav"), 1.0f, G->TRUE_);
	// self.nextthink = time + 2;
	self.set (&qfields::nextthink, G->time + 2.0f);
	// self.think = cu_shub_finale_3;
	self.set (&qfields::think, G->cu_shub_finale_3);
	// }
}

// copper/cu_m_oldone.qc:196
void cu_shub_finale_3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shub_finale_3, 7);
	const Ent self = game::self ();
	// self.enemy.cu_strength = 2;
	Ent (self->enemy).set (&qfields::cu_strength, 2.0f);
	// self.enemy.think = cu_old_thrash1;
	Ent (self->enemy).set (&qfields::think, G->cu_old_thrash1);
	// }
}

// copper/cu_m_oldone.qc:203
void cu_shub_finale_4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shub_finale_4, 6);
	float x, y, z, cu_r, t3;
	int cu_n;
	glm::vec3 cu_org;
	// sound (self, cu_CHAN_VOICE, "boss2/pop2.wav", 1, cu_ATTN_NONE);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(62010, "boss2/pop2.wav"), 1.0f, G->cVR_OffHand);
	// cu_org = self.origin;
	cu_org = E(G->self)->origin;
	// for (z = 16; z <= 144; z += 96)
	z = 16.0f;
	for (;;)
	{
		frame.loop (2);
		if (!(z <= 144.0f)) break;
		// for (x = -64; x <= 64; x += 32)
		x = -64.0f;
		for (;;)
		{
			frame.loop (2);
			if (!(x <= 64.0f)) break;
			// for (y = -64; y <= 64; y += 32)
			y = -64.0f;
			for (;;)
			{
				frame.loop (2);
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
		Ent (cu_n).set (&qfields::angles, E(G->self)->angles);
		// setorigin (cu_n, self.origin + v_forward * 128);
		QBUILTIN(qb::setorigin, cu_n, E(G->self)->origin + (G->v_forward * 128.0f));
		// if (cu_skill > 2) // axe on nightmare because you are very badass
		if (G->cu_skill > 2.0f)
		{
			// cu_n.angles_y -= 35;
			QSETF(cu_n, fld::angles_y, 826958, E(cu_n)->angles.y - 35.0f);
			// cu_n.frame = 17 + floor(random() * 9.9);
			t3 = 17.0f + qbi::floor(qbi::random() * 9.89999962f);
			Ent (cu_n).set (&qfields::frame, t3);
			// else
			// cu_n.angles_y += 25;
		}
		else
		{
			QSETF(cu_n, fld::angles_y, 826969, E(cu_n)->angles.y + 25.0f);
			// cu_n.frame = 12 + floor(random() * 2.9);
			t3 = 12.0f + qbi::floor(qbi::random() * 2.9000001f);
			Ent (cu_n).set (&qfields::frame, t3);
			// cu_n.think = cu_shub_dudecycle;
		}
		Ent (cu_n).set (&qfields::think, G->cu_shub_dudecycle);
		// cu_n.nextthink = time + 0.1;
		Ent (cu_n).set (&qfields::nextthink, G->time + 0.100000001f);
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
		qc::WriteString(G->VR_ATT_DAGGER_, QI(E(G->self)->noise4.bits ()));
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
}

// copper/cu_m_oldone.qc:334
void cu_shub_axefinale_1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shub_axefinale_1, 1);
	// cu_shub_set_viewpoints();
	QCPP_CALL(827006, 0, qct::cu_shub_set_viewpoints);
	// cu_shub_finale_4();
	QCPP_CALL(827007, 0, qct::cu_shub_finale_4);
	// }
}

// copper/cu_m_oldone.qc:344
void cu_shub_gibnearby ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shub_gibnearby, 3);
	int cu_head;
	// cu_head = findradius(self.origin, 272);
	cu_head = QBUILTINI(qb::findradius, E(G->self)->origin, 272.0f);
	// while (cu_head)
	for (;;)
	{
		frame.loop (1);
		if (!cu_head) break;
		// if (cu_head.flags & cu_FL_MONSTER)
		if ((float)((int)E(cu_head)->flags & (int)G->FL_MONSTER_) != 0.0f)
		{
			// cu_monster_kill(cu_head);
			qc::cu_monster_kill(cu_head);
		}
		// cu_head = cu_head.chain;
		cu_head = E(cu_head)->chain.ofs ();
	}
	// }
	// cu_head = cu_findradiusplus(self.origin, 272, model, "progs/backpack.mdl");
	cu_head = qc::cu_findradiusplus(E(G->self)->origin, 272.0f, fld::model, QSTR(54033, "progs/backpack.mdl"));
	// while (cu_head)
	for (;;)
	{
		frame.loop (1);
		if (!cu_head) break;
		// remove(cu_head);
		QBUILTIN(qb::remove, cu_head);
		// cu_head = cu_head.chain;
		cu_head = E(cu_head)->chain.ofs ();
	}
	// }
	// }
}

// copper/cu_m_oldone.qc:366
void cu_shub_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shub_die, 6);
	// self.deadflag = cu_DEAD_DYING;
	game::self ().set (&qfields::deadflag, G->TRUE_);
	// if (self.spawnflags & 1)
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// cu_shub_finale_4();
		qc::cu_shub_finale_4();
		// }
		return;
	}
	// cu_shub_finale_1();
	qc::cu_shub_finale_1();
	// }
}

// copper/cu_m_oldone.qc:377
void cu_shub_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shub_use, 7);
	const Ent self = game::self ();
	// self.cu_strength -= 1;
	self.set (&qfields::cu_strength, self->cu_strength - 1.0f);
	// self.enemy = cu_activator;
	self.set (&qfields::enemy, G->cu_activator);
	// cu_old_thrash1();
	qc::cu_old_thrash1();
	// }
}

// copper/cu_m_oldone.qc:384
void cu_shub_pain (int, float cu_damage)
{
	const FnFrame frame (fnum::cu_shub_pain, 3);
	const Ent self = game::self ();
	// if (self.deadflag) return;
	if (self->deadflag != 0.0f)
	{
		return;
	}
	// if (cu_damage >= 10000)
	if (cu_damage >= 10000.0f)
	{
		// cu_shub_use();
		qc::cu_shub_use();
	}
	// if (self.health > 0)
	if (self->health > 0.0f)
	{
		// self.health = 49999; // stay dead
		self.set (&qfields::health, 49999.0f);
	}
	// }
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_oldone, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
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
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.cu_type = "boss";
	self.set (&qfields::cu_type, game::Str (QSTR(61606, "boss")));
	// setmodel (self, "progs/oldone.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(62020, "progs/oldone.mdl"));
	// setsize (self, '-128 -128 -24', '128 128 256');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-128.0f, -128.0f, -24.0f), glm::vec3(128.0f, 128.0f, 256.0f));
	// if (!self.cu_strength)
	if (!QI(self->cu_strength))
	{
		// self.cu_strength = 3;
		self.set (&qfields::cu_strength, 3.0f);
	}
	// if (!self.map)
	if (QCPP_SNOT(self->map))
	{
		// self.map = "start";
		self.set (&qfields::map, game::Str (QSTR(54065, "start")));
	}
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ(self->deathtype, G->cu_string_null))
	{
		// self.deathtype = "became one with Shub-Niggurath";
		self.set (&qfields::deathtype, game::Str (QSTR(76139, "became one with Shub-Niggurath")));
	}
	// self.health = 49999;  // kill by telefrag
	self.set (&qfields::health, 49999.0f);
	// self.think = cu_old_idle1;
	self.set (&qfields::think, G->cu_old_idle1);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.takedamage = cu_DAMAGE_YES;
	self.set (&qfields::takedamage, G->TRUE_);
	// self.cu_th_pain = cu_shub_pain;
	self.set (&qfields::cu_th_pain, G->cu_shub_pain);
	// self.cu_th_die = cu_shub_die;
	self.set (&qfields::cu_th_die, G->cu_shub_die);
	// self.use = cu_shub_use;
	self.set (&qfields::use, G->cu_shub_use);
	// if (self.message != cu_string_null)
	if (QI(QCPP_SNE(self->message, G->cu_string_null)))
	{
		// self.noise4 = self.message;
		self.set (&qfields::noise4, self->message);
		// self.message = cu_string_null;
		self.set (&qfields::message, G->cu_string_null);
		// else
		// self.noise4 = "Congratulations, and well done! You have\nbeaten the hideous Shub-Niggurath and\nher hundreds of ugly changelings and\nmonsters. You have proven 
	}
	else
	{
		self.set (&qfields::noise4, game::Str (QSTR(76140, "Congratulations, and well done! You have\nbeaten the hideous ...")));
		// total_monsters = total_monsters + 1;
	}
	G->total_monsters = G->total_monsters + 1.0f;
	// }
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
