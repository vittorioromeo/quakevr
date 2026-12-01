// orig_mon_zombie.cpp -- the game code of QuakeC's orig_mon_zombie.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/orig_mon_zombie.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_mg3.h"
#include "decls/vr_mg3_shub.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/orig_mon_zombie.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int nextthink = 46;
constexpr int velocity_z = 18;
constexpr int ideal_yaw = 85;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int zombie_stand1 = 6252;
constexpr int zombie_stand2 = 6253;
constexpr int zombie_stand3 = 6254;
constexpr int zombie_stand4 = 6255;
constexpr int zombie_stand5 = 6256;
constexpr int zombie_stand6 = 6257;
constexpr int zombie_stand7 = 6258;
constexpr int zombie_stand8 = 6259;
constexpr int zombie_stand9 = 6260;
constexpr int zombie_stand10 = 6261;
constexpr int zombie_stand11 = 6262;
constexpr int zombie_stand12 = 6263;
constexpr int zombie_stand13 = 6264;
constexpr int zombie_stand14 = 6265;
constexpr int zombie_stand15 = 6266;
constexpr int zombie_lurk = 6267;
constexpr int zombie_cruc1 = 6268;
constexpr int zombie_cruc2 = 6269;
constexpr int zombie_cruc3 = 6270;
constexpr int zombie_cruc4 = 6271;
constexpr int zombie_cruc5 = 6272;
constexpr int zombie_cruc6 = 6273;
constexpr int zombie_walk1 = 6274;
constexpr int zombie_walk2 = 6275;
constexpr int zombie_walk3 = 6276;
constexpr int zombie_walk4 = 6277;
constexpr int zombie_walk5 = 6278;
constexpr int zombie_walk6 = 6279;
constexpr int zombie_walk7 = 6280;
constexpr int zombie_walk8 = 6281;
constexpr int zombie_walk9 = 6282;
constexpr int zombie_walk10 = 6283;
constexpr int zombie_walk11 = 6284;
constexpr int zombie_walk12 = 6285;
constexpr int zombie_walk13 = 6286;
constexpr int zombie_walk14 = 6287;
constexpr int zombie_walk15 = 6288;
constexpr int zombie_walk16 = 6289;
constexpr int zombie_walk17 = 6290;
constexpr int zombie_walk18 = 6291;
constexpr int zombie_walk19 = 6292;
constexpr int zombie_run1 = 6293;
constexpr int zombie_run2 = 6294;
constexpr int zombie_run3 = 6295;
constexpr int zombie_run4 = 6296;
constexpr int zombie_run5 = 6297;
constexpr int zombie_run6 = 6298;
constexpr int zombie_run7 = 6299;
constexpr int zombie_run8 = 6300;
constexpr int zombie_run9 = 6301;
constexpr int zombie_run10 = 6302;
constexpr int zombie_run11 = 6303;
constexpr int zombie_run12 = 6304;
constexpr int zombie_run13 = 6305;
constexpr int zombie_run14 = 6306;
constexpr int zombie_run15 = 6307;
constexpr int zombie_run16 = 6308;
constexpr int zombie_run17 = 6309;
constexpr int zombie_run18 = 6310;
constexpr int ZombieGrenadeTouch = 6311;
constexpr int ZombieFireGrenade = 6312;
constexpr int zombie_atta1 = 6313;
constexpr int zombie_atta2 = 6314;
constexpr int zombie_atta3 = 6315;
constexpr int zombie_atta4 = 6316;
constexpr int zombie_atta5 = 6317;
constexpr int zombie_atta6 = 6318;
constexpr int zombie_atta7 = 6319;
constexpr int zombie_atta8 = 6320;
constexpr int zombie_atta9 = 6321;
constexpr int zombie_atta10 = 6322;
constexpr int zombie_atta11 = 6323;
constexpr int zombie_atta12 = 6324;
constexpr int zombie_atta13 = 6325;
constexpr int zombie_attb1 = 6326;
constexpr int zombie_attb2 = 6327;
constexpr int zombie_attb3 = 6328;
constexpr int zombie_attb4 = 6329;
constexpr int zombie_attb5 = 6330;
constexpr int zombie_attb6 = 6331;
constexpr int zombie_attb7 = 6332;
constexpr int zombie_attb8 = 6333;
constexpr int zombie_attb9 = 6334;
constexpr int zombie_attb10 = 6335;
constexpr int zombie_attb11 = 6336;
constexpr int zombie_attb12 = 6337;
constexpr int zombie_attb13 = 6338;
constexpr int zombie_attb14 = 6339;
constexpr int zombie_attc1 = 6340;
constexpr int zombie_attc2 = 6341;
constexpr int zombie_attc3 = 6342;
constexpr int zombie_attc4 = 6343;
constexpr int zombie_attc5 = 6344;
constexpr int zombie_attc6 = 6345;
constexpr int zombie_attc7 = 6346;
constexpr int zombie_attc8 = 6347;
constexpr int zombie_attc9 = 6348;
constexpr int zombie_attc10 = 6349;
constexpr int zombie_attc11 = 6350;
constexpr int zombie_attc12 = 6351;
constexpr int zombie_missile = 6352;
constexpr int zombie_paina1 = 6353;
constexpr int zombie_paina2 = 6354;
constexpr int zombie_paina3 = 6355;
constexpr int zombie_paina4 = 6356;
constexpr int zombie_paina5 = 6357;
constexpr int zombie_paina6 = 6358;
constexpr int zombie_paina7 = 6359;
constexpr int zombie_paina8 = 6360;
constexpr int zombie_paina9 = 6361;
constexpr int zombie_paina10 = 6362;
constexpr int zombie_paina11 = 6363;
constexpr int zombie_paina12 = 6364;
constexpr int zombie_painb1 = 6365;
constexpr int zombie_painb2 = 6366;
constexpr int zombie_painb3 = 6367;
constexpr int zombie_painb4 = 6368;
constexpr int zombie_painb5 = 6369;
constexpr int zombie_painb6 = 6370;
constexpr int zombie_painb7 = 6371;
constexpr int zombie_painb8 = 6372;
constexpr int zombie_painb9 = 6373;
constexpr int zombie_painb10 = 6374;
constexpr int zombie_painb11 = 6375;
constexpr int zombie_painb12 = 6376;
constexpr int zombie_painb13 = 6377;
constexpr int zombie_painb14 = 6378;
constexpr int zombie_painb15 = 6379;
constexpr int zombie_painb16 = 6380;
constexpr int zombie_painb17 = 6381;
constexpr int zombie_painb18 = 6382;
constexpr int zombie_painb19 = 6383;
constexpr int zombie_painb20 = 6384;
constexpr int zombie_painb21 = 6385;
constexpr int zombie_painb22 = 6386;
constexpr int zombie_painb23 = 6387;
constexpr int zombie_painb24 = 6388;
constexpr int zombie_painb25 = 6389;
constexpr int zombie_painb26 = 6390;
constexpr int zombie_painb27 = 6391;
constexpr int zombie_painb28 = 6392;
constexpr int zombie_painc1 = 6393;
constexpr int zombie_painc2 = 6394;
constexpr int zombie_painc3 = 6395;
constexpr int zombie_painc4 = 6396;
constexpr int zombie_painc5 = 6397;
constexpr int zombie_painc6 = 6398;
constexpr int zombie_painc7 = 6399;
constexpr int zombie_painc8 = 6400;
constexpr int zombie_painc9 = 6401;
constexpr int zombie_painc10 = 6402;
constexpr int zombie_painc11 = 6403;
constexpr int zombie_painc12 = 6404;
constexpr int zombie_painc13 = 6405;
constexpr int zombie_painc14 = 6406;
constexpr int zombie_painc15 = 6407;
constexpr int zombie_painc16 = 6408;
constexpr int zombie_painc17 = 6409;
constexpr int zombie_painc18 = 6410;
constexpr int zombie_paind1 = 6411;
constexpr int zombie_paind2 = 6412;
constexpr int zombie_paind3 = 6413;
constexpr int zombie_paind4 = 6414;
constexpr int zombie_paind5 = 6415;
constexpr int zombie_paind6 = 6416;
constexpr int zombie_paind7 = 6417;
constexpr int zombie_paind8 = 6418;
constexpr int zombie_paind9 = 6419;
constexpr int zombie_paind10 = 6420;
constexpr int zombie_paind11 = 6421;
constexpr int zombie_paind12 = 6422;
constexpr int zombie_paind13 = 6423;
constexpr int mg3_zombie_hang1 = 6424;
constexpr int zombie_lie = 6425;
constexpr int zombie_paine1 = 6426;
constexpr int zombie_paine2 = 6427;
constexpr int zombie_paine3 = 6428;
constexpr int zombie_paine4 = 6429;
constexpr int zombie_paine5 = 6430;
constexpr int zombie_paine6 = 6431;
constexpr int zombie_paine7 = 6432;
constexpr int zombie_paine8 = 6433;
constexpr int zombie_paine9 = 6434;
constexpr int zombie_paine10 = 6435;
constexpr int zombie_paine11 = 6436;
constexpr int zombie_paine12 = 6437;
constexpr int zombie_paine13 = 6438;
constexpr int zombie_paine14 = 6439;
constexpr int zombie_paine15 = 6440;
constexpr int zombie_paine16 = 6441;
constexpr int zombie_paine17 = 6442;
constexpr int zombie_paine18 = 6443;
constexpr int zombie_paine19 = 6444;
constexpr int zombie_paine20 = 6445;
constexpr int zombie_paine21 = 6446;
constexpr int zombie_paine22 = 6447;
constexpr int zombie_paine23 = 6448;
constexpr int zombie_paine24 = 6449;
constexpr int zombie_paine25 = 6450;
constexpr int zombie_paine26 = 6451;
constexpr int zombie_paine27 = 6452;
constexpr int zombie_paine28 = 6453;
constexpr int zombie_paine29 = 6454;
constexpr int zombie_paine30 = 6455;
constexpr int zombie_die = 6456;
constexpr int zombie_fall = 6457;
constexpr int zombie_pain = 6458;
constexpr int VR_Zombie_SawDown = 6459;
constexpr int VR_Zombie_SawHurt = 6460;
constexpr int zombie_sleep = 6461;
constexpr int zombie_wake = 6462;
constexpr int zombie_escape1 = 6463;
constexpr int zombie_escape2 = 6464;
constexpr int zombie_escape3 = 6465;
constexpr int zombie_escape4 = 6466;
constexpr int zombie_escape5 = 6467;
constexpr int zombie_escape6 = 6468;
constexpr int zombie_escape7 = 6469;
constexpr int zombie_escape8 = 6470;
constexpr int zombie_escape9 = 6471;
constexpr int zombie_escape10 = 6472;
constexpr int zombie_escape11 = 6473;
constexpr int zombie_escape12 = 6474;
constexpr int zombie_escape13 = 6475;
constexpr int zombie_escape14 = 6476;
constexpr int zombie_escape15 = 6477;
constexpr int zombie_escape16 = 6478;
constexpr int zombie_escape = 6479;
constexpr int zombie_lay12 = 6480;
constexpr int zombie_lay12_pain = 6481;
constexpr int zombie_lay = 6482;
constexpr int monster_zombie_precache = 6483;
constexpr int monster_zombie = 6484;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm chainsaw_zombie_cut_g_of_g {62087}; // "chainsaw: zombie cut %g of %g (%s)\n"
constexpr game::StrImm down_gibbed {62088}; // "down: gibbed"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm knocked_down {58549}; // "knocked down"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm oldnew_child {62059}; // "oldnew_child"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
constexpr game::StrImm progs_h_zombie_mdl {53720}; // "progs/h_zombie.mdl"
constexpr game::StrImm progs_zom_gib_mdl {55616}; // "progs/zom_gib.mdl"
constexpr game::StrImm progs_zombie_mdl {55615}; // "progs/zombie.mdl"
constexpr game::StrImm zgrenade {62060}; // "zgrenade"
constexpr game::StrImm zombie_idle_w2_wav {55624}; // "zombie/idle_w2.wav"
constexpr game::StrImm zombie_z_fall_wav {55622}; // "zombie/z_fall.wav"
constexpr game::StrImm zombie_z_gib_wav {55619}; // "zombie/z_gib.wav"
constexpr game::StrImm zombie_z_hit_wav {55623}; // "zombie/z_hit.wav"
constexpr game::StrImm zombie_z_idle1_wav {55617}; // "zombie/z_idle1.wav"
constexpr game::StrImm zombie_z_idle_wav {53636}; // "zombie/z_idle.wav"
constexpr game::StrImm zombie_z_miss_wav {55197}; // "zombie/z_miss.wav"
constexpr game::StrImm zombie_z_pain1_wav {55621}; // "zombie/z_pain1.wav"
constexpr game::StrImm zombie_z_pain_wav {55620}; // "zombie/z_pain.wav"
constexpr game::StrImm zombie_z_shot1_wav {55618}; // "zombie/z_shot1.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// orig_mon_zombie.qc:69
void zombie_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand1);
	// void() zombie_stand1    =[    $stand1,        zombie_stand2    ] {ai_stand();};
	game::self ().state (0.0f, G->zombie_stand2);
	qc::ai_stand ();
}

// orig_mon_zombie.qc:70
void zombie_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand2);
	// void() zombie_stand2    =[    $stand2,        zombie_stand3    ] {ai_stand();};
	game::self ().state (1.0f, G->zombie_stand3);
	qc::ai_stand ();
}

// orig_mon_zombie.qc:71
void zombie_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand3);
	// void() zombie_stand3    =[    $stand3,        zombie_stand4    ] {ai_stand();};
	game::self ().state (2.0f, G->zombie_stand4);
	qc::ai_stand ();
}

// orig_mon_zombie.qc:72
void zombie_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand4);
	// void() zombie_stand4    =[    $stand4,        zombie_stand5    ] {ai_stand();};
	game::self ().state (3.0f, G->zombie_stand5);
	qc::ai_stand ();
}

// orig_mon_zombie.qc:73
void zombie_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand5);
	// void() zombie_stand5    =[    $stand5,        zombie_stand6    ] {ai_stand();};
	game::self ().state (4.0f, G->zombie_stand6);
	qc::ai_stand ();
}

// orig_mon_zombie.qc:74
void zombie_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand6);
	// void() zombie_stand6    =[    $stand6,        zombie_stand7    ] {ai_stand();};
	game::self ().state (5.0f, G->zombie_stand7);
	qc::ai_stand ();
}

// orig_mon_zombie.qc:75
void zombie_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand7);
	// void() zombie_stand7    =[    $stand7,        zombie_stand8    ] {ai_stand();};
	game::self ().state (6.0f, G->zombie_stand8);
	qc::ai_stand ();
}

// orig_mon_zombie.qc:76
void zombie_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand8);
	// void() zombie_stand8    =[    $stand8,        zombie_stand9    ] {ai_stand();};
	game::self ().state (7.0f, G->zombie_stand9);
	qc::ai_stand ();
}

