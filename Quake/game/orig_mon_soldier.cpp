// orig_mon_soldier.cpp -- the game code of QuakeC's orig_mon_soldier.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/orig_mon_soldier.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_mg3.h"
#include "decls/weapons.h"
#include "gview/orig_mon_soldier.h"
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
constexpr int remove = 14;
constexpr int setmodel = 4;
constexpr int setsize = 5;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int army_stand1 = 5988;
constexpr int army_stand2 = 5989;
constexpr int army_stand3 = 5990;
constexpr int army_stand4 = 5991;
constexpr int army_stand5 = 5992;
constexpr int army_stand6 = 5993;
constexpr int army_stand7 = 5994;
constexpr int army_stand8 = 5995;
constexpr int army_walk1 = 5996;
constexpr int army_walk2 = 5997;
constexpr int army_walk3 = 5998;
constexpr int army_walk4 = 5999;
constexpr int army_walk5 = 6000;
constexpr int army_walk6 = 6001;
constexpr int army_walk7 = 6002;
constexpr int army_walk8 = 6003;
constexpr int army_walk9 = 6004;
constexpr int army_walk10 = 6005;
constexpr int army_walk11 = 6006;
constexpr int army_walk12 = 6007;
constexpr int army_walk13 = 6008;
constexpr int army_walk14 = 6009;
constexpr int army_walk15 = 6010;
constexpr int army_walk16 = 6011;
constexpr int army_walk17 = 6012;
constexpr int army_walk18 = 6013;
constexpr int army_walk19 = 6014;
constexpr int army_walk20 = 6015;
constexpr int army_walk21 = 6016;
constexpr int army_walk22 = 6017;
constexpr int army_walk23 = 6018;
constexpr int army_walk24 = 6019;
constexpr int army_run1 = 6020;
constexpr int army_run2 = 6021;
constexpr int army_run3 = 6022;
constexpr int army_run4 = 6023;
constexpr int army_run5 = 6024;
constexpr int army_run6 = 6025;
constexpr int army_run7 = 6026;
constexpr int army_run8 = 6027;
constexpr int army_atk1 = 6028;
constexpr int army_atk2 = 6029;
constexpr int army_atk3 = 6030;
constexpr int army_atk4 = 6031;
constexpr int army_atk5 = 6032;
constexpr int army_atk6 = 6033;
constexpr int army_atk7 = 6034;
constexpr int army_atk8 = 6035;
constexpr int army_atk9 = 6036;
constexpr int army_shove1 = 6037;
constexpr int army_shove2 = 6038;
constexpr int army_shove3 = 6039;
constexpr int army_shove4 = 6040;
constexpr int army_shove5 = 6041;
constexpr int army_shove6 = 6042;
constexpr int army_pain1 = 6043;
constexpr int army_pain2 = 6044;
constexpr int army_pain3 = 6045;
constexpr int army_pain4 = 6046;
constexpr int army_pain5 = 6047;
constexpr int army_pain6 = 6048;
constexpr int army_painb1 = 6049;
constexpr int army_painb2 = 6050;
constexpr int army_painb3 = 6051;
constexpr int army_painb4 = 6052;
constexpr int army_painb5 = 6053;
constexpr int army_painb6 = 6054;
constexpr int army_painb7 = 6055;
constexpr int army_painb8 = 6056;
constexpr int army_painb9 = 6057;
constexpr int army_painb10 = 6058;
constexpr int army_painb11 = 6059;
constexpr int army_painb12 = 6060;
constexpr int army_painb13 = 6061;
constexpr int army_painb14 = 6062;
constexpr int army_painc1 = 6063;
constexpr int army_painc2 = 6064;
constexpr int army_painc3 = 6065;
constexpr int army_painc4 = 6066;
constexpr int army_painc5 = 6067;
constexpr int army_painc6 = 6068;
constexpr int army_painc7 = 6069;
constexpr int army_painc8 = 6070;
constexpr int army_painc9 = 6071;
constexpr int army_painc10 = 6072;
constexpr int army_painc11 = 6073;
constexpr int army_painc12 = 6074;
constexpr int army_painc13 = 6075;
constexpr int army_pain = 6076;
constexpr int army_burst_round = 6077;
constexpr int army_burst = 6078;
constexpr int army_fire = 6079;
constexpr int SoldierDrop = 6080;
constexpr int army_die1 = 6081;
constexpr int army_die2 = 6082;
constexpr int army_die3 = 6083;
constexpr int army_die4 = 6084;
constexpr int army_die5 = 6085;
constexpr int army_die6 = 6086;
constexpr int army_die7 = 6087;
constexpr int army_die8 = 6088;
constexpr int army_die9 = 6089;
constexpr int army_die10 = 6090;
constexpr int army_cdie1 = 6091;
constexpr int army_cdie2 = 6092;
constexpr int army_cdie3 = 6093;
constexpr int army_cdie4 = 6094;
constexpr int army_cdie5 = 6095;
constexpr int army_cdie6 = 6096;
constexpr int army_cdie7 = 6097;
constexpr int army_cdie8 = 6098;
constexpr int army_cdie9 = 6099;
constexpr int army_cdie10 = 6100;
constexpr int army_cdie11 = 6101;
constexpr int army_die = 6102;
constexpr int monster_army_precache = 6103;
constexpr int monster_army = 6104;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// orig_mon_soldier.qc:49
void army_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_stand1, 2);
	// void()    army_stand1    =[    $stand1,    army_stand2    ] {ai_stand();};
	QCPP_STATE(0.0f, G->army_stand2);
	QCPP_CALL(362062, 0, qct::ai_stand);
}

// orig_mon_soldier.qc:50
void army_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_stand2, 2);
	// void()    army_stand2    =[    $stand2,    army_stand3    ] {ai_stand();};
	QCPP_STATE(1.0f, G->army_stand3);
	QCPP_CALL(362065, 0, qct::ai_stand);
}

// orig_mon_soldier.qc:51
void army_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_stand3, 2);
	// void()    army_stand3    =[    $stand3,    army_stand4    ] {ai_stand();};
	QCPP_STATE(2.0f, G->army_stand4);
	QCPP_CALL(362068, 0, qct::ai_stand);
}

// orig_mon_soldier.qc:52
void army_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_stand4, 2);
	// void()    army_stand4    =[    $stand4,    army_stand5    ] {ai_stand();};
	QCPP_STATE(3.0f, G->army_stand5);
	QCPP_CALL(362071, 0, qct::ai_stand);
}

// orig_mon_soldier.qc:53
void army_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_stand5, 2);
	// void()    army_stand5    =[    $stand5,    army_stand6    ] {ai_stand();};
	QCPP_STATE(4.0f, G->army_stand6);
	QCPP_CALL(362074, 0, qct::ai_stand);
}

// orig_mon_soldier.qc:54
void army_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_stand6, 2);
	// void()    army_stand6    =[    $stand6,    army_stand7    ] {ai_stand();};
	QCPP_STATE(5.0f, G->army_stand7);
	QCPP_CALL(362077, 0, qct::ai_stand);
}

// orig_mon_soldier.qc:55
void army_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_stand7, 2);
	// void()    army_stand7    =[    $stand7,    army_stand8    ] {ai_stand();};
	QCPP_STATE(6.0f, G->army_stand8);
	QCPP_CALL(362080, 0, qct::ai_stand);
}

// orig_mon_soldier.qc:56
void army_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_stand8, 2);
	// void()    army_stand8    =[    $stand8,    army_stand1    ] {ai_stand();};
	QCPP_STATE(7.0f, G->army_stand1);
	QCPP_CALL(362083, 0, qct::ai_stand);
}

