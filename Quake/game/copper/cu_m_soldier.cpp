// cu_m_soldier.cpp -- the game code of QuakeC's copper/cu_m_soldier.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu_m_soldier.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_m_soldier.h"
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
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_army_stand1 = 23227;
constexpr int cu_army_stand2 = 23228;
constexpr int cu_army_stand3 = 23229;
constexpr int cu_army_stand4 = 23230;
constexpr int cu_army_stand5 = 23231;
constexpr int cu_army_stand6 = 23232;
constexpr int cu_army_stand7 = 23233;
constexpr int cu_army_stand8 = 23234;
constexpr int cu_army_walk1 = 23235;
constexpr int cu_army_walk2 = 23236;
constexpr int cu_army_walk3 = 23237;
constexpr int cu_army_walk4 = 23238;
constexpr int cu_army_walk5 = 23239;
constexpr int cu_army_walk6 = 23240;
constexpr int cu_army_walk7 = 23241;
constexpr int cu_army_walk8 = 23242;
constexpr int cu_army_walk9 = 23243;
constexpr int cu_army_walk10 = 23244;
constexpr int cu_army_walk11 = 23245;
constexpr int cu_army_walk12 = 23246;
constexpr int cu_army_walk13 = 23247;
constexpr int cu_army_walk14 = 23248;
constexpr int cu_army_walk15 = 23249;
constexpr int cu_army_walk16 = 23250;
constexpr int cu_army_walk17 = 23251;
constexpr int cu_army_walk18 = 23252;
constexpr int cu_army_walk19 = 23253;
constexpr int cu_army_walk20 = 23254;
constexpr int cu_army_walk21 = 23255;
constexpr int cu_army_walk22 = 23256;
constexpr int cu_army_walk23 = 23257;
constexpr int cu_army_walk24 = 23258;
constexpr int cu_army_run1 = 23259;
constexpr int cu_army_run2 = 23260;
constexpr int cu_army_run3 = 23261;
constexpr int cu_army_run4 = 23262;
constexpr int cu_army_run5 = 23263;
constexpr int cu_army_run6 = 23264;
constexpr int cu_army_run7 = 23265;
constexpr int cu_army_run8 = 23266;
constexpr int cu_army_atk1 = 23267;
constexpr int cu_army_atk2 = 23268;
constexpr int cu_army_atk3 = 23269;
constexpr int cu_army_atk4 = 23270;
constexpr int cu_army_atk5 = 23271;
constexpr int cu_army_atk6 = 23272;
constexpr int cu_army_atk7 = 23273;
constexpr int cu_army_atk8 = 23274;
constexpr int cu_army_atk9 = 23275;
constexpr int cu_army_pain1 = 23276;
constexpr int cu_army_pain2 = 23277;
constexpr int cu_army_pain3 = 23278;
constexpr int cu_army_pain4 = 23279;
constexpr int cu_army_pain5 = 23280;
constexpr int cu_army_pain6 = 23281;
constexpr int cu_army_painb1 = 23282;
constexpr int cu_army_painb2 = 23283;
constexpr int cu_army_painb3 = 23284;
constexpr int cu_army_painb4 = 23285;
constexpr int cu_army_painb5 = 23286;
constexpr int cu_army_painb6 = 23287;
constexpr int cu_army_painb7 = 23288;
constexpr int cu_army_painb8 = 23289;
constexpr int cu_army_painb9 = 23290;
constexpr int cu_army_painb10 = 23291;
constexpr int cu_army_painb11 = 23292;
constexpr int cu_army_painb12 = 23293;
constexpr int cu_army_painb13 = 23294;
constexpr int cu_army_painb14 = 23295;
constexpr int cu_army_painc1 = 23296;
constexpr int cu_army_painc2 = 23297;
constexpr int cu_army_painc3 = 23298;
constexpr int cu_army_painc4 = 23299;
constexpr int cu_army_painc5 = 23300;
constexpr int cu_army_painc6 = 23301;
constexpr int cu_army_painc7 = 23302;
constexpr int cu_army_painc8 = 23303;
constexpr int cu_army_painc9 = 23304;
constexpr int cu_army_painc10 = 23305;
constexpr int cu_army_painc11 = 23306;
constexpr int cu_army_painc12 = 23307;
constexpr int cu_army_painc13 = 23308;
constexpr int cu_army_pain = 23309;
constexpr int cu_army_aim = 23310;
constexpr int cu_army_fire = 23311;
constexpr int cu_SoldierCheckAttack = 23312;
constexpr int cu_army_die1 = 23313;
constexpr int cu_army_die2 = 23314;
constexpr int cu_army_die3 = 23315;
constexpr int cu_army_die4 = 23316;
constexpr int cu_army_die5 = 23317;
constexpr int cu_army_die6 = 23318;
constexpr int cu_army_die7 = 23319;
constexpr int cu_army_die8 = 23320;
constexpr int cu_army_die9 = 23321;
constexpr int cu_army_die10 = 23322;
constexpr int cu_army_cdie1 = 23323;
constexpr int cu_army_cdie2 = 23324;
constexpr int cu_army_cdie3 = 23325;
constexpr int cu_army_cdie4 = 23326;
constexpr int cu_army_cdie5 = 23327;
constexpr int cu_army_cdie6 = 23328;
constexpr int cu_army_cdie7 = 23329;
constexpr int cu_army_cdie8 = 23330;
constexpr int cu_army_cdie9 = 23331;
constexpr int cu_army_cdie10 = 23332;
constexpr int cu_army_cdie11 = 23333;
constexpr int cu_army_die = 23334;
constexpr int cu_monster_army_spawn = 23335;
constexpr int cu_monster_army_spawner = 23336;
constexpr int cu_monster_army = 23337;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// copper/cu_m_soldier.qc:50
void cu_army_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_stand1, 2);
	// void() cu_army_stand1 =[ $stand1, cu_army_stand2 ] {cu_ai_stand();}
	QCPP_STATE(0.0f, G->cu_army_stand2);
	QCPP_CALL(818517, 0, qct::cu_ai_stand);
}

// copper/cu_m_soldier.qc:51
void cu_army_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_stand2, 2);
	// void() cu_army_stand2 =[ $stand2, cu_army_stand3 ] {cu_ai_stand();}
	QCPP_STATE(1.0f, G->cu_army_stand3);
	QCPP_CALL(818520, 0, qct::cu_ai_stand);
}

// copper/cu_m_soldier.qc:52
void cu_army_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_stand3, 2);
	// void() cu_army_stand3 =[ $stand3, cu_army_stand4 ] {cu_ai_stand();}
	QCPP_STATE(2.0f, G->cu_army_stand4);
	QCPP_CALL(818523, 0, qct::cu_ai_stand);
}

// copper/cu_m_soldier.qc:53
void cu_army_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_stand4, 2);
	// void() cu_army_stand4 =[ $stand4, cu_army_stand5 ] {cu_ai_stand();}
	QCPP_STATE(3.0f, G->cu_army_stand5);
	QCPP_CALL(818526, 0, qct::cu_ai_stand);
}

// copper/cu_m_soldier.qc:54
void cu_army_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_stand5, 2);
	// void() cu_army_stand5 =[ $stand5, cu_army_stand6 ] {cu_ai_stand();}
	QCPP_STATE(4.0f, G->cu_army_stand6);
	QCPP_CALL(818529, 0, qct::cu_ai_stand);
}