// orig_mon_zombie.qc:77
void zombie_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand9);
	// void() zombie_stand9    =[    $stand9,        zombie_stand10    ] {ai_stand();};
	game::self ().state (8.0f, G->zombie_stand10);
	qc::ai_stand ();
}

// orig_mon_zombie.qc:78
void zombie_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand10);
	// void() zombie_stand10    =[    $stand10,        zombie_stand11    ] {ai_stand();};
	game::self ().state (9.0f, G->zombie_stand11);
	qc::ai_stand ();
}

// orig_mon_zombie.qc:79
void zombie_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand11);
	// void() zombie_stand11    =[    $stand11,        zombie_stand12    ] {ai_stand();};
	game::self ().state (10.0f, G->zombie_stand12);
	qc::ai_stand ();
}

// orig_mon_zombie.qc:80
void zombie_stand12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand12);
	// void() zombie_stand12    =[    $stand12,        zombie_stand13    ] {ai_stand();};
	game::self ().state (11.0f, G->zombie_stand13);
	qc::ai_stand ();
}

// orig_mon_zombie.qc:81
void zombie_stand13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand13);
	// void() zombie_stand13    =[    $stand13,        zombie_stand14    ] {ai_stand();};
	game::self ().state (12.0f, G->zombie_stand14);
	qc::ai_stand ();
}

// orig_mon_zombie.qc:82
void zombie_stand14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand14);
	// void() zombie_stand14    =[    $stand14,        zombie_stand15    ] {ai_stand();};
	game::self ().state (13.0f, G->zombie_stand15);
	qc::ai_stand ();
}

// orig_mon_zombie.qc:83
void zombie_stand15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand15);
	// void() zombie_stand15    =[    $stand15,        zombie_stand1    ] {ai_stand();};
	game::self ().state (14.0f, G->zombie_stand1);
	qc::ai_stand ();
}

// orig_mon_zombie.qc:88
void zombie_lurk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_lurk);
	const Ent self = game::self ();
	float t1 = F (86279); // (read before written on a path: the VM's slot)
	float t0;
	// if(!VR_OtherFlags() && (self.spawnflags & SPAWN_SNEAKY))
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = (float)((int)self->spawnflags & (int)G->FL_CLIENT_);
	}
	if (t0 && t1)
	{
		// if(!self.pain_finished)
		if (!QI (self->pain_finished))
		{
			// if(FindTarget ())
			t0 = qc::FindTarget () != 0.0f;
			if (!QI (t0))
				goto s364774;
			// return;
			return;
		}
		// if(self.pain_finished < time)
		if (self->pain_finished < G->time)
		{
			// self.think = zombie_escape1;
			self.set (&qfields::think, G->zombie_escape1);
			// self.nextthink = time + 0.1;
			self.set (&qfields::nextthink, G->time + 0.100000001f);
			// return;
			return;
		}
		// self.nextthink = time + 0.1 + random()*0.1;
	}
s364774:
	t0 = G->time + 0.100000001f;
	t1 = qbi::random () * 0.100000001f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
	// };
}

// orig_mon_zombie.qc:111
void zombie_cruc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_cruc1);
	bool t0;
	// void() zombie_cruc1    = [ $cruc_1, zombie_cruc2 ]
	game::self ().state (192.0f, G->zombie_cruc2);
	// zombie_lurk();
	qc::zombie_lurk ();
	// if(random() < 0.1)
	t0 = qbi::random () < 0.100000001f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "zombie/idle_w2.wav", 1, ATTN_STATIC);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::zombie_idle_w2_wav, 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// };
}

// orig_mon_zombie.qc:117
void zombie_cruc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_cruc2);
	// void() zombie_cruc2    = [ $cruc_2, zombie_cruc3 ] { zombie_lurk(); };
	game::self ().state (193.0f, G->zombie_cruc3);
	qc::zombie_lurk ();
}

// orig_mon_zombie.qc:118
void zombie_cruc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_cruc3);
	// void() zombie_cruc3    = [ $cruc_3, zombie_cruc4 ] { zombie_lurk(); };
	game::self ().state (194.0f, G->zombie_cruc4);
	qc::zombie_lurk ();
}

// orig_mon_zombie.qc:119
void zombie_cruc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_cruc4);
	// void() zombie_cruc4    = [ $cruc_4, zombie_cruc5 ] { zombie_lurk(); };
	game::self ().state (195.0f, G->zombie_cruc5);
	qc::zombie_lurk ();
}

// orig_mon_zombie.qc:120
void zombie_cruc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_cruc5);
	// void() zombie_cruc5    = [ $cruc_5, zombie_cruc6 ] { zombie_lurk(); };
	game::self ().state (196.0f, G->zombie_cruc6);
	qc::zombie_lurk ();
}

// orig_mon_zombie.qc:121
void zombie_cruc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_cruc6);
	// void() zombie_cruc6    = [ $cruc_6, zombie_cruc1 ] { zombie_lurk(); };
	game::self ().state (197.0f, G->zombie_cruc1);
	qc::zombie_lurk ();
}

// orig_mon_zombie.qc:123
void zombie_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk1);
	// void() zombie_walk1        =[    $walk1,        zombie_walk2    ] {ai_walk(0);};
	game::self ().state (15.0f, G->zombie_walk2);
	qc::ai_walk (0.0f);
}

// orig_mon_zombie.qc:124
void zombie_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk2);
	// void() zombie_walk2        =[    $walk2,        zombie_walk3    ] {ai_walk(2);};
	game::self ().state (16.0f, G->zombie_walk3);
	qc::ai_walk (2.0f);
}

// orig_mon_zombie.qc:125
void zombie_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk3);
	// void() zombie_walk3        =[    $walk3,        zombie_walk4    ] {ai_walk(3);};
	game::self ().state (17.0f, G->zombie_walk4);
	qc::ai_walk (3.0f);
}

// orig_mon_zombie.qc:126
void zombie_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk4);
	// void() zombie_walk4        =[    $walk4,        zombie_walk5    ] {ai_walk(2);};
	game::self ().state (18.0f, G->zombie_walk5);
	qc::ai_walk (2.0f);
}

// orig_mon_zombie.qc:127
void zombie_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk5);
	// void() zombie_walk5        =[    $walk5,        zombie_walk6    ] {ai_walk(1);};
	game::self ().state (19.0f, G->zombie_walk6);
	qc::ai_walk (1.0f);
}

// orig_mon_zombie.qc:128
void zombie_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk6);
	// void() zombie_walk6        =[    $walk6,        zombie_walk7    ] {ai_walk(0);};
	game::self ().state (20.0f, G->zombie_walk7);
	qc::ai_walk (0.0f);
}

// orig_mon_zombie.qc:129
void zombie_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk7);
	// void() zombie_walk7        =[    $walk7,        zombie_walk8    ] {ai_walk(0);};
	game::self ().state (21.0f, G->zombie_walk8);
	qc::ai_walk (0.0f);
}

// orig_mon_zombie.qc:130
void zombie_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk8);
	// void() zombie_walk8        =[    $walk8,        zombie_walk9    ] {ai_walk(0);};
	game::self ().state (22.0f, G->zombie_walk9);
	qc::ai_walk (0.0f);
}

// orig_mon_zombie.qc:131
void zombie_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk9);
	// void() zombie_walk9        =[    $walk9,        zombie_walk10    ] {ai_walk(0);};
	game::self ().state (23.0f, G->zombie_walk10);
	qc::ai_walk (0.0f);
}

// orig_mon_zombie.qc:132
void zombie_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk10);
	// void() zombie_walk10    =[    $walk10,    zombie_walk11    ] {ai_walk(0);};
	game::self ().state (24.0f, G->zombie_walk11);
	qc::ai_walk (0.0f);
}

// orig_mon_zombie.qc:133
void zombie_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk11);
	// void() zombie_walk11    =[    $walk11,    zombie_walk12    ] {ai_walk(2);};
	game::self ().state (25.0f, G->zombie_walk12);
	qc::ai_walk (2.0f);
}

// orig_mon_zombie.qc:134
void zombie_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk12);
	// void() zombie_walk12    =[    $walk12,    zombie_walk13    ] {ai_walk(2);};
	game::self ().state (26.0f, G->zombie_walk13);
	qc::ai_walk (2.0f);
}

// orig_mon_zombie.qc:135
void zombie_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk13);
	// void() zombie_walk13    =[    $walk13,    zombie_walk14    ] {ai_walk(1);};
	game::self ().state (27.0f, G->zombie_walk14);
	qc::ai_walk (1.0f);
}

// orig_mon_zombie.qc:136
void zombie_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk14);
	// void() zombie_walk14    =[    $walk14,    zombie_walk15    ] {ai_walk(0);};
	game::self ().state (28.0f, G->zombie_walk15);
	qc::ai_walk (0.0f);
}

// orig_mon_zombie.qc:137
void zombie_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk15);
	// void() zombie_walk15    =[    $walk15,    zombie_walk16    ] {ai_walk(0);};
	game::self ().state (29.0f, G->zombie_walk16);
	qc::ai_walk (0.0f);
}

// orig_mon_zombie.qc:138
void zombie_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk16);
	// void() zombie_walk16    =[    $walk16,    zombie_walk17    ] {ai_walk(0);};
	game::self ().state (30.0f, G->zombie_walk17);
	qc::ai_walk (0.0f);
}

// orig_mon_zombie.qc:139
void zombie_walk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk17);
	// void() zombie_walk17    =[    $walk17,    zombie_walk18    ] {ai_walk(0);};
	game::self ().state (31.0f, G->zombie_walk18);
	qc::ai_walk (0.0f);
}

// orig_mon_zombie.qc:140
void zombie_walk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk18);
	// void() zombie_walk18    =[    $walk18,    zombie_walk19    ] {ai_walk(0);};
	game::self ().state (32.0f, G->zombie_walk19);
	qc::ai_walk (0.0f);
}

// orig_mon_zombie.qc:141
void zombie_walk19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk19);
	bool t0;
	// void() zombie_walk19    =[    $walk19,    zombie_walk1    ] {
	game::self ().state (33.0f, G->zombie_walk1);
	// ai_walk(0);
	qc::ai_walk (0.0f);
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "zombie/z_idle.wav", 1, ATTN_IDLE);};
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
}

// orig_mon_zombie.qc:146
void zombie_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run1);
	// void() zombie_run1        =[    $run1,        zombie_run2    ] {ai_run(1);self.inpain = 0;};
	game::self ().state (34.0f, G->zombie_run2);
	qc::ai_run (1.0f);
	game::self ().set (&qfields::inpain, 0.0f);
}

// orig_mon_zombie.qc:147
void zombie_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run2);
	// void() zombie_run2        =[    $run2,        zombie_run3    ] {ai_run(1);};
	game::self ().state (35.0f, G->zombie_run3);
	qc::ai_run (1.0f);
}

// orig_mon_zombie.qc:148
void zombie_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run3);
	// void() zombie_run3        =[    $run3,        zombie_run4    ] {ai_run(0);};
	game::self ().state (36.0f, G->zombie_run4);
	qc::ai_run (0.0f);
}

// orig_mon_zombie.qc:149
void zombie_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run4);
	// void() zombie_run4        =[    $run4,        zombie_run5    ] {ai_run(1);};
	game::self ().state (37.0f, G->zombie_run5);
	qc::ai_run (1.0f);
}

// orig_mon_zombie.qc:150
void zombie_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run5);
	// void() zombie_run5        =[    $run5,        zombie_run6    ] {ai_run(2);};
	game::self ().state (38.0f, G->zombie_run6);
	qc::ai_run (2.0f);
}

// orig_mon_zombie.qc:151
void zombie_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run6);
	// void() zombie_run6        =[    $run6,        zombie_run7    ] {ai_run(3);};
	game::self ().state (39.0f, G->zombie_run7);
	qc::ai_run (3.0f);
}

// orig_mon_zombie.qc:152
void zombie_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run7);
	// void() zombie_run7        =[    $run7,        zombie_run8    ] {ai_run(4);};
	game::self ().state (40.0f, G->zombie_run8);
	qc::ai_run (4.0f);
}

// orig_mon_zombie.qc:153
void zombie_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run8);
	// void() zombie_run8        =[    $run8,        zombie_run9    ] {ai_run(4);};
	game::self ().state (41.0f, G->zombie_run9);
	qc::ai_run (4.0f);
}

// orig_mon_zombie.qc:154
void zombie_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run9);
	// void() zombie_run9        =[    $run9,        zombie_run10    ] {ai_run(2);};
	game::self ().state (42.0f, G->zombie_run10);
	qc::ai_run (2.0f);
}

// orig_mon_zombie.qc:155
void zombie_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run10);
	// void() zombie_run10        =[    $run10,        zombie_run11    ] {ai_run(0);};
	game::self ().state (43.0f, G->zombie_run11);
	qc::ai_run (0.0f);
}

// orig_mon_zombie.qc:156
void zombie_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run11);
	// void() zombie_run11        =[    $run11,        zombie_run12    ] {ai_run(0);};
	game::self ().state (44.0f, G->zombie_run12);
	qc::ai_run (0.0f);
}

// orig_mon_zombie.qc:157
void zombie_run12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run12);
	// void() zombie_run12        =[    $run12,        zombie_run13    ] {ai_run(0);};
	game::self ().state (45.0f, G->zombie_run13);
	qc::ai_run (0.0f);
}

// orig_mon_zombie.qc:158
void zombie_run13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run13);
	// void() zombie_run13        =[    $run13,        zombie_run14    ] {ai_run(2);};
	game::self ().state (46.0f, G->zombie_run14);
	qc::ai_run (2.0f);
}

// orig_mon_zombie.qc:159
void zombie_run14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run14);
	// void() zombie_run14        =[    $run14,        zombie_run15    ] {ai_run(4);};
	game::self ().state (47.0f, G->zombie_run15);
	qc::ai_run (4.0f);
}

// orig_mon_zombie.qc:160
void zombie_run15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run15);
	// void() zombie_run15        =[    $run15,        zombie_run16    ] {ai_run(6);};
	game::self ().state (48.0f, G->zombie_run16);
	qc::ai_run (6.0f);
}

// orig_mon_zombie.qc:161
void zombie_run16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run16);
	// void() zombie_run16        =[    $run16,        zombie_run17    ] {ai_run(7);};
	game::self ().state (49.0f, G->zombie_run17);
	qc::ai_run (7.0f);
}

// orig_mon_zombie.qc:162
void zombie_run17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run17);
	// void() zombie_run17        =[    $run17,        zombie_run18    ] {ai_run(3);};
	game::self ().state (50.0f, G->zombie_run18);
	qc::ai_run (3.0f);
}