// orig_mon_soldier.qc:58
void army_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_walk1, 2);
	bool t0;
	// void()    army_walk1    =[    $prowl_1,    army_walk2    ] {
	QCPP_STATE(90.0f, G->army_walk2);
	// if(random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "soldier/idle.wav", 1, ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55583, "soldier/idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// ai_walk(1);};
	qc::ai_walk(1.0f);
}

// orig_mon_soldier.qc:62
void army_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_walk2, 3);
	// void()    army_walk2    =[    $prowl_2,    army_walk3    ] {ai_walk(1);};
	QCPP_STATE(91.0f, G->army_walk3);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362100, 1, qct::ai_walk);
}

// orig_mon_soldier.qc:63
void army_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_walk3, 3);
	// void()    army_walk3    =[    $prowl_3,    army_walk4    ] {ai_walk(1);};
	QCPP_STATE(92.0f, G->army_walk4);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362104, 1, qct::ai_walk);
}

// orig_mon_soldier.qc:64
void army_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_walk4, 3);
	// void()    army_walk4    =[    $prowl_4,    army_walk5    ] {ai_walk(1);};
	QCPP_STATE(93.0f, G->army_walk5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362108, 1, qct::ai_walk);
}

// orig_mon_soldier.qc:65
void army_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_walk5, 3);
	// void()    army_walk5    =[    $prowl_5,    army_walk6    ] {ai_walk(2);};
	QCPP_STATE(94.0f, G->army_walk6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(362112, 1, qct::ai_walk);
}

// orig_mon_soldier.qc:66
void army_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_walk6, 3);
	// void()    army_walk6    =[    $prowl_6,    army_walk7    ] {ai_walk(3);};
	QCPP_STATE(95.0f, G->army_walk7);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(362116, 1, qct::ai_walk);
}

// orig_mon_soldier.qc:67
void army_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_walk7, 3);
	// void()    army_walk7    =[    $prowl_7,    army_walk8    ] {ai_walk(4);};
	QCPP_STATE(96.0f, G->army_walk8);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(362120, 1, qct::ai_walk);
}

// orig_mon_soldier.qc:68
void army_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_walk8, 3);
	// void()    army_walk8    =[    $prowl_8,    army_walk9    ] {ai_walk(4);};
	QCPP_STATE(97.0f, G->army_walk9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(362124, 1, qct::ai_walk);
}

// orig_mon_soldier.qc:69
void army_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_walk9, 3);
	// void()    army_walk9    =[    $prowl_9,    army_walk10    ] {ai_walk(2);};
	QCPP_STATE(98.0f, G->army_walk10);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(362128, 1, qct::ai_walk);
}

// orig_mon_soldier.qc:70
void army_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_walk10, 3);
	// void()    army_walk10    =[    $prowl_10,    army_walk11    ] {ai_walk(2);};
	QCPP_STATE(99.0f, G->army_walk11);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(362132, 1, qct::ai_walk);
}

// orig_mon_soldier.qc:71
void army_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_walk11, 3);
	// void()    army_walk11    =[    $prowl_11,    army_walk12    ] {ai_walk(2);};
	QCPP_STATE(100.0f, G->army_walk12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(362136, 1, qct::ai_walk);
}

// orig_mon_soldier.qc:72
void army_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_walk12, 3);
	// void()    army_walk12    =[    $prowl_12,    army_walk13    ] {ai_walk(1);};
	QCPP_STATE(101.0f, G->army_walk13);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362140, 1, qct::ai_walk);
}

// orig_mon_soldier.qc:73
void army_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_walk13, 3);
	// void()    army_walk13    =[    $prowl_13,    army_walk14    ] {ai_walk(0);};
	QCPP_STATE(102.0f, G->army_walk14);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(362144, 1, qct::ai_walk);
}

// orig_mon_soldier.qc:74
void army_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_walk14, 3);
	// void()    army_walk14    =[    $prowl_14,    army_walk15    ] {ai_walk(1);};
	QCPP_STATE(103.0f, G->army_walk15);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362148, 1, qct::ai_walk);
}

// orig_mon_soldier.qc:75
void army_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_walk15, 3);
	// void()    army_walk15    =[    $prowl_15,    army_walk16    ] {ai_walk(1);};
	QCPP_STATE(104.0f, G->army_walk16);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362152, 1, qct::ai_walk);
}

// orig_mon_soldier.qc:76
void army_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_walk16, 3);
	// void()    army_walk16    =[    $prowl_16,    army_walk17    ] {ai_walk(1);};
	QCPP_STATE(105.0f, G->army_walk17);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362156, 1, qct::ai_walk);
}

// orig_mon_soldier.qc:77
void army_walk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_walk17, 3);
	// void()    army_walk17    =[    $prowl_17,    army_walk18    ] {ai_walk(3);};
	QCPP_STATE(106.0f, G->army_walk18);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(362160, 1, qct::ai_walk);
}

// orig_mon_soldier.qc:78
void army_walk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_walk18, 3);
	// void()    army_walk18    =[    $prowl_18,    army_walk19    ] {ai_walk(3);};
	QCPP_STATE(107.0f, G->army_walk19);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(362164, 1, qct::ai_walk);
}

// orig_mon_soldier.qc:79
void army_walk19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_walk19, 3);
	// void()    army_walk19    =[    $prowl_19,    army_walk20    ] {ai_walk(3);};
	QCPP_STATE(108.0f, G->army_walk20);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(362168, 1, qct::ai_walk);
}

// orig_mon_soldier.qc:80
void army_walk20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_walk20, 3);
	// void()    army_walk20    =[    $prowl_20,    army_walk21    ] {ai_walk(3);};
	QCPP_STATE(109.0f, G->army_walk21);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(362172, 1, qct::ai_walk);
}

// orig_mon_soldier.qc:81
void army_walk21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_walk21, 3);
	// void()    army_walk21    =[    $prowl_21,    army_walk22    ] {ai_walk(2);};
	QCPP_STATE(110.0f, G->army_walk22);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(362176, 1, qct::ai_walk);
}

// orig_mon_soldier.qc:82
void army_walk22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_walk22, 3);
	// void()    army_walk22    =[    $prowl_22,    army_walk23    ] {ai_walk(1);};
	QCPP_STATE(111.0f, G->army_walk23);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362180, 1, qct::ai_walk);
}

// orig_mon_soldier.qc:83
void army_walk23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_walk23, 3);
	// void()    army_walk23    =[    $prowl_23,    army_walk24    ] {ai_walk(1);};
	QCPP_STATE(112.0f, G->army_walk24);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362184, 1, qct::ai_walk);
}

// orig_mon_soldier.qc:84
void army_walk24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_walk24, 3);
	// void()    army_walk24    =[    $prowl_24,    army_walk1    ] {ai_walk(1);};
	QCPP_STATE(113.0f, G->army_walk1);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362188, 1, qct::ai_walk);
}

// orig_mon_soldier.qc:86
void army_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_run1, 2);
	bool t0;
	// void()    army_run1    =[    $run1,        army_run2    ] {
	QCPP_STATE(73.0f, G->army_run2);
	// if(random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "soldier/idle.wav", 1, ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55583, "soldier/idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// ai_run(11);};
	qc::ai_run(11.0f);
}

// orig_mon_soldier.qc:90
void army_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_run2, 3);
	// void()    army_run2    =[    $run2,        army_run3    ] {ai_run(15);};
	QCPP_STATE(74.0f, G->army_run3);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(362205, 1, qct::ai_run);
}

// orig_mon_soldier.qc:91
void army_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_run3, 3);
	// void()    army_run3    =[    $run3,        army_run4    ] {ai_run(10);};
	QCPP_STATE(75.0f, G->army_run4);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(362209, 1, qct::ai_run);
}

// orig_mon_soldier.qc:92
void army_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_run4, 3);
	// void()    army_run4    =[    $run4,        army_run5    ] {ai_run(10);};
	QCPP_STATE(76.0f, G->army_run5);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(362213, 1, qct::ai_run);
}