// copper/cu_m_soldier.qc:55
void cu_army_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_stand6, 2);
	// void() cu_army_stand6 =[ $stand6, cu_army_stand7 ] {cu_ai_stand();}
	QCPP_STATE(5.0f, G->cu_army_stand7);
	QCPP_CALL(818532, 0, qct::cu_ai_stand);
}

// copper/cu_m_soldier.qc:56
void cu_army_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_stand7, 2);
	// void() cu_army_stand7 =[ $stand7, cu_army_stand8 ] {cu_ai_stand();}
	QCPP_STATE(6.0f, G->cu_army_stand8);
	QCPP_CALL(818535, 0, qct::cu_ai_stand);
}

// copper/cu_m_soldier.qc:57
void cu_army_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_stand8, 2);
	// void() cu_army_stand8 =[ $stand8, cu_army_stand1 ] {cu_ai_stand();}
	QCPP_STATE(7.0f, G->cu_army_stand1);
	QCPP_CALL(818538, 0, qct::cu_ai_stand);
}

// copper/cu_m_soldier.qc:59
void cu_army_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_walk1, 2);
	bool t0;
	// void() cu_army_walk1 =[ $prowl_1, cu_army_walk2 ] {
	QCPP_STATE(90.0f, G->cu_army_walk2);
	// if (random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// sound (self, cu_CHAN_VOICE, "soldier/idle.wav", 1, cu_ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55583, "soldier/idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// cu_ai_walk(1);}
	qc::cu_ai_walk(1.0f);
}

// copper/cu_m_soldier.qc:63
void cu_army_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_walk2, 3);
	// void() cu_army_walk2 =[ $prowl_2, cu_army_walk3 ] {cu_ai_walk(1);}
	QCPP_STATE(91.0f, G->cu_army_walk3);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(818555, 1, qct::cu_ai_walk);
}

// copper/cu_m_soldier.qc:64
void cu_army_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_walk3, 3);
	// void() cu_army_walk3 =[ $prowl_3, cu_army_walk4 ] {cu_ai_walk(1);}
	QCPP_STATE(92.0f, G->cu_army_walk4);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(818559, 1, qct::cu_ai_walk);
}

// copper/cu_m_soldier.qc:65
void cu_army_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_walk4, 3);
	// void() cu_army_walk4 =[ $prowl_4, cu_army_walk5 ] {cu_ai_walk(1);}
	QCPP_STATE(93.0f, G->cu_army_walk5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(818563, 1, qct::cu_ai_walk);
}

// copper/cu_m_soldier.qc:66
void cu_army_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_walk5, 3);
	// void() cu_army_walk5 =[ $prowl_5, cu_army_walk6 ] {cu_ai_walk(2);}
	QCPP_STATE(94.0f, G->cu_army_walk6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(818567, 1, qct::cu_ai_walk);
}

// copper/cu_m_soldier.qc:67
void cu_army_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_walk6, 3);
	// void() cu_army_walk6 =[ $prowl_6, cu_army_walk7 ] {cu_ai_walk(3);}
	QCPP_STATE(95.0f, G->cu_army_walk7);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(818571, 1, qct::cu_ai_walk);
}

// copper/cu_m_soldier.qc:68
void cu_army_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_walk7, 3);
	// void() cu_army_walk7 =[ $prowl_7, cu_army_walk8 ] {cu_ai_walk(4);}
	QCPP_STATE(96.0f, G->cu_army_walk8);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(818575, 1, qct::cu_ai_walk);
}

// copper/cu_m_soldier.qc:69
void cu_army_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_walk8, 3);
	// void() cu_army_walk8 =[ $prowl_8, cu_army_walk9 ] {cu_ai_walk(4);}
	QCPP_STATE(97.0f, G->cu_army_walk9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(818579, 1, qct::cu_ai_walk);
}

// copper/cu_m_soldier.qc:70
void cu_army_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_walk9, 3);
	// void() cu_army_walk9 =[ $prowl_9, cu_army_walk10 ] {cu_ai_walk(2);}
	QCPP_STATE(98.0f, G->cu_army_walk10);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(818583, 1, qct::cu_ai_walk);
}

// copper/cu_m_soldier.qc:71
void cu_army_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_walk10, 3);
	// void() cu_army_walk10 =[ $prowl_10, cu_army_walk11 ] {cu_ai_walk(2);}
	QCPP_STATE(99.0f, G->cu_army_walk11);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(818587, 1, qct::cu_ai_walk);
}

// copper/cu_m_soldier.qc:72
void cu_army_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_walk11, 3);
	// void() cu_army_walk11 =[ $prowl_11, cu_army_walk12 ] {cu_ai_walk(2);}
	QCPP_STATE(100.0f, G->cu_army_walk12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(818591, 1, qct::cu_ai_walk);
}

// copper/cu_m_soldier.qc:73
void cu_army_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_walk12, 3);
	// void() cu_army_walk12 =[ $prowl_12, cu_army_walk13 ] {cu_ai_walk(1);}
	QCPP_STATE(101.0f, G->cu_army_walk13);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(818595, 1, qct::cu_ai_walk);
}

// copper/cu_m_soldier.qc:74
void cu_army_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_walk13, 3);
	// void() cu_army_walk13 =[ $prowl_13, cu_army_walk14 ] {cu_ai_walk(0);}
	QCPP_STATE(102.0f, G->cu_army_walk14);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(818599, 1, qct::cu_ai_walk);
}

// copper/cu_m_soldier.qc:75
void cu_army_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_walk14, 3);
	// void() cu_army_walk14 =[ $prowl_14, cu_army_walk15 ] {cu_ai_walk(1);}
	QCPP_STATE(103.0f, G->cu_army_walk15);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(818603, 1, qct::cu_ai_walk);
}

// copper/cu_m_soldier.qc:76
void cu_army_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_walk15, 3);
	// void() cu_army_walk15 =[ $prowl_15, cu_army_walk16 ] {cu_ai_walk(1);}
	QCPP_STATE(104.0f, G->cu_army_walk16);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(818607, 1, qct::cu_ai_walk);
}

// copper/cu_m_soldier.qc:77
void cu_army_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_walk16, 3);
	// void() cu_army_walk16 =[ $prowl_16, cu_army_walk17 ] {cu_ai_walk(1);}
	QCPP_STATE(105.0f, G->cu_army_walk17);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(818611, 1, qct::cu_ai_walk);
}

// copper/cu_m_soldier.qc:78
void cu_army_walk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_walk17, 3);
	// void() cu_army_walk17 =[ $prowl_17, cu_army_walk18 ] {cu_ai_walk(3);}
	QCPP_STATE(106.0f, G->cu_army_walk18);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(818615, 1, qct::cu_ai_walk);
}

// copper/cu_m_soldier.qc:79
void cu_army_walk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_walk18, 3);
	// void() cu_army_walk18 =[ $prowl_18, cu_army_walk19 ] {cu_ai_walk(3);}
	QCPP_STATE(107.0f, G->cu_army_walk19);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(818619, 1, qct::cu_ai_walk);
}