// orig_mon_zombie.qc:163
void zombie_run18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run18);
	bool t0;
	// void() zombie_run18        =[    $run18,        zombie_run1    ] {
	game::self ().state (51.0f, G->zombie_run1);
	// ai_run(8);
	qc::ai_run (8.0f);
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "zombie/z_idle.wav", 1, ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// if(random() > 0.8)
	t0 = qbi::random () > 0.800000012f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "zombie/z_idle1.wav", 1, ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle1_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// };
}

// orig_mon_zombie.qc:180
void ZombieGrenadeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ZombieGrenadeTouch);
	float t1, t2;
	int t0;
	// if(other == self.owner)
	if (G->other == E (G->self)->owner)
	{
		// return;        // don't explode on owner
		return;
	}
	// if(self.owner.mg3_szombie && (MG3_Shub_Is(other) || other.classname == "oldnew_child"))
	t0 = QI (E (E (G->self)->owner)->mg3_szombie);
	t1 = QF (t0) != 0.0f;
	if (QI (t1))
	{
		t1 = qc::MG3_Shub_Is (G->other);
		t2 = t1 != 0.0f;
		if (!QI (t2))
		{
			t2 = QCPP_SEQ (E (G->other)->classname, qstr::oldnew_child);
		}
		t1 = t1 || t2;
	}
	if (QF (t0) && t1)
	{
		// remove(self); // (a shub zombie's flesh passes Shub and her eyes: upstream SzombieGrenadeTouch)
		bi::remove (G->self);
		// return;
		return;
	}
	// if(other.takedamage)
	if (E (G->other)->takedamage != 0.0f)
	{
		// VR_Proj_Begin(QVR_PROJ_BOLT, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
		qc::VR_Proj_Begin (game::self (), G->TRUE_, 0.0f);
		// T_Damage(other, self, self.owner, 10);
		qc::T_Damage (G->other, G->self, Ent (QI (E (G->self)->owner.bits ())), 10.0f);
		// sound(self, CHAN_WEAPON, "zombie/z_hit.wav", 1, ATTN_NORM);
		qc::sound (G->self, G->TRUE_, qstr::zombie_z_hit_wav, 1.0f, G->TRUE_);
		// VR_Proj_End();
		qc::VR_Proj_End ();
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// sound(self, CHAN_WEAPON, "zombie/z_miss.wav", 1, ATTN_NORM);    // bounce sound
	qc::sound (G->self, G->TRUE_, qstr::zombie_z_miss_wav, 1.0f, G->TRUE_);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.avelocity = '0 0 0';
	game::self ().set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	// self.touch = SUB_Remove;
	game::self ().set (&qfields::touch, G->SUB_Remove);
	// };
}

// orig_mon_zombie.qc:209
void ZombieFireGrenade (Ent self, glm::vec3 st)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ZombieFireGrenade);
	int missile, t0;
	glm::vec3 org, v0;
	// sound(self, CHAN_WEAPON, "zombie/z_shot1.wav", 1, ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::zombie_z_shot1_wav, 1.0f, G->TRUE_);
	// missile = spawn();
	missile = bi::spawn ().ofs ();
	// missile.classname = "zgrenade";
	Ent (missile).set (&qfields::classname, qstr::zgrenade);
	// missile.owner = self;
	Ent (missile).set (&qfields::owner, self);
	// VR_AI_Tag(missile);
	qc::VR_AI_Tag (self, Ent (missile));
	// missile.movetype = MOVETYPE_BOUNCE;
	Ent (missile).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// missile.solid = SOLID_BBOX;
	Ent (missile).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// org = self.origin + st_x * v_forward + st_y * v_right + (st_z - 24) * v_up;
	v0 = self->origin + (st.x * G->v_forward);
	v0 = v0 + (st.y * G->v_right);
	org = v0 + ((st.z - 24.0f) * G->v_up);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// if(!VR_AI_ShotReady(org)) { remove(missile); return; }
	t0 = QI (qc::VR_AI_ShotReady (self, org));
	if (!t0)
	{
		bi::remove (Ent (missile));
		return;
	}
	// missile.velocity = normalize(VR_AI_Origin(self.enemy) - org);
	Ent (missile).set (&qfields::velocity, qbi::normalize (qc::VR_AI_Origin (self, self->enemy) - org));
	// missile.velocity = missile.velocity * AD_MonsterSpeed(600, AD_PROJ_ZOMBIE); // AD support: AD's speed for the skill by the Projectile Rules (vr_ad_bridge.qc)
	v0 = E (missile)->velocity;
	v0 = v0 * qc::AD_MonsterSpeed (600.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	Ent (missile).set (&qfields::velocity, v0);
	// missile.velocity_z = 200;
	QSETF (missile, fld::velocity_z, 365088, 200.0f);
	// VR_Lob_Aim(missile, org); // QVR: at the enemy's height (vr_ogre_aim_height)
	qc::VR_Lob_Aim (self, Ent (missile), org);
	// missile.velocity = VR_AimCone_Bend(missile.velocity, VR_AIM_WIDE); // QVR: bent to its facing's aim cone (vr_aimcone.qc)
	Ent (missile).set (&qfields::velocity, qc::VR_AimCone_Bend (self, E (missile)->velocity, G->VR_ATT_DAGGER_));
	// missile.avelocity = '3000 1000 2000';
	Ent (missile).set (&qfields::avelocity, glm::vec3 (3000.0f, 1000.0f, 2000.0f));
	// missile.touch = ZombieGrenadeTouch;
	Ent (missile).set (&qfields::touch, G->ZombieGrenadeTouch);
	// missile.nextthink = time + 2.5;
	Ent (missile).set (&qfields::nextthink, G->time + 2.5f);
	// missile.think = SUB_Remove;
	Ent (missile).set (&qfields::think, G->SUB_Remove);
	// setmodel(missile, "progs/zom_gib.mdl");
	bi::setmodel (Ent (missile), qstr::progs_zom_gib_mdl);
	// setsize(missile, '0 0 0', '0 0 0');
	bi::setsize (Ent (missile), glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// setorigin(missile, org);
	bi::setorigin (Ent (missile), org);
	// };
}

// orig_mon_zombie.qc:250
void zombie_atta1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_atta1);
	// void() zombie_atta1        =[    $atta1,        zombie_atta2    ] {ai_face();};
	self.state (52.0f, G->zombie_atta2);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:251
void zombie_atta2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_atta2);
	// void() zombie_atta2        =[    $atta2,        zombie_atta3    ] {ai_face();};
	self.state (53.0f, G->zombie_atta3);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:252
void zombie_atta3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_atta3);
	// void() zombie_atta3        =[    $atta3,        zombie_atta4    ] {ai_face();};
	self.state (54.0f, G->zombie_atta4);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:253
void zombie_atta4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_atta4);
	// void() zombie_atta4        =[    $atta4,        zombie_atta5    ] {ai_face();};
	self.state (55.0f, G->zombie_atta5);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:254
void zombie_atta5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_atta5);
	// void() zombie_atta5        =[    $atta5,        zombie_atta6    ] {ai_face();};
	self.state (56.0f, G->zombie_atta6);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:255
void zombie_atta6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_atta6);
	// void() zombie_atta6        =[    $atta6,        zombie_atta7    ] {ai_face();};
	self.state (57.0f, G->zombie_atta7);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:256
void zombie_atta7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_atta7);
	// void() zombie_atta7        =[    $atta7,        zombie_atta8    ] {ai_face();};
	self.state (58.0f, G->zombie_atta8);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:257
void zombie_atta8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_atta8);
	// void() zombie_atta8        =[    $atta8,        zombie_atta9    ] {ai_face();};
	self.state (59.0f, G->zombie_atta9);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:258
void zombie_atta9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_atta9);
	// void() zombie_atta9        =[    $atta9,        zombie_atta10    ] {ai_face();};
	self.state (60.0f, G->zombie_atta10);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:259
void zombie_atta10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_atta10);
	// void() zombie_atta10    =[    $atta10,    zombie_atta11    ] {ai_face();};
	self.state (61.0f, G->zombie_atta11);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:260
void zombie_atta11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_atta11);
	// void() zombie_atta11    =[    $atta11,    zombie_atta12    ] {ai_face();};
	self.state (62.0f, G->zombie_atta12);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:261
void zombie_atta12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_atta12);
	// void() zombie_atta12    =[    $atta12,    zombie_atta13    ] {ai_face();};
	self.state (63.0f, G->zombie_atta13);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:262
void zombie_atta13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_atta13);
	bool t0;
	// void() zombie_atta13    =[    $atta13,    zombie_run1    ] {
	self.state (64.0f, G->zombie_run1);
	// if(VR_AimCone_Wait(zombie_atta13, VR_AIM_WIDE)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->zombie_atta13, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ai_face();ZombieFireGrenade('-10 -22 30');};
	qc::ai_face (self);
	qc::ZombieFireGrenade (self, glm::vec3 (-10.0f, -22.0f, 30.0f));
}

// orig_mon_zombie.qc:266
void zombie_attb1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attb1);
	// void() zombie_attb1        =[    $attb1,        zombie_attb2    ] {ai_face();};
	self.state (65.0f, G->zombie_attb2);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:267
void zombie_attb2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attb2);
	// void() zombie_attb2        =[    $attb2,        zombie_attb3    ] {ai_face();};
	self.state (66.0f, G->zombie_attb3);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:268
void zombie_attb3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attb3);
	// void() zombie_attb3        =[    $attb3,        zombie_attb4    ] {ai_face();};
	self.state (67.0f, G->zombie_attb4);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:269
void zombie_attb4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attb4);
	// void() zombie_attb4        =[    $attb4,        zombie_attb5    ] {ai_face();};
	self.state (68.0f, G->zombie_attb5);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:270
void zombie_attb5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attb5);
	// void() zombie_attb5        =[    $attb5,        zombie_attb6    ] {ai_face();};
	self.state (69.0f, G->zombie_attb6);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:271
void zombie_attb6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attb6);
	// void() zombie_attb6        =[    $attb6,        zombie_attb7    ] {ai_face();};
	self.state (70.0f, G->zombie_attb7);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:272
void zombie_attb7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attb7);
	// void() zombie_attb7        =[    $attb7,        zombie_attb8    ] {ai_face();};
	self.state (71.0f, G->zombie_attb8);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:273
void zombie_attb8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attb8);
	// void() zombie_attb8        =[    $attb8,        zombie_attb9    ] {ai_face();};
	self.state (72.0f, G->zombie_attb9);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:274
void zombie_attb9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attb9);
	// void() zombie_attb9        =[    $attb9,        zombie_attb10    ] {ai_face();};
	self.state (73.0f, G->zombie_attb10);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:275
void zombie_attb10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attb10);
	// void() zombie_attb10    =[    $attb10,    zombie_attb11    ] {ai_face();};
	self.state (74.0f, G->zombie_attb11);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:276
void zombie_attb11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attb11);
	// void() zombie_attb11    =[    $attb11,    zombie_attb12    ] {ai_face();};
	self.state (75.0f, G->zombie_attb12);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:277
void zombie_attb12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attb12);
	// void() zombie_attb12    =[    $attb12,    zombie_attb13    ] {ai_face();};
	self.state (76.0f, G->zombie_attb13);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:278
void zombie_attb13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attb13);
	// void() zombie_attb13    =[    $attb13,    zombie_attb14    ] {ai_face();};
	self.state (77.0f, G->zombie_attb14);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:279
void zombie_attb14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attb14);
	bool t0;
	// void() zombie_attb14    =[    $attb13,    zombie_run1    ] {
	self.state (77.0f, G->zombie_run1);
	// if(VR_AimCone_Wait(zombie_attb14, VR_AIM_WIDE)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->zombie_attb14, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ai_face();ZombieFireGrenade('-10 -24 29');};
	qc::ai_face (self);
	qc::ZombieFireGrenade (self, glm::vec3 (-10.0f, -24.0f, 29.0f));
}

// orig_mon_zombie.qc:283
void zombie_attc1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attc1);
	// void() zombie_attc1        =[    $attc1,        zombie_attc2    ] {ai_face();};
	self.state (79.0f, G->zombie_attc2);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:284
void zombie_attc2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attc2);
	// void() zombie_attc2        =[    $attc2,        zombie_attc3    ] {ai_face();};
	self.state (80.0f, G->zombie_attc3);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:285
void zombie_attc3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attc3);
	// void() zombie_attc3        =[    $attc3,        zombie_attc4    ] {ai_face();};
	self.state (81.0f, G->zombie_attc4);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:286
void zombie_attc4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attc4);
	// void() zombie_attc4        =[    $attc4,        zombie_attc5    ] {ai_face();};
	self.state (82.0f, G->zombie_attc5);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:287
void zombie_attc5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attc5);
	// void() zombie_attc5        =[    $attc5,        zombie_attc6    ] {ai_face();};
	self.state (83.0f, G->zombie_attc6);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:288
void zombie_attc6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attc6);
	// void() zombie_attc6        =[    $attc6,        zombie_attc7    ] {ai_face();};
	self.state (84.0f, G->zombie_attc7);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:289
void zombie_attc7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attc7);
	// void() zombie_attc7        =[    $attc7,        zombie_attc8    ] {ai_face();};
	self.state (85.0f, G->zombie_attc8);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:290
void zombie_attc8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attc8);
	// void() zombie_attc8        =[    $attc8,        zombie_attc9    ] {ai_face();};
	self.state (86.0f, G->zombie_attc9);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:291
void zombie_attc9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attc9);
	// void() zombie_attc9        =[    $attc9,        zombie_attc10    ] {ai_face();};
	self.state (87.0f, G->zombie_attc10);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:292
void zombie_attc10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attc10);
	// void() zombie_attc10    =[    $attc10,    zombie_attc11    ] {ai_face();};
	self.state (88.0f, G->zombie_attc11);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:293
void zombie_attc11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attc11);
	// void() zombie_attc11    =[    $attc11,    zombie_attc12    ] {ai_face();};
	self.state (89.0f, G->zombie_attc12);
	qc::ai_face (self);
}

// orig_mon_zombie.qc:294
void zombie_attc12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attc12);
	bool t0;
	// void() zombie_attc12    =[    $attc12,    zombie_run1        ] {
	self.state (90.0f, G->zombie_run1);
	// if(VR_AimCone_Wait(zombie_attc12, VR_AIM_WIDE)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait (self, G->zombie_attc12, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ai_face();ZombieFireGrenade('-12 -19 29');};
	qc::ai_face (self);
	qc::ZombieFireGrenade (self, glm::vec3 (-12.0f, -19.0f, 29.0f));
}

// orig_mon_zombie.qc:299
void zombie_missile ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_missile);
	float r;
	// droptofloor();
	bi::droptofloor ();
	// r = random();
	r = qbi::random ();
	// if(r < 0.3)
	if (r < 0.300000012f)
	{
		// zombie_atta1();
		qc::zombie_atta1 (game::self ());
		// };
		return;
	}
	// else if(r < 0.6)
	if (r < 0.600000024f)
	{
		// zombie_attb1();
		qc::zombie_attb1 (game::self ());
		// };
		return;
	}
	// zombie_attc1();
	qc::zombie_attc1 (game::self ());
	// };
}