// orig_mon_soldier.qc:93
void army_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_run5, 3);
	// void()    army_run5    =[    $run5,        army_run6    ] {ai_run(8);};
	QCPP_STATE(77.0f, G->army_run6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(362217, 1, qct::ai_run);
}

// orig_mon_soldier.qc:94
void army_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_run6, 3);
	// void()    army_run6    =[    $run6,        army_run7    ] {ai_run(15);};
	QCPP_STATE(78.0f, G->army_run7);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(362221, 1, qct::ai_run);
}

// orig_mon_soldier.qc:95
void army_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_run7, 3);
	// void()    army_run7    =[    $run7,        army_run8    ] {ai_run(10);};
	QCPP_STATE(79.0f, G->army_run8);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(362225, 1, qct::ai_run);
}

// orig_mon_soldier.qc:96
void army_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_run8, 3);
	// void()    army_run8    =[    $run8,        army_run1    ] {ai_run(8);};
	QCPP_STATE(80.0f, G->army_run1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(362229, 1, qct::ai_run);
}

// orig_mon_soldier.qc:98
void army_atk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_atk1, 2);
	// void()    army_atk1    =[    $shoot1,    army_atk2    ] {ai_face();};
	QCPP_STATE(81.0f, G->army_atk2);
	QCPP_CALL(362232, 0, qct::ai_face);
}

// orig_mon_soldier.qc:99
void army_atk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_atk2, 2);
	// void()    army_atk2    =[    $shoot2,    army_atk3    ] {ai_face();};
	QCPP_STATE(82.0f, G->army_atk3);
	QCPP_CALL(362235, 0, qct::ai_face);
}

// orig_mon_soldier.qc:100
void army_atk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_atk3, 2);
	// void()    army_atk3    =[    $shoot3,    army_atk4    ] {ai_face();};
	QCPP_STATE(83.0f, G->army_atk4);
	QCPP_CALL(362238, 0, qct::ai_face);
}

// orig_mon_soldier.qc:101
void army_atk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_atk4, 2);
	// void()    army_atk4    =[    $shoot4,    army_atk5    ] {ai_face();};
	QCPP_STATE(84.0f, G->army_atk5);
	QCPP_CALL(362241, 0, qct::ai_face);
}

// orig_mon_soldier.qc:102
void army_atk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_atk5, 2);
	float t0;
	// void()    army_atk5    =[    $shoot5,    army_atk6    ] {ai_face();
	QCPP_STATE(85.0f, G->army_atk6);
	qc::ai_face();
	// if(VR_AimCone_Wait(army_atk5, VR_AIM_NARROW)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->army_atk5.num (), G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// army_fire();
	qc::army_fire();
	// self.effects = self.effects | EF_MUZZLEFLASH;};
	game::self ().set (&qfields::effects, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
}

// orig_mon_soldier.qc:106
void army_atk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_atk6, 2);
	// void()    army_atk6    =[    $shoot6,    army_atk7    ] {ai_face();army_burst();};
	QCPP_STATE(86.0f, G->army_atk7);
	QCPP_CALL(362258, 0, qct::ai_face);
	QCPP_CALL(362259, 0, qct::army_burst);
}

// orig_mon_soldier.qc:107
void army_atk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_atk7, 2);
	// void()    army_atk7    =[    $shoot7,    army_atk8    ] {ai_face();army_burst();SUB_CheckRefire (army_atk1);};
	QCPP_STATE(87.0f, G->army_atk8);
	QCPP_CALL(362262, 0, qct::ai_face);
	QCPP_CALL(362263, 0, qct::army_burst);
	I(OFS_PARM0) = G->army_atk1.num ();
	QCPP_CALL(362265, 1, qct::SUB_CheckRefire);
}

// orig_mon_soldier.qc:108
void army_atk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_atk8, 2);
	// void()    army_atk8    =[    $shoot8,    army_atk9    ] {ai_face();};
	QCPP_STATE(88.0f, G->army_atk9);
	QCPP_CALL(362268, 0, qct::ai_face);
}

// orig_mon_soldier.qc:109
void army_atk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_atk9, 2);
	// void()    army_atk9    =[    $shoot9,    army_run1    ] {ai_face();};
	QCPP_STATE(89.0f, G->army_run1);
	QCPP_CALL(362271, 0, qct::ai_face);
}

// orig_mon_soldier.qc:112
void army_shove1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_shove1, 2);
	// void()    army_shove1    =[    $shove1,    army_shove2    ] {ai_face();};
	QCPP_STATE(114.0f, G->army_shove2);
	QCPP_CALL(362274, 0, qct::ai_face);
}

// orig_mon_soldier.qc:113
void army_shove2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_shove2, 2);
	// void()    army_shove2    =[    $shove2,    army_shove3    ] {ai_face();};
	QCPP_STATE(115.0f, G->army_shove3);
	QCPP_CALL(362277, 0, qct::ai_face);
}

// orig_mon_soldier.qc:114
void army_shove3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_shove3, 2);
	// void()    army_shove3    =[    $shove3,    army_shove4    ] {ai_face();};
	QCPP_STATE(116.0f, G->army_shove4);
	QCPP_CALL(362280, 0, qct::ai_face);
}

// orig_mon_soldier.qc:115
void army_shove4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_shove4, 2);
	// void()    army_shove4    =[    $shove4,    army_shove5    ] {VR_EnemyShove_Hit();};
	QCPP_STATE(117.0f, G->army_shove5);
	QCPP_CALL(362283, 0, qct::VR_EnemyShove_Hit);
}

// orig_mon_soldier.qc:116
void army_shove5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_shove5, 2);
	// void()    army_shove5    =[    $shove5,    army_shove6    ] {};
	QCPP_STATE(118.0f, G->army_shove6);
}

// orig_mon_soldier.qc:117
void army_shove6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_shove6, 2);
	// void()    army_shove6    =[    $shove6,    army_run1    ] {};
	QCPP_STATE(119.0f, G->army_run1);
}

// orig_mon_soldier.qc:120
void army_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_pain1, 2);
	// void()    army_pain1    =[    $pain1,        army_pain2    ] {};
	QCPP_STATE(40.0f, G->army_pain2);
}

// orig_mon_soldier.qc:121
void army_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_pain2, 2);
	// void()    army_pain2    =[    $pain2,        army_pain3    ] {};
	QCPP_STATE(41.0f, G->army_pain3);
}

// orig_mon_soldier.qc:122
void army_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_pain3, 2);
	// void()    army_pain3    =[    $pain3,        army_pain4    ] {};
	QCPP_STATE(42.0f, G->army_pain4);
}

// orig_mon_soldier.qc:123
void army_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_pain4, 2);
	// void()    army_pain4    =[    $pain4,        army_pain5    ] {};
	QCPP_STATE(43.0f, G->army_pain5);
}

// orig_mon_soldier.qc:124
void army_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_pain5, 2);
	// void()    army_pain5    =[    $pain5,        army_pain6    ] {};
	QCPP_STATE(44.0f, G->army_pain6);
}

// orig_mon_soldier.qc:125
void army_pain6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_pain6, 3);
	// void()    army_pain6    =[    $pain6,        army_run1    ] {ai_pain(1);};
	QCPP_STATE(45.0f, G->army_run1);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362301, 1, qct::ai_pain);
}

// orig_mon_soldier.qc:127
void army_painb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_painb1, 2);
	// void()    army_painb1    =[    $painb1,    army_painb2    ] {};
	QCPP_STATE(46.0f, G->army_painb2);
}

// orig_mon_soldier.qc:128
void army_painb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_painb2, 3);
	// void()    army_painb2    =[    $painb2,    army_painb3    ] {ai_painforward(13);};
	QCPP_STATE(47.0f, G->army_painb3);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(362307, 1, qct::ai_painforward);
}