// copper/cu_m_soldier.qc:80
void cu_army_walk19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_walk19, 3);
	// void() cu_army_walk19 =[ $prowl_19, cu_army_walk20 ] {cu_ai_walk(3);}
	QCPP_STATE(108.0f, G->cu_army_walk20);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(818623, 1, qct::cu_ai_walk);
}

// copper/cu_m_soldier.qc:81
void cu_army_walk20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_walk20, 3);
	// void() cu_army_walk20 =[ $prowl_20, cu_army_walk21 ] {cu_ai_walk(3);}
	QCPP_STATE(109.0f, G->cu_army_walk21);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(818627, 1, qct::cu_ai_walk);
}

// copper/cu_m_soldier.qc:82
void cu_army_walk21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_walk21, 3);
	// void() cu_army_walk21 =[ $prowl_21, cu_army_walk22 ] {cu_ai_walk(2);}
	QCPP_STATE(110.0f, G->cu_army_walk22);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(818631, 1, qct::cu_ai_walk);
}

// copper/cu_m_soldier.qc:83
void cu_army_walk22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_walk22, 3);
	// void() cu_army_walk22 =[ $prowl_22, cu_army_walk23 ] {cu_ai_walk(1);}
	QCPP_STATE(111.0f, G->cu_army_walk23);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(818635, 1, qct::cu_ai_walk);
}

// copper/cu_m_soldier.qc:84
void cu_army_walk23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_walk23, 3);
	// void() cu_army_walk23 =[ $prowl_23, cu_army_walk24 ] {cu_ai_walk(1);}
	QCPP_STATE(112.0f, G->cu_army_walk24);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(818639, 1, qct::cu_ai_walk);
}

// copper/cu_m_soldier.qc:85
void cu_army_walk24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_walk24, 3);
	// void() cu_army_walk24 =[ $prowl_24, cu_army_walk1 ] {cu_ai_walk(1);}
	QCPP_STATE(113.0f, G->cu_army_walk1);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(818643, 1, qct::cu_ai_walk);
}

// copper/cu_m_soldier.qc:87
void cu_army_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_run1, 2);
	// void() cu_army_run1 =[ $run1,  cu_army_run2 ] {
	QCPP_STATE(73.0f, G->cu_army_run2);
	// if (random() < 0.2 && time > self.cu_show_hostile)
	if (qbi::random() < 0.200000003f && G->time > E(G->self)->cu_show_hostile)
	{
		// sound (self, cu_CHAN_VOICE, "soldier/idle.wav", 1, cu_ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55583, "soldier/idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// cu_ai_run(11);}
	qc::cu_ai_run(11.0f);
}

// copper/cu_m_soldier.qc:91
void cu_army_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_run2, 3);
	// void() cu_army_run2 =[ $run2,  cu_army_run3 ] {cu_ai_run(15);}
	QCPP_STATE(74.0f, G->cu_army_run3);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(818664, 1, qct::cu_ai_run);
}

// copper/cu_m_soldier.qc:92
void cu_army_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_run3, 3);
	// void() cu_army_run3 =[ $run3,  cu_army_run4 ] {cu_ai_run(10);}
	QCPP_STATE(75.0f, G->cu_army_run4);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(818668, 1, qct::cu_ai_run);
}

// copper/cu_m_soldier.qc:93
void cu_army_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_run4, 3);
	// void() cu_army_run4 =[ $run4,  cu_army_run5 ] {cu_ai_run(10);}
	QCPP_STATE(76.0f, G->cu_army_run5);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(818672, 1, qct::cu_ai_run);
}

// copper/cu_m_soldier.qc:94
void cu_army_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_run5, 3);
	// void() cu_army_run5 =[ $run5,  cu_army_run6 ] {cu_ai_run(8);}
	QCPP_STATE(77.0f, G->cu_army_run6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(818676, 1, qct::cu_ai_run);
}

// copper/cu_m_soldier.qc:95
void cu_army_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_run6, 3);
	// void() cu_army_run6 =[ $run6,  cu_army_run7 ] {cu_ai_run(15);}
	QCPP_STATE(78.0f, G->cu_army_run7);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(818680, 1, qct::cu_ai_run);
}

// copper/cu_m_soldier.qc:96
void cu_army_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_run7, 3);
	// void() cu_army_run7 =[ $run7,  cu_army_run8 ] {cu_ai_run(10);}
	QCPP_STATE(79.0f, G->cu_army_run8);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(818684, 1, qct::cu_ai_run);
}

// copper/cu_m_soldier.qc:97
void cu_army_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_run8, 3);
	// void() cu_army_run8 =[ $run8,  cu_army_run1 ] {cu_ai_run(8);}
	QCPP_STATE(80.0f, G->cu_army_run1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(818688, 1, qct::cu_ai_run);
}

// copper/cu_m_soldier.qc:99
void cu_army_atk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_atk1, 2);
	// void() cu_army_atk1 =[ $shoot1, cu_army_atk2 ] {cu_nmfast();cu_ai_face();}
	QCPP_STATE(81.0f, G->cu_army_atk2);
	QCPP_CALL(818691, 0, qct::cu_nmfast);
	QCPP_CALL(818692, 0, qct::cu_ai_face);
}

// copper/cu_m_soldier.qc:100
void cu_army_atk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_atk2, 2);
	// void() cu_army_atk2 =[ $shoot2, cu_army_atk3 ] {cu_nmfast();cu_ai_face();}
	QCPP_STATE(82.0f, G->cu_army_atk3);
	QCPP_CALL(818695, 0, qct::cu_nmfast);
	QCPP_CALL(818696, 0, qct::cu_ai_face);
}

// copper/cu_m_soldier.qc:101
void cu_army_atk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_atk3, 2);
	// void() cu_army_atk3 =[ $shoot3, cu_army_atk4 ] {cu_nmfast();cu_ai_face(); cu_army_aim(); }
	QCPP_STATE(83.0f, G->cu_army_atk4);
	QCPP_CALL(818699, 0, qct::cu_nmfast);
	QCPP_CALL(818700, 0, qct::cu_ai_face);
	QCPP_CALL(818701, 0, qct::cu_army_aim);
}

// copper/cu_m_soldier.qc:102
void cu_army_atk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_atk4, 2);
	// void() cu_army_atk4 =[ $shoot4, cu_army_atk5 ] {cu_nmfast();cu_ai_face();}
	QCPP_STATE(84.0f, G->cu_army_atk5);
	QCPP_CALL(818704, 0, qct::cu_nmfast);
	QCPP_CALL(818705, 0, qct::cu_ai_face);
}

// copper/cu_m_soldier.qc:103
void cu_army_atk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_atk5, 2);
	// void() cu_army_atk5 =[ $shoot5, cu_army_atk6 ] {cu_nmfast();cu_ai_face(); cu_army_fire(); }
	QCPP_STATE(85.0f, G->cu_army_atk6);
	QCPP_CALL(818708, 0, qct::cu_nmfast);
	QCPP_CALL(818709, 0, qct::cu_ai_face);
	QCPP_CALL(818710, 0, qct::cu_army_fire);
}

// copper/cu_m_soldier.qc:104
void cu_army_atk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_atk6, 2);
	// void() cu_army_atk6 =[ $shoot6, cu_army_atk7 ] {cu_ai_face();}
	QCPP_STATE(86.0f, G->cu_army_atk7);
	QCPP_CALL(818713, 0, qct::cu_ai_face);
}

