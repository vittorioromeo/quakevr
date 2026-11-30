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
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int effects = 32;
constexpr int pain_finished = 476;
constexpr int damage_weapon = 729;
constexpr int solid = 9;
constexpr int ammo_shells = 54;
constexpr int cnt = 519;
constexpr int health = 48;
constexpr int th_stand = 462;
constexpr int th_walk = 463;
constexpr int th_run = 464;
constexpr int th_missile = 465;
constexpr int th_vrshove = 2068;
constexpr int th_pain = 467;
constexpr int th_die = 468;
constexpr int use = 43;
constexpr int movetype = 8;
} // namespace fld
namespace qb
{
constexpr int remove = 14;
constexpr int setmodel = 4;
constexpr int setsize = 5;
} // namespace qb
} // namespace

namespace qc
{

// orig_mon_soldier.qc:49
void army_stand1 ()
{
	QCPP_ENTERF(5988, 2);
	// void()    army_stand1    =[    $stand1,    army_stand2    ] {ai_stand();};
	QCPP_STATE(0.0f, G->army_stand2);
	QCPP_CALL(362062, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:50
void army_stand2 ()
{
	QCPP_ENTERF(5989, 2);
	// void()    army_stand2    =[    $stand2,    army_stand3    ] {ai_stand();};
	QCPP_STATE(1.0f, G->army_stand3);
	QCPP_CALL(362065, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:51
void army_stand3 ()
{
	QCPP_ENTERF(5990, 2);
	// void()    army_stand3    =[    $stand3,    army_stand4    ] {ai_stand();};
	QCPP_STATE(2.0f, G->army_stand4);
	QCPP_CALL(362068, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:52
void army_stand4 ()
{
	QCPP_ENTERF(5991, 2);
	// void()    army_stand4    =[    $stand4,    army_stand5    ] {ai_stand();};
	QCPP_STATE(3.0f, G->army_stand5);
	QCPP_CALL(362071, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:53
void army_stand5 ()
{
	QCPP_ENTERF(5992, 2);
	// void()    army_stand5    =[    $stand5,    army_stand6    ] {ai_stand();};
	QCPP_STATE(4.0f, G->army_stand6);
	QCPP_CALL(362074, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:54
void army_stand6 ()
{
	QCPP_ENTERF(5993, 2);
	// void()    army_stand6    =[    $stand6,    army_stand7    ] {ai_stand();};
	QCPP_STATE(5.0f, G->army_stand7);
	QCPP_CALL(362077, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:55
void army_stand7 ()
{
	QCPP_ENTERF(5994, 2);
	// void()    army_stand7    =[    $stand7,    army_stand8    ] {ai_stand();};
	QCPP_STATE(6.0f, G->army_stand8);
	QCPP_CALL(362080, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:56
void army_stand8 ()
{
	QCPP_ENTERF(5995, 2);
	// void()    army_stand8    =[    $stand8,    army_stand1    ] {ai_stand();};
	QCPP_STATE(7.0f, G->army_stand1);
	QCPP_CALL(362083, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:58
void army_walk1 ()
{
	QCPP_ENTERF(5996, 2);
	bool t0;
	// void()    army_walk1    =[    $prowl_1,    army_walk2    ] {
	QCPP_STATE(90.0f, G->army_walk2);
	// if(random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "soldier/idle.wav", 1, ATTN_IDLE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55583, "soldier/idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// ai_walk(1);};
	qc::ai_walk(1.0f);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:62
void army_walk2 ()
{
	QCPP_ENTERF(5997, 3);
	// void()    army_walk2    =[    $prowl_2,    army_walk3    ] {ai_walk(1);};
	QCPP_STATE(91.0f, G->army_walk3);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362100, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:63
void army_walk3 ()
{
	QCPP_ENTERF(5998, 3);
	// void()    army_walk3    =[    $prowl_3,    army_walk4    ] {ai_walk(1);};
	QCPP_STATE(92.0f, G->army_walk4);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362104, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:64
void army_walk4 ()
{
	QCPP_ENTERF(5999, 3);
	// void()    army_walk4    =[    $prowl_4,    army_walk5    ] {ai_walk(1);};
	QCPP_STATE(93.0f, G->army_walk5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362108, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:65
void army_walk5 ()
{
	QCPP_ENTERF(6000, 3);
	// void()    army_walk5    =[    $prowl_5,    army_walk6    ] {ai_walk(2);};
	QCPP_STATE(94.0f, G->army_walk6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(362112, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:66
void army_walk6 ()
{
	QCPP_ENTERF(6001, 3);
	// void()    army_walk6    =[    $prowl_6,    army_walk7    ] {ai_walk(3);};
	QCPP_STATE(95.0f, G->army_walk7);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(362116, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:67
void army_walk7 ()
{
	QCPP_ENTERF(6002, 3);
	// void()    army_walk7    =[    $prowl_7,    army_walk8    ] {ai_walk(4);};
	QCPP_STATE(96.0f, G->army_walk8);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(362120, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:68
void army_walk8 ()
{
	QCPP_ENTERF(6003, 3);
	// void()    army_walk8    =[    $prowl_8,    army_walk9    ] {ai_walk(4);};
	QCPP_STATE(97.0f, G->army_walk9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(362124, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:69
void army_walk9 ()
{
	QCPP_ENTERF(6004, 3);
	// void()    army_walk9    =[    $prowl_9,    army_walk10    ] {ai_walk(2);};
	QCPP_STATE(98.0f, G->army_walk10);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(362128, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:70
void army_walk10 ()
{
	QCPP_ENTERF(6005, 3);
	// void()    army_walk10    =[    $prowl_10,    army_walk11    ] {ai_walk(2);};
	QCPP_STATE(99.0f, G->army_walk11);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(362132, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:71
void army_walk11 ()
{
	QCPP_ENTERF(6006, 3);
	// void()    army_walk11    =[    $prowl_11,    army_walk12    ] {ai_walk(2);};
	QCPP_STATE(100.0f, G->army_walk12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(362136, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:72
void army_walk12 ()
{
	QCPP_ENTERF(6007, 3);
	// void()    army_walk12    =[    $prowl_12,    army_walk13    ] {ai_walk(1);};
	QCPP_STATE(101.0f, G->army_walk13);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362140, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:73
void army_walk13 ()
{
	QCPP_ENTERF(6008, 3);
	// void()    army_walk13    =[    $prowl_13,    army_walk14    ] {ai_walk(0);};
	QCPP_STATE(102.0f, G->army_walk14);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(362144, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:74
void army_walk14 ()
{
	QCPP_ENTERF(6009, 3);
	// void()    army_walk14    =[    $prowl_14,    army_walk15    ] {ai_walk(1);};
	QCPP_STATE(103.0f, G->army_walk15);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362148, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:75
void army_walk15 ()
{
	QCPP_ENTERF(6010, 3);
	// void()    army_walk15    =[    $prowl_15,    army_walk16    ] {ai_walk(1);};
	QCPP_STATE(104.0f, G->army_walk16);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362152, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:76
void army_walk16 ()
{
	QCPP_ENTERF(6011, 3);
	// void()    army_walk16    =[    $prowl_16,    army_walk17    ] {ai_walk(1);};
	QCPP_STATE(105.0f, G->army_walk17);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362156, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:77
void army_walk17 ()
{
	QCPP_ENTERF(6012, 3);
	// void()    army_walk17    =[    $prowl_17,    army_walk18    ] {ai_walk(3);};
	QCPP_STATE(106.0f, G->army_walk18);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(362160, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:78
void army_walk18 ()
{
	QCPP_ENTERF(6013, 3);
	// void()    army_walk18    =[    $prowl_18,    army_walk19    ] {ai_walk(3);};
	QCPP_STATE(107.0f, G->army_walk19);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(362164, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:79
void army_walk19 ()
{
	QCPP_ENTERF(6014, 3);
	// void()    army_walk19    =[    $prowl_19,    army_walk20    ] {ai_walk(3);};
	QCPP_STATE(108.0f, G->army_walk20);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(362168, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:80
void army_walk20 ()
{
	QCPP_ENTERF(6015, 3);
	// void()    army_walk20    =[    $prowl_20,    army_walk21    ] {ai_walk(3);};
	QCPP_STATE(109.0f, G->army_walk21);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(362172, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:81
void army_walk21 ()
{
	QCPP_ENTERF(6016, 3);
	// void()    army_walk21    =[    $prowl_21,    army_walk22    ] {ai_walk(2);};
	QCPP_STATE(110.0f, G->army_walk22);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(362176, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:82
void army_walk22 ()
{
	QCPP_ENTERF(6017, 3);
	// void()    army_walk22    =[    $prowl_22,    army_walk23    ] {ai_walk(1);};
	QCPP_STATE(111.0f, G->army_walk23);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362180, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:83
void army_walk23 ()
{
	QCPP_ENTERF(6018, 3);
	// void()    army_walk23    =[    $prowl_23,    army_walk24    ] {ai_walk(1);};
	QCPP_STATE(112.0f, G->army_walk24);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362184, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:84
void army_walk24 ()
{
	QCPP_ENTERF(6019, 3);
	// void()    army_walk24    =[    $prowl_24,    army_walk1    ] {ai_walk(1);};
	QCPP_STATE(113.0f, G->army_walk1);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362188, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:86
void army_run1 ()
{
	QCPP_ENTERF(6020, 2);
	bool t0;
	// void()    army_run1    =[    $run1,        army_run2    ] {
	QCPP_STATE(73.0f, G->army_run2);
	// if(random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "soldier/idle.wav", 1, ATTN_IDLE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55583, "soldier/idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// ai_run(11);};
	qc::ai_run(11.0f);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:90
void army_run2 ()
{
	QCPP_ENTERF(6021, 3);
	// void()    army_run2    =[    $run2,        army_run3    ] {ai_run(15);};
	QCPP_STATE(74.0f, G->army_run3);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(362205, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:91
void army_run3 ()
{
	QCPP_ENTERF(6022, 3);
	// void()    army_run3    =[    $run3,        army_run4    ] {ai_run(10);};
	QCPP_STATE(75.0f, G->army_run4);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(362209, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:92
void army_run4 ()
{
	QCPP_ENTERF(6023, 3);
	// void()    army_run4    =[    $run4,        army_run5    ] {ai_run(10);};
	QCPP_STATE(76.0f, G->army_run5);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(362213, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:93
void army_run5 ()
{
	QCPP_ENTERF(6024, 3);
	// void()    army_run5    =[    $run5,        army_run6    ] {ai_run(8);};
	QCPP_STATE(77.0f, G->army_run6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(362217, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:94
void army_run6 ()
{
	QCPP_ENTERF(6025, 3);
	// void()    army_run6    =[    $run6,        army_run7    ] {ai_run(15);};
	QCPP_STATE(78.0f, G->army_run7);
	F(OFS_PARM0) = 15.0f;
	QCPP_CALL(362221, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:95
void army_run7 ()
{
	QCPP_ENTERF(6026, 3);
	// void()    army_run7    =[    $run7,        army_run8    ] {ai_run(10);};
	QCPP_STATE(79.0f, G->army_run8);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(362225, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:96
void army_run8 ()
{
	QCPP_ENTERF(6027, 3);
	// void()    army_run8    =[    $run8,        army_run1    ] {ai_run(8);};
	QCPP_STATE(80.0f, G->army_run1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(362229, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:98
void army_atk1 ()
{
	QCPP_ENTERF(6028, 2);
	// void()    army_atk1    =[    $shoot1,    army_atk2    ] {ai_face();};
	QCPP_STATE(81.0f, G->army_atk2);
	QCPP_CALL(362232, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:99
void army_atk2 ()
{
	QCPP_ENTERF(6029, 2);
	// void()    army_atk2    =[    $shoot2,    army_atk3    ] {ai_face();};
	QCPP_STATE(82.0f, G->army_atk3);
	QCPP_CALL(362235, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:100
void army_atk3 ()
{
	QCPP_ENTERF(6030, 2);
	// void()    army_atk3    =[    $shoot3,    army_atk4    ] {ai_face();};
	QCPP_STATE(83.0f, G->army_atk4);
	QCPP_CALL(362238, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:101
void army_atk4 ()
{
	QCPP_ENTERF(6031, 2);
	// void()    army_atk4    =[    $shoot4,    army_atk5    ] {ai_face();};
	QCPP_STATE(84.0f, G->army_atk5);
	QCPP_CALL(362241, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:102
void army_atk5 ()
{
	QCPP_ENTERF(6032, 2);
	float t0;
	// void()    army_atk5    =[    $shoot5,    army_atk6    ] {ai_face();
	QCPP_STATE(85.0f, G->army_atk6);
	qc::ai_face();
	// if(VR_AimCone_Wait(army_atk5, VR_AIM_NARROW)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->army_atk5, G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// army_fire();
	qc::army_fire();
	// self.effects = self.effects | EF_MUZZLEFLASH;};
	QSETF(G->self, fld::effects, 362254, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:106
void army_atk6 ()
{
	QCPP_ENTERF(6033, 2);
	// void()    army_atk6    =[    $shoot6,    army_atk7    ] {ai_face();army_burst();};
	QCPP_STATE(86.0f, G->army_atk7);
	QCPP_CALL(362258, 0, qct::ai_face);
	QCPP_CALL(362259, 0, qct::army_burst);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:107
void army_atk7 ()
{
	QCPP_ENTERF(6034, 2);
	// void()    army_atk7    =[    $shoot7,    army_atk8    ] {ai_face();army_burst();SUB_CheckRefire (army_atk1);};
	QCPP_STATE(87.0f, G->army_atk8);
	QCPP_CALL(362262, 0, qct::ai_face);
	QCPP_CALL(362263, 0, qct::army_burst);
	I(OFS_PARM0) = G->army_atk1;
	QCPP_CALL(362265, 1, qct::SUB_CheckRefire);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:108
void army_atk8 ()
{
	QCPP_ENTERF(6035, 2);
	// void()    army_atk8    =[    $shoot8,    army_atk9    ] {ai_face();};
	QCPP_STATE(88.0f, G->army_atk9);
	QCPP_CALL(362268, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:109
void army_atk9 ()
{
	QCPP_ENTERF(6036, 2);
	// void()    army_atk9    =[    $shoot9,    army_run1    ] {ai_face();};
	QCPP_STATE(89.0f, G->army_run1);
	QCPP_CALL(362271, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:112
void army_shove1 ()
{
	QCPP_ENTERF(6037, 2);
	// void()    army_shove1    =[    $shove1,    army_shove2    ] {ai_face();};
	QCPP_STATE(114.0f, G->army_shove2);
	QCPP_CALL(362274, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:113
void army_shove2 ()
{
	QCPP_ENTERF(6038, 2);
	// void()    army_shove2    =[    $shove2,    army_shove3    ] {ai_face();};
	QCPP_STATE(115.0f, G->army_shove3);
	QCPP_CALL(362277, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:114
void army_shove3 ()
{
	QCPP_ENTERF(6039, 2);
	// void()    army_shove3    =[    $shove3,    army_shove4    ] {ai_face();};
	QCPP_STATE(116.0f, G->army_shove4);
	QCPP_CALL(362280, 0, qct::ai_face);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:115
void army_shove4 ()
{
	QCPP_ENTERF(6040, 2);
	// void()    army_shove4    =[    $shove4,    army_shove5    ] {VR_EnemyShove_Hit();};
	QCPP_STATE(117.0f, G->army_shove5);
	QCPP_CALL(362283, 0, qct::VR_EnemyShove_Hit);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:116
void army_shove5 ()
{
	QCPP_ENTERF(6041, 2);
	// void()    army_shove5    =[    $shove5,    army_shove6    ] {};
	QCPP_STATE(118.0f, G->army_shove6);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:117
void army_shove6 ()
{
	QCPP_ENTERF(6042, 2);
	// void()    army_shove6    =[    $shove6,    army_run1    ] {};
	QCPP_STATE(119.0f, G->army_run1);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:120
void army_pain1 ()
{
	QCPP_ENTERF(6043, 2);
	// void()    army_pain1    =[    $pain1,        army_pain2    ] {};
	QCPP_STATE(40.0f, G->army_pain2);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:121
void army_pain2 ()
{
	QCPP_ENTERF(6044, 2);
	// void()    army_pain2    =[    $pain2,        army_pain3    ] {};
	QCPP_STATE(41.0f, G->army_pain3);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:122
void army_pain3 ()
{
	QCPP_ENTERF(6045, 2);
	// void()    army_pain3    =[    $pain3,        army_pain4    ] {};
	QCPP_STATE(42.0f, G->army_pain4);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:123
void army_pain4 ()
{
	QCPP_ENTERF(6046, 2);
	// void()    army_pain4    =[    $pain4,        army_pain5    ] {};
	QCPP_STATE(43.0f, G->army_pain5);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:124
void army_pain5 ()
{
	QCPP_ENTERF(6047, 2);
	// void()    army_pain5    =[    $pain5,        army_pain6    ] {};
	QCPP_STATE(44.0f, G->army_pain6);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:125
void army_pain6 ()
{
	QCPP_ENTERF(6048, 3);
	// void()    army_pain6    =[    $pain6,        army_run1    ] {ai_pain(1);};
	QCPP_STATE(45.0f, G->army_run1);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362301, 1, qct::ai_pain);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:127
void army_painb1 ()
{
	QCPP_ENTERF(6049, 2);
	// void()    army_painb1    =[    $painb1,    army_painb2    ] {};
	QCPP_STATE(46.0f, G->army_painb2);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:128
void army_painb2 ()
{
	QCPP_ENTERF(6050, 3);
	// void()    army_painb2    =[    $painb2,    army_painb3    ] {ai_painforward(13);};
	QCPP_STATE(47.0f, G->army_painb3);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(362307, 1, qct::ai_painforward);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:129
void army_painb3 ()
{
	QCPP_ENTERF(6051, 3);
	// void()    army_painb3    =[    $painb3,    army_painb4    ] {ai_painforward(9);};
	QCPP_STATE(48.0f, G->army_painb4);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(362311, 1, qct::ai_painforward);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:130
void army_painb4 ()
{
	QCPP_ENTERF(6052, 2);
	// void()    army_painb4    =[    $painb4,    army_painb5    ] {};
	QCPP_STATE(49.0f, G->army_painb5);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:131
void army_painb5 ()
{
	QCPP_ENTERF(6053, 2);
	// void()    army_painb5    =[    $painb5,    army_painb6    ] {};
	QCPP_STATE(50.0f, G->army_painb6);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:132
void army_painb6 ()
{
	QCPP_ENTERF(6054, 2);
	// void()    army_painb6    =[    $painb6,    army_painb7    ] {};
	QCPP_STATE(51.0f, G->army_painb7);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:133
void army_painb7 ()
{
	QCPP_ENTERF(6055, 2);
	// void()    army_painb7    =[    $painb7,    army_painb8    ] {};
	QCPP_STATE(52.0f, G->army_painb8);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:134
void army_painb8 ()
{
	QCPP_ENTERF(6056, 2);
	// void()    army_painb8    =[    $painb8,    army_painb9    ] {};
	QCPP_STATE(53.0f, G->army_painb9);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:135
void army_painb9 ()
{
	QCPP_ENTERF(6057, 2);
	// void()    army_painb9    =[    $painb9,    army_painb10] {};
	QCPP_STATE(54.0f, G->army_painb10);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:136
void army_painb10 ()
{
	QCPP_ENTERF(6058, 2);
	// void()    army_painb10=[    $painb10,    army_painb11] {};
	QCPP_STATE(55.0f, G->army_painb11);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:137
void army_painb11 ()
{
	QCPP_ENTERF(6059, 2);
	// void()    army_painb11=[    $painb11,    army_painb12] {};
	QCPP_STATE(56.0f, G->army_painb12);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:138
void army_painb12 ()
{
	QCPP_ENTERF(6060, 3);
	// void()    army_painb12=[    $painb12,    army_painb13] {ai_pain(2);};
	QCPP_STATE(57.0f, G->army_painb13);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(362331, 1, qct::ai_pain);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:139
void army_painb13 ()
{
	QCPP_ENTERF(6061, 2);
	// void()    army_painb13=[    $painb13,    army_painb14] {};
	QCPP_STATE(58.0f, G->army_painb14);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:140
void army_painb14 ()
{
	QCPP_ENTERF(6062, 2);
	// void()    army_painb14=[    $painb14,    army_run1    ] {};
	QCPP_STATE(59.0f, G->army_run1);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:142
void army_painc1 ()
{
	QCPP_ENTERF(6063, 2);
	// void()    army_painc1    =[    $painc1,    army_painc2    ] {};
	QCPP_STATE(60.0f, G->army_painc2);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:143
void army_painc2 ()
{
	QCPP_ENTERF(6064, 3);
	// void()    army_painc2    =[    $painc2,    army_painc3    ] {ai_pain(1);};
	QCPP_STATE(61.0f, G->army_painc3);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362341, 1, qct::ai_pain);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:144
void army_painc3 ()
{
	QCPP_ENTERF(6065, 2);
	// void()    army_painc3    =[    $painc3,    army_painc4    ] {};
	QCPP_STATE(62.0f, G->army_painc4);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:145
void army_painc4 ()
{
	QCPP_ENTERF(6066, 2);
	// void()    army_painc4    =[    $painc4,    army_painc5    ] {};
	QCPP_STATE(63.0f, G->army_painc5);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:146
void army_painc5 ()
{
	QCPP_ENTERF(6067, 3);
	// void()    army_painc5    =[    $painc5,    army_painc6    ] {ai_painforward(1);};
	QCPP_STATE(64.0f, G->army_painc6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362349, 1, qct::ai_painforward);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:147
void army_painc6 ()
{
	QCPP_ENTERF(6068, 3);
	// void()    army_painc6    =[    $painc6,    army_painc7    ] {ai_painforward(1);};
	QCPP_STATE(65.0f, G->army_painc7);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362353, 1, qct::ai_painforward);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:148
void army_painc7 ()
{
	QCPP_ENTERF(6069, 2);
	// void()    army_painc7    =[    $painc7,    army_painc8    ] {};
	QCPP_STATE(66.0f, G->army_painc8);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:149
void army_painc8 ()
{
	QCPP_ENTERF(6070, 3);
	// void()    army_painc8    =[    $painc8,    army_painc9    ] {ai_pain(1);};
	QCPP_STATE(67.0f, G->army_painc9);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(362359, 1, qct::ai_pain);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:150
void army_painc9 ()
{
	QCPP_ENTERF(6071, 3);
	// void()    army_painc9    =[    $painc9,    army_painc10] {ai_painforward(4);};
	QCPP_STATE(68.0f, G->army_painc10);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(362363, 1, qct::ai_painforward);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:151
void army_painc10 ()
{
	QCPP_ENTERF(6072, 3);
	// void()    army_painc10=[    $painc10,    army_painc11] {ai_painforward(3);};
	QCPP_STATE(69.0f, G->army_painc11);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(362367, 1, qct::ai_painforward);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:152
void army_painc11 ()
{
	QCPP_ENTERF(6073, 3);
	// void()    army_painc11=[    $painc11,    army_painc12] {ai_painforward(6);};
	QCPP_STATE(70.0f, G->army_painc12);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(362371, 1, qct::ai_painforward);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:153
void army_painc12 ()
{
	QCPP_ENTERF(6074, 3);
	// void()    army_painc12=[    $painc12,    army_painc13] {ai_painforward(8);};
	QCPP_STATE(71.0f, G->army_painc13);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(362375, 1, qct::ai_painforward);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:154
void army_painc13 ()
{
	QCPP_ENTERF(6075, 2);
	// void()    army_painc13=[    $painc13,    army_run1] {};
	QCPP_STATE(72.0f, G->army_run1);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:157
void army_pain (int, float damage)
{
	QCPP_ENTERF(6076, 3);
	float r, t0;
	// if(self.pain_finished > time)
	if (E(G->self)->pain_finished > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(MG3_ShrugsOff(100, damage))
	t0 = qc::MG3_ShrugsOff(100.0f, damage) != 0.0f;
	if (QI(t0))
	{
		// return; // QVR: Dawn of the Machine's skill 3 (vr_mg3_bn.qc)
		QCPP_LEAVE(); return;
	}
	// r = random();
	r = qbi::random();
	// if(r < 0.2)
	if (r < 0.200000003f)
	{
		// self.pain_finished = time + 0.6;
		QSETF(G->self, fld::pain_finished, 362394, G->time + 0.600000024f);
		// army_pain1();
		qc::army_pain1();
		// sound(self, CHAN_VOICE, "soldier/pain1.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55584, "soldier/pain1.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if(r < 0.6)
	if (r < 0.600000024f)
	{
		// self.pain_finished = time + 1.1;
		QSETF(G->self, fld::pain_finished, 362407, G->time + 1.10000002f);
		// army_painb1();
		qc::army_painb1();
		// sound(self, CHAN_VOICE, "soldier/pain2.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55585, "soldier/pain2.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// self.pain_finished = time + 1.1;
	QSETF(G->self, fld::pain_finished, 362418, G->time + 1.10000002f);
	// army_painc1();
	qc::army_painc1();
	// sound(self, CHAN_VOICE, "soldier/pain2.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55585, "soldier/pain2.wav"), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:195
void army_burst_round ()
{
	QCPP_ENTERF(6077, 1);
	glm::vec3 dir, v0;
	// ai_face();
	qc::ai_face();
	// if(self.enemy == world)
	if (E(G->self)->enemy == G->world)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// sound(self, CHAN_AUTO, VR_BurstSound(), 1, ATTN_NORM); // (not its weapon channel: each round's tail rings on)
	I(OFS_RETURN) = qc::VR_BurstSound();
	qc::sound(G->self, G->cVR_OffHand, QI(F(OFS_RETURN)), 1.0f, G->TRUE_);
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
	QSETF(G->self, fld::damage_weapon, 362459, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:215
void army_burst ()
{
	QCPP_ENTERF(6078, 2);
	float t0;
	// if(!cvar_hget(cvarh_vr_grunt_burst))
	t0 = qbi::cvar_hget(G->cvarh_vr_grunt_burst);
	if (!QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// army_burst_round();
	qc::army_burst_round();
	// self.effects = self.effects | EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 362470, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:225
void army_fire ()
{
	QCPP_ENTERF(6079, 2);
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
		QCPP_LEAVE(); return;
	}
	// ai_face();
	qc::ai_face();
	// sound(self, CHAN_WEAPON, "soldier/sattck1.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(55586, "soldier/sattck1.wav"), 1.0f, G->TRUE_);
	// en = self.enemy;
	en = E(G->self)->enemy;
	// dir = en.origin - en.velocity*0.2;
	dir = E(en)->origin - (E(en)->velocity * 0.200000003f);
	// dir = normalize(dir - self.origin);
	dir = qbi::normalize(dir - E(G->self)->origin);
	// EnemyFireBullets(4, dir, '0.1 0.1 0');
	qc::EnemyFireBullets(4.0f, dir, glm::vec3(0.100000001f, 0.100000001f, 0.0f));
	// vr_agr_shots_grunt = vr_agr_shots_grunt + 1; // (the tests: vr_armedrepl_test.qc)
	G->vr_agr_shots_grunt = G->vr_agr_shots_grunt + 1.0f;
	// self.damage_weapon = IT_SHOTGUN;
	QSETF(G->self, fld::damage_weapon, 362500, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:256
void SoldierDrop ()
{
	QCPP_ENTERF(6080, 1);
	int entPlayer, t0;
	// entPlayer = FindEntPlayerForDrop();
	entPlayer = qc::FindEntPlayerForDrop();
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 362505, 0.0f);
	// if(VR_AG_SoldierDrop())
	t0 = QI(qc::VR_AG_SoldierDrop() != 0.0f);
	if (t0)
	{
		// return; // VR: an armed grunt's loot: its reserve's ammo (vr_armedgrunt.qc; its weapon fell as it died)
		QCPP_LEAVE(); return;
	}
	// if(self.vr_dummy_dead)
	if (E(G->self)->vr_dummy_dead != 0.0f)
	{
		// return; // VR: the firing range's training dummy killed as a grunt (vr_dummy.qc): no loot
		QCPP_LEAVE(); return;
	}
	// self.ammo_shells = 5;
	QSETF(G->self, fld::ammo_shells, 362515, 5.0f);
	// DropBackpack();
	qc::DropBackpack();
	// if(entPlayer != world && ShouldDropEnemyWpn(0.45))
	t0 = QI(entPlayer != G->world);
	if (t0)
	{
		F(OFS_RETURN) = qc::ShouldDropEnemyWpn(0.449999988f);
	}
	if (QF(t0) && F(OFS_RETURN))
	{
		// if(!TryEnemyDrop(self, entPlayer, WID_AXE, 0.2))
		t0 = QI(qc::TryEnemyDrop(G->self, entPlayer, 2.0f, 0.200000003f));
		if (!t0)
		{
			// if(!TryEnemyDrop(self, entPlayer, WID_SHOTGUN, 0.4))
			t0 = QI(qc::TryEnemyDrop(G->self, entPlayer, 4.0f, 0.400000006f));
			if (!t0)
			{
				// if(!TryEnemyDrop(self, entPlayer, WID_SUPER_SHOTGUN, 0.6))
				t0 = QI(qc::TryEnemyDrop(G->self, entPlayer, 5.0f, 0.600000024f));
				if (!t0)
				{
				}
				// }
			}
		}
	}
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:281
void army_die1 ()
{
	QCPP_ENTERF(6081, 2);
	// void()    army_die1    =[    $death1,    army_die2    ] {};
	QCPP_STATE(8.0f, G->army_die2);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:282
void army_die2 ()
{
	QCPP_ENTERF(6082, 2);
	// void()    army_die2    =[    $death2,    army_die3    ] {};
	QCPP_STATE(9.0f, G->army_die3);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:283
void army_die3 ()
{
	QCPP_ENTERF(6083, 2);
	// void()    army_die3    =[    $death3,    army_die4    ]
	QCPP_STATE(10.0f, G->army_die4);
	// SoldierDrop();
	QCPP_CALL(362551, 0, qct::SoldierDrop);
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:287
void army_die4 ()
{
	QCPP_ENTERF(6084, 2);
	// void()    army_die4    =[    $death4,    army_die5    ] {};
	QCPP_STATE(11.0f, G->army_die5);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:288
void army_die5 ()
{
	QCPP_ENTERF(6085, 2);
	// void()    army_die5    =[    $death5,    army_die6    ] {};
	QCPP_STATE(12.0f, G->army_die6);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:289
void army_die6 ()
{
	QCPP_ENTERF(6086, 2);
	// void()    army_die6    =[    $death6,    army_die7    ] {};
	QCPP_STATE(13.0f, G->army_die7);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:290
void army_die7 ()
{
	QCPP_ENTERF(6087, 2);
	// void()    army_die7    =[    $death7,    army_die8    ] {};
	QCPP_STATE(14.0f, G->army_die8);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:291
void army_die8 ()
{
	QCPP_ENTERF(6088, 2);
	// void()    army_die8    =[    $death8,    army_die9    ] {};
	QCPP_STATE(15.0f, G->army_die9);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:292
void army_die9 ()
{
	QCPP_ENTERF(6089, 2);
	// void()    army_die9    =[    $death9,    army_die10    ] {};
	QCPP_STATE(16.0f, G->army_die10);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:293
void army_die10 ()
{
	QCPP_ENTERF(6090, 2);
	// void()    army_die10    =[    $death10,    army_die10    ] {monster_check_remove_corpse();};
	QCPP_STATE(17.0f, G->army_die10);
	QCPP_CALL(362566, 0, qct::monster_check_remove_corpse);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:295
void army_cdie1 ()
{
	QCPP_ENTERF(6091, 2);
	// void()    army_cdie1    =[    $deathc1,    army_cdie2    ] {};
	QCPP_STATE(18.0f, G->army_cdie2);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:296
void army_cdie2 ()
{
	QCPP_ENTERF(6092, 3);
	// void()    army_cdie2    =[    $deathc2,    army_cdie3    ] {ai_back(5);};
	QCPP_STATE(19.0f, G->army_cdie3);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(362572, 1, qct::ai_back);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:297
void army_cdie3 ()
{
	QCPP_ENTERF(6093, 2);
	// void()    army_cdie3    =[    $deathc3,    army_cdie4    ]
	QCPP_STATE(20.0f, G->army_cdie4);
	// SoldierDrop();
	QCPP_CALL(362575, 0, qct::SoldierDrop);
	// ai_back(4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(362577, 1, qct::ai_back);
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:302
void army_cdie4 ()
{
	QCPP_ENTERF(6094, 3);
	// void()    army_cdie4    =[    $deathc4,    army_cdie5    ] {ai_back(13);};
	QCPP_STATE(21.0f, G->army_cdie5);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(362581, 1, qct::ai_back);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:303
void army_cdie5 ()
{
	QCPP_ENTERF(6095, 3);
	// void()    army_cdie5    =[    $deathc5,    army_cdie6    ] {ai_back(3);};
	QCPP_STATE(22.0f, G->army_cdie6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(362585, 1, qct::ai_back);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:304
void army_cdie6 ()
{
	QCPP_ENTERF(6096, 3);
	// void()    army_cdie6    =[    $deathc6,    army_cdie7    ] {ai_back(4);};
	QCPP_STATE(23.0f, G->army_cdie7);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(362589, 1, qct::ai_back);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:305
void army_cdie7 ()
{
	QCPP_ENTERF(6097, 2);
	// void()    army_cdie7    =[    $deathc7,    army_cdie8    ] {};
	QCPP_STATE(24.0f, G->army_cdie8);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:306
void army_cdie8 ()
{
	QCPP_ENTERF(6098, 2);
	// void()    army_cdie8    =[    $deathc8,    army_cdie9    ] {};
	QCPP_STATE(25.0f, G->army_cdie9);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:307
void army_cdie9 ()
{
	QCPP_ENTERF(6099, 2);
	// void()    army_cdie9    =[    $deathc9,    army_cdie10    ] {};
	QCPP_STATE(26.0f, G->army_cdie10);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:308
void army_cdie10 ()
{
	QCPP_ENTERF(6100, 2);
	// void()    army_cdie10    =[    $deathc10,    army_cdie11    ] {};
	QCPP_STATE(27.0f, G->army_cdie11);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:309
void army_cdie11 ()
{
	QCPP_ENTERF(6101, 2);
	// void()    army_cdie11    =[    $deathc11,    army_cdie11    ] {monster_check_remove_corpse();};
	QCPP_STATE(28.0f, G->army_cdie11);
	QCPP_CALL(362600, 0, qct::monster_check_remove_corpse);
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:313
void army_die ()
{
	QCPP_ENTERF(6102, 1);
	float t0;
	// if(!VR_AG_Dying())
	t0 = qc::VR_AG_Dying();
	if (!QI(t0))
	{
		// VR_DropEnemyGun(WID_GRUNTGUN);
		qc::VR_DropEnemyGun(15.0f);
	}
	// if(self.health < -35)
	if (E(G->self)->health < -35.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53745, "player/udeath.wav"), 1.0f, G->TRUE_);
		// ThrowHead ("progs/h_guard.mdl", self.health);
		qc::ThrowHead(QSTR(53705, "progs/h_guard.mdl"), E(G->self)->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib(QSTR(53702, "progs/gib1.mdl"), E(G->self)->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib(QSTR(53703, "progs/gib2.mdl"), E(G->self)->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib(QSTR(53704, "progs/gib3.mdl"), E(G->self)->health);
		// SoldierDrop();
		qc::SoldierDrop();
		// return;
		QCPP_LEAVE(); return;
	}
	// sound(self, CHAN_VOICE, "soldier/death1.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55582, "soldier/death1.wav"), 1.0f, G->TRUE_);
	// if(random() < 0.5)
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		// army_die1();
		qc::army_die1();
		// };
		QCPP_LEAVE(); return;
	}
	// army_cdie1();
	qc::army_cdie1();
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_soldier.qc:343
void monster_army_precache ()
{
	QCPP_ENTERF(6103, 2);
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
	QCPP_LEAVE(); return;
}

/*QUAKED monster_army (1 0 0) (-16 -16 -24) (16 16 40) Ambush
*/
// orig_mon_soldier.qc:364
void monster_army ()
{
	QCPP_ENTERF(6104, 1);
	float t1 = F(86274); // (read before written on a path: the VM's slot)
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
	// if(VR_AGR_Replace(0)) return; // VR: its armed version in its place, its own rifle (vr_agrunt_repl: vr_armedrepl.qc)
	t0 = qc::VR_AGR_Replace(0.0f) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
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
		QSETF(G->self, fld::cnt, 362694, -1.0f);
	}
	// self.health = 30;
	QSETF(G->self, fld::health, 362696, 30.0f);
	// self.th_stand = army_stand1;
	QSETI(G->self, fld::th_stand, 362698, G->army_stand1);
	// self.th_walk = army_walk1;
	QSETI(G->self, fld::th_walk, 362700, G->army_walk1);
	// self.th_run = army_run1;
	QSETI(G->self, fld::th_run, 362702, G->army_run1);
	// self.th_missile = army_atk1;
	QSETI(G->self, fld::th_missile, 362704, G->army_atk1);
	// self.th_vrshove = army_shove1;
	QSETI(G->self, fld::th_vrshove, 362706, G->army_shove1);
	// self.th_pain = army_pain;
	QSETI(G->self, fld::th_pain, 362708, G->army_pain);
	// self.th_die = army_die;
	QSETI(G->self, fld::th_die, 362710, G->army_die);
	// monster_add_to_counter();
	qc::monster_add_to_counter();
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)))
	if (!qc::VR_OtherFlags() && (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_))
	{
		// self.use = army_start;
		QSETI(G->self, fld::use, 362720, G->army_start);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.solid = SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 362723, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 362725, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/soldier.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55480, "progs/soldier.mdl"));
	// setsize(self, '-12 -12 -24', '12 12 27');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-12.0f, -12.0f, -24.0f), glm::vec3(12.0f, 12.0f, 27.0f));
	// VR_Knockdown_SetupOwn(cvarh_vr_knockdown_chance_army, $painb7, army_painb7); // VR: knocked down (vr_knockdown.qc): sat on the floor: painb7 on rises
	qc::VR_Knockdown_SetupOwn(G->cvarh_vr_knockdown_chance_army, 52.0f, G->army_painb7);
	// walkmonster_start();
	qc::walkmonster_start();
	// };
	QCPP_LEAVE(); return;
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