// orig_mon_soldier.qc:129
void army_painb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_painb3, 3);
	// void()    army_painb3    =[    $painb3,    army_painb4    ] {ai_painforward(9);};
	QCPP_STATE(48.0f, G->army_painb4);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(362311, 1, qct::ai_painforward);
}

// orig_mon_soldier.qc:130
void army_painb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_painb4, 2);
	// void()    army_painb4    =[    $painb4,    army_painb5    ] {};
	QCPP_STATE(49.0f, G->army_painb5);
}

// orig_mon_soldier.qc:131
void army_painb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_painb5, 2);
	// void()    army_painb5    =[    $painb5,    army_painb6    ] {};
	QCPP_STATE(50.0f, G->army_painb6);
}

// orig_mon_soldier.qc:132
void army_painb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_painb6, 2);
	// void()    army_painb6    =[    $painb6,    army_painb7    ] {};
	QCPP_STATE(51.0f, G->army_painb7);
}

// orig_mon_soldier.qc:133
void army_painb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_painb7, 2);
	// void()    army_painb7    =[    $painb7,    army_painb8    ] {};
	QCPP_STATE(52.0f, G->army_painb8);
}

// orig_mon_soldier.qc:134
void army_painb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_painb8, 2);
	// void()    army_painb8    =[    $painb8,    army_painb9    ] {};
	QCPP_STATE(53.0f, G->army_painb9);
}

// orig_mon_soldier.qc:135
void army_painb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_painb9, 2);
	// void()    army_painb9    =[    $painb9,    army_painb10] {};
	QCPP_STATE(54.0f, G->army_painb10);
}

// orig_mon_soldier.qc:136
void army_painb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_painb10, 2);
	// void()    army_painb10=[    $painb10,    army_painb11] {};
	QCPP_STATE(55.0f, G->army_painb11);
}

// orig_mon_soldier.qc:137
void army_painb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_painb11, 2);
	// void()    army_painb11=[    $painb11,    army_painb12] {};
	QCPP_STATE(56.0f, G->army_painb12);
}

// orig_mon_soldier.qc:138
void army_painb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_painb12, 3);
	// void()    army_painb12=[    $painb12,    army_painb13] {ai_pain(2);};
	QCPP_STATE(57.0f, G->army_painb13);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(362331, 1, qct::ai_pain);
}

// orig_mon_soldier.qc:139
void army_painb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_painb13, 2);
	// void()    army_painb13=[    $painb13,    army_painb14] {};
	QCPP_STATE(58.0f, G->army_painb14);
}

// orig_mon_soldier.qc:140
void army_painb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_painb14, 2);
	// void()    army_painb14=[    $painb14,    army_run1    ] {};
	QCPP_STATE(59.0f, G->army_run1);
}

// orig_mon_soldier.qc:142
void army_painc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_painc1, 2);
	// void()    army_painc1    =[    $painc1,    army_painc2    ] {};
	QCPP_STATE(60.0f, G->army_painc2);
}

// orig_mon_soldier.qc:143
void army_painc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_painc2, 3);
	// void()    army_painc2    =[    $painc2,    army_painc3    ] {ai_pain(1);};
	QCPP_STATE(61.0f, G->army_painc3);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362341, 1, qct::ai_pain);
}

// orig_mon_soldier.qc:144
void army_painc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_painc3, 2);
	// void()    army_painc3    =[    $painc3,    army_painc4    ] {};
	QCPP_STATE(62.0f, G->army_painc4);
}

// orig_mon_soldier.qc:145
void army_painc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_painc4, 2);
	// void()    army_painc4    =[    $painc4,    army_painc5    ] {};
	QCPP_STATE(63.0f, G->army_painc5);
}

// orig_mon_soldier.qc:146
void army_painc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_painc5, 3);
	// void()    army_painc5    =[    $painc5,    army_painc6    ] {ai_painforward(1);};
	QCPP_STATE(64.0f, G->army_painc6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362349, 1, qct::ai_painforward);
}

// orig_mon_soldier.qc:147
void army_painc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_painc6, 3);
	// void()    army_painc6    =[    $painc6,    army_painc7    ] {ai_painforward(1);};
	QCPP_STATE(65.0f, G->army_painc7);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362353, 1, qct::ai_painforward);
}

// orig_mon_soldier.qc:148
void army_painc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_painc7, 2);
	// void()    army_painc7    =[    $painc7,    army_painc8    ] {};
	QCPP_STATE(66.0f, G->army_painc8);
}

// orig_mon_soldier.qc:149
void army_painc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_painc8, 3);
	// void()    army_painc8    =[    $painc8,    army_painc9    ] {ai_pain(1);};
	QCPP_STATE(67.0f, G->army_painc9);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362359, 1, qct::ai_pain);
}

// orig_mon_soldier.qc:150
void army_painc9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_painc9, 3);
	// void()    army_painc9    =[    $painc9,    army_painc10] {ai_painforward(4);};
	QCPP_STATE(68.0f, G->army_painc10);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(362363, 1, qct::ai_painforward);
}

// orig_mon_soldier.qc:151
void army_painc10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_painc10, 3);
	// void()    army_painc10=[    $painc10,    army_painc11] {ai_painforward(3);};
	QCPP_STATE(69.0f, G->army_painc11);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(362367, 1, qct::ai_painforward);
}

// orig_mon_soldier.qc:152
void army_painc11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_painc11, 3);
	// void()    army_painc11=[    $painc11,    army_painc12] {ai_painforward(6);};
	QCPP_STATE(70.0f, G->army_painc12);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(362371, 1, qct::ai_painforward);
}

// orig_mon_soldier.qc:153
void army_painc12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_painc12, 3);
	// void()    army_painc12=[    $painc12,    army_painc13] {ai_painforward(8);};
	QCPP_STATE(71.0f, G->army_painc13);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(362375, 1, qct::ai_painforward);
}

// orig_mon_soldier.qc:154
void army_painc13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_painc13, 2);
	// void()    army_painc13=[    $painc13,    army_run1] {};
	QCPP_STATE(72.0f, G->army_run1);
}

// orig_mon_soldier.qc:157
void army_pain (int, float damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_pain, 3);
	const Ent self = game::self ();
	float r, t0;
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// if(MG3_ShrugsOff(100, damage))
	t0 = qc::MG3_ShrugsOff(100.0f, damage) != 0.0f;
	if (QI(t0))
	{
		// return; // QVR: Dawn of the Machine's skill 3 (vr_mg3_bn.qc)
		return;
	}
	// r = random();
	r = qbi::random();
	// if(r < 0.2)
	if (r < 0.200000003f)
	{
		// self.pain_finished = time + 0.6;
		self.set (&qfields::pain_finished, G->time + 0.600000024f);
		// army_pain1();
		qc::army_pain1();
		// sound(self, CHAN_VOICE, "soldier/pain1.wav", 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55584, "soldier/pain1.wav"), 1.0f, G->TRUE_);
		// };
		return;
	}
	// else if(r < 0.6)
	if (r < 0.600000024f)
	{
		// self.pain_finished = time + 1.1;
		self.set (&qfields::pain_finished, G->time + 1.10000002f);
		// army_painb1();
		qc::army_painb1();
		// sound(self, CHAN_VOICE, "soldier/pain2.wav", 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55585, "soldier/pain2.wav"), 1.0f, G->TRUE_);
		// };
		return;
	}
	// self.pain_finished = time + 1.1;
	self.set (&qfields::pain_finished, G->time + 1.10000002f);
	// army_painc1();
	qc::army_painc1();
	// sound(self, CHAN_VOICE, "soldier/pain2.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55585, "soldier/pain2.wav"), 1.0f, G->TRUE_);
	// };
}