// copper/cu_m_soldier.qc:105
void cu_army_atk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_atk7, 2);
	// void() cu_army_atk7 =[ $shoot7, cu_army_atk8 ] {cu_ai_face(); cu_ai_check_refire (cu_army_atk3);}
	QCPP_STATE(87.0f, G->cu_army_atk8);
	QCPP_CALL(818716, 0, qct::cu_ai_face);
	I(OFS_PARM0) = G->cu_army_atk3.num ();
	QCPP_CALL(818718, 1, qct::cu_ai_check_refire);
}

// copper/cu_m_soldier.qc:106
void cu_army_atk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_atk8, 2);
	float t0;
	// void() cu_army_atk8 =[ $shoot8, cu_army_atk9 ] {cu_ai_face(); cu_ai_attack_finished (0.3 + random() + random());}
	QCPP_STATE(88.0f, G->cu_army_atk9);
	qc::cu_ai_face();
	t0 = 0.300000012f + qbi::random();
	qc::cu_ai_attack_finished(t0 + qbi::random());
}

// copper/cu_m_soldier.qc:107
void cu_army_atk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_atk9, 2);
	// void() cu_army_atk9 =[ $shoot9, cu_army_run1 ] {cu_ai_face();}
	QCPP_STATE(89.0f, G->cu_army_run1);
	QCPP_CALL(818729, 0, qct::cu_ai_face);
}

// copper/cu_m_soldier.qc:110
void cu_army_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_pain1, 2);
	// void() cu_army_pain1 =[ $pain1,  cu_army_pain2 ] {}
	QCPP_STATE(40.0f, G->cu_army_pain2);
}

// copper/cu_m_soldier.qc:111
void cu_army_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_pain2, 2);
	// void() cu_army_pain2 =[ $pain2,  cu_army_pain3 ] {}
	QCPP_STATE(41.0f, G->cu_army_pain3);
}

// copper/cu_m_soldier.qc:112
void cu_army_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_pain3, 2);
	// void() cu_army_pain3 =[ $pain3,  cu_army_pain4 ] {}
	QCPP_STATE(42.0f, G->cu_army_pain4);
}

// copper/cu_m_soldier.qc:113
void cu_army_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_pain4, 2);
	// void() cu_army_pain4 =[ $pain4,  cu_army_pain5 ] {}
	QCPP_STATE(43.0f, G->cu_army_pain5);
}

// copper/cu_m_soldier.qc:114
void cu_army_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_pain5, 2);
	// void() cu_army_pain5 =[ $pain5,  cu_army_pain6 ] {}
	QCPP_STATE(44.0f, G->cu_army_pain6);
}

// copper/cu_m_soldier.qc:115
void cu_army_pain6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_pain6, 3);
	// void() cu_army_pain6 =[ $pain6,  cu_army_run1 ] {cu_ai_pain(1);}
	QCPP_STATE(45.0f, G->cu_army_run1);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(818743, 1, qct::cu_ai_pain);
}

// copper/cu_m_soldier.qc:117
void cu_army_painb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_painb1, 2);
	// void() cu_army_painb1 =[ $painb1, cu_army_painb2 ] {}
	QCPP_STATE(46.0f, G->cu_army_painb2);
}

// copper/cu_m_soldier.qc:118
void cu_army_painb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_painb2, 3);
	// void() cu_army_painb2 =[ $painb2, cu_army_painb3 ] {cu_ai_painforward(13);}
	QCPP_STATE(47.0f, G->cu_army_painb3);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(818749, 1, qct::cu_ai_painforward);
}

// copper/cu_m_soldier.qc:119
void cu_army_painb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_painb3, 3);
	// void() cu_army_painb3 =[ $painb3, cu_army_painb4 ] {cu_ai_painforward(9);}
	QCPP_STATE(48.0f, G->cu_army_painb4);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(818753, 1, qct::cu_ai_painforward);
}

// copper/cu_m_soldier.qc:120
void cu_army_painb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_painb4, 2);
	// void() cu_army_painb4 =[ $painb4, cu_army_painb5 ] {}
	QCPP_STATE(49.0f, G->cu_army_painb5);
}

// copper/cu_m_soldier.qc:121
void cu_army_painb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_painb5, 2);
	// void() cu_army_painb5 =[ $painb5, cu_army_painb6 ] {}
	QCPP_STATE(50.0f, G->cu_army_painb6);
}

// copper/cu_m_soldier.qc:122
void cu_army_painb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_painb6, 2);
	// void() cu_army_painb6 =[ $painb6, cu_army_painb7 ] {}
	QCPP_STATE(51.0f, G->cu_army_painb7);
}

// copper/cu_m_soldier.qc:123
void cu_army_painb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_painb7, 2);
	// void() cu_army_painb7 =[ $painb7, cu_army_painb8 ] {}
	QCPP_STATE(52.0f, G->cu_army_painb8);
}

// copper/cu_m_soldier.qc:124
void cu_army_painb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_painb8, 2);
	// void() cu_army_painb8 =[ $painb8, cu_army_painb9 ] {}
	QCPP_STATE(53.0f, G->cu_army_painb9);
}

// copper/cu_m_soldier.qc:125
void cu_army_painb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_painb9, 2);
	// void() cu_army_painb9 =[ $painb9, cu_army_painb10] {}
	QCPP_STATE(54.0f, G->cu_army_painb10);
}

// copper/cu_m_soldier.qc:126
void cu_army_painb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_painb10, 2);
	// void() cu_army_painb10=[ $painb10, cu_army_painb11] {}
	QCPP_STATE(55.0f, G->cu_army_painb11);
}

// copper/cu_m_soldier.qc:127
void cu_army_painb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_painb11, 2);
	// void() cu_army_painb11=[ $painb11, cu_army_painb12] {}
	QCPP_STATE(56.0f, G->cu_army_painb12);
}

// copper/cu_m_soldier.qc:128
void cu_army_painb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_painb12, 3);
	// void() cu_army_painb12=[ $painb12, cu_army_painb13] {cu_ai_pain(2);}
	QCPP_STATE(57.0f, G->cu_army_painb13);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(818773, 1, qct::cu_ai_pain);
}

// copper/cu_m_soldier.qc:129
void cu_army_painb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_painb13, 2);
	// void() cu_army_painb13=[ $painb13, cu_army_painb14] {}
	QCPP_STATE(58.0f, G->cu_army_painb14);
}

// copper/cu_m_soldier.qc:130
void cu_army_painb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_painb14, 2);
	// void() cu_army_painb14=[ $painb14, cu_army_run1 ] {}
	QCPP_STATE(59.0f, G->cu_army_run1);
}

// copper/cu_m_soldier.qc:132
void cu_army_painc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_painc1, 2);
	// void() cu_army_painc1 =[ $painc1, cu_army_painc2 ] {}
	QCPP_STATE(60.0f, G->cu_army_painc2);
}

// copper/cu_m_soldier.qc:133
void cu_army_painc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_painc2, 3);
	// void() cu_army_painc2 =[ $painc2, cu_army_painc3 ] {cu_ai_pain(1);}
	QCPP_STATE(61.0f, G->cu_army_painc3);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(818783, 1, qct::cu_ai_pain);
}