// orig_mon_zombie.qc:322
void zombie_paina1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paina1);
	// void() zombie_paina1    =[    $paina1,    zombie_paina2    ] {sound(self, CHAN_VOICE, "zombie/z_pain.wav", 1, ATTN_NORM);};
	self.state (91.0f, G->zombie_paina2);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_pain_wav, 1.0f, G->TRUE_);
}

// orig_mon_zombie.qc:323
void zombie_paina2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paina2);
	// void() zombie_paina2    =[    $paina2,    zombie_paina3    ] {ai_painforward(3);};
	self.state (92.0f, G->zombie_paina3);
	qc::ai_painforward (self, 3.0f);
}

// orig_mon_zombie.qc:324
void zombie_paina3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paina3);
	// void() zombie_paina3    =[    $paina3,    zombie_paina4    ] {ai_painforward(1);};
	self.state (93.0f, G->zombie_paina4);
	qc::ai_painforward (self, 1.0f);
}

// orig_mon_zombie.qc:325
void zombie_paina4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paina4);
	// void() zombie_paina4    =[    $paina4,    zombie_paina5    ] {ai_pain(1);};
	self.state (94.0f, G->zombie_paina5);
	qc::ai_pain (self, 1.0f);
}

// orig_mon_zombie.qc:326
void zombie_paina5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paina5);
	// void() zombie_paina5    =[    $paina5,    zombie_paina6    ] {ai_pain(3);};
	self.state (95.0f, G->zombie_paina6);
	qc::ai_pain (self, 3.0f);
}

// orig_mon_zombie.qc:327
void zombie_paina6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paina6);
	// void() zombie_paina6    =[    $paina6,    zombie_paina7    ] {ai_pain(1);};
	self.state (96.0f, G->zombie_paina7);
	qc::ai_pain (self, 1.0f);
}

// orig_mon_zombie.qc:328
void zombie_paina7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paina7);
	// void() zombie_paina7    =[    $paina7,    zombie_paina8    ] {};
	game::self ().state (97.0f, G->zombie_paina8);
}

// orig_mon_zombie.qc:329
void zombie_paina8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paina8);
	// void() zombie_paina8    =[    $paina8,    zombie_paina9    ] {};
	game::self ().state (98.0f, G->zombie_paina9);
}

// orig_mon_zombie.qc:330
void zombie_paina9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paina9);
	// void() zombie_paina9    =[    $paina9,    zombie_paina10    ] {};
	game::self ().state (99.0f, G->zombie_paina10);
}

// orig_mon_zombie.qc:331
void zombie_paina10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paina10);
	// void() zombie_paina10    =[    $paina10,    zombie_paina11    ] {};
	game::self ().state (100.0f, G->zombie_paina11);
}

// orig_mon_zombie.qc:332
void zombie_paina11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paina11);
	// void() zombie_paina11    =[    $paina11,    zombie_paina12    ] {};
	game::self ().state (101.0f, G->zombie_paina12);
}

// orig_mon_zombie.qc:333
void zombie_paina12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paina12);
	// void() zombie_paina12    =[    $paina12,    zombie_run1        ] {};
	game::self ().state (102.0f, G->zombie_run1);
}

// orig_mon_zombie.qc:335
void zombie_painb1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb1);
	// void() zombie_painb1    =[    $painb1,    zombie_painb2    ] {sound(self, CHAN_VOICE, "zombie/z_pain1.wav", 1, ATTN_NORM);};
	self.state (103.0f, G->zombie_painb2);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_pain1_wav, 1.0f, G->TRUE_);
}

// orig_mon_zombie.qc:336
void zombie_painb2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb2);
	// void() zombie_painb2    =[    $painb2,    zombie_painb3    ] {ai_pain(2);};
	self.state (104.0f, G->zombie_painb3);
	qc::ai_pain (self, 2.0f);
}

// orig_mon_zombie.qc:337
void zombie_painb3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb3);
	// void() zombie_painb3    =[    $painb3,    zombie_painb4    ] {ai_pain(8);};
	self.state (105.0f, G->zombie_painb4);
	qc::ai_pain (self, 8.0f);
}

// orig_mon_zombie.qc:338
void zombie_painb4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb4);
	// void() zombie_painb4    =[    $painb4,    zombie_painb5    ] {ai_pain(6);};
	self.state (106.0f, G->zombie_painb5);
	qc::ai_pain (self, 6.0f);
}

// orig_mon_zombie.qc:339
void zombie_painb5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb5);
	// void() zombie_painb5    =[    $painb5,    zombie_painb6    ] {ai_pain(2);};
	self.state (107.0f, G->zombie_painb6);
	qc::ai_pain (self, 2.0f);
}

// orig_mon_zombie.qc:340
void zombie_painb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb6);
	// void() zombie_painb6    =[    $painb6,    zombie_painb7    ] {};
	game::self ().state (108.0f, G->zombie_painb7);
}

// orig_mon_zombie.qc:341
void zombie_painb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb7);
	// void() zombie_painb7    =[    $painb7,    zombie_painb8    ] {};
	game::self ().state (109.0f, G->zombie_painb8);
}

// orig_mon_zombie.qc:342
void zombie_painb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb8);
	// void() zombie_painb8    =[    $painb8,    zombie_painb9    ] {};
	game::self ().state (110.0f, G->zombie_painb9);
}

// orig_mon_zombie.qc:343
void zombie_painb9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb9);
	// void() zombie_painb9    =[    $painb9,    zombie_painb10    ] {
	self.state (111.0f, G->zombie_painb10);
	// sound(self, CHAN_BODY, "zombie/z_fall.wav", 1, ATTN_NORM);
	qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::zombie_z_fall_wav, 1.0f, G->TRUE_);
	// self.wad = ZOMBIE_ONGROUND;
	self.set (&qfields::wad, game::Str (G->ZOMBIE_ONGROUND_));
	// };
}

// orig_mon_zombie.qc:349
void zombie_painb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb10);
	// void() zombie_painb10    =[    $painb10,    zombie_painb11    ] {};
	game::self ().state (112.0f, G->zombie_painb11);
}

// orig_mon_zombie.qc:350
void zombie_painb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb11);
	// void() zombie_painb11    =[    $painb11,    zombie_painb12    ] {};
	game::self ().state (113.0f, G->zombie_painb12);
}

// orig_mon_zombie.qc:351
void zombie_painb12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb12);
	// void() zombie_painb12    =[    $painb12,    zombie_painb13    ]
	self.state (114.0f, G->zombie_painb13);
	// self.wad = "";
	self.set (&qfields::wad, qstr::empty);
	// };
}

// orig_mon_zombie.qc:356
void zombie_painb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb13);
	// void() zombie_painb13    =[    $painb13,    zombie_painb14    ] {};
	game::self ().state (115.0f, G->zombie_painb14);
}

// orig_mon_zombie.qc:357
void zombie_painb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb14);
	// void() zombie_painb14    =[    $painb14,    zombie_painb15    ] {};
	game::self ().state (116.0f, G->zombie_painb15);
}

// orig_mon_zombie.qc:358
void zombie_painb15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb15);
	// void() zombie_painb15    =[    $painb15,    zombie_painb16    ] {};
	game::self ().state (117.0f, G->zombie_painb16);
}

// orig_mon_zombie.qc:359
void zombie_painb16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb16);
	// void() zombie_painb16    =[    $painb16,    zombie_painb17    ] {};
	game::self ().state (118.0f, G->zombie_painb17);
}

// orig_mon_zombie.qc:360
void zombie_painb17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb17);
	// void() zombie_painb17    =[    $painb17,    zombie_painb18    ] {};
	game::self ().state (119.0f, G->zombie_painb18);
}

// orig_mon_zombie.qc:361
void zombie_painb18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb18);
	// void() zombie_painb18    =[    $painb18,    zombie_painb19    ] {};
	game::self ().state (120.0f, G->zombie_painb19);
}

// orig_mon_zombie.qc:362
void zombie_painb19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb19);
	// void() zombie_painb19    =[    $painb19,    zombie_painb20    ] {};
	game::self ().state (121.0f, G->zombie_painb20);
}

// orig_mon_zombie.qc:363
void zombie_painb20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb20);
	// void() zombie_painb20    =[    $painb20,    zombie_painb21    ] {};
	game::self ().state (122.0f, G->zombie_painb21);
}

// orig_mon_zombie.qc:364
void zombie_painb21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb21);
	// void() zombie_painb21    =[    $painb21,    zombie_painb22    ] {};
	game::self ().state (123.0f, G->zombie_painb22);
}

// orig_mon_zombie.qc:365
void zombie_painb22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb22);
	// void() zombie_painb22    =[    $painb22,    zombie_painb23    ] {};
	game::self ().state (124.0f, G->zombie_painb23);
}

// orig_mon_zombie.qc:366
void zombie_painb23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb23);
	// void() zombie_painb23    =[    $painb23,    zombie_painb24    ] {};
	game::self ().state (125.0f, G->zombie_painb24);
}

// orig_mon_zombie.qc:367
void zombie_painb24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb24);
	// void() zombie_painb24    =[    $painb24,    zombie_painb25    ] {};
	game::self ().state (126.0f, G->zombie_painb25);
}

// orig_mon_zombie.qc:368
void zombie_painb25 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb25);
	// void() zombie_painb25    =[    $painb25,    zombie_painb26    ] {ai_painforward(1);};
	self.state (127.0f, G->zombie_painb26);
	qc::ai_painforward (self, 1.0f);
}

// orig_mon_zombie.qc:369
void zombie_painb26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb26);
	// void() zombie_painb26    =[    $painb26,    zombie_painb27    ] {};
	game::self ().state (128.0f, G->zombie_painb27);
}

// orig_mon_zombie.qc:370
void zombie_painb27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb27);
	// void() zombie_painb27    =[    $painb27,    zombie_painb28    ] {};
	game::self ().state (129.0f, G->zombie_painb28);
}

// orig_mon_zombie.qc:371
void zombie_painb28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb28);
	// void() zombie_painb28    =[    $painb28,    zombie_run1        ] {};
	game::self ().state (130.0f, G->zombie_run1);
}

// orig_mon_zombie.qc:373
void zombie_painc1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc1);
	// void() zombie_painc1    =[    $painc1,    zombie_painc2    ] {sound(self, CHAN_VOICE, "zombie/z_pain1.wav", 1, ATTN_NORM);};
	self.state (131.0f, G->zombie_painc2);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_pain1_wav, 1.0f, G->TRUE_);
}

// orig_mon_zombie.qc:374
void zombie_painc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc2);
	// void() zombie_painc2    =[    $painc2,    zombie_painc3    ] {};
	game::self ().state (132.0f, G->zombie_painc3);
}

// orig_mon_zombie.qc:375
void zombie_painc3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc3);
	// void() zombie_painc3    =[    $painc3,    zombie_painc4    ] {ai_pain(3);};
	self.state (133.0f, G->zombie_painc4);
	qc::ai_pain (self, 3.0f);
}

// orig_mon_zombie.qc:376
void zombie_painc4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc4);
	// void() zombie_painc4    =[    $painc4,    zombie_painc5    ] {ai_pain(1);};
	self.state (134.0f, G->zombie_painc5);
	qc::ai_pain (self, 1.0f);
}

// orig_mon_zombie.qc:377
void zombie_painc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc5);
	// void() zombie_painc5    =[    $painc5,    zombie_painc6    ] {};
	game::self ().state (135.0f, G->zombie_painc6);
}

// orig_mon_zombie.qc:378
void zombie_painc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc6);
	// void() zombie_painc6    =[    $painc6,    zombie_painc7    ] {};
	game::self ().state (136.0f, G->zombie_painc7);
}

// orig_mon_zombie.qc:379
void zombie_painc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc7);
	// void() zombie_painc7    =[    $painc7,    zombie_painc8    ] {};
	game::self ().state (137.0f, G->zombie_painc8);
}

// orig_mon_zombie.qc:380
void zombie_painc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc8);
	// void() zombie_painc8    =[    $painc8,    zombie_painc9    ] {};
	game::self ().state (138.0f, G->zombie_painc9);
}

// orig_mon_zombie.qc:381
void zombie_painc9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc9);
	// void() zombie_painc9    =[    $painc9,    zombie_painc10    ] {};
	game::self ().state (139.0f, G->zombie_painc10);
}

// orig_mon_zombie.qc:382
void zombie_painc10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc10);
	// void() zombie_painc10    =[    $painc10,    zombie_painc11    ] {};
	game::self ().state (140.0f, G->zombie_painc11);
}

// orig_mon_zombie.qc:383
void zombie_painc11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc11);
	// void() zombie_painc11    =[    $painc11,    zombie_painc12    ] {ai_painforward(1);};
	self.state (141.0f, G->zombie_painc12);
	qc::ai_painforward (self, 1.0f);
}

// orig_mon_zombie.qc:384
void zombie_painc12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc12);
	// void() zombie_painc12    =[    $painc12,    zombie_painc13    ] {ai_painforward(1);};
	self.state (142.0f, G->zombie_painc13);
	qc::ai_painforward (self, 1.0f);
}

// orig_mon_zombie.qc:385
void zombie_painc13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc13);
	// void() zombie_painc13    =[    $painc13,    zombie_painc14    ] {};
	game::self ().state (143.0f, G->zombie_painc14);
}

// orig_mon_zombie.qc:386
void zombie_painc14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc14);
	// void() zombie_painc14    =[    $painc14,    zombie_painc15    ] {};
	game::self ().state (144.0f, G->zombie_painc15);
}

// orig_mon_zombie.qc:387
void zombie_painc15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc15);
	// void() zombie_painc15    =[    $painc15,    zombie_painc16    ] {};
	game::self ().state (145.0f, G->zombie_painc16);
}

// orig_mon_zombie.qc:388
void zombie_painc16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc16);
	// void() zombie_painc16    =[    $painc16,    zombie_painc17    ] {};
	game::self ().state (146.0f, G->zombie_painc17);
}

// orig_mon_zombie.qc:389
void zombie_painc17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc17);
	// void() zombie_painc17    =[    $painc17,    zombie_painc18    ] {};
	game::self ().state (147.0f, G->zombie_painc18);
}

// orig_mon_zombie.qc:390
void zombie_painc18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc18);
	// void() zombie_painc18    =[    $painc18,    zombie_run1    ] {};
	game::self ().state (148.0f, G->zombie_run1);
}

// orig_mon_zombie.qc:392
void zombie_paind1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paind1);
	// void() zombie_paind1    =[    $paind1,    zombie_paind2    ]
	self.state (149.0f, G->zombie_paind2);
	// sound(self, CHAN_VOICE, "zombie/z_pain.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_pain_wav, 1.0f, G->TRUE_);
	// droptofloor();
	bi::droptofloor ();
	// };
}