// orig_mon_soldier.qc:195
void army_burst_round ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_burst_round, 1);
	glm::vec3 dir, v0;
	// ai_face();
	qc::ai_face();
	// if(self.enemy == world)
	if (E(G->self)->enemy == G->world)
	{
		// return;
		return;
	}
	// sound(self, CHAN_AUTO, VR_BurstSound(), 1, ATTN_NORM); // (not its weapon channel: each round's tail rings on)
	I(OFS_RETURN) = qc::VR_BurstSound();
	qc::sound(G->self.ofs (), G->cVR_OffHand, QI(F(OFS_RETURN)), 1.0f, G->TRUE_);
	// dir = self.enemy.origin - self.enemy.velocity * 0.2; // as the shotgun: aimed a little behind a moving target
	v0 = E(E(G->self)->enemy)->origin;
	dir = v0 - (E(E(G->self)->enemy)->velocity * 0.200000003f);
	// dir = normalize(dir - self.origin);
	dir = qbi::normalize(dir - E(G->self)->origin);
	// vr_pellet_damage = cvar_hget(cvarh_vr_grunt_burst_damage);
	G->vr_pellet_damage = qbi::cvar_hget(G->cvarh_vr_grunt_burst_damage);
	// EnemyFireBullets(1, dir, VR_GRUNT_BURST_SPREAD);
	qc::EnemyFireBullets(1.0f, dir, G->VR_GRUNT_BURST_SPREAD_);
	// vr_pellet_damage = 0;
	G->vr_pellet_damage = 0.0f;
	// vr_agr_shots_grunt = vr_agr_shots_grunt + 1; // (the tests: vr_armedrepl_test.qc)
	G->vr_agr_shots_grunt = G->vr_agr_shots_grunt + 1.0f;
	// self.damage_weapon = IT_SHOTGUN; // HONEY
	game::self ().set (&qfields::damage_weapon, G->TRUE_);
	// };
}

// orig_mon_soldier.qc:215
void army_burst ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_burst, 2);
	float t0;
	// if(!cvar_hget(cvarh_vr_grunt_burst))
	t0 = qbi::cvar_hget(G->cvarh_vr_grunt_burst);
	if (!QI(t0))
	{
		// return;
		return;
	}
	// army_burst_round();
	qc::army_burst_round();
	// self.effects = self.effects | EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// };
}

// orig_mon_soldier.qc:225
void army_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_fire, 2);
	float t0;
	int en;
	glm::vec3 dir;
	// if(cvar_hget(cvarh_vr_grunt_burst))
	t0 = qbi::cvar_hget(G->cvarh_vr_grunt_burst) != 0.0f;
	if (QI(t0))
	{
		// army_burst_round();
		qc::army_burst_round();
		// return;
		return;
	}
	// ai_face();
	qc::ai_face();
	// sound(self, CHAN_WEAPON, "soldier/sattck1.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(55586, "soldier/sattck1.wav"), 1.0f, G->TRUE_);
	// en = self.enemy;
	en = E(G->self)->enemy.ofs ();
	// dir = en.origin - en.velocity*0.2;
	dir = E(en)->origin - (E(en)->velocity * 0.200000003f);
	// dir = normalize(dir - self.origin);
	dir = qbi::normalize(dir - E(G->self)->origin);
	// EnemyFireBullets(4, dir, '0.1 0.1 0');
	qc::EnemyFireBullets(4.0f, dir, glm::vec3(0.100000001f, 0.100000001f, 0.0f));
	// vr_agr_shots_grunt = vr_agr_shots_grunt + 1; // (the tests: vr_armedrepl_test.qc)
	G->vr_agr_shots_grunt = G->vr_agr_shots_grunt + 1.0f;
	// self.damage_weapon = IT_SHOTGUN;
	game::self ().set (&qfields::damage_weapon, G->TRUE_);
	// };
}

// orig_mon_soldier.qc:256
void SoldierDrop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SoldierDrop, 1);
	const Ent self = game::self ();
	int entPlayer, t0;
	// entPlayer = FindEntPlayerForDrop();
	entPlayer = qc::FindEntPlayerForDrop();
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// if(VR_AG_SoldierDrop())
	t0 = QI(qc::VR_AG_SoldierDrop() != 0.0f);
	if (t0)
	{
		// return; // VR: an armed grunt's loot: its reserve's ammo (vr_armedgrunt.qc; its weapon fell as it died)
		return;
	}
	// if(self.vr_dummy_dead)
	if (self->vr_dummy_dead != 0.0f)
	{
		// return; // VR: the firing range's training dummy killed as a grunt (vr_dummy.qc): no loot
		return;
	}
	// self.ammo_shells = 5;
	self.set (&qfields::ammo_shells, 5.0f);
	// DropBackpack();
	qc::DropBackpack();
	// if(entPlayer != world && ShouldDropEnemyWpn(0.45))
	t0 = QI(entPlayer != G->world.ofs ());
	if (t0)
	{
		F(OFS_RETURN) = qc::ShouldDropEnemyWpn(0.449999988f);
	}
	if (QF(t0) && F(OFS_RETURN))
	{
		// if(!TryEnemyDrop(self, entPlayer, WID_AXE, 0.2))
		t0 = QI(qc::TryEnemyDrop(G->self.ofs (), entPlayer, 2.0f, 0.200000003f));
		if (!t0)
		{
			// if(!TryEnemyDrop(self, entPlayer, WID_SHOTGUN, 0.4))
			t0 = QI(qc::TryEnemyDrop(G->self.ofs (), entPlayer, 4.0f, 0.400000006f));
			if (!t0)
			{
				// if(!TryEnemyDrop(self, entPlayer, WID_SUPER_SHOTGUN, 0.6))
				t0 = QI(qc::TryEnemyDrop(G->self.ofs (), entPlayer, 5.0f, 0.600000024f));
				if (!t0)
				{
				}
				// }
			}
		}
	}
}

// orig_mon_soldier.qc:281
void army_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_die1, 2);
	// void()    army_die1    =[    $death1,    army_die2    ] {};
	QCPP_STATE(8.0f, G->army_die2);
}

// orig_mon_soldier.qc:282
void army_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_die2, 2);
	// void()    army_die2    =[    $death2,    army_die3    ] {};
	QCPP_STATE(9.0f, G->army_die3);
}

// orig_mon_soldier.qc:283
void army_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_die3, 2);
	// void()    army_die3    =[    $death3,    army_die4    ]
	QCPP_STATE(10.0f, G->army_die4);
	// SoldierDrop();
	QCPP_CALL(362551, 0, qct::SoldierDrop);
	// };
}

// orig_mon_soldier.qc:287
void army_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_die4, 2);
	// void()    army_die4    =[    $death4,    army_die5    ] {};
	QCPP_STATE(11.0f, G->army_die5);
}

// orig_mon_soldier.qc:288
void army_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_die5, 2);
	// void()    army_die5    =[    $death5,    army_die6    ] {};
	QCPP_STATE(12.0f, G->army_die6);
}

// orig_mon_soldier.qc:289
void army_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_die6, 2);
	// void()    army_die6    =[    $death6,    army_die7    ] {};
	QCPP_STATE(13.0f, G->army_die7);
}

// orig_mon_soldier.qc:290
void army_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_die7, 2);
	// void()    army_die7    =[    $death7,    army_die8    ] {};
	QCPP_STATE(14.0f, G->army_die8);
}

// orig_mon_soldier.qc:291
void army_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_die8, 2);
	// void()    army_die8    =[    $death8,    army_die9    ] {};
	QCPP_STATE(15.0f, G->army_die9);
}

// orig_mon_soldier.qc:292
void army_die9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_die9, 2);
	// void()    army_die9    =[    $death9,    army_die10    ] {};
	QCPP_STATE(16.0f, G->army_die10);
}