// copper/cu_m_soldier.qc:134
void cu_army_painc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_painc3, 2);
	// void() cu_army_painc3 =[ $painc3, cu_army_painc4 ] {}
	QCPP_STATE(62.0f, G->cu_army_painc4);
}

// copper/cu_m_soldier.qc:135
void cu_army_painc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_painc4, 2);
	// void() cu_army_painc4 =[ $painc4, cu_army_painc5 ] {}
	QCPP_STATE(63.0f, G->cu_army_painc5);
}

// copper/cu_m_soldier.qc:136
void cu_army_painc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_painc5, 3);
	// void() cu_army_painc5 =[ $painc5, cu_army_painc6 ] {cu_ai_painforward(1);}
	QCPP_STATE(64.0f, G->cu_army_painc6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(818791, 1, qct::cu_ai_painforward);
}

// copper/cu_m_soldier.qc:137
void cu_army_painc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_painc6, 3);
	// void() cu_army_painc6 =[ $painc6, cu_army_painc7 ] {cu_ai_painforward(1);}
	QCPP_STATE(65.0f, G->cu_army_painc7);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(818795, 1, qct::cu_ai_painforward);
}

// copper/cu_m_soldier.qc:138
void cu_army_painc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_painc7, 2);
	// void() cu_army_painc7 =[ $painc7, cu_army_painc8 ] {}
	QCPP_STATE(66.0f, G->cu_army_painc8);
}

// copper/cu_m_soldier.qc:139
void cu_army_painc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_painc8, 3);
	// void() cu_army_painc8 =[ $painc8, cu_army_painc9 ] {cu_ai_pain(1);}
	QCPP_STATE(67.0f, G->cu_army_painc9);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(818801, 1, qct::cu_ai_pain);
}

// copper/cu_m_soldier.qc:140
void cu_army_painc9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_painc9, 3);
	// void() cu_army_painc9 =[ $painc9, cu_army_painc10] {cu_ai_painforward(4);}
	QCPP_STATE(68.0f, G->cu_army_painc10);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(818805, 1, qct::cu_ai_painforward);
}

// copper/cu_m_soldier.qc:141
void cu_army_painc10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_painc10, 3);
	// void() cu_army_painc10=[ $painc10, cu_army_painc11] {cu_ai_painforward(3);}
	QCPP_STATE(69.0f, G->cu_army_painc11);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(818809, 1, qct::cu_ai_painforward);
}

// copper/cu_m_soldier.qc:142
void cu_army_painc11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_painc11, 3);
	// void() cu_army_painc11=[ $painc11, cu_army_painc12] {cu_ai_painforward(6);}
	QCPP_STATE(70.0f, G->cu_army_painc12);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(818813, 1, qct::cu_ai_painforward);
}

// copper/cu_m_soldier.qc:143
void cu_army_painc12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_painc12, 3);
	// void() cu_army_painc12=[ $painc12, cu_army_painc13] {cu_ai_painforward(8);}
	QCPP_STATE(71.0f, G->cu_army_painc13);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(818817, 1, qct::cu_ai_painforward);
}

// copper/cu_m_soldier.qc:144
void cu_army_painc13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_painc13, 2);
	// void() cu_army_painc13=[ $painc13, cu_army_run1] {}
	QCPP_STATE(72.0f, G->cu_army_run1);
}

// copper/cu_m_soldier.qc:147
void cu_army_pain (int, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_pain, 3);
	const Ent self = game::self ();
	float cu_r;
	// if (self.cu_pain_finished > time)
	if (self->cu_pain_finished > G->time)
	{
		// return;
		return;
	}
	// cu_r = random();
	cu_r = qbi::random();
	// if (cu_r < 0.2)
	if (cu_r < 0.200000003f)
	{
		// cu_PainFinished(0.6);
		qc::cu_PainFinished(0.600000024f);
		// cu_army_pain1 ();
		qc::cu_army_pain1();
		// sound (self, cu_CHAN_VOICE, "soldier/pain1.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55584, "soldier/pain1.wav"), 1.0f, G->TRUE_);
		// }
		return;
	}
	// else if (cu_r < 0.6)
	if (cu_r < 0.600000024f)
	{
		// cu_PainFinished(1.1);
		qc::cu_PainFinished(1.10000002f);
		// cu_army_painb1 ();
		qc::cu_army_painb1();
		// sound (self, cu_CHAN_VOICE, "soldier/pain2.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55585, "soldier/pain2.wav"), 1.0f, G->TRUE_);
		// }
		return;
	}
	// cu_PainFinished(1.1);
	qc::cu_PainFinished(1.10000002f);
	// cu_army_painc1 ();
	qc::cu_army_painc1();
	// sound (self, cu_CHAN_VOICE, "soldier/pain2.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55585, "soldier/pain2.wav"), 1.0f, G->TRUE_);
	// }
}

// copper/cu_m_soldier.qc:185
void cu_army_aim ()
{
	const FnFrame frame (fnum::cu_army_aim, 1);
	const Ent self = game::self ();
	glm::vec3 v0;
	// self.dest = cu_enemy_vispos() + cu_enemy_aim_vertical() - self.origin;
	v0 = qc::cu_enemy_vispos();
	v0 = v0 + qc::cu_enemy_aim_vertical();
	self.set (&qfields::dest, v0 - self->origin);
	// }
}

// copper/cu_m_soldier.qc:191
void cu_army_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_fire, 1);
	glm::vec3 cu_dir;
	// cu_ai_face();
	qc::cu_ai_face();
	// self.effects = self.effects | cu_EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, cu_CHAN_WEAPON, "soldier/sattck1.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(55586, "soldier/sattck1.wav"), 1.0f, G->TRUE_);
	// cu_dir = normalize (self.dest);
	cu_dir = qbi::normalize(E(G->self)->dest);
	// cu_ClearMultiDamage ();
	qc::cu_ClearMultiDamage();
	// cu_FireBullets (4, cu_dir, '0.1 0.1 0');
	qc::cu_FireBullets(4.0f, cu_dir, glm::vec3(0.100000001f, 0.100000001f, 0.0f));
	// cu_ApplyMultiDamage ();
	qc::cu_ApplyMultiDamage(0.0f);
	// }
}

// copper/cu_m_soldier.qc:219
float cu_SoldierCheckAttack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_SoldierCheckAttack, 3);
	const Ent self = game::self ();
	float cu_chance, t0;
	// if (time < self.cu_attack_finished)
	if (G->time < self->cu_attack_finished)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (cu_enemy_range >= cu_RANGE_FAR)
	if (G->cu_enemy_range >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// return cu_FALSE;
		return 0.0f;
	}
	// if (!cu_CheckClearAttack()) return cu_FALSE;
	t0 = qc::cu_CheckClearAttack();
	if (!QI(t0))
	{
		return 0.0f;
	}
	// if (cu_enemy_range == cu_RANGE_MELEE)
	if (G->cu_enemy_range == G->cVR_OffHand)
	{
		// cu_chance = 0.9;
		cu_chance = 0.899999976f;
		// else if (cu_enemy_range == cu_RANGE_NEAR)
	}
	else if (G->cu_enemy_range == G->TRUE_)
	{
		// cu_chance = 0.4;
		cu_chance = 0.400000006f;
		// else if (cu_enemy_range == cu_RANGE_MID)
	}
	else if (G->cu_enemy_range == G->VR_ATT_DAGGER_)
	{
		// cu_chance = 0.05;
		cu_chance = 0.0500000007f;
		// else
		// cu_chance = 0;
	}
	else
	{
		cu_chance = 0.0f;
		// if (random () < cu_chance)
	}
	t0 = qbi::random() < cu_chance;
	if (QI(t0))
	{
		// self.cu_attack_state = cu_AS_MISSILE;
		self.set (&qfields::cu_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// cu_ai_attack_finished (1 + random() + random());
		t0 = 1.0f + qbi::random();
		qc::cu_ai_attack_finished(t0 + qbi::random());
		// return cu_TRUE;
		return G->TRUE_;
	}
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_m_soldier.qc:253
void cu_army_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_die1, 2);
	// void() cu_army_die1 =[ $death1, cu_army_die2 ] {}
	QCPP_STATE(8.0f, G->cu_army_die2);
}