// orig_mon_zombie.qc:397
void zombie_paind2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paind2);
	// void() zombie_paind2    =[    $paind2,    zombie_paind3    ] {};
	game::self ().state (150.0f, G->zombie_paind3);
}

// orig_mon_zombie.qc:398
void zombie_paind3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paind3);
	// void() zombie_paind3    =[    $paind3,    zombie_paind4    ] {};
	game::self ().state (151.0f, G->zombie_paind4);
}

// orig_mon_zombie.qc:399
void zombie_paind4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paind4);
	// void() zombie_paind4    =[    $paind4,    zombie_paind5    ] {};
	game::self ().state (152.0f, G->zombie_paind5);
}

// orig_mon_zombie.qc:400
void zombie_paind5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paind5);
	// void() zombie_paind5    =[    $paind5,    zombie_paind6    ] {};
	game::self ().state (153.0f, G->zombie_paind6);
}

// orig_mon_zombie.qc:401
void zombie_paind6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paind6);
	// void() zombie_paind6    =[    $paind6,    zombie_paind7    ] {};
	game::self ().state (154.0f, G->zombie_paind7);
}

// orig_mon_zombie.qc:402
void zombie_paind7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paind7);
	// void() zombie_paind7    =[    $paind7,    zombie_paind8    ] {};
	game::self ().state (155.0f, G->zombie_paind8);
}

// orig_mon_zombie.qc:403
void zombie_paind8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paind8);
	// void() zombie_paind8    =[    $paind8,    zombie_paind9    ] {};
	game::self ().state (156.0f, G->zombie_paind9);
}

// orig_mon_zombie.qc:404
void zombie_paind9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paind9);
	// void() zombie_paind9    =[    $paind9,    zombie_paind10    ] {ai_pain(1);};
	self.state (157.0f, G->zombie_paind10);
	qc::ai_pain (self, 1.0f);
}

// orig_mon_zombie.qc:405
void zombie_paind10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paind10);
	// void() zombie_paind10    =[    $paind10,    zombie_paind11    ] {};
	game::self ().state (158.0f, G->zombie_paind11);
}

// orig_mon_zombie.qc:406
void zombie_paind11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paind11);
	// void() zombie_paind11    =[    $paind11,    zombie_paind12    ] {};
	game::self ().state (159.0f, G->zombie_paind12);
}

// orig_mon_zombie.qc:407
void zombie_paind12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paind12);
	// void() zombie_paind12    =[    $paind12,    zombie_paind13    ] {};
	game::self ().state (160.0f, G->zombie_paind13);
}

// orig_mon_zombie.qc:408
void zombie_paind13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paind13);
	// void() zombie_paind13    =[    $paind13,    zombie_run1    ] {};
	game::self ().state (161.0f, G->zombie_run1);
}

// orig_mon_zombie.qc:410
void mg3_zombie_hang1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mg3_zombie_hang1);
	// void() mg3_zombie_hang1 =[    $paine1,    mg3_zombie_hang1 ] {}; // (Dawn of the Machine's hanging zombie: vr_mg3_bn.qc)
	game::self ().state (162.0f, G->mg3_zombie_hang1);
}

// orig_mon_zombie.qc:414
void zombie_lie (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_lie);
	// setsize(self, '-16 -16 -24', '16 16 -16');
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, -16.0f));
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
}

// orig_mon_zombie.qc:418
void zombie_paine1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine1);
	// void() zombie_paine1    =[    $paine1,    zombie_paine2    ]
	self.state (162.0f, G->zombie_paine2);
	// sound(self, CHAN_VOICE, "zombie/z_pain.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_pain_wav, 1.0f, G->TRUE_);
	// self.health = 60;
	self.set (&qfields::health, 60.0f);
	// };
}

// orig_mon_zombie.qc:423
void zombie_paine2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine2);
	// void() zombie_paine2    =[    $paine2,    zombie_paine3    ] {ai_pain(8);};
	self.state (163.0f, G->zombie_paine3);
	qc::ai_pain (self, 8.0f);
}

// orig_mon_zombie.qc:424
void zombie_paine3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine3);
	// void() zombie_paine3    =[    $paine3,    zombie_paine4    ] {ai_pain(5);};
	self.state (164.0f, G->zombie_paine4);
	qc::ai_pain (self, 5.0f);
}

// orig_mon_zombie.qc:425
void zombie_paine4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine4);
	// void() zombie_paine4    =[    $paine4,    zombie_paine5    ] {ai_pain(3);};
	self.state (165.0f, G->zombie_paine5);
	qc::ai_pain (self, 3.0f);
}

// orig_mon_zombie.qc:426
void zombie_paine5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine5);
	// void() zombie_paine5    =[    $paine5,    zombie_paine6    ] {ai_pain(1);};
	self.state (166.0f, G->zombie_paine6);
	qc::ai_pain (self, 1.0f);
}

// orig_mon_zombie.qc:427
void zombie_paine6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine6);
	// void() zombie_paine6    =[    $paine6,    zombie_paine7    ] {ai_pain(2);};
	self.state (167.0f, G->zombie_paine7);
	qc::ai_pain (self, 2.0f);
}

// orig_mon_zombie.qc:428
void zombie_paine7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine7);
	// void() zombie_paine7    =[    $paine7,    zombie_paine8    ] {ai_pain(1);};
	self.state (168.0f, G->zombie_paine8);
	qc::ai_pain (self, 1.0f);
}

// orig_mon_zombie.qc:429
void zombie_paine8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine8);
	// void() zombie_paine8    =[    $paine8,    zombie_paine9    ] {ai_pain(1);};
	self.state (169.0f, G->zombie_paine9);
	qc::ai_pain (self, 1.0f);
}

// orig_mon_zombie.qc:430
void zombie_paine9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine9);
	// void() zombie_paine9    =[    $paine9,    zombie_paine10    ] {ai_pain(2);};
	self.state (170.0f, G->zombie_paine10);
	qc::ai_pain (self, 2.0f);
}

// orig_mon_zombie.qc:431
void zombie_paine10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine10);
	// void() zombie_paine10    =[    $paine10,    zombie_paine11    ]
	self.state (171.0f, G->zombie_paine11);
	// sound(self, CHAN_BODY, "zombie/z_fall.wav", 1, ATTN_NORM);
	qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::zombie_z_fall_wav, 1.0f, G->TRUE_);
	// zombie_lie(); // QVR: lying in reach of shots (stock: not solid, only an explosion's blast could reach it)
	qc::zombie_lie (self);
	// self.wad = ZOMBIE_ONGROUND;
	self.set (&qfields::wad, game::Str (G->ZOMBIE_ONGROUND_));
	// };
}

// orig_mon_zombie.qc:439
void zombie_paine11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine11);
	// void() zombie_paine11    =[    $paine11,    zombie_paine12    ]
	self.state (172.0f, G->zombie_paine12);
	// droptofloor();
	bi::droptofloor ();
	// self.nextthink = self.nextthink + 5;
	self.set (&qfields::nextthink, self->nextthink + 5.0f);
	// self.health = 60;
	self.set (&qfields::health, 60.0f);
	// };
}

// orig_mon_zombie.qc:445
void zombie_paine12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine12);
	int t0;
	// void() zombie_paine12    =[    $paine12,    zombie_paine13    ]
	self.state (173.0f, G->zombie_paine13);
	// droptofloor();
	bi::droptofloor ();
	// self.health = 60;
	self.set (&qfields::health, 60.0f);
	// sound(self, CHAN_VOICE, "zombie/z_idle.wav", 1, ATTN_IDLE);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
	// setsize(self, VEC_HULL_MIN, VEC_HULL_MAX);
	bi::setsize (self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if(!walkmove(0, 0))
	t0 = QI (bi::walkmove (0.0f, 0.0f));
	if (!t0)
	{
		// self.think = zombie_paine11;
		self.set (&qfields::think, G->zombie_paine11);
		// zombie_lie(); // QVR: (stock: not solid; it could lie there for good, untouchable)
		qc::zombie_lie (self);
		// return;
		return;
	}
	// self.wad = "";
	self.set (&qfields::wad, qstr::empty);
	// };
}

// orig_mon_zombie.qc:463
void zombie_paine13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine13);
	// void() zombie_paine13    =[    $paine13,    zombie_paine14    ] {};
	game::self ().state (174.0f, G->zombie_paine14);
}

// orig_mon_zombie.qc:464
void zombie_paine14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine14);
	// void() zombie_paine14    =[    $paine14,    zombie_paine15    ] {};
	game::self ().state (175.0f, G->zombie_paine15);
}

// orig_mon_zombie.qc:465
void zombie_paine15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine15);
	// void() zombie_paine15    =[    $paine15,    zombie_paine16    ] {};
	game::self ().state (176.0f, G->zombie_paine16);
}

// orig_mon_zombie.qc:466
void zombie_paine16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine16);
	// void() zombie_paine16    =[    $paine16,    zombie_paine17    ] {};
	game::self ().state (177.0f, G->zombie_paine17);
}

// orig_mon_zombie.qc:467
void zombie_paine17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine17);
	// void() zombie_paine17    =[    $paine17,    zombie_paine18    ] {};
	game::self ().state (178.0f, G->zombie_paine18);
}

// orig_mon_zombie.qc:468
void zombie_paine18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine18);
	// void() zombie_paine18    =[    $paine18,    zombie_paine19    ] {};
	game::self ().state (179.0f, G->zombie_paine19);
}

// orig_mon_zombie.qc:469
void zombie_paine19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine19);
	// void() zombie_paine19    =[    $paine19,    zombie_paine20    ] {};
	game::self ().state (180.0f, G->zombie_paine20);
}

// orig_mon_zombie.qc:470
void zombie_paine20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine20);
	// void() zombie_paine20    =[    $paine20,    zombie_paine21    ] {};
	game::self ().state (181.0f, G->zombie_paine21);
}

// orig_mon_zombie.qc:471
void zombie_paine21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine21);
	// void() zombie_paine21    =[    $paine21,    zombie_paine22    ] {};
	game::self ().state (182.0f, G->zombie_paine22);
}

// orig_mon_zombie.qc:472
void zombie_paine22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine22);
	// void() zombie_paine22    =[    $paine22,    zombie_paine23    ] {};
	game::self ().state (183.0f, G->zombie_paine23);
}

// orig_mon_zombie.qc:473
void zombie_paine23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine23);
	// void() zombie_paine23    =[    $paine23,    zombie_paine24    ] {};
	game::self ().state (184.0f, G->zombie_paine24);
}

// orig_mon_zombie.qc:474
void zombie_paine24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine24);
	// void() zombie_paine24    =[    $paine24,    zombie_paine25    ] {};
	game::self ().state (185.0f, G->zombie_paine25);
}

// orig_mon_zombie.qc:475
void zombie_paine25 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine25);
	// void() zombie_paine25    =[    $paine25,    zombie_paine26    ] {ai_painforward(5);};
	self.state (186.0f, G->zombie_paine26);
	qc::ai_painforward (self, 5.0f);
}

// orig_mon_zombie.qc:476
void zombie_paine26 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine26);
	// void() zombie_paine26    =[    $paine26,    zombie_paine27    ] {ai_painforward(3);};
	self.state (187.0f, G->zombie_paine27);
	qc::ai_painforward (self, 3.0f);
}

// orig_mon_zombie.qc:477
void zombie_paine27 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine27);
	// void() zombie_paine27    =[    $paine27,    zombie_paine28    ] {ai_painforward(1);};
	self.state (188.0f, G->zombie_paine28);
	qc::ai_painforward (self, 1.0f);
}

// orig_mon_zombie.qc:478
void zombie_paine28 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine28);
	// void() zombie_paine28    =[    $paine28,    zombie_paine29    ] {ai_pain(1);};
	self.state (189.0f, G->zombie_paine29);
	qc::ai_pain (self, 1.0f);
}

// orig_mon_zombie.qc:479
void zombie_paine29 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine29);
	// void() zombie_paine29    =[    $paine29,    zombie_paine30    ] {};
	game::self ().state (190.0f, G->zombie_paine30);
}

// orig_mon_zombie.qc:480
void zombie_paine30 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine30);
	// void() zombie_paine30    =[    $paine30,    zombie_run1        ] {};
	game::self ().state (191.0f, G->zombie_run1);
}

// orig_mon_zombie.qc:483
void zombie_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_die);
	// sound(self, CHAN_VOICE, "zombie/z_gib.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_gib_wav, 1.0f, G->TRUE_);
	// ThrowHead ("progs/h_zombie.mdl", self.health);
	F (OFS_PARM1) = self->health;
	I (OFS_PARM0) = qstr::progs_h_zombie_mdl.id ();
	QCPP_CALL (365630, 2, qct::ThrowHead);
	// ThrowGib("progs/gib1.mdl", self.health);
	F (OFS_PARM1) = self->health;
	I (OFS_PARM0) = qstr::progs_gib1_mdl.id ();
	QCPP_CALL (365633, 2, qct::ThrowGib);
	// ThrowGib("progs/gib2.mdl", self.health);
	F (OFS_PARM1) = self->health;
	I (OFS_PARM0) = qstr::progs_gib2_mdl.id ();
	QCPP_CALL (365636, 2, qct::ThrowGib);
	// ThrowGib("progs/gib3.mdl", self.health);
	F (OFS_PARM1) = self->health;
	I (OFS_PARM0) = qstr::progs_gib3_mdl.id ();
	QCPP_CALL (365639, 2, qct::ThrowGib);
	// };
}

// orig_mon_zombie.qc:514
void zombie_fall (Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_fall);
	const Ent self = game::self ();
	int t0;
	// self.inpain = 2;
	self.set (&qfields::inpain, 2.0f);
	// if(VR_Knockdown_ZombieFall(self, attacker))
	t0 = QI (qc::VR_Knockdown_ZombieFall (G->self, attacker) != 0.0f);
	if (t0)
	{
		// sound(self, CHAN_VOICE, "zombie/z_pain.wav", 1, ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::zombie_z_pain_wav, 1.0f, G->TRUE_);
		// return;
		return;
	}
	// zombie_paine1();
	qc::zombie_paine1 (self);
	// };
}