// orig_mon_soldier.qc:293
void army_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_die10, 2);
	// void()    army_die10    =[    $death10,    army_die10    ] {monster_check_remove_corpse();};
	QCPP_STATE(17.0f, G->army_die10);
	QCPP_CALL(362566, 0, qct::monster_check_remove_corpse);
}

// orig_mon_soldier.qc:295
void army_cdie1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_cdie1, 2);
	// void()    army_cdie1    =[    $deathc1,    army_cdie2    ] {};
	QCPP_STATE(18.0f, G->army_cdie2);
}

// orig_mon_soldier.qc:296
void army_cdie2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_cdie2, 3);
	// void()    army_cdie2    =[    $deathc2,    army_cdie3    ] {ai_back(5);};
	QCPP_STATE(19.0f, G->army_cdie3);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(362572, 1, qct::ai_back);
}

// orig_mon_soldier.qc:297
void army_cdie3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_cdie3, 2);
	// void()    army_cdie3    =[    $deathc3,    army_cdie4    ]
	QCPP_STATE(20.0f, G->army_cdie4);
	// SoldierDrop();
	QCPP_CALL(362575, 0, qct::SoldierDrop);
	// ai_back(4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(362577, 1, qct::ai_back);
	// };
}

// orig_mon_soldier.qc:302
void army_cdie4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_cdie4, 3);
	// void()    army_cdie4    =[    $deathc4,    army_cdie5    ] {ai_back(13);};
	QCPP_STATE(21.0f, G->army_cdie5);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(362581, 1, qct::ai_back);
}

// orig_mon_soldier.qc:303
void army_cdie5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_cdie5, 3);
	// void()    army_cdie5    =[    $deathc5,    army_cdie6    ] {ai_back(3);};
	QCPP_STATE(22.0f, G->army_cdie6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(362585, 1, qct::ai_back);
}

// orig_mon_soldier.qc:304
void army_cdie6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_cdie6, 3);
	// void()    army_cdie6    =[    $deathc6,    army_cdie7    ] {ai_back(4);};
	QCPP_STATE(23.0f, G->army_cdie7);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(362589, 1, qct::ai_back);
}

// orig_mon_soldier.qc:305
void army_cdie7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_cdie7, 2);
	// void()    army_cdie7    =[    $deathc7,    army_cdie8    ] {};
	QCPP_STATE(24.0f, G->army_cdie8);
}

// orig_mon_soldier.qc:306
void army_cdie8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_cdie8, 2);
	// void()    army_cdie8    =[    $deathc8,    army_cdie9    ] {};
	QCPP_STATE(25.0f, G->army_cdie9);
}

// orig_mon_soldier.qc:307
void army_cdie9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_cdie9, 2);
	// void()    army_cdie9    =[    $deathc9,    army_cdie10    ] {};
	QCPP_STATE(26.0f, G->army_cdie10);
}

// orig_mon_soldier.qc:308
void army_cdie10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_cdie10, 2);
	// void()    army_cdie10    =[    $deathc10,    army_cdie11    ] {};
	QCPP_STATE(27.0f, G->army_cdie11);
}

// orig_mon_soldier.qc:309
void army_cdie11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_cdie11, 2);
	// void()    army_cdie11    =[    $deathc11,    army_cdie11    ] {monster_check_remove_corpse();};
	QCPP_STATE(28.0f, G->army_cdie11);
	QCPP_CALL(362600, 0, qct::monster_check_remove_corpse);
}

// orig_mon_soldier.qc:313
void army_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::army_die, 1);
	const Ent self = game::self ();
	float t0;
	// if(!VR_AG_Dying())
	t0 = qc::VR_AG_Dying();
	if (!QI(t0))
	{
		// VR_DropEnemyGun(WID_GRUNTGUN);
		qc::VR_DropEnemyGun(15.0f);
	}
	// if(self.health < -35)
	if (self->health < -35.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(53745, "player/udeath.wav"), 1.0f, G->TRUE_);
		// ThrowHead ("progs/h_guard.mdl", self.health);
		qc::ThrowHead(QSTR(53705, "progs/h_guard.mdl"), self->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib(QSTR(53702, "progs/gib1.mdl"), self->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib(QSTR(53703, "progs/gib2.mdl"), self->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib(QSTR(53704, "progs/gib3.mdl"), self->health);
		// SoldierDrop();
		qc::SoldierDrop();
		// return;
		return;
	}
	// sound(self, CHAN_VOICE, "soldier/death1.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55582, "soldier/death1.wav"), 1.0f, G->TRUE_);
	// if(random() < 0.5)
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		// army_die1();
		qc::army_die1();
		// };
		return;
	}
	// army_cdie1();
	qc::army_cdie1();
	// };
}

// orig_mon_soldier.qc:343
void monster_army_precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_army_precache, 2);
	// precache_model("progs/soldier.mdl");
	I(OFS_PARM0) = QSTR(55480, "progs/soldier.mdl");
	QCPP_BUILTIN(362644, 1, 19); // precache_model
	// precache_model("progs/h_guard.mdl");
	I(OFS_PARM0) = QSTR(53705, "progs/h_guard.mdl");
	QCPP_BUILTIN(362646, 1, 19); // precache_model
	// precache_model("progs/gib1.mdl");
	I(OFS_PARM0) = QSTR(53702, "progs/gib1.mdl");
	QCPP_BUILTIN(362648, 1, 19); // precache_model
	// precache_model("progs/gib2.mdl");
	I(OFS_PARM0) = QSTR(53703, "progs/gib2.mdl");
	QCPP_BUILTIN(362650, 1, 19); // precache_model
	// precache_model("progs/gib3.mdl");
	I(OFS_PARM0) = QSTR(53704, "progs/gib3.mdl");
	QCPP_BUILTIN(362652, 1, 19); // precache_model
	// precache_sound("soldier/death1.wav");
	I(OFS_PARM0) = QSTR(55582, "soldier/death1.wav");
	QCPP_BUILTIN(362654, 1, 18); // precache_sound
	// precache_sound("soldier/idle.wav");
	I(OFS_PARM0) = QSTR(55583, "soldier/idle.wav");
	QCPP_BUILTIN(362656, 1, 18); // precache_sound
	// precache_sound("soldier/pain1.wav");
	I(OFS_PARM0) = QSTR(55584, "soldier/pain1.wav");
	QCPP_BUILTIN(362658, 1, 18); // precache_sound
	// precache_sound("soldier/pain2.wav");
	I(OFS_PARM0) = QSTR(55585, "soldier/pain2.wav");
	QCPP_BUILTIN(362660, 1, 18); // precache_sound
	// precache_sound("soldier/sattck1.wav");
	I(OFS_PARM0) = QSTR(55586, "soldier/sattck1.wav");
	QCPP_BUILTIN(362662, 1, 18); // precache_sound
	// precache_sound("soldier/sight1.wav");
	I(OFS_PARM0) = QSTR(53652, "soldier/sight1.wav");
	QCPP_BUILTIN(362664, 1, 18); // precache_sound
	// precache_sound("player/udeath.wav");        // gib death
	I(OFS_PARM0) = QSTR(53745, "player/udeath.wav");
	QCPP_BUILTIN(362666, 1, 18); // precache_sound
	// }
}