// copper/cu_m_soldier.qc:254
void cu_army_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_die2, 2);
	// void() cu_army_die2 =[ $death2, cu_army_die3 ] {}
	QCPP_STATE(9.0f, G->cu_army_die3);
}

// copper/cu_m_soldier.qc:255
void cu_army_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_die3, 6);
	const Ent self = game::self ();
	// void() cu_army_die3 =[ $death3, cu_army_die4 ]
	QCPP_STATE(10.0f, G->cu_army_die4);
	// {self.solid = cu_SOLID_NOT;self.ammo_shells = 5;cu_DropBackpack();}
	self.set (&qfields::solid, 0.0f);
	self.set (&qfields::ammo_shells, 5.0f);
	qc::cu_DropBackpack();
}

// copper/cu_m_soldier.qc:257
void cu_army_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_die4, 2);
	// void() cu_army_die4 =[ $death4, cu_army_die5 ] {}
	QCPP_STATE(11.0f, G->cu_army_die5);
}

// copper/cu_m_soldier.qc:258
void cu_army_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_die5, 2);
	// void() cu_army_die5 =[ $death5, cu_army_die6 ] {}
	QCPP_STATE(12.0f, G->cu_army_die6);
}

// copper/cu_m_soldier.qc:259
void cu_army_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_die6, 2);
	// void() cu_army_die6 =[ $death6, cu_army_die7 ] {}
	QCPP_STATE(13.0f, G->cu_army_die7);
}

// copper/cu_m_soldier.qc:260
void cu_army_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_die7, 2);
	// void() cu_army_die7 =[ $death7, cu_army_die8 ] {}
	QCPP_STATE(14.0f, G->cu_army_die8);
}

// copper/cu_m_soldier.qc:261
void cu_army_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_die8, 2);
	// void() cu_army_die8 =[ $death8, cu_army_die9 ] {}
	QCPP_STATE(15.0f, G->cu_army_die9);
}

// copper/cu_m_soldier.qc:262
void cu_army_die9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_die9, 2);
	// void() cu_army_die9 =[ $death9, cu_army_die10 ] {}
	QCPP_STATE(16.0f, G->cu_army_die10);
}

// copper/cu_m_soldier.qc:263
void cu_army_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_die10, 2);
	// void() cu_army_die10 =[ $death10, cu_SUB_Null ] {}
	QCPP_STATE(17.0f, G->cu_SUB_Null);
}

// copper/cu_m_soldier.qc:265
void cu_army_cdie1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_cdie1, 2);
	// void() cu_army_cdie1 =[ $deathc1, cu_army_cdie2 ] {}
	QCPP_STATE(18.0f, G->cu_army_cdie2);
}

// copper/cu_m_soldier.qc:266
void cu_army_cdie2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_cdie2, 3);
	// void() cu_army_cdie2 =[ $deathc2, cu_army_cdie3 ] {cu_ai_back(5);}
	QCPP_STATE(19.0f, G->cu_army_cdie3);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(818957, 1, qct::cu_ai_back);
}

// copper/cu_m_soldier.qc:267
void cu_army_cdie3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_cdie3, 6);
	const Ent self = game::self ();
	// void() cu_army_cdie3 =[ $deathc3, cu_army_cdie4 ]
	QCPP_STATE(20.0f, G->cu_army_cdie4);
	// {self.solid = cu_SOLID_NOT;self.ammo_shells = 5;cu_DropBackpack();cu_ai_back(4);}
	self.set (&qfields::solid, 0.0f);
	self.set (&qfields::ammo_shells, 5.0f);
	qc::cu_DropBackpack();
	qc::cu_ai_back(4.0f);
}

// copper/cu_m_soldier.qc:269
void cu_army_cdie4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_cdie4, 3);
	// void() cu_army_cdie4 =[ $deathc4, cu_army_cdie5 ] {cu_ai_back(13);}
	QCPP_STATE(21.0f, G->cu_army_cdie5);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(818970, 1, qct::cu_ai_back);
}

// copper/cu_m_soldier.qc:270
void cu_army_cdie5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_cdie5, 3);
	// void() cu_army_cdie5 =[ $deathc5, cu_army_cdie6 ] {cu_ai_back(3);}
	QCPP_STATE(22.0f, G->cu_army_cdie6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(818974, 1, qct::cu_ai_back);
}

// copper/cu_m_soldier.qc:271
void cu_army_cdie6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_cdie6, 3);
	// void() cu_army_cdie6 =[ $deathc6, cu_army_cdie7 ] {cu_ai_back(4);}
	QCPP_STATE(23.0f, G->cu_army_cdie7);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(818978, 1, qct::cu_ai_back);
}

// copper/cu_m_soldier.qc:272
void cu_army_cdie7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_cdie7, 2);
	// void() cu_army_cdie7 =[ $deathc7, cu_army_cdie8 ] {}
	QCPP_STATE(24.0f, G->cu_army_cdie8);
}

// copper/cu_m_soldier.qc:273
void cu_army_cdie8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_cdie8, 2);
	// void() cu_army_cdie8 =[ $deathc8, cu_army_cdie9 ] {}
	QCPP_STATE(25.0f, G->cu_army_cdie9);
}

// copper/cu_m_soldier.qc:274
void cu_army_cdie9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_cdie9, 2);
	// void() cu_army_cdie9 =[ $deathc9, cu_army_cdie10 ] {}
	QCPP_STATE(26.0f, G->cu_army_cdie10);
}

// copper/cu_m_soldier.qc:275
void cu_army_cdie10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_cdie10, 2);
	// void() cu_army_cdie10 =[ $deathc10, cu_army_cdie11 ] {}
	QCPP_STATE(27.0f, G->cu_army_cdie11);
}

// copper/cu_m_soldier.qc:276
void cu_army_cdie11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_cdie11, 2);
	// void() cu_army_cdie11 =[ $deathc11, cu_SUB_Null ] {}
	QCPP_STATE(28.0f, G->cu_SUB_Null);
}