// orig_mon_zombie.qc:525
void zombie_pain (Ent attacker, float take)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_pain);
	const Ent self = game::self ();
	float r;
	if (qc::VR_Cruc_OnWall (self.ofs ()))
	{
		return; // QVR: still on its wall: its hits are summed there (vr_crucified.cpp VR_Cruc_Damage)
	}
	// self.health = 60;        // allways reset health
	self.set (&qfields::health, 60.0f);
	// if(take < 9)
	if (take < 9.0f)
	{
		// return;                // totally ignore
		return;
	}
	// if(self.inpain == 2)
	if (self->inpain == 2.0f)
	{
		// return;            // down on ground, so don't reset any counters
		return;
	}
	// if(self.vr_knockdown)
	if (self->vr_knockdown != 0.0f)
	{
		// return;
		return;
	}
	// if(take >= 25)
	if (take >= 25.0f)
	{
		// zombie_fall(attacker);
		qc::zombie_fall (attacker);
		// return;
		return;
	}
	// if(self.inpain)
	if (self->inpain != 0.0f)
	{
		// self.pain_finished = time + 3;
		self.set (&qfields::pain_finished, G->time + 3.0f);
		// return;            // currently going through an animation, don't change
		return;
	}
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// zombie_fall(attacker);
		qc::zombie_fall (attacker);
		// return;
		return;
	}
	// self.inpain = 1;
	self.set (&qfields::inpain, 1.0f);
	// r = random();
	r = qbi::random ();
	// if(r < 0.25)
	if (r < 0.25f)
	{
		// zombie_paina1();
		qc::zombie_paina1 (self);
		// };
		return;
	}
	// else if(r <  0.5)
	if (r < 0.5f)
	{
		// zombie_painb1();
		qc::zombie_painb1 (self);
		// };
		return;
	}
	// else if(r <  0.75)
	if (r < 0.75f)
	{
		// zombie_painc1();
		qc::zombie_painc1 (self);
		// };
		return;
	}
	// zombie_paind1();
	qc::zombie_paind1 (self);
	// };
}

// orig_mon_zombie.qc:588
float VR_Zombie_SawDown (Ent z)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Zombie_SawDown);
	int t1 = I (86279); // (read before written on a path: the VM's slot)
	int t0;
	// return z.classname == "monster_zombie" && z.th_pain == zombie_pain && z.inpain == 2 && z.health > 0;
	t0 = QI (QCPP_SEQ (E (z)->classname, qstr::monster_zombie));
	if (t0)
	{
		t1 = QI (E (z)->th_pain == G->zombie_pain);
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (E (z)->inpain == 2.0f);
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (E (z)->health > 0.0f);
	}
	return QF (t0) && QF (t1);
}

// orig_mon_zombie.qc:595
float VR_Zombie_SawHurt (Ent z, float hurt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Zombie_SawHurt);
	float need, ternary, scale;
	int t1 = I (86279); // (read before written on a path: the VM's slot)
	int ternary_77503, t0;
	// if(z.classname != "monster_zombie" || z.th_pain != zombie_pain || z.health <= 0 || hurt <= 0)
	t0 = QI (QCPP_SNE (E (z)->classname, qstr::monster_zombie));
	if (!t0)
	{
		t1 = QI (E (z)->th_pain != G->zombie_pain);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (!t0)
	{
		t1 = QI (E (z)->health <= 0.0f);
	}
	t0 = QI (QF (t0) || QF (t1));
	if (QF (t0) || (hurt <= 0.0f))
	{
		// return hurt;
		return hurt;
	}
	// if(time > z.vr_saw_zombie_last + VR_SAW_ZOMBIE_GAP)
	if (G->time > (E (z)->vr_saw_zombie_last + G->VR_BLADE_FROM_CLUB_))
	{
		// z.vr_saw_zombie_sum = 0;
		z.set (&qfields::vr_saw_zombie_sum, 0.0f);
	}
	// z.vr_saw_zombie_last = time;
	z.set (&qfields::vr_saw_zombie_last, G->time);
	// z.vr_saw_zombie_sum = z.vr_saw_zombie_sum + hurt;
	z.set (&qfields::vr_saw_zombie_sum, E (z)->vr_saw_zombie_sum + hurt);
	// float need = z.inpain == 2 ? VR_SAW_ZOMBIE_GIB : VR_SAW_ZOMBIE_DOWN;
	if (E (z)->inpain == 2.0f)
	{
		ternary = G->VR_MELEE_TIPJUMP_;
	}
	else
	{
		ternary = G->IID_ROCKETS_;
	}
	need = ternary;
	// if(cvar_hget(cvarh_vr_debug_chainsaw))
	t0 = QI (qbi::cvar_hget (G->cvarh_vr_debug_chainsaw) != 0.0f);
	if (t0)
	{
		// z.inpain == 2 ? "down: gibbed" : "knocked down"));
		if (E (z)->inpain == 2.0f)
		{
			ternary_77503 = qstr::down_gibbed.id ();
		}
		else
		{
			ternary_77503 = qstr::knocked_down.id ();
		}
		bi::dprint (bi::sprintf (qstr::chainsaw_zombie_cut_g_of_g, E (z)->vr_saw_zombie_sum, need, ternary_77503));
	}
	// if(z.vr_saw_zombie_sum < need)
	if (E (z)->vr_saw_zombie_sum < need)
	{
		// return hurt;
		return hurt;
	}
	// z.vr_saw_zombie_sum = 0;
	z.set (&qfields::vr_saw_zombie_sum, 0.0f);
	// float scale = max(0.01, cvar_hget(cvarh_vr_damage_to_enemies));
	scale = qbi::max_ (0.00999999978f, qbi::cvar_hget (G->cvarh_vr_damage_to_enemies));
	// return max(hurt, ceil(need / scale));
	return qbi::max_ (hurt, qbi::ceil (need / scale));
}

// orig_mon_zombie.qc:622
void zombie_sleep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_sleep);
	// void() zombie_sleep =[ $paine11, zombie_sleep ] { ai_stand(); };
	game::self ().state (172.0f, G->zombie_sleep);
	qc::ai_stand ();
}

// orig_mon_zombie.qc:625
void zombie_wake (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_wake);
	// self.th_stand = zombie_stand1;
	self.set (&qfields::th_stand, G->zombie_stand1);
	// self.th_walk = zombie_walk1;
	self.set (&qfields::th_walk, G->zombie_walk1);
	// self.th_pain = zombie_pain;
	self.set (&qfields::th_pain, G->zombie_pain);
	// self.th_run = zombie_run1;
	self.set (&qfields::th_run, G->zombie_run1);
	// self.th_missile = zombie_missile;
	self.set (&qfields::th_missile, G->zombie_missile);
	// zombie_paine12();
	qc::zombie_paine12 (self);
	// };
}

// orig_mon_zombie.qc:639
void zombie_escape1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape1);
	// void() zombie_escape1=[ $cruc_1, zombie_escape2 ] {self.nextthink=time+0.20;};
	self.state (192.0f, G->zombie_escape2);
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// orig_mon_zombie.qc:640
void zombie_escape2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape2);
	// void() zombie_escape2=[ $cruc_2, zombie_escape3 ] {self.nextthink=time+0.20;};
	self.state (193.0f, G->zombie_escape3);
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// orig_mon_zombie.qc:641
void zombie_escape3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape3);
	// void() zombie_escape3=[ $cruc_3, zombie_escape4 ] {self.nextthink=time+0.20;};
	self.state (194.0f, G->zombie_escape4);
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// orig_mon_zombie.qc:642
void zombie_escape4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape4);
	// void() zombie_escape4=[ $cruc_4, zombie_escape5 ] {self.nextthink=time+0.20;};
	self.state (195.0f, G->zombie_escape5);
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// orig_mon_zombie.qc:643
void zombie_escape5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape5);
	// void() zombie_escape5=[ $cruc_5, zombie_escape6 ] {self.nextthink=time+0.15;};
	self.state (196.0f, G->zombie_escape6);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// orig_mon_zombie.qc:644
void zombie_escape6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape6);
	// void() zombie_escape6=[ $cruc_6, zombie_escape7 ] {self.nextthink=time+0.15;};
	self.state (197.0f, G->zombie_escape7);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// orig_mon_zombie.qc:645
void zombie_escape7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape7);
	// void() zombie_escape7=[ $cruc_7, zombie_escape8 ] {self.nextthink=time+0.15;};
	self.state (198.0f, G->zombie_escape8);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// orig_mon_zombie.qc:646
void zombie_escape8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape8);
	// void() zombie_escape8=[ $cruc_8, zombie_escape9 ] {self.nextthink=time+0.15;};
	self.state (199.0f, G->zombie_escape9);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// orig_mon_zombie.qc:647
void zombie_escape9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape9);
	// void() zombie_escape9=[ $cruc_9, zombie_escape10 ] {self.nextthink=time+0.15;};
	self.state (200.0f, G->zombie_escape10);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// orig_mon_zombie.qc:648
void zombie_escape10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape10);
	// void() zombie_escape10=[$cruc_10, zombie_escape11] {self.nextthink=time+0.15;};
	self.state (201.0f, G->zombie_escape11);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// orig_mon_zombie.qc:649
void zombie_escape11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape11);
	// void() zombie_escape11=[$cruc_11, zombie_escape12] {self.nextthink=time+0.10;};
	self.state (202.0f, G->zombie_escape12);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// orig_mon_zombie.qc:650
void zombie_escape12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape12);
	// void() zombie_escape12=[$cruc_12, zombie_escape13] {self.nextthink=time+0.10;};
	self.state (203.0f, G->zombie_escape13);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// orig_mon_zombie.qc:651
void zombie_escape13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape13);
	// void() zombie_escape13=[$cruc_13, zombie_escape14] {self.nextthink=time+0.10;};
	self.state (204.0f, G->zombie_escape14);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// orig_mon_zombie.qc:652
void zombie_escape14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape14);
	// void() zombie_escape14=[$cruc_14, zombie_escape15]
	self.state (205.0f, G->zombie_escape15);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// setorigin(self, self.origin + v_forward * 8);
	bi::setorigin (self, self->origin + (G->v_forward * 8.0f));
	// self.nextthink=time+0.15;
	self.set (&qfields::nextthink, G->time + 0.150000006f);
	// };
}

// orig_mon_zombie.qc:658
void zombie_escape15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape15);
	// void() zombie_escape15=[ $cruc_15, zombie_escape16]
	self.state (206.0f, G->zombie_escape16);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// setorigin(self, self.origin + v_forward * 8);
	bi::setorigin (self, self->origin + (G->v_forward * 8.0f));
	// self.nextthink=time+0.15;
	self.set (&qfields::nextthink, G->time + 0.150000006f);
	// };
}

// orig_mon_zombie.qc:664
void zombie_escape16 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape16);
	// void() zombie_escape16 = [ $cruc_16, zombie_run1 ]
	self.state (207.0f, G->zombie_run1);
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.takedamage = DAMAGE_AIM;
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.th_stand = zombie_stand1;
	self.set (&qfields::th_stand, G->zombie_stand1);
	// self.th_walk = zombie_walk1;
	self.set (&qfields::th_walk, G->zombie_walk1);
	// self.th_pain = zombie_pain;
	self.set (&qfields::th_pain, G->zombie_pain);
	// self.th_run = zombie_run1;
	self.set (&qfields::th_run, G->zombie_run1);
	// self.th_missile = zombie_missile;
	self.set (&qfields::th_missile, G->zombie_missile);
	// self.health = 60;
	self.set (&qfields::health, 60.0f);
	// sound(self, CHAN_VOICE, "zombie/z_idle.wav", 1, ATTN_IDLE);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::zombie_z_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
	// droptofloor();
	bi::droptofloor ();
	// };
}

// orig_mon_zombie.qc:681
void zombie_escape (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape);
	// if(!self.pain_finished)
	if (!QI (self->pain_finished))
	{
		// self.pain_finished = time + self.delay;
		self.set (&qfields::pain_finished, G->time + self->delay);
	}
	// self.think = zombie_cruc1;
	self.set (&qfields::think, G->zombie_cruc1);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// orig_mon_zombie.qc:691
void zombie_lay12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_lay12);
	// void() zombie_lay12   =[ $paine12,   zombie_paine13 ]
	self.state (173.0f, G->zombie_paine13);
	// {self.th_pain = zombie_pain;};
	self.set (&qfields::th_pain, G->zombie_pain);
}

// orig_mon_zombie.qc:695
void zombie_lay12_pain (Ent self, Ent, float)
{
	const FnFrame frame (fnum::zombie_lay12_pain);
	// zombie_lay12();
	qc::zombie_lay12 (self);
	// }
}

// orig_mon_zombie.qc:699
void zombie_lay ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_lay);
	const Ent self = game::self ();
	int t0;
	// void() zombie_lay   =[ $paine11,   zombie_lay ]
	self.state (172.0f, G->zombie_lay);
	// self.th_stand = zombie_stand1;
	self.set (&qfields::th_stand, G->zombie_stand1);
	// self.th_pain = zombie_lay12_pain;
	self.set (&qfields::th_pain, G->zombie_lay12_pain);
	// self.nextthink = self.nextthink + 0.1;
	self.set (&qfields::nextthink, self->nextthink + 0.100000001f);
	// self.health = 60;
	self.set (&qfields::health, 60.0f);
	// if(FindTarget ())
	t0 = QI (qc::FindTarget () != 0.0f);
	if (t0)
	{
		// zombie_lay12();
		qc::zombie_lay12 (self);
		// return;
		return;
	}
	// };
}

// orig_mon_zombie.qc:718
void monster_zombie_precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_zombie_precache);
	// precache_model("progs/zombie.mdl");
	bi::precache_model (qstr::progs_zombie_mdl);
	// precache_model("progs/h_zombie.mdl");
	bi::precache_model (qstr::progs_h_zombie_mdl);
	// precache_model("progs/zom_gib.mdl");
	bi::precache_model (qstr::progs_zom_gib_mdl);
	// precache_sound("zombie/z_idle.wav");
	bi::precache_sound (qstr::zombie_z_idle_wav);
	// precache_sound("zombie/z_idle1.wav");
	bi::precache_sound (qstr::zombie_z_idle1_wav);
	// precache_sound("zombie/z_shot1.wav");
	bi::precache_sound (qstr::zombie_z_shot1_wav);
	// precache_sound("zombie/z_gib.wav");
	bi::precache_sound (qstr::zombie_z_gib_wav);
	// precache_sound("zombie/z_pain.wav");
	bi::precache_sound (qstr::zombie_z_pain_wav);
	// precache_sound("zombie/z_pain1.wav");
	bi::precache_sound (qstr::zombie_z_pain1_wav);
	// precache_sound("zombie/z_fall.wav");
	bi::precache_sound (qstr::zombie_z_fall_wav);
	// precache_sound("zombie/z_miss.wav");
	bi::precache_sound (qstr::zombie_z_miss_wav);
	// precache_sound("zombie/z_hit.wav");
	bi::precache_sound (qstr::zombie_z_hit_wav);
	// precache_sound("zombie/idle_w2.wav");
	bi::precache_sound (qstr::zombie_idle_w2_wav);
	// }
}