/*QUAKED monster_army (1 0 0) (-16 -16 -24) (16 16 40) Ambush
*/
// orig_mon_soldier.qc:364
void monster_army ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_army, 1);
	float t1 = F(86274); // (read before written on a path: the VM's slot)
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
	// if(VR_AGR_Replace(0)) return; // VR: its armed version in its place, its own rifle (vr_agrunt_repl: vr_armedrepl.qc)
	t0 = qc::VR_AGR_Replace(0.0f) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// monster_army_precache();
	qc::monster_army_precache();
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)) && !self.cnt){
	t0 = !qc::VR_OtherFlags();
	if (QI(t0))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->FL_FORCEGRABBABLE_);
	}
	if ((t0 && t1) && !E(G->self)->cnt)
	{
		// self.cnt = -1;
		game::self ().set (&qfields::cnt, -1.0f);
	}
	// self.health = 30;
	game::self ().set (&qfields::health, 30.0f);
	// self.th_stand = army_stand1;
	game::self ().set (&qfields::th_stand, G->army_stand1);
	// self.th_walk = army_walk1;
	game::self ().set (&qfields::th_walk, G->army_walk1);
	// self.th_run = army_run1;
	game::self ().set (&qfields::th_run, G->army_run1);
	// self.th_missile = army_atk1;
	game::self ().set (&qfields::th_missile, G->army_atk1);
	// self.th_vrshove = army_shove1;
	game::self ().set (&qfields::th_vrshove, G->army_shove1);
	// self.th_pain = army_pain;
	game::self ().set (&qfields::th_pain, G->army_pain);
	// self.th_die = army_die;
	game::self ().set (&qfields::th_die, G->army_die);
	// monster_add_to_counter();
	qc::monster_add_to_counter();
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)))
	if (!qc::VR_OtherFlags() && (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_))
	{
		// self.use = army_start;
		game::self ().set (&qfields::use, G->army_start);
		// return;
		return;
	}
	// self.solid = SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/soldier.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55480, "progs/soldier.mdl"));
	// setsize(self, '-12 -12 -24', '12 12 27');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-12.0f, -12.0f, -24.0f), glm::vec3(12.0f, 12.0f, 27.0f));
	// VR_Knockdown_SetupOwn(cvarh_vr_knockdown_chance_army, $painb7, army_painb7); // VR: knocked down (vr_knockdown.qc): sat on the floor: painb7 on rises
	qc::VR_Knockdown_SetupOwn(G->cvarh_vr_knockdown_chance_army, 52.0f, G->army_painb7.num ());
	// walkmonster_start();
	qc::walkmonster_start();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void army_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::army_stand1 ();
	QCPP_DONEG();
}
void army_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::army_stand2 ();
	QCPP_DONEG();
}
void army_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::army_stand3 ();
	QCPP_DONEG();
}
void army_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::army_stand4 ();
	QCPP_DONEG();
}
void army_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::army_stand5 ();
	QCPP_DONEG();
}
void army_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::army_stand6 ();
	QCPP_DONEG();
}
void army_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::army_stand7 ();
	QCPP_DONEG();
}
void army_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::army_stand8 ();
	QCPP_DONEG();
}
void army_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::army_walk1 ();
	QCPP_DONEG();
}
void army_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::army_walk2 ();
	QCPP_DONEG();
}
void army_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::army_walk3 ();
	QCPP_DONEG();
}
void army_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::army_walk4 ();
	QCPP_DONEG();
}
void army_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::army_walk5 ();
	QCPP_DONEG();
}
void army_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::army_walk6 ();
	QCPP_DONEG();
}
void army_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::army_walk7 ();
	QCPP_DONEG();
}
void army_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::army_walk8 ();
	QCPP_DONEG();
}
void army_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::army_walk9 ();
	QCPP_DONEG();
}
void army_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::army_walk10 ();
	QCPP_DONEG();
}
void army_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::army_walk11 ();
	QCPP_DONEG();
}
void army_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::army_walk12 ();
	QCPP_DONEG();
}
void army_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::army_walk13 ();
	QCPP_DONEG();
}
void army_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::army_walk14 ();
	QCPP_DONEG();
}
void army_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::army_walk15 ();
	QCPP_DONEG();
}
void army_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::army_walk16 ();
	QCPP_DONEG();
}
void army_walk17 ()
{
	float *const qg = qcvm->globals;
	qc::army_walk17 ();
	QCPP_DONEG();
}
void army_walk18 ()
{
	float *const qg = qcvm->globals;
	qc::army_walk18 ();
	QCPP_DONEG();
}
void army_walk19 ()
{
	float *const qg = qcvm->globals;
	qc::army_walk19 ();
	QCPP_DONEG();
}
void army_walk20 ()
{
	float *const qg = qcvm->globals;
	qc::army_walk20 ();
	QCPP_DONEG();
}
void army_walk21 ()
{
	float *const qg = qcvm->globals;
	qc::army_walk21 ();
	QCPP_DONEG();
}
void army_walk22 ()
{
	float *const qg = qcvm->globals;
	qc::army_walk22 ();
	QCPP_DONEG();
}
void army_walk23 ()
{
	float *const qg = qcvm->globals;
	qc::army_walk23 ();
	QCPP_DONEG();
}
void army_walk24 ()
{
	float *const qg = qcvm->globals;
	qc::army_walk24 ();
	QCPP_DONEG();
}
void army_run1 ()
{
	float *const qg = qcvm->globals;
	qc::army_run1 ();
	QCPP_DONEG();
}
void army_run2 ()
{
	float *const qg = qcvm->globals;
	qc::army_run2 ();
	QCPP_DONEG();
}
void army_run3 ()
{
	float *const qg = qcvm->globals;
	qc::army_run3 ();
	QCPP_DONEG();
}
void army_run4 ()
{
	float *const qg = qcvm->globals;
	qc::army_run4 ();
	QCPP_DONEG();
}
void army_run5 ()
{
	float *const qg = qcvm->globals;
	qc::army_run5 ();
	QCPP_DONEG();
}
void army_run6 ()
{
	float *const qg = qcvm->globals;
	qc::army_run6 ();
	QCPP_DONEG();
}
void army_run7 ()
{
	float *const qg = qcvm->globals;
	qc::army_run7 ();
	QCPP_DONEG();
}
void army_run8 ()
{
	float *const qg = qcvm->globals;
	qc::army_run8 ();
	QCPP_DONEG();
}
void army_atk1 ()
{
	float *const qg = qcvm->globals;
	qc::army_atk1 ();
	QCPP_DONEG();
}
void army_atk2 ()
{
	float *const qg = qcvm->globals;
	qc::army_atk2 ();
	QCPP_DONEG();
}
void army_atk3 ()
{
	float *const qg = qcvm->globals;
	qc::army_atk3 ();
	QCPP_DONEG();
}
void army_atk4 ()
{
	float *const qg = qcvm->globals;
	qc::army_atk4 ();
	QCPP_DONEG();
}
void army_atk5 ()
{
	float *const qg = qcvm->globals;
	qc::army_atk5 ();
	QCPP_DONEG();
}
void army_atk6 ()
{
	float *const qg = qcvm->globals;
	qc::army_atk6 ();
	QCPP_DONEG();
}
void army_atk7 ()
{
	float *const qg = qcvm->globals;
	qc::army_atk7 ();
	QCPP_DONEG();
}
void army_atk8 ()
{
	float *const qg = qcvm->globals;
	qc::army_atk8 ();
	QCPP_DONEG();
}
void army_atk9 ()
{
	float *const qg = qcvm->globals;
	qc::army_atk9 ();
	QCPP_DONEG();
}
void army_shove1 ()
{
	float *const qg = qcvm->globals;
	qc::army_shove1 ();
	QCPP_DONEG();
}
void army_shove2 ()
{
	float *const qg = qcvm->globals;
	qc::army_shove2 ();
	QCPP_DONEG();
}
void army_shove3 ()
{
	float *const qg = qcvm->globals;
	qc::army_shove3 ();
	QCPP_DONEG();
}
void army_shove4 ()
{
	float *const qg = qcvm->globals;
	qc::army_shove4 ();
	QCPP_DONEG();
}
void army_shove5 ()
{
	float *const qg = qcvm->globals;
	qc::army_shove5 ();
	QCPP_DONEG();
}
void army_shove6 ()
{
	float *const qg = qcvm->globals;
	qc::army_shove6 ();
	QCPP_DONEG();
}
void army_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::army_pain1 ();
	QCPP_DONEG();
}
void army_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::army_pain2 ();
	QCPP_DONEG();
}
void army_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::army_pain3 ();
	QCPP_DONEG();
}
void army_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::army_pain4 ();
	QCPP_DONEG();
}
void army_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::army_pain5 ();
	QCPP_DONEG();
}
void army_pain6 ()
{
	float *const qg = qcvm->globals;
	qc::army_pain6 ();
	QCPP_DONEG();
}
void army_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::army_painb1 ();
	QCPP_DONEG();
}
void army_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::army_painb2 ();
	QCPP_DONEG();
}
void army_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::army_painb3 ();
	QCPP_DONEG();
}
void army_painb4 ()
{
	float *const qg = qcvm->globals;
	qc::army_painb4 ();
	QCPP_DONEG();
}
void army_painb5 ()
{
	float *const qg = qcvm->globals;
	qc::army_painb5 ();
	QCPP_DONEG();
}
void army_painb6 ()
{
	float *const qg = qcvm->globals;
	qc::army_painb6 ();
	QCPP_DONEG();
}
void army_painb7 ()
{
	float *const qg = qcvm->globals;
	qc::army_painb7 ();
	QCPP_DONEG();
}
void army_painb8 ()
{
	float *const qg = qcvm->globals;
	qc::army_painb8 ();
	QCPP_DONEG();
}
void army_painb9 ()
{
	float *const qg = qcvm->globals;
	qc::army_painb9 ();
	QCPP_DONEG();
}
void army_painb10 ()
{
	float *const qg = qcvm->globals;
	qc::army_painb10 ();
	QCPP_DONEG();
}
void army_painb11 ()
{
	float *const qg = qcvm->globals;
	qc::army_painb11 ();
	QCPP_DONEG();
}
void army_painb12 ()
{
	float *const qg = qcvm->globals;
	qc::army_painb12 ();
	QCPP_DONEG();
}
void army_painb13 ()
{
	float *const qg = qcvm->globals;
	qc::army_painb13 ();
	QCPP_DONEG();
}
void army_painb14 ()
{
	float *const qg = qcvm->globals;
	qc::army_painb14 ();
	QCPP_DONEG();
}
void army_painc1 ()
{
	float *const qg = qcvm->globals;
	qc::army_painc1 ();
	QCPP_DONEG();
}
void army_painc2 ()
{
	float *const qg = qcvm->globals;
	qc::army_painc2 ();
	QCPP_DONEG();
}
void army_painc3 ()
{
	float *const qg = qcvm->globals;
	qc::army_painc3 ();
	QCPP_DONEG();
}
void army_painc4 ()
{
	float *const qg = qcvm->globals;
	qc::army_painc4 ();
	QCPP_DONEG();
}
void army_painc5 ()
{
	float *const qg = qcvm->globals;
	qc::army_painc5 ();
	QCPP_DONEG();
}
void army_painc6 ()
{
	float *const qg = qcvm->globals;
	qc::army_painc6 ();
	QCPP_DONEG();
}
void army_painc7 ()
{
	float *const qg = qcvm->globals;
	qc::army_painc7 ();
	QCPP_DONEG();
}
void army_painc8 ()
{
	float *const qg = qcvm->globals;
	qc::army_painc8 ();
	QCPP_DONEG();
}
void army_painc9 ()
{
	float *const qg = qcvm->globals;
	qc::army_painc9 ();
	QCPP_DONEG();
}
void army_painc10 ()
{
	float *const qg = qcvm->globals;
	qc::army_painc10 ();
	QCPP_DONEG();
}
void army_painc11 ()
{
	float *const qg = qcvm->globals;
	qc::army_painc11 ();
	QCPP_DONEG();
}
void army_painc12 ()
{
	float *const qg = qcvm->globals;
	qc::army_painc12 ();
	QCPP_DONEG();
}
void army_painc13 ()
{
	float *const qg = qcvm->globals;
	qc::army_painc13 ();
	QCPP_DONEG();
}
void army_pain ()
{
	float *const qg = qcvm->globals;
	qc::army_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void army_burst_round ()
{
	float *const qg = qcvm->globals;
	qc::army_burst_round ();
	QCPP_DONEG();
}
void army_burst ()
{
	float *const qg = qcvm->globals;
	qc::army_burst ();
	QCPP_DONEG();
}
void army_fire ()
{
	float *const qg = qcvm->globals;
	qc::army_fire ();
	QCPP_DONEG();
}
void SoldierDrop ()
{
	float *const qg = qcvm->globals;
	qc::SoldierDrop ();
	QCPP_DONEG();
}
void army_die1 ()
{
	float *const qg = qcvm->globals;
	qc::army_die1 ();
	QCPP_DONEG();
}
void army_die2 ()
{
	float *const qg = qcvm->globals;
	qc::army_die2 ();
	QCPP_DONEG();
}
void army_die3 ()
{
	float *const qg = qcvm->globals;
	qc::army_die3 ();
	QCPP_DONEG();
}
void army_die4 ()
{
	float *const qg = qcvm->globals;
	qc::army_die4 ();
	QCPP_DONEG();
}
void army_die5 ()
{
	float *const qg = qcvm->globals;
	qc::army_die5 ();
	QCPP_DONEG();
}
void army_die6 ()
{
	float *const qg = qcvm->globals;
	qc::army_die6 ();
	QCPP_DONEG();
}
void army_die7 ()
{
	float *const qg = qcvm->globals;
	qc::army_die7 ();
	QCPP_DONEG();
}
void army_die8 ()
{
	float *const qg = qcvm->globals;
	qc::army_die8 ();
	QCPP_DONEG();
}
void army_die9 ()
{
	float *const qg = qcvm->globals;
	qc::army_die9 ();
	QCPP_DONEG();
}
void army_die10 ()
{
	float *const qg = qcvm->globals;
	qc::army_die10 ();
	QCPP_DONEG();
}
void army_cdie1 ()
{
	float *const qg = qcvm->globals;
	qc::army_cdie1 ();
	QCPP_DONEG();
}
void army_cdie2 ()
{
	float *const qg = qcvm->globals;
	qc::army_cdie2 ();
	QCPP_DONEG();
}
void army_cdie3 ()
{
	float *const qg = qcvm->globals;
	qc::army_cdie3 ();
	QCPP_DONEG();
}
void army_cdie4 ()
{
	float *const qg = qcvm->globals;
	qc::army_cdie4 ();
	QCPP_DONEG();
}
void army_cdie5 ()
{
	float *const qg = qcvm->globals;
	qc::army_cdie5 ();
	QCPP_DONEG();
}
void army_cdie6 ()
{
	float *const qg = qcvm->globals;
	qc::army_cdie6 ();
	QCPP_DONEG();
}
void army_cdie7 ()
{
	float *const qg = qcvm->globals;
	qc::army_cdie7 ();
	QCPP_DONEG();
}
void army_cdie8 ()
{
	float *const qg = qcvm->globals;
	qc::army_cdie8 ();
	QCPP_DONEG();
}
void army_cdie9 ()
{
	float *const qg = qcvm->globals;
	qc::army_cdie9 ();
	QCPP_DONEG();
}
void army_cdie10 ()
{
	float *const qg = qcvm->globals;
	qc::army_cdie10 ();
	QCPP_DONEG();
}
void army_cdie11 ()
{
	float *const qg = qcvm->globals;
	qc::army_cdie11 ();
	QCPP_DONEG();
}
void army_die ()
{
	float *const qg = qcvm->globals;
	qc::army_die ();
	QCPP_DONEG();
}
void monster_army_precache ()
{
	float *const qg = qcvm->globals;
	qc::monster_army_precache ();
	QCPP_DONEG();
}
void monster_army ()
{
	float *const qg = qcvm->globals;
	qc::monster_army ();
	QCPP_DONEG();
}
} // namespace qct