// copper/cu_m_soldier.qc:280
void cu_army_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_army_die, 3);
	const Ent self = game::self ();
	float t0;
	// if (self.health < -35)
	if (self->health < -35.0f)
	{
		// cu_Gib("progs/h_guard.mdl", self.health);
		qc::cu_Gib(QSTR(53705, "progs/h_guard.mdl"), self->health);
		// self.ammo_shells = 5;
		self.set (&qfields::ammo_shells, 5.0f);
		// cu_DropBackpack();
		qc::cu_DropBackpack();
		// return;
		return;
	}
	// sound (self, cu_CHAN_VOICE, "soldier/death1.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55582, "soldier/death1.wav"), 1.0f, G->TRUE_);
	// if (random() < 0.5)
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		// cu_army_die1 ();
		qc::cu_army_die1();
		// }
		return;
	}
	// cu_army_cdie1 ();
	qc::cu_army_cdie1();
	// }
}

// copper/cu_m_soldier.qc:299
void cu_monster_army_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_army_spawn, 7);
	// self.classname = "monster_army";
	game::self ().set (&qfields::classname, game::Str (QSTR(53651, "monster_army")));
	// self.solid = cu_SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel (self, "progs/soldier.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55480, "progs/soldier.mdl"));
	// setsize (self, '-16 -16 -24', '16 16 40');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 40.0f));
	// self.health = 35;
	game::self ().set (&qfields::health, 35.0f);
	// self.cu_th_stand = cu_army_stand1;
	game::self ().set (&qfields::cu_th_stand, G->cu_army_stand1);
	// self.cu_th_walk = cu_army_walk1;
	game::self ().set (&qfields::cu_th_walk, G->cu_army_walk1);
	// self.cu_th_run = cu_army_run1;
	game::self ().set (&qfields::cu_th_run, G->cu_army_run1);
	// self.cu_th_missile = cu_army_atk1;
	game::self ().set (&qfields::cu_th_missile, G->cu_army_atk1);
	// self.cu_th_pain = cu_army_pain;
	game::self ().set (&qfields::cu_th_pain, G->cu_army_pain);
	// self.cu_th_die = cu_army_die;
	game::self ().set (&qfields::cu_th_die, G->cu_army_die);
	// self.cu_th_checkattack = cu_SoldierCheckAttack;
	game::self ().set (&qfields::cu_th_checkattack, G->cu_SoldierCheckAttack);
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ(E(G->self)->deathtype, G->cu_string_null))
	{
		// self.deathtype = "was shot by a Grunt";
		game::self ().set (&qfields::deathtype, game::Str (QSTR(76056, "was shot by a Grunt")));
	}
	// cu_walkmonster_start ();
	qc::cu_walkmonster_start();
	// }
}

// copper/cu_m_soldier.qc:324
void cu_monster_army_spawner ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_army_spawner, 2);
	// void() cu_monster_army_spawner = {cu_mon_spawner_use(cu_monster_army_spawn);}
	I(OFS_PARM0) = G->cu_monster_army_spawn.num ();
	QCPP_CALL(819048, 1, qct::cu_mon_spawner_use);
}