/*QUAKED monster_zombie (1 0 0) (-16 -16 -24) (16 16 32) Crucified Lying ambush Sneaky

Crucified - Zombie stays stuck in the wall, moans and writhes.
Lying - Zombie will start lying down, and stand when player spotted.
Ambush - Just like all the other ambush flags.
Sneaky - Zombie stays stuck in the wall, but breaks his chains, hops off the wall, and attacks after seeing the player.

If crucified, stick the bounding box 12 pixels back into a wall to look right.
*/
// orig_mon_zombie.qc:745
void monster_zombie ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_zombie);
	float t1 = F (86279); // (read before written on a path: the VM's slot)
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (game::self ()) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// VR_Knockdown_SetupOwn(cvarh_vr_knockdown_chance_zombie, $paine12, zombie_paine13); // VR: knocked down (vr_knockdown.qc): lying: paine13 on rises
	qc::VR_Knockdown_SetupOwn (game::self (), G->cvarh_vr_knockdown_chance_zombie, 173.0f, G->zombie_paine13);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// monster_zombie_precache();
	qc::monster_zombie_precache ();
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)) && !self.cnt){
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = (float)((int)E (G->self)->spawnflags & (int)G->FL_FORCEGRABBABLE_);
	}
	if ((t0 && t1) && !E (G->self)->cnt)
	{
		// self.cnt = -1;
		game::self ().set (&qfields::cnt, -1.0f);
	}
	// self.health = 60;
	game::self ().set (&qfields::health, 60.0f);
	// self.th_stand = zombie_stand1;
	game::self ().set (&qfields::th_stand, G->zombie_stand1);
	// self.th_walk = zombie_walk1;
	game::self ().set (&qfields::th_walk, G->zombie_walk1);
	// self.th_run = zombie_run1;
	game::self ().set (&qfields::th_run, G->zombie_run1);
	// self.th_pain = zombie_pain;
	game::self ().set (&qfields::th_pain, G->zombie_pain);
	// self.th_die = zombie_die;
	game::self ().set (&qfields::th_die, G->zombie_die);
	// self.th_missile = zombie_missile;
	game::self ().set (&qfields::th_missile, G->zombie_missile);
	// if(MG3_Campaign() && (self.spawnflags & MG3_ZOMBIE_CLOSE_THROW))
	t0 = qc::MG3_Campaign ();
	t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (G->self)->spawnflags & (int)G->VR_HANDGUARD_MAIN_);
	}
	if (t0 && t1)
	{
		// self.th_missile = SUB_Null; // QVR: Dawn of the Machine's spawnflag 128: it throws flesh only up close
		game::self ().set (&qfields::th_missile, G->SUB_Null);
		// self.th_melee = zombie_missile;
		game::self ().set (&qfields::th_melee, G->zombie_missile);
	}
	// monster_add_to_counter();
	qc::monster_add_to_counter (game::self ());
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)))
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = (float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_);
	}
	if (t0 && t1)
	{
		// self.use = zombie_start2;
		game::self ().set (&qfields::use, G->zombie_start2);
		// return;
		return;
	}
	// self.solid = SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	game::self ().set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/zombie.mdl");
	bi::setmodel (G->self, qstr::progs_zombie_mdl);
	// setsize(self, '-12 -12 -24', '12 12 24');
	bi::setsize (G->self, glm::vec3 (-12.0f, -12.0f, -24.0f), glm::vec3 (12.0f, 12.0f, 24.0f));
	// if(self.spawnflags & SPAWN_CRUCIFIED)
	if ((float)((int)E (G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.movetype = MOVETYPE_NONE;
		game::self ().set (&qfields::movetype, 0.0f);
		// zombie_cruc1();
		qc::zombie_cruc1 ();
		qc::VR_Cruc_Setup (game::self ()); // QVR: it can be torn off its wall (vr_crucified.cpp)
		// else if(MG3_Campaign() && (self.spawnflags & MG3_ZOMBIE_HANGING))
	}
	else
	{
		t0 = qc::MG3_Campaign ();
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = (float)((int)E (G->self)->spawnflags & (int)G->IT_LASER_CANNON_);
		}
		if (t0 && t1)
		{
			// self.movetype = MOVETYPE_NONE; // QVR: Dawn of the Machine's hanging zombie: still, in its pain frame
			game::self ().set (&qfields::movetype, 0.0f);
			// setsize(self, '-16 -16 -24', '16 16 40');
			bi::setsize (G->self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 40.0f));
			// mg3_zombie_hang1();
			qc::mg3_zombie_hang1 ();
			// else if(!VR_OtherFlags() && (self.spawnflags & SPAWN_LYING))
		}
		else
		{
			t0 = !qc::VR_OtherFlags ();
			if (QI (t0))
			{
				t1 = (float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
			}
			if (t0 && t1)
			{
				// self.solid = SOLID_NOT;
				game::self ().set (&qfields::solid, 0.0f);
				// self.th_stand = zombie_sleep;
				game::self ().set (&qfields::th_stand, G->zombie_sleep);
				// self.th_run = zombie_wake;
				game::self ().set (&qfields::th_run, G->zombie_wake);
				// self.th_walk = zombie_wake;
				game::self ().set (&qfields::th_walk, G->zombie_wake);
				// self.th_pain = asPainFn(zombie_wake);
				I (OFS_RETURN) = qc::asPainFn (G->zombie_wake.num ());
				game::self ().set (&qfields::th_pain, game::Fn (I (OFS_RETURN)));
				// self.th_missile = zombie_wake;
				game::self ().set (&qfields::th_missile, G->zombie_wake);
				// setsize(self, '-16 -16 -24', '16 16 -16');
				bi::setsize (G->self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, -16.0f));
				// if(!VR_OtherFlags() && (self.spawnflags & SPAWN_AMBUSH))
				t0 = !qc::VR_OtherFlags ();
				if (QI (t0))
				{
					t1 = (float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				}
				if (t0 && t1)
				{
					// self.spawnflags = SPAWN_LYING;
					game::self ().set (&qfields::spawnflags, G->VR_ATT_DAGGER_);
				}
				// walkmonster_start();
				qc::walkmonster_start (game::self ());
				// else if(!VR_OtherFlags() && (self.spawnflags & SPAWN_SNEAKY))
			}
			else
			{
				t0 = !qc::VR_OtherFlags ();
				if (QI (t0))
				{
					t1 = (float)((int)E (G->self)->spawnflags & (int)G->FL_CLIENT_);
				}
				if (t0 && t1)
				{
					// self.movetype = MOVETYPE_NONE;
					game::self ().set (&qfields::movetype, 0.0f);
					// self.solid = SOLID_NOT;
					game::self ().set (&qfields::solid, 0.0f);
					// self.th_stand = zombie_cruc1;
					game::self ().set (&qfields::th_stand, G->zombie_cruc1);
					// self.th_run = zombie_escape;
					game::self ().set (&qfields::th_run, G->zombie_escape);
					// self.th_walk = zombie_escape;
					game::self ().set (&qfields::th_walk, G->zombie_escape);
					// self.th_pain = asPainFn(zombie_escape);
					I (OFS_RETURN) = qc::asPainFn (G->zombie_escape.num ());
					game::self ().set (&qfields::th_pain, game::Fn (I (OFS_RETURN)));
					// self.th_missile = zombie_escape;
					game::self ().set (&qfields::th_missile, G->zombie_escape);
					// if(!self.delay)
					if (!QI (E (G->self)->delay))
					{
						// self.delay = 3;
						game::self ().set (&qfields::delay, 3.0f);
					}
					// self.ideal_yaw = self.angles * '0 1 0';
					QSETF (G->self, fld::ideal_yaw, 366148, qdot (E (G->self)->angles, glm::vec3 (0.0f, 1.0f, 0.0f)));
					// if(!self.yaw_speed)
					if (!QI (E (G->self)->yaw_speed))
					{
						// self.yaw_speed = 20;
						game::self ().set (&qfields::yaw_speed, 20.0f);
					}
					// self.view_ofs = '0 0 25';
					game::self ().set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 25.0f));
					// self.flags = self.flags | FL_MONSTER;
					game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)G->FL_MONSTER_));
					// self.th_stand ();
					QCALLD (E (G->self)->th_stand);
					// self.nextthink = self.nextthink + random()*0.5;
					t0 = E (G->self)->nextthink;
					t1 = qbi::random () * 0.5f;
					t0 = t0 + t1;
					t1 = QF (QCPP_ADDRESS (G->self, fld::nextthink, 366166));
					QCPP_STOREP (QI (t1), QI (t0));
					// total_monsters = total_monsters + 1;
					G->total_monsters = G->total_monsters + 1.0f;
					// else
					// if(!VR_OtherFlags() && (self.spawnflags & SPAWN_AMBUSH))
				}
				else
				{
					if (!qc::VR_OtherFlags () &&
					    (float)((int)E (G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))
					{
						// self.spawnflags = SPAWN_LYING;
						game::self ().set (&qfields::spawnflags, G->VR_ATT_DAGGER_);
					}
					// walkmonster_start();
					qc::walkmonster_start (game::self ());
					// if(!VR_OtherFlags() && (self.spawnflags & SPAWN_LYINGDOWN))
				}
			}
		}
	}
	if (!qc::VR_OtherFlags () && (float)((int)E (G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_))
	{
		// self.th_stand = zombie_lay;
		game::self ().set (&qfields::th_stand, G->zombie_lay);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void zombie_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_stand1 ();
	QCPP_DONEG ();
}
void zombie_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_stand2 ();
	QCPP_DONEG ();
}
void zombie_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_stand3 ();
	QCPP_DONEG ();
}
void zombie_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_stand4 ();
	QCPP_DONEG ();
}
void zombie_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_stand5 ();
	QCPP_DONEG ();
}
void zombie_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_stand6 ();
	QCPP_DONEG ();
}
void zombie_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_stand7 ();
	QCPP_DONEG ();
}
void zombie_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_stand8 ();
	QCPP_DONEG ();
}
void zombie_stand9 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_stand9 ();
	QCPP_DONEG ();
}
void zombie_stand10 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_stand10 ();
	QCPP_DONEG ();
}
void zombie_stand11 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_stand11 ();
	QCPP_DONEG ();
}
void zombie_stand12 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_stand12 ();
	QCPP_DONEG ();
}
void zombie_stand13 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_stand13 ();
	QCPP_DONEG ();
}
void zombie_stand14 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_stand14 ();
	QCPP_DONEG ();
}
void zombie_stand15 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_stand15 ();
	QCPP_DONEG ();
}
void zombie_lurk ()
{
	float* const qg = qcvm->globals;
	qc::zombie_lurk ();
	QCPP_DONEG ();
}
void zombie_cruc1 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_cruc1 ();
	QCPP_DONEG ();
}
void zombie_cruc2 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_cruc2 ();
	QCPP_DONEG ();
}
void zombie_cruc3 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_cruc3 ();
	QCPP_DONEG ();
}
void zombie_cruc4 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_cruc4 ();
	QCPP_DONEG ();
}
void zombie_cruc5 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_cruc5 ();
	QCPP_DONEG ();
}
void zombie_cruc6 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_cruc6 ();
	QCPP_DONEG ();
}
void zombie_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_walk1 ();
	QCPP_DONEG ();
}
void zombie_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_walk2 ();
	QCPP_DONEG ();
}
void zombie_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_walk3 ();
	QCPP_DONEG ();
}
void zombie_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_walk4 ();
	QCPP_DONEG ();
}
void zombie_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_walk5 ();
	QCPP_DONEG ();
}
void zombie_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_walk6 ();
	QCPP_DONEG ();
}
void zombie_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_walk7 ();
	QCPP_DONEG ();
}
void zombie_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_walk8 ();
	QCPP_DONEG ();
}
void zombie_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_walk9 ();
	QCPP_DONEG ();
}
void zombie_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_walk10 ();
	QCPP_DONEG ();
}
void zombie_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_walk11 ();
	QCPP_DONEG ();
}
void zombie_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_walk12 ();
	QCPP_DONEG ();
}
void zombie_walk13 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_walk13 ();
	QCPP_DONEG ();
}
void zombie_walk14 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_walk14 ();
	QCPP_DONEG ();
}
void zombie_walk15 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_walk15 ();
	QCPP_DONEG ();
}
void zombie_walk16 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_walk16 ();
	QCPP_DONEG ();
}
void zombie_walk17 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_walk17 ();
	QCPP_DONEG ();
}
void zombie_walk18 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_walk18 ();
	QCPP_DONEG ();
}
void zombie_walk19 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_walk19 ();
	QCPP_DONEG ();
}
void zombie_run1 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_run1 ();
	QCPP_DONEG ();
}
void zombie_run2 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_run2 ();
	QCPP_DONEG ();
}
void zombie_run3 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_run3 ();
	QCPP_DONEG ();
}
void zombie_run4 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_run4 ();
	QCPP_DONEG ();
}
void zombie_run5 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_run5 ();
	QCPP_DONEG ();
}
void zombie_run6 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_run6 ();
	QCPP_DONEG ();
}
void zombie_run7 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_run7 ();
	QCPP_DONEG ();
}
void zombie_run8 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_run8 ();
	QCPP_DONEG ();
}
void zombie_run9 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_run9 ();
	QCPP_DONEG ();
}
void zombie_run10 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_run10 ();
	QCPP_DONEG ();
}
void zombie_run11 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_run11 ();
	QCPP_DONEG ();
}
void zombie_run12 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_run12 ();
	QCPP_DONEG ();
}
void zombie_run13 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_run13 ();
	QCPP_DONEG ();
}
void zombie_run14 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_run14 ();
	QCPP_DONEG ();
}
void zombie_run15 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_run15 ();
	QCPP_DONEG ();
}
void zombie_run16 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_run16 ();
	QCPP_DONEG ();
}
void zombie_run17 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_run17 ();
	QCPP_DONEG ();
}
void zombie_run18 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_run18 ();
	QCPP_DONEG ();
}
void ZombieGrenadeTouch ()
{
	float* const qg = qcvm->globals;
	qc::ZombieGrenadeTouch ();
	QCPP_DONEG ();
}
void ZombieFireGrenade ()
{
	float* const qg = qcvm->globals;
	qc::ZombieFireGrenade (game::self (), QV (OFS_PARM0));
	QCPP_DONEG ();
}
void zombie_atta1 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_atta1 (game::self ());
	QCPP_DONEG ();
}
void zombie_atta2 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_atta2 (game::self ());
	QCPP_DONEG ();
}
void zombie_atta3 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_atta3 (game::self ());
	QCPP_DONEG ();
}
void zombie_atta4 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_atta4 (game::self ());
	QCPP_DONEG ();
}
void zombie_atta5 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_atta5 (game::self ());
	QCPP_DONEG ();
}
void zombie_atta6 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_atta6 (game::self ());
	QCPP_DONEG ();
}
void zombie_atta7 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_atta7 (game::self ());
	QCPP_DONEG ();
}
void zombie_atta8 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_atta8 (game::self ());
	QCPP_DONEG ();
}
void zombie_atta9 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_atta9 (game::self ());
	QCPP_DONEG ();
}
void zombie_atta10 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_atta10 (game::self ());
	QCPP_DONEG ();
}
void zombie_atta11 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_atta11 (game::self ());
	QCPP_DONEG ();
}
void zombie_atta12 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_atta12 (game::self ());
	QCPP_DONEG ();
}
void zombie_atta13 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_atta13 (game::self ());
	QCPP_DONEG ();
}
void zombie_attb1 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_attb1 (game::self ());
	QCPP_DONEG ();
}
void zombie_attb2 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_attb2 (game::self ());
	QCPP_DONEG ();
}
void zombie_attb3 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_attb3 (game::self ());
	QCPP_DONEG ();
}
void zombie_attb4 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_attb4 (game::self ());
	QCPP_DONEG ();
}
void zombie_attb5 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_attb5 (game::self ());
	QCPP_DONEG ();
}
void zombie_attb6 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_attb6 (game::self ());
	QCPP_DONEG ();
}
void zombie_attb7 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_attb7 (game::self ());
	QCPP_DONEG ();
}
void zombie_attb8 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_attb8 (game::self ());
	QCPP_DONEG ();
}
void zombie_attb9 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_attb9 (game::self ());
	QCPP_DONEG ();
}
void zombie_attb10 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_attb10 (game::self ());
	QCPP_DONEG ();
}
void zombie_attb11 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_attb11 (game::self ());
	QCPP_DONEG ();
}
void zombie_attb12 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_attb12 (game::self ());
	QCPP_DONEG ();
}
void zombie_attb13 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_attb13 (game::self ());
	QCPP_DONEG ();
}
void zombie_attb14 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_attb14 (game::self ());
	QCPP_DONEG ();
}
void zombie_attc1 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_attc1 (game::self ());
	QCPP_DONEG ();
}
void zombie_attc2 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_attc2 (game::self ());
	QCPP_DONEG ();
}
void zombie_attc3 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_attc3 (game::self ());
	QCPP_DONEG ();
}
void zombie_attc4 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_attc4 (game::self ());
	QCPP_DONEG ();
}
void zombie_attc5 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_attc5 (game::self ());
	QCPP_DONEG ();
}
void zombie_attc6 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_attc6 (game::self ());
	QCPP_DONEG ();
}
void zombie_attc7 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_attc7 (game::self ());
	QCPP_DONEG ();
}
void zombie_attc8 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_attc8 (game::self ());
	QCPP_DONEG ();
}
void zombie_attc9 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_attc9 (game::self ());
	QCPP_DONEG ();
}
void zombie_attc10 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_attc10 (game::self ());
	QCPP_DONEG ();
}
void zombie_attc11 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_attc11 (game::self ());
	QCPP_DONEG ();
}
void zombie_attc12 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_attc12 (game::self ());
	QCPP_DONEG ();
}
void zombie_missile ()
{
	float* const qg = qcvm->globals;
	qc::zombie_missile ();
	QCPP_DONEG ();
}
void zombie_paina1 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paina1 (game::self ());
	QCPP_DONEG ();
}
void zombie_paina2 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paina2 (game::self ());
	QCPP_DONEG ();
}
void zombie_paina3 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paina3 (game::self ());
	QCPP_DONEG ();
}
void zombie_paina4 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paina4 (game::self ());
	QCPP_DONEG ();
}
void zombie_paina5 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paina5 (game::self ());
	QCPP_DONEG ();
}
void zombie_paina6 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paina6 (game::self ());
	QCPP_DONEG ();
}
void zombie_paina7 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paina7 ();
	QCPP_DONEG ();
}
void zombie_paina8 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paina8 ();
	QCPP_DONEG ();
}
void zombie_paina9 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paina9 ();
	QCPP_DONEG ();
}
void zombie_paina10 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paina10 ();
	QCPP_DONEG ();
}
void zombie_paina11 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paina11 ();
	QCPP_DONEG ();
}
void zombie_paina12 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paina12 ();
	QCPP_DONEG ();
}
void zombie_painb1 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painb1 (game::self ());
	QCPP_DONEG ();
}
void zombie_painb2 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painb2 (game::self ());
	QCPP_DONEG ();
}
void zombie_painb3 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painb3 (game::self ());
	QCPP_DONEG ();
}
void zombie_painb4 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painb4 (game::self ());
	QCPP_DONEG ();
}
void zombie_painb5 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painb5 (game::self ());
	QCPP_DONEG ();
}
void zombie_painb6 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painb6 ();
	QCPP_DONEG ();
}
void zombie_painb7 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painb7 ();
	QCPP_DONEG ();
}
void zombie_painb8 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painb8 ();
	QCPP_DONEG ();
}
void zombie_painb9 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painb9 (game::self ());
	QCPP_DONEG ();
}
void zombie_painb10 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painb10 ();
	QCPP_DONEG ();
}
void zombie_painb11 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painb11 ();
	QCPP_DONEG ();
}
void zombie_painb12 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painb12 (game::self ());
	QCPP_DONEG ();
}
void zombie_painb13 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painb13 ();
	QCPP_DONEG ();
}
void zombie_painb14 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painb14 ();
	QCPP_DONEG ();
}
void zombie_painb15 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painb15 ();
	QCPP_DONEG ();
}
void zombie_painb16 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painb16 ();
	QCPP_DONEG ();
}
void zombie_painb17 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painb17 ();
	QCPP_DONEG ();
}
void zombie_painb18 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painb18 ();
	QCPP_DONEG ();
}
void zombie_painb19 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painb19 ();
	QCPP_DONEG ();
}
void zombie_painb20 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painb20 ();
	QCPP_DONEG ();
}
void zombie_painb21 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painb21 ();
	QCPP_DONEG ();
}
void zombie_painb22 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painb22 ();
	QCPP_DONEG ();
}
void zombie_painb23 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painb23 ();
	QCPP_DONEG ();
}
void zombie_painb24 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painb24 ();
	QCPP_DONEG ();
}
void zombie_painb25 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painb25 (game::self ());
	QCPP_DONEG ();
}
void zombie_painb26 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painb26 ();
	QCPP_DONEG ();
}
void zombie_painb27 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painb27 ();
	QCPP_DONEG ();
}
void zombie_painb28 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painb28 ();
	QCPP_DONEG ();
}
void zombie_painc1 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painc1 (game::self ());
	QCPP_DONEG ();
}
void zombie_painc2 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painc2 ();
	QCPP_DONEG ();
}
void zombie_painc3 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painc3 (game::self ());
	QCPP_DONEG ();
}
void zombie_painc4 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painc4 (game::self ());
	QCPP_DONEG ();
}
void zombie_painc5 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painc5 ();
	QCPP_DONEG ();
}
void zombie_painc6 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painc6 ();
	QCPP_DONEG ();
}
void zombie_painc7 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painc7 ();
	QCPP_DONEG ();
}
void zombie_painc8 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painc8 ();
	QCPP_DONEG ();
}
void zombie_painc9 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painc9 ();
	QCPP_DONEG ();
}
void zombie_painc10 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painc10 ();
	QCPP_DONEG ();
}
void zombie_painc11 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painc11 (game::self ());
	QCPP_DONEG ();
}
void zombie_painc12 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painc12 (game::self ());
	QCPP_DONEG ();
}
void zombie_painc13 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painc13 ();
	QCPP_DONEG ();
}
void zombie_painc14 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painc14 ();
	QCPP_DONEG ();
}
void zombie_painc15 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painc15 ();
	QCPP_DONEG ();
}
void zombie_painc16 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painc16 ();
	QCPP_DONEG ();
}
void zombie_painc17 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painc17 ();
	QCPP_DONEG ();
}
void zombie_painc18 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_painc18 ();
	QCPP_DONEG ();
}
void zombie_paind1 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paind1 (game::self ());
	QCPP_DONEG ();
}
void zombie_paind2 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paind2 ();
	QCPP_DONEG ();
}
void zombie_paind3 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paind3 ();
	QCPP_DONEG ();
}
void zombie_paind4 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paind4 ();
	QCPP_DONEG ();
}
void zombie_paind5 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paind5 ();
	QCPP_DONEG ();
}
void zombie_paind6 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paind6 ();
	QCPP_DONEG ();
}
void zombie_paind7 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paind7 ();
	QCPP_DONEG ();
}
void zombie_paind8 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paind8 ();
	QCPP_DONEG ();
}
void zombie_paind9 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paind9 (game::self ());
	QCPP_DONEG ();
}
void zombie_paind10 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paind10 ();
	QCPP_DONEG ();
}
void zombie_paind11 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paind11 ();
	QCPP_DONEG ();
}
void zombie_paind12 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paind12 ();
	QCPP_DONEG ();
}
void zombie_paind13 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paind13 ();
	QCPP_DONEG ();
}
void mg3_zombie_hang1 ()
{
	float* const qg = qcvm->globals;
	qc::mg3_zombie_hang1 ();
	QCPP_DONEG ();
}
void zombie_lie ()
{
	float* const qg = qcvm->globals;
	qc::zombie_lie (game::self ());
	QCPP_DONEG ();
}
void zombie_paine1 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine1 (game::self ());
	QCPP_DONEG ();
}
void zombie_paine2 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine2 (game::self ());
	QCPP_DONEG ();
}
void zombie_paine3 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine3 (game::self ());
	QCPP_DONEG ();
}
void zombie_paine4 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine4 (game::self ());
	QCPP_DONEG ();
}
void zombie_paine5 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine5 (game::self ());
	QCPP_DONEG ();
}
void zombie_paine6 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine6 (game::self ());
	QCPP_DONEG ();
}
void zombie_paine7 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine7 (game::self ());
	QCPP_DONEG ();
}
void zombie_paine8 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine8 (game::self ());
	QCPP_DONEG ();
}
void zombie_paine9 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine9 (game::self ());
	QCPP_DONEG ();
}
void zombie_paine10 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine10 (game::self ());
	QCPP_DONEG ();
}
void zombie_paine11 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine11 (game::self ());
	QCPP_DONEG ();
}
void zombie_paine12 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine12 (game::self ());
	QCPP_DONEG ();
}
void zombie_paine13 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine13 ();
	QCPP_DONEG ();
}
void zombie_paine14 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine14 ();
	QCPP_DONEG ();
}
void zombie_paine15 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine15 ();
	QCPP_DONEG ();
}
void zombie_paine16 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine16 ();
	QCPP_DONEG ();
}
void zombie_paine17 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine17 ();
	QCPP_DONEG ();
}
void zombie_paine18 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine18 ();
	QCPP_DONEG ();
}
void zombie_paine19 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine19 ();
	QCPP_DONEG ();
}
void zombie_paine20 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine20 ();
	QCPP_DONEG ();
}
void zombie_paine21 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine21 ();
	QCPP_DONEG ();
}
void zombie_paine22 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine22 ();
	QCPP_DONEG ();
}
void zombie_paine23 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine23 ();
	QCPP_DONEG ();
}
void zombie_paine24 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine24 ();
	QCPP_DONEG ();
}
void zombie_paine25 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine25 (game::self ());
	QCPP_DONEG ();
}
void zombie_paine26 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine26 (game::self ());
	QCPP_DONEG ();
}
void zombie_paine27 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine27 (game::self ());
	QCPP_DONEG ();
}
void zombie_paine28 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine28 (game::self ());
	QCPP_DONEG ();
}
void zombie_paine29 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine29 ();
	QCPP_DONEG ();
}
void zombie_paine30 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_paine30 ();
	QCPP_DONEG ();
}
void zombie_die ()
{
	float* const qg = qcvm->globals;
	qc::zombie_die (game::self ());
	QCPP_DONEG ();
}
void zombie_fall ()
{
	float* const qg = qcvm->globals;
	qc::zombie_fall (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void zombie_pain ()
{
	float* const qg = qcvm->globals;
	qc::zombie_pain (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_Zombie_SawDown ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Zombie_SawDown (Ent (I (OFS_PARM0)));
}
void VR_Zombie_SawHurt ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Zombie_SawHurt (Ent (I (OFS_PARM0)), F (OFS_PARM1));
}
void zombie_sleep ()
{
	float* const qg = qcvm->globals;
	qc::zombie_sleep ();
	QCPP_DONEG ();
}
void zombie_wake ()
{
	float* const qg = qcvm->globals;
	qc::zombie_wake (game::self ());
	QCPP_DONEG ();
}
void zombie_escape1 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_escape1 (game::self ());
	QCPP_DONEG ();
}
void zombie_escape2 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_escape2 (game::self ());
	QCPP_DONEG ();
}
void zombie_escape3 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_escape3 (game::self ());
	QCPP_DONEG ();
}
void zombie_escape4 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_escape4 (game::self ());
	QCPP_DONEG ();
}
void zombie_escape5 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_escape5 (game::self ());
	QCPP_DONEG ();
}
void zombie_escape6 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_escape6 (game::self ());
	QCPP_DONEG ();
}
void zombie_escape7 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_escape7 (game::self ());
	QCPP_DONEG ();
}
void zombie_escape8 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_escape8 (game::self ());
	QCPP_DONEG ();
}
void zombie_escape9 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_escape9 (game::self ());
	QCPP_DONEG ();
}
void zombie_escape10 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_escape10 (game::self ());
	QCPP_DONEG ();
}
void zombie_escape11 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_escape11 (game::self ());
	QCPP_DONEG ();
}
void zombie_escape12 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_escape12 (game::self ());
	QCPP_DONEG ();
}
void zombie_escape13 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_escape13 (game::self ());
	QCPP_DONEG ();
}
void zombie_escape14 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_escape14 (game::self ());
	QCPP_DONEG ();
}
void zombie_escape15 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_escape15 (game::self ());
	QCPP_DONEG ();
}
void zombie_escape16 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_escape16 (game::self ());
	QCPP_DONEG ();
}
void zombie_escape ()
{
	float* const qg = qcvm->globals;
	qc::zombie_escape (game::self ());
	QCPP_DONEG ();
}
void zombie_lay12 ()
{
	float* const qg = qcvm->globals;
	qc::zombie_lay12 (game::self ());
	QCPP_DONEG ();
}
void zombie_lay12_pain ()
{
	float* const qg = qcvm->globals;
	qc::zombie_lay12_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void zombie_lay ()
{
	float* const qg = qcvm->globals;
	qc::zombie_lay ();
	QCPP_DONEG ();
}
void monster_zombie_precache ()
{
	float* const qg = qcvm->globals;
	qc::monster_zombie_precache ();
	QCPP_DONEG ();
}
void monster_zombie ()
{
	float* const qg = qcvm->globals;
	qc::monster_zombie ();
	QCPP_DONEG ();
}
} // namespace qct