/*cu:QUAKED monster_army (1 0 0) (-16 -16 -24) (16 16 40) AMBUSH ? ? ? TRIGGERED NOTFOG NOTELEFRAG INSTAWAKE
Grunt, 30 health points.

Flags:
"ambush" only wake up on seeing the player, not another monster getting angry

"Triggered"	will not spawn until triggered - triggering again will wake him up. Set 'count' to make this a multi-use spawner.
"NoTfog" 	supress teleport glitter when spawned with 'triggered'
"NoTelefrag" will silently fail to spawn if doing so would telefrag an existing monster. will try again automatically 2x/second until it succeeds.
"Instawake" spawn angry at activator

Keys:
"target" entity to trigger when killed
"targetname" entity name
"movedir" set to a velocity to make the monster jump on awakening
*/
// copper/cu_m_soldier.qc:346
void cu_monster_army ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_army, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// if (cu_nomonster()) return;
	t0 = qc::cu_nomonster() != 0.0f;
	if (QI(t0))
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
	// precache_model ("progs/soldier.mdl");
	QBUILTIN(qb::precache_model, QSTR(55480, "progs/soldier.mdl"));
	// precache_model ("progs/h_guard.mdl");
	QBUILTIN(qb::precache_model, QSTR(53705, "progs/h_guard.mdl"));
	// precache_model ("progs/gib1.mdl");
	QBUILTIN(qb::precache_model, QSTR(53702, "progs/gib1.mdl"));
	// precache_model ("progs/gib2.mdl");
	QBUILTIN(qb::precache_model, QSTR(53703, "progs/gib2.mdl"));
	// precache_model ("progs/gib3.mdl");
	QBUILTIN(qb::precache_model, QSTR(53704, "progs/gib3.mdl"));
	// precache_sound ("soldier/death1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55582, "soldier/death1.wav"));
	// precache_sound ("soldier/idle.wav");
	QBUILTIN(qb::precache_sound, QSTR(55583, "soldier/idle.wav"));
	// precache_sound ("soldier/pain1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55584, "soldier/pain1.wav"));
	// precache_sound ("soldier/pain2.wav");
	QBUILTIN(qb::precache_sound, QSTR(55585, "soldier/pain2.wav"));
	// precache_sound ("soldier/sattck1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55586, "soldier/sattck1.wav"));
	// precache_sound ("soldier/sight1.wav");
	QBUILTIN(qb::precache_sound, QSTR(53652, "soldier/sight1.wav"));
	// precache_sound ("player/udeath.wav");  // gib death
	QBUILTIN(qb::precache_sound, QSTR(53745, "player/udeath.wav"));
	// self.health = 35;
	game::self ().set (&qfields::health, 35.0f);
	// setsize (self, '-16 -16 -24', '16 16 40');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 40.0f));
	// if ( cu_monster_spawnsetup( cu_monster_army_spawner ) ) return;
	t0 = qc::cu_monster_spawnsetup(G->cu_monster_army_spawner.num ()) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// cu_addmonster(1);
	qc::cu_addmonster(1.0f);
	// cu_monster_army_spawn();
	qc::cu_monster_army_spawn();
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_army_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_stand1 ();
	QCPP_DONEG();
}
void cu_army_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_stand2 ();
	QCPP_DONEG();
}
void cu_army_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_stand3 ();
	QCPP_DONEG();
}
void cu_army_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_stand4 ();
	QCPP_DONEG();
}
void cu_army_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_stand5 ();
	QCPP_DONEG();
}
void cu_army_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_stand6 ();
	QCPP_DONEG();
}
void cu_army_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_stand7 ();
	QCPP_DONEG();
}
void cu_army_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_stand8 ();
	QCPP_DONEG();
}
void cu_army_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_walk1 ();
	QCPP_DONEG();
}
void cu_army_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_walk2 ();
	QCPP_DONEG();
}
void cu_army_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_walk3 ();
	QCPP_DONEG();
}
void cu_army_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_walk4 ();
	QCPP_DONEG();
}
void cu_army_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_walk5 ();
	QCPP_DONEG();
}
void cu_army_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_walk6 ();
	QCPP_DONEG();
}
void cu_army_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_walk7 ();
	QCPP_DONEG();
}
void cu_army_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_walk8 ();
	QCPP_DONEG();
}
void cu_army_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_walk9 ();
	QCPP_DONEG();
}
void cu_army_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_walk10 ();
	QCPP_DONEG();
}
void cu_army_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_walk11 ();
	QCPP_DONEG();
}
void cu_army_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_walk12 ();
	QCPP_DONEG();
}
void cu_army_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_walk13 ();
	QCPP_DONEG();
}
void cu_army_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_walk14 ();
	QCPP_DONEG();
}
void cu_army_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_walk15 ();
	QCPP_DONEG();
}
void cu_army_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_walk16 ();
	QCPP_DONEG();
}
void cu_army_walk17 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_walk17 ();
	QCPP_DONEG();
}
void cu_army_walk18 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_walk18 ();
	QCPP_DONEG();
}
void cu_army_walk19 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_walk19 ();
	QCPP_DONEG();
}
void cu_army_walk20 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_walk20 ();
	QCPP_DONEG();
}
void cu_army_walk21 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_walk21 ();
	QCPP_DONEG();
}
void cu_army_walk22 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_walk22 ();
	QCPP_DONEG();
}
void cu_army_walk23 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_walk23 ();
	QCPP_DONEG();
}
void cu_army_walk24 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_walk24 ();
	QCPP_DONEG();
}
void cu_army_run1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_run1 ();
	QCPP_DONEG();
}
void cu_army_run2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_run2 ();
	QCPP_DONEG();
}
void cu_army_run3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_run3 ();
	QCPP_DONEG();
}
void cu_army_run4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_run4 ();
	QCPP_DONEG();
}
void cu_army_run5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_run5 ();
	QCPP_DONEG();
}
void cu_army_run6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_run6 ();
	QCPP_DONEG();
}
void cu_army_run7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_run7 ();
	QCPP_DONEG();
}
void cu_army_run8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_run8 ();
	QCPP_DONEG();
}
void cu_army_atk1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_atk1 ();
	QCPP_DONEG();
}
void cu_army_atk2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_atk2 ();
	QCPP_DONEG();
}
void cu_army_atk3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_atk3 ();
	QCPP_DONEG();
}
void cu_army_atk4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_atk4 ();
	QCPP_DONEG();
}
void cu_army_atk5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_atk5 ();
	QCPP_DONEG();
}
void cu_army_atk6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_atk6 ();
	QCPP_DONEG();
}
void cu_army_atk7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_atk7 ();
	QCPP_DONEG();
}
void cu_army_atk8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_atk8 ();
	QCPP_DONEG();
}
void cu_army_atk9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_atk9 ();
	QCPP_DONEG();
}
void cu_army_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_pain1 ();
	QCPP_DONEG();
}
void cu_army_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_pain2 ();
	QCPP_DONEG();
}
void cu_army_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_pain3 ();
	QCPP_DONEG();
}
void cu_army_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_pain4 ();
	QCPP_DONEG();
}
void cu_army_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_pain5 ();
	QCPP_DONEG();
}
void cu_army_pain6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_pain6 ();
	QCPP_DONEG();
}
void cu_army_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_painb1 ();
	QCPP_DONEG();
}
void cu_army_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_painb2 ();
	QCPP_DONEG();
}
void cu_army_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_painb3 ();
	QCPP_DONEG();
}
void cu_army_painb4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_painb4 ();
	QCPP_DONEG();
}
void cu_army_painb5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_painb5 ();
	QCPP_DONEG();
}
void cu_army_painb6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_painb6 ();
	QCPP_DONEG();
}
void cu_army_painb7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_painb7 ();
	QCPP_DONEG();
}
void cu_army_painb8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_painb8 ();
	QCPP_DONEG();
}
void cu_army_painb9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_painb9 ();
	QCPP_DONEG();
}
void cu_army_painb10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_painb10 ();
	QCPP_DONEG();
}
void cu_army_painb11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_painb11 ();
	QCPP_DONEG();
}
void cu_army_painb12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_painb12 ();
	QCPP_DONEG();
}
void cu_army_painb13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_painb13 ();
	QCPP_DONEG();
}
void cu_army_painb14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_painb14 ();
	QCPP_DONEG();
}
void cu_army_painc1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_painc1 ();
	QCPP_DONEG();
}
void cu_army_painc2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_painc2 ();
	QCPP_DONEG();
}
void cu_army_painc3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_painc3 ();
	QCPP_DONEG();
}
void cu_army_painc4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_painc4 ();
	QCPP_DONEG();
}
void cu_army_painc5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_painc5 ();
	QCPP_DONEG();
}
void cu_army_painc6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_painc6 ();
	QCPP_DONEG();
}
void cu_army_painc7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_painc7 ();
	QCPP_DONEG();
}
void cu_army_painc8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_painc8 ();
	QCPP_DONEG();
}
void cu_army_painc9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_painc9 ();
	QCPP_DONEG();
}
void cu_army_painc10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_painc10 ();
	QCPP_DONEG();
}
void cu_army_painc11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_painc11 ();
	QCPP_DONEG();
}
void cu_army_painc12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_painc12 ();
	QCPP_DONEG();
}
void cu_army_painc13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_painc13 ();
	QCPP_DONEG();
}
void cu_army_pain ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_army_aim ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_aim ();
	QCPP_DONEG();
}
void cu_army_fire ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_fire ();
	QCPP_DONEG();
}
void cu_SoldierCheckAttack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_SoldierCheckAttack ();
}
void cu_army_die1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_die1 ();
	QCPP_DONEG();
}
void cu_army_die2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_die2 ();
	QCPP_DONEG();
}
void cu_army_die3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_die3 ();
	QCPP_DONEG();
}
void cu_army_die4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_die4 ();
	QCPP_DONEG();
}
void cu_army_die5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_die5 ();
	QCPP_DONEG();
}
void cu_army_die6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_die6 ();
	QCPP_DONEG();
}
void cu_army_die7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_die7 ();
	QCPP_DONEG();
}
void cu_army_die8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_die8 ();
	QCPP_DONEG();
}
void cu_army_die9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_die9 ();
	QCPP_DONEG();
}
void cu_army_die10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_die10 ();
	QCPP_DONEG();
}
void cu_army_cdie1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_cdie1 ();
	QCPP_DONEG();
}
void cu_army_cdie2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_cdie2 ();
	QCPP_DONEG();
}
void cu_army_cdie3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_cdie3 ();
	QCPP_DONEG();
}
void cu_army_cdie4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_cdie4 ();
	QCPP_DONEG();
}
void cu_army_cdie5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_cdie5 ();
	QCPP_DONEG();
}
void cu_army_cdie6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_cdie6 ();
	QCPP_DONEG();
}
void cu_army_cdie7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_cdie7 ();
	QCPP_DONEG();
}
void cu_army_cdie8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_cdie8 ();
	QCPP_DONEG();
}
void cu_army_cdie9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_cdie9 ();
	QCPP_DONEG();
}
void cu_army_cdie10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_cdie10 ();
	QCPP_DONEG();
}
void cu_army_cdie11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_cdie11 ();
	QCPP_DONEG();
}
void cu_army_die ()
{
	float *const qg = qcvm->globals;
	qc::cu_army_die ();
	QCPP_DONEG();
}
void cu_monster_army_spawn ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_army_spawn ();
	QCPP_DONEG();
}
void cu_monster_army_spawner ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_army_spawner ();
	QCPP_DONEG();
}
void cu_monster_army ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_army ();
	QCPP_DONEG();
}
} // namespace qct
