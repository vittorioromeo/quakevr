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
constexpr int remove = 14;
constexpr int spawn = 13;
constexpr int makevectors = 2;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int droptofloor = 30;
constexpr int walkmove = 29;
constexpr int sprintf = 65;
constexpr int dprint = 22;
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
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// orig_mon_zombie.qc:69
void zombie_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand1, 2);
	// void() zombie_stand1    =[    $stand1,        zombie_stand2    ] {ai_stand();};
	QCPP_STATE(0.0f, G->zombie_stand2);
	QCPP_CALL(364707, 0, qct::ai_stand);
}

// orig_mon_zombie.qc:70
void zombie_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand2, 2);
	// void() zombie_stand2    =[    $stand2,        zombie_stand3    ] {ai_stand();};
	QCPP_STATE(1.0f, G->zombie_stand3);
	QCPP_CALL(364710, 0, qct::ai_stand);
}

// orig_mon_zombie.qc:71
void zombie_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand3, 2);
	// void() zombie_stand3    =[    $stand3,        zombie_stand4    ] {ai_stand();};
	QCPP_STATE(2.0f, G->zombie_stand4);
	QCPP_CALL(364713, 0, qct::ai_stand);
}

// orig_mon_zombie.qc:72
void zombie_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand4, 2);
	// void() zombie_stand4    =[    $stand4,        zombie_stand5    ] {ai_stand();};
	QCPP_STATE(3.0f, G->zombie_stand5);
	QCPP_CALL(364716, 0, qct::ai_stand);
}

// orig_mon_zombie.qc:73
void zombie_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand5, 2);
	// void() zombie_stand5    =[    $stand5,        zombie_stand6    ] {ai_stand();};
	QCPP_STATE(4.0f, G->zombie_stand6);
	QCPP_CALL(364719, 0, qct::ai_stand);
}

// orig_mon_zombie.qc:74
void zombie_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand6, 2);
	// void() zombie_stand6    =[    $stand6,        zombie_stand7    ] {ai_stand();};
	QCPP_STATE(5.0f, G->zombie_stand7);
	QCPP_CALL(364722, 0, qct::ai_stand);
}

// orig_mon_zombie.qc:75
void zombie_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand7, 2);
	// void() zombie_stand7    =[    $stand7,        zombie_stand8    ] {ai_stand();};
	QCPP_STATE(6.0f, G->zombie_stand8);
	QCPP_CALL(364725, 0, qct::ai_stand);
}

// orig_mon_zombie.qc:76
void zombie_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand8, 2);
	// void() zombie_stand8    =[    $stand8,        zombie_stand9    ] {ai_stand();};
	QCPP_STATE(7.0f, G->zombie_stand9);
	QCPP_CALL(364728, 0, qct::ai_stand);
}

// orig_mon_zombie.qc:77
void zombie_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand9, 2);
	// void() zombie_stand9    =[    $stand9,        zombie_stand10    ] {ai_stand();};
	QCPP_STATE(8.0f, G->zombie_stand10);
	QCPP_CALL(364731, 0, qct::ai_stand);
}

// orig_mon_zombie.qc:78
void zombie_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand10, 2);
	// void() zombie_stand10    =[    $stand10,        zombie_stand11    ] {ai_stand();};
	QCPP_STATE(9.0f, G->zombie_stand11);
	QCPP_CALL(364734, 0, qct::ai_stand);
}

// orig_mon_zombie.qc:79
void zombie_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand11, 2);
	// void() zombie_stand11    =[    $stand11,        zombie_stand12    ] {ai_stand();};
	QCPP_STATE(10.0f, G->zombie_stand12);
	QCPP_CALL(364737, 0, qct::ai_stand);
}

// orig_mon_zombie.qc:80
void zombie_stand12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand12, 2);
	// void() zombie_stand12    =[    $stand12,        zombie_stand13    ] {ai_stand();};
	QCPP_STATE(11.0f, G->zombie_stand13);
	QCPP_CALL(364740, 0, qct::ai_stand);
}

// orig_mon_zombie.qc:81
void zombie_stand13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand13, 2);
	// void() zombie_stand13    =[    $stand13,        zombie_stand14    ] {ai_stand();};
	QCPP_STATE(12.0f, G->zombie_stand14);
	QCPP_CALL(364743, 0, qct::ai_stand);
}

// orig_mon_zombie.qc:82
void zombie_stand14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand14, 2);
	// void() zombie_stand14    =[    $stand14,        zombie_stand15    ] {ai_stand();};
	QCPP_STATE(13.0f, G->zombie_stand15);
	QCPP_CALL(364746, 0, qct::ai_stand);
}

// orig_mon_zombie.qc:83
void zombie_stand15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_stand15, 2);
	// void() zombie_stand15    =[    $stand15,        zombie_stand1    ] {ai_stand();};
	QCPP_STATE(14.0f, G->zombie_stand1);
	QCPP_CALL(364749, 0, qct::ai_stand);
}

// orig_mon_zombie.qc:88
void zombie_lurk ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_lurk, 1);
	const Ent self = game::self ();
	float t1 = F(86279); // (read before written on a path: the VM's slot)
	float t0;
	// if(!VR_OtherFlags() && (self.spawnflags & SPAWN_SNEAKY))
	t0 = !qc::VR_OtherFlags();
	if (QI(t0))
	{
		t1 = (float)((int)self->spawnflags & (int)G->FL_CLIENT_);
	}
	if (t0 && t1)
	{
		// if(!self.pain_finished)
		if (!QI(self->pain_finished))
		{
			// if(FindTarget ())
			t0 = qc::FindTarget() != 0.0f;
			if (!QI(t0)) goto s364774;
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
	t1 = qbi::random() * 0.100000001f;
	t0 = t0 + t1;
	self.set (&qfields::nextthink, t0);
	// };
}

// orig_mon_zombie.qc:111
void zombie_cruc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_cruc1, 2);
	bool t0;
	// void() zombie_cruc1    = [ $cruc_1, zombie_cruc2 ]
	QCPP_STATE(192.0f, G->zombie_cruc2);
	// zombie_lurk();
	qc::zombie_lurk();
	// if(random() < 0.1)
	t0 = qbi::random() < 0.100000001f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "zombie/idle_w2.wav", 1, ATTN_STATIC);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55624, "zombie/idle_w2.wav"), 1.0f, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	}
	// };
}

// orig_mon_zombie.qc:117
void zombie_cruc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_cruc2, 2);
	// void() zombie_cruc2    = [ $cruc_2, zombie_cruc3 ] { zombie_lurk(); };
	QCPP_STATE(193.0f, G->zombie_cruc3);
	QCPP_CALL(364794, 0, qct::zombie_lurk);
}

// orig_mon_zombie.qc:118
void zombie_cruc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_cruc3, 2);
	// void() zombie_cruc3    = [ $cruc_3, zombie_cruc4 ] { zombie_lurk(); };
	QCPP_STATE(194.0f, G->zombie_cruc4);
	QCPP_CALL(364797, 0, qct::zombie_lurk);
}

// orig_mon_zombie.qc:119
void zombie_cruc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_cruc4, 2);
	// void() zombie_cruc4    = [ $cruc_4, zombie_cruc5 ] { zombie_lurk(); };
	QCPP_STATE(195.0f, G->zombie_cruc5);
	QCPP_CALL(364800, 0, qct::zombie_lurk);
}

// orig_mon_zombie.qc:120
void zombie_cruc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_cruc5, 2);
	// void() zombie_cruc5    = [ $cruc_5, zombie_cruc6 ] { zombie_lurk(); };
	QCPP_STATE(196.0f, G->zombie_cruc6);
	QCPP_CALL(364803, 0, qct::zombie_lurk);
}

// orig_mon_zombie.qc:121
void zombie_cruc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_cruc6, 2);
	// void() zombie_cruc6    = [ $cruc_6, zombie_cruc1 ] { zombie_lurk(); };
	QCPP_STATE(197.0f, G->zombie_cruc1);
	QCPP_CALL(364806, 0, qct::zombie_lurk);
}

// orig_mon_zombie.qc:123
void zombie_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk1, 3);
	// void() zombie_walk1        =[    $walk1,        zombie_walk2    ] {ai_walk(0);};
	QCPP_STATE(15.0f, G->zombie_walk2);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(364810, 1, qct::ai_walk);
}

// orig_mon_zombie.qc:124
void zombie_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk2, 3);
	// void() zombie_walk2        =[    $walk2,        zombie_walk3    ] {ai_walk(2);};
	QCPP_STATE(16.0f, G->zombie_walk3);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(364814, 1, qct::ai_walk);
}

// orig_mon_zombie.qc:125
void zombie_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk3, 3);
	// void() zombie_walk3        =[    $walk3,        zombie_walk4    ] {ai_walk(3);};
	QCPP_STATE(17.0f, G->zombie_walk4);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(364818, 1, qct::ai_walk);
}

// orig_mon_zombie.qc:126
void zombie_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk4, 3);
	// void() zombie_walk4        =[    $walk4,        zombie_walk5    ] {ai_walk(2);};
	QCPP_STATE(18.0f, G->zombie_walk5);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(364822, 1, qct::ai_walk);
}

// orig_mon_zombie.qc:127
void zombie_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk5, 3);
	// void() zombie_walk5        =[    $walk5,        zombie_walk6    ] {ai_walk(1);};
	QCPP_STATE(19.0f, G->zombie_walk6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(364826, 1, qct::ai_walk);
}

// orig_mon_zombie.qc:128
void zombie_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk6, 3);
	// void() zombie_walk6        =[    $walk6,        zombie_walk7    ] {ai_walk(0);};
	QCPP_STATE(20.0f, G->zombie_walk7);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(364830, 1, qct::ai_walk);
}

// orig_mon_zombie.qc:129
void zombie_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk7, 3);
	// void() zombie_walk7        =[    $walk7,        zombie_walk8    ] {ai_walk(0);};
	QCPP_STATE(21.0f, G->zombie_walk8);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(364834, 1, qct::ai_walk);
}

// orig_mon_zombie.qc:130
void zombie_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk8, 3);
	// void() zombie_walk8        =[    $walk8,        zombie_walk9    ] {ai_walk(0);};
	QCPP_STATE(22.0f, G->zombie_walk9);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(364838, 1, qct::ai_walk);
}

// orig_mon_zombie.qc:131
void zombie_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk9, 3);
	// void() zombie_walk9        =[    $walk9,        zombie_walk10    ] {ai_walk(0);};
	QCPP_STATE(23.0f, G->zombie_walk10);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(364842, 1, qct::ai_walk);
}

// orig_mon_zombie.qc:132
void zombie_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk10, 3);
	// void() zombie_walk10    =[    $walk10,    zombie_walk11    ] {ai_walk(0);};
	QCPP_STATE(24.0f, G->zombie_walk11);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(364846, 1, qct::ai_walk);
}

// orig_mon_zombie.qc:133
void zombie_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk11, 3);
	// void() zombie_walk11    =[    $walk11,    zombie_walk12    ] {ai_walk(2);};
	QCPP_STATE(25.0f, G->zombie_walk12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(364850, 1, qct::ai_walk);
}

// orig_mon_zombie.qc:134
void zombie_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk12, 3);
	// void() zombie_walk12    =[    $walk12,    zombie_walk13    ] {ai_walk(2);};
	QCPP_STATE(26.0f, G->zombie_walk13);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(364854, 1, qct::ai_walk);
}

// orig_mon_zombie.qc:135
void zombie_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk13, 3);
	// void() zombie_walk13    =[    $walk13,    zombie_walk14    ] {ai_walk(1);};
	QCPP_STATE(27.0f, G->zombie_walk14);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(364858, 1, qct::ai_walk);
}

// orig_mon_zombie.qc:136
void zombie_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk14, 3);
	// void() zombie_walk14    =[    $walk14,    zombie_walk15    ] {ai_walk(0);};
	QCPP_STATE(28.0f, G->zombie_walk15);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(364862, 1, qct::ai_walk);
}

// orig_mon_zombie.qc:137
void zombie_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk15, 3);
	// void() zombie_walk15    =[    $walk15,    zombie_walk16    ] {ai_walk(0);};
	QCPP_STATE(29.0f, G->zombie_walk16);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(364866, 1, qct::ai_walk);
}

// orig_mon_zombie.qc:138
void zombie_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk16, 3);
	// void() zombie_walk16    =[    $walk16,    zombie_walk17    ] {ai_walk(0);};
	QCPP_STATE(30.0f, G->zombie_walk17);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(364870, 1, qct::ai_walk);
}

// orig_mon_zombie.qc:139
void zombie_walk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk17, 3);
	// void() zombie_walk17    =[    $walk17,    zombie_walk18    ] {ai_walk(0);};
	QCPP_STATE(31.0f, G->zombie_walk18);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(364874, 1, qct::ai_walk);
}

// orig_mon_zombie.qc:140
void zombie_walk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk18, 3);
	// void() zombie_walk18    =[    $walk18,    zombie_walk19    ] {ai_walk(0);};
	QCPP_STATE(32.0f, G->zombie_walk19);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(364878, 1, qct::ai_walk);
}

// orig_mon_zombie.qc:141
void zombie_walk19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_walk19, 3);
	bool t0;
	// void() zombie_walk19    =[    $walk19,    zombie_walk1    ] {
	QCPP_STATE(33.0f, G->zombie_walk1);
	// ai_walk(0);
	qc::ai_walk(0.0f);
	// if(random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "zombie/z_idle.wav", 1, ATTN_IDLE);};
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(53636, "zombie/z_idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
}

// orig_mon_zombie.qc:146
void zombie_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run1, 3);
	// void() zombie_run1        =[    $run1,        zombie_run2    ] {ai_run(1);self.inpain = 0;};
	QCPP_STATE(34.0f, G->zombie_run2);
	qc::ai_run(1.0f);
	game::self ().set (&qfields::inpain, 0.0f);
}

// orig_mon_zombie.qc:147
void zombie_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run2, 3);
	// void() zombie_run2        =[    $run2,        zombie_run3    ] {ai_run(1);};
	QCPP_STATE(35.0f, G->zombie_run3);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(364901, 1, qct::ai_run);
}

// orig_mon_zombie.qc:148
void zombie_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run3, 3);
	// void() zombie_run3        =[    $run3,        zombie_run4    ] {ai_run(0);};
	QCPP_STATE(36.0f, G->zombie_run4);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(364905, 1, qct::ai_run);
}

// orig_mon_zombie.qc:149
void zombie_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run4, 3);
	// void() zombie_run4        =[    $run4,        zombie_run5    ] {ai_run(1);};
	QCPP_STATE(37.0f, G->zombie_run5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(364909, 1, qct::ai_run);
}

// orig_mon_zombie.qc:150
void zombie_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run5, 3);
	// void() zombie_run5        =[    $run5,        zombie_run6    ] {ai_run(2);};
	QCPP_STATE(38.0f, G->zombie_run6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(364913, 1, qct::ai_run);
}

// orig_mon_zombie.qc:151
void zombie_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run6, 3);
	// void() zombie_run6        =[    $run6,        zombie_run7    ] {ai_run(3);};
	QCPP_STATE(39.0f, G->zombie_run7);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(364917, 1, qct::ai_run);
}

// orig_mon_zombie.qc:152
void zombie_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run7, 3);
	// void() zombie_run7        =[    $run7,        zombie_run8    ] {ai_run(4);};
	QCPP_STATE(40.0f, G->zombie_run8);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(364921, 1, qct::ai_run);
}

// orig_mon_zombie.qc:153
void zombie_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run8, 3);
	// void() zombie_run8        =[    $run8,        zombie_run9    ] {ai_run(4);};
	QCPP_STATE(41.0f, G->zombie_run9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(364925, 1, qct::ai_run);
}

// orig_mon_zombie.qc:154
void zombie_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run9, 3);
	// void() zombie_run9        =[    $run9,        zombie_run10    ] {ai_run(2);};
	QCPP_STATE(42.0f, G->zombie_run10);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(364929, 1, qct::ai_run);
}

// orig_mon_zombie.qc:155
void zombie_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run10, 3);
	// void() zombie_run10        =[    $run10,        zombie_run11    ] {ai_run(0);};
	QCPP_STATE(43.0f, G->zombie_run11);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(364933, 1, qct::ai_run);
}

// orig_mon_zombie.qc:156
void zombie_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run11, 3);
	// void() zombie_run11        =[    $run11,        zombie_run12    ] {ai_run(0);};
	QCPP_STATE(44.0f, G->zombie_run12);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(364937, 1, qct::ai_run);
}

// orig_mon_zombie.qc:157
void zombie_run12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run12, 3);
	// void() zombie_run12        =[    $run12,        zombie_run13    ] {ai_run(0);};
	QCPP_STATE(45.0f, G->zombie_run13);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(364941, 1, qct::ai_run);
}

// orig_mon_zombie.qc:158
void zombie_run13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run13, 3);
	// void() zombie_run13        =[    $run13,        zombie_run14    ] {ai_run(2);};
	QCPP_STATE(46.0f, G->zombie_run14);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(364945, 1, qct::ai_run);
}

// orig_mon_zombie.qc:159
void zombie_run14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run14, 3);
	// void() zombie_run14        =[    $run14,        zombie_run15    ] {ai_run(4);};
	QCPP_STATE(47.0f, G->zombie_run15);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(364949, 1, qct::ai_run);
}

// orig_mon_zombie.qc:160
void zombie_run15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run15, 3);
	// void() zombie_run15        =[    $run15,        zombie_run16    ] {ai_run(6);};
	QCPP_STATE(48.0f, G->zombie_run16);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(364953, 1, qct::ai_run);
}

// orig_mon_zombie.qc:161
void zombie_run16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run16, 3);
	// void() zombie_run16        =[    $run16,        zombie_run17    ] {ai_run(7);};
	QCPP_STATE(49.0f, G->zombie_run17);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(364957, 1, qct::ai_run);
}

// orig_mon_zombie.qc:162
void zombie_run17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run17, 3);
	// void() zombie_run17        =[    $run17,        zombie_run18    ] {ai_run(3);};
	QCPP_STATE(50.0f, G->zombie_run18);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(364961, 1, qct::ai_run);
}

// orig_mon_zombie.qc:163
void zombie_run18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_run18, 3);
	bool t0;
	// void() zombie_run18        =[    $run18,        zombie_run1    ] {
	QCPP_STATE(51.0f, G->zombie_run1);
	// ai_run(8);
	qc::ai_run(8.0f);
	// if(random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "zombie/z_idle.wav", 1, ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(53636, "zombie/z_idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// if(random() > 0.8)
	t0 = qbi::random() > 0.800000012f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "zombie/z_idle1.wav", 1, ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55617, "zombie/z_idle1.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// };
}

// orig_mon_zombie.qc:180
void ZombieGrenadeTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ZombieGrenadeTouch, 3);
	float t1, t2;
	int t0;
	// if(other == self.owner)
	if (G->other == E(G->self)->owner)
	{
		// return;        // don't explode on owner
		return;
	}
	// if(self.owner.mg3_szombie && (MG3_Shub_Is(other) || other.classname == "oldnew_child"))
	t0 = QI(E(E(G->self)->owner)->mg3_szombie);
	t1 = QF(t0) != 0.0f;
	if (QI(t1))
	{
		t1 = qc::MG3_Shub_Is(G->other.ofs ());
		t2 = t1 != 0.0f;
		if (!QI(t2))
		{
			t2 = QCPP_SEQ(E(G->other)->classname, QSTR(62059, "oldnew_child"));
		}
		t1 = t1 || t2;
	}
	if (QF(t0) && t1)
	{
		// remove(self); // (a shub zombie's flesh passes Shub and her eyes: upstream SzombieGrenadeTouch)
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// if(other.takedamage)
	if (E(G->other)->takedamage != 0.0f)
	{
		// VR_Proj_Begin(QVR_PROJ_BOLT, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
		qc::VR_Proj_Begin(G->TRUE_, 0.0f);
		// T_Damage(other, self, self.owner, 10);
		qc::T_Damage(G->other.ofs (), G->self.ofs (), QI(E(G->self)->owner.bits ()), 10.0f);
		// sound(self, CHAN_WEAPON, "zombie/z_hit.wav", 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(55623, "zombie/z_hit.wav"), 1.0f, G->TRUE_);
		// VR_Proj_End();
		qc::VR_Proj_End();
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// sound(self, CHAN_WEAPON, "zombie/z_miss.wav", 1, ATTN_NORM);    // bounce sound
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(55197, "zombie/z_miss.wav"), 1.0f, G->TRUE_);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.avelocity = '0 0 0';
	game::self ().set (&qfields::avelocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.touch = SUB_Remove;
	game::self ().set (&qfields::touch, G->SUB_Remove);
	// };
}

// orig_mon_zombie.qc:209
void ZombieFireGrenade (glm::vec3 st)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ZombieFireGrenade, 6);
	const Ent self = game::self ();
	int missile, t0;
	glm::vec3 org, v0;
	// sound(self, CHAN_WEAPON, "zombie/z_shot1.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(55618, "zombie/z_shot1.wav"), 1.0f, G->TRUE_);
	// missile = spawn();
	missile = QBUILTINI(qb::spawn);
	// missile.classname = "zgrenade";
	Ent (missile).set (&qfields::classname, game::Str (QSTR(62060, "zgrenade")));
	// missile.owner = self;
	Ent (missile).set (&qfields::owner, G->self);
	// VR_AI_Tag(missile);
	qc::VR_AI_Tag(missile);
	// missile.movetype = MOVETYPE_BOUNCE;
	Ent (missile).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// missile.solid = SOLID_BBOX;
	Ent (missile).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// org = self.origin + st_x * v_forward + st_y * v_right + (st_z - 24) * v_up;
	v0 = self->origin + (st.x * G->v_forward);
	v0 = v0 + (st.y * G->v_right);
	org = v0 + ((st.z - 24.0f) * G->v_up);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// if(!VR_AI_ShotReady(org)) { remove(missile); return; }
	t0 = QI(qc::VR_AI_ShotReady(org));
	if (!t0)
	{
		QBUILTIN(qb::remove, missile);
		return;
	}
	// missile.velocity = normalize(VR_AI_Origin(self.enemy) - org);
	QSETV(OFS_RETURN, qbi::normalize(qc::VR_AI_Origin(QI(self->enemy.bits ())) - org));
	Ent (missile).set (&qfields::velocity, QV(OFS_RETURN));
	// missile.velocity = missile.velocity * AD_MonsterSpeed(600, AD_PROJ_ZOMBIE); // AD support: AD's speed for the skill by the Projectile Rules (vr_ad_bridge.qc)
	v0 = E(missile)->velocity;
	v0 = v0 * qc::AD_MonsterSpeed(600.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	Ent (missile).set (&qfields::velocity, v0);
	// missile.velocity_z = 200;
	QSETF(missile, fld::velocity_z, 365088, 200.0f);
	// VR_Lob_Aim(missile, org); // QVR: at the enemy's height (vr_ogre_aim_height)
	qc::VR_Lob_Aim(missile, org);
	// missile.velocity = VR_AimCone_Bend(missile.velocity, VR_AIM_WIDE); // QVR: bent to its facing's aim cone (vr_aimcone.qc)
	QSETV(OFS_RETURN, qc::VR_AimCone_Bend(E(missile)->velocity, G->VR_ATT_DAGGER_));
	Ent (missile).set (&qfields::velocity, QV(OFS_RETURN));
	// missile.avelocity = '3000 1000 2000';
	Ent (missile).set (&qfields::avelocity, glm::vec3(3000.0f, 1000.0f, 2000.0f));
	// missile.touch = ZombieGrenadeTouch;
	Ent (missile).set (&qfields::touch, G->ZombieGrenadeTouch);
	// missile.nextthink = time + 2.5;
	Ent (missile).set (&qfields::nextthink, G->time + 2.5f);
	// missile.think = SUB_Remove;
	Ent (missile).set (&qfields::think, G->SUB_Remove);
	// setmodel(missile, "progs/zom_gib.mdl");
	QBUILTIN(qb::setmodel, missile, QSTR(55616, "progs/zom_gib.mdl"));
	// setsize(missile, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, missile, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// setorigin(missile, org);
	QBUILTIN(qb::setorigin, missile, org);
	// };
}

// orig_mon_zombie.qc:250
void zombie_atta1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_atta1, 2);
	// void() zombie_atta1        =[    $atta1,        zombie_atta2    ] {ai_face();};
	QCPP_STATE(52.0f, G->zombie_atta2);
	QCPP_CALL(365119, 0, qct::ai_face);
}

// orig_mon_zombie.qc:251
void zombie_atta2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_atta2, 2);
	// void() zombie_atta2        =[    $atta2,        zombie_atta3    ] {ai_face();};
	QCPP_STATE(53.0f, G->zombie_atta3);
	QCPP_CALL(365122, 0, qct::ai_face);
}

// orig_mon_zombie.qc:252
void zombie_atta3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_atta3, 2);
	// void() zombie_atta3        =[    $atta3,        zombie_atta4    ] {ai_face();};
	QCPP_STATE(54.0f, G->zombie_atta4);
	QCPP_CALL(365125, 0, qct::ai_face);
}

// orig_mon_zombie.qc:253
void zombie_atta4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_atta4, 2);
	// void() zombie_atta4        =[    $atta4,        zombie_atta5    ] {ai_face();};
	QCPP_STATE(55.0f, G->zombie_atta5);
	QCPP_CALL(365128, 0, qct::ai_face);
}

// orig_mon_zombie.qc:254
void zombie_atta5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_atta5, 2);
	// void() zombie_atta5        =[    $atta5,        zombie_atta6    ] {ai_face();};
	QCPP_STATE(56.0f, G->zombie_atta6);
	QCPP_CALL(365131, 0, qct::ai_face);
}

// orig_mon_zombie.qc:255
void zombie_atta6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_atta6, 2);
	// void() zombie_atta6        =[    $atta6,        zombie_atta7    ] {ai_face();};
	QCPP_STATE(57.0f, G->zombie_atta7);
	QCPP_CALL(365134, 0, qct::ai_face);
}

// orig_mon_zombie.qc:256
void zombie_atta7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_atta7, 2);
	// void() zombie_atta7        =[    $atta7,        zombie_atta8    ] {ai_face();};
	QCPP_STATE(58.0f, G->zombie_atta8);
	QCPP_CALL(365137, 0, qct::ai_face);
}

// orig_mon_zombie.qc:257
void zombie_atta8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_atta8, 2);
	// void() zombie_atta8        =[    $atta8,        zombie_atta9    ] {ai_face();};
	QCPP_STATE(59.0f, G->zombie_atta9);
	QCPP_CALL(365140, 0, qct::ai_face);
}

// orig_mon_zombie.qc:258
void zombie_atta9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_atta9, 2);
	// void() zombie_atta9        =[    $atta9,        zombie_atta10    ] {ai_face();};
	QCPP_STATE(60.0f, G->zombie_atta10);
	QCPP_CALL(365143, 0, qct::ai_face);
}

// orig_mon_zombie.qc:259
void zombie_atta10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_atta10, 2);
	// void() zombie_atta10    =[    $atta10,    zombie_atta11    ] {ai_face();};
	QCPP_STATE(61.0f, G->zombie_atta11);
	QCPP_CALL(365146, 0, qct::ai_face);
}

// orig_mon_zombie.qc:260
void zombie_atta11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_atta11, 2);
	// void() zombie_atta11    =[    $atta11,    zombie_atta12    ] {ai_face();};
	QCPP_STATE(62.0f, G->zombie_atta12);
	QCPP_CALL(365149, 0, qct::ai_face);
}

// orig_mon_zombie.qc:261
void zombie_atta12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_atta12, 2);
	// void() zombie_atta12    =[    $atta12,    zombie_atta13    ] {ai_face();};
	QCPP_STATE(63.0f, G->zombie_atta13);
	QCPP_CALL(365152, 0, qct::ai_face);
}

// orig_mon_zombie.qc:262
void zombie_atta13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_atta13, 4);
	bool t0;
	// void() zombie_atta13    =[    $atta13,    zombie_run1    ] {
	QCPP_STATE(64.0f, G->zombie_run1);
	// if(VR_AimCone_Wait(zombie_atta13, VR_AIM_WIDE)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->zombie_atta13.num (), G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ai_face();ZombieFireGrenade('-10 -22 30');};
	qc::ai_face();
	qc::ZombieFireGrenade(glm::vec3(-10.0f, -22.0f, 30.0f));
}

// orig_mon_zombie.qc:266
void zombie_attb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attb1, 2);
	// void() zombie_attb1        =[    $attb1,        zombie_attb2    ] {ai_face();};
	QCPP_STATE(65.0f, G->zombie_attb2);
	QCPP_CALL(365166, 0, qct::ai_face);
}

// orig_mon_zombie.qc:267
void zombie_attb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attb2, 2);
	// void() zombie_attb2        =[    $attb2,        zombie_attb3    ] {ai_face();};
	QCPP_STATE(66.0f, G->zombie_attb3);
	QCPP_CALL(365169, 0, qct::ai_face);
}

// orig_mon_zombie.qc:268
void zombie_attb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attb3, 2);
	// void() zombie_attb3        =[    $attb3,        zombie_attb4    ] {ai_face();};
	QCPP_STATE(67.0f, G->zombie_attb4);
	QCPP_CALL(365172, 0, qct::ai_face);
}

// orig_mon_zombie.qc:269
void zombie_attb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attb4, 2);
	// void() zombie_attb4        =[    $attb4,        zombie_attb5    ] {ai_face();};
	QCPP_STATE(68.0f, G->zombie_attb5);
	QCPP_CALL(365175, 0, qct::ai_face);
}

// orig_mon_zombie.qc:270
void zombie_attb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attb5, 2);
	// void() zombie_attb5        =[    $attb5,        zombie_attb6    ] {ai_face();};
	QCPP_STATE(69.0f, G->zombie_attb6);
	QCPP_CALL(365178, 0, qct::ai_face);
}

// orig_mon_zombie.qc:271
void zombie_attb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attb6, 2);
	// void() zombie_attb6        =[    $attb6,        zombie_attb7    ] {ai_face();};
	QCPP_STATE(70.0f, G->zombie_attb7);
	QCPP_CALL(365181, 0, qct::ai_face);
}

// orig_mon_zombie.qc:272
void zombie_attb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attb7, 2);
	// void() zombie_attb7        =[    $attb7,        zombie_attb8    ] {ai_face();};
	QCPP_STATE(71.0f, G->zombie_attb8);
	QCPP_CALL(365184, 0, qct::ai_face);
}

// orig_mon_zombie.qc:273
void zombie_attb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attb8, 2);
	// void() zombie_attb8        =[    $attb8,        zombie_attb9    ] {ai_face();};
	QCPP_STATE(72.0f, G->zombie_attb9);
	QCPP_CALL(365187, 0, qct::ai_face);
}

// orig_mon_zombie.qc:274
void zombie_attb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attb9, 2);
	// void() zombie_attb9        =[    $attb9,        zombie_attb10    ] {ai_face();};
	QCPP_STATE(73.0f, G->zombie_attb10);
	QCPP_CALL(365190, 0, qct::ai_face);
}

// orig_mon_zombie.qc:275
void zombie_attb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attb10, 2);
	// void() zombie_attb10    =[    $attb10,    zombie_attb11    ] {ai_face();};
	QCPP_STATE(74.0f, G->zombie_attb11);
	QCPP_CALL(365193, 0, qct::ai_face);
}

// orig_mon_zombie.qc:276
void zombie_attb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attb11, 2);
	// void() zombie_attb11    =[    $attb11,    zombie_attb12    ] {ai_face();};
	QCPP_STATE(75.0f, G->zombie_attb12);
	QCPP_CALL(365196, 0, qct::ai_face);
}

// orig_mon_zombie.qc:277
void zombie_attb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attb12, 2);
	// void() zombie_attb12    =[    $attb12,    zombie_attb13    ] {ai_face();};
	QCPP_STATE(76.0f, G->zombie_attb13);
	QCPP_CALL(365199, 0, qct::ai_face);
}

// orig_mon_zombie.qc:278
void zombie_attb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attb13, 2);
	// void() zombie_attb13    =[    $attb13,    zombie_attb14    ] {ai_face();};
	QCPP_STATE(77.0f, G->zombie_attb14);
	QCPP_CALL(365202, 0, qct::ai_face);
}

// orig_mon_zombie.qc:279
void zombie_attb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attb14, 4);
	bool t0;
	// void() zombie_attb14    =[    $attb13,    zombie_run1    ] {
	QCPP_STATE(77.0f, G->zombie_run1);
	// if(VR_AimCone_Wait(zombie_attb14, VR_AIM_WIDE)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->zombie_attb14.num (), G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ai_face();ZombieFireGrenade('-10 -24 29');};
	qc::ai_face();
	qc::ZombieFireGrenade(glm::vec3(-10.0f, -24.0f, 29.0f));
}

// orig_mon_zombie.qc:283
void zombie_attc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attc1, 2);
	// void() zombie_attc1        =[    $attc1,        zombie_attc2    ] {ai_face();};
	QCPP_STATE(79.0f, G->zombie_attc2);
	QCPP_CALL(365216, 0, qct::ai_face);
}

// orig_mon_zombie.qc:284
void zombie_attc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attc2, 2);
	// void() zombie_attc2        =[    $attc2,        zombie_attc3    ] {ai_face();};
	QCPP_STATE(80.0f, G->zombie_attc3);
	QCPP_CALL(365219, 0, qct::ai_face);
}

// orig_mon_zombie.qc:285
void zombie_attc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attc3, 2);
	// void() zombie_attc3        =[    $attc3,        zombie_attc4    ] {ai_face();};
	QCPP_STATE(81.0f, G->zombie_attc4);
	QCPP_CALL(365222, 0, qct::ai_face);
}

// orig_mon_zombie.qc:286
void zombie_attc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attc4, 2);
	// void() zombie_attc4        =[    $attc4,        zombie_attc5    ] {ai_face();};
	QCPP_STATE(82.0f, G->zombie_attc5);
	QCPP_CALL(365225, 0, qct::ai_face);
}

// orig_mon_zombie.qc:287
void zombie_attc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attc5, 2);
	// void() zombie_attc5        =[    $attc5,        zombie_attc6    ] {ai_face();};
	QCPP_STATE(83.0f, G->zombie_attc6);
	QCPP_CALL(365228, 0, qct::ai_face);
}

// orig_mon_zombie.qc:288
void zombie_attc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attc6, 2);
	// void() zombie_attc6        =[    $attc6,        zombie_attc7    ] {ai_face();};
	QCPP_STATE(84.0f, G->zombie_attc7);
	QCPP_CALL(365231, 0, qct::ai_face);
}

// orig_mon_zombie.qc:289
void zombie_attc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attc7, 2);
	// void() zombie_attc7        =[    $attc7,        zombie_attc8    ] {ai_face();};
	QCPP_STATE(85.0f, G->zombie_attc8);
	QCPP_CALL(365234, 0, qct::ai_face);
}

// orig_mon_zombie.qc:290
void zombie_attc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attc8, 2);
	// void() zombie_attc8        =[    $attc8,        zombie_attc9    ] {ai_face();};
	QCPP_STATE(86.0f, G->zombie_attc9);
	QCPP_CALL(365237, 0, qct::ai_face);
}

// orig_mon_zombie.qc:291
void zombie_attc9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attc9, 2);
	// void() zombie_attc9        =[    $attc9,        zombie_attc10    ] {ai_face();};
	QCPP_STATE(87.0f, G->zombie_attc10);
	QCPP_CALL(365240, 0, qct::ai_face);
}

// orig_mon_zombie.qc:292
void zombie_attc10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attc10, 2);
	// void() zombie_attc10    =[    $attc10,    zombie_attc11    ] {ai_face();};
	QCPP_STATE(88.0f, G->zombie_attc11);
	QCPP_CALL(365243, 0, qct::ai_face);
}

// orig_mon_zombie.qc:293
void zombie_attc11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attc11, 2);
	// void() zombie_attc11    =[    $attc11,    zombie_attc12    ] {ai_face();};
	QCPP_STATE(89.0f, G->zombie_attc12);
	QCPP_CALL(365246, 0, qct::ai_face);
}

// orig_mon_zombie.qc:294
void zombie_attc12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_attc12, 4);
	bool t0;
	// void() zombie_attc12    =[    $attc12,    zombie_run1        ] {
	QCPP_STATE(90.0f, G->zombie_run1);
	// if(VR_AimCone_Wait(zombie_attc12, VR_AIM_WIDE)) return; // QVR: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->zombie_attc12.num (), G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		return;
	}
	// ai_face();ZombieFireGrenade('-12 -19 29');};
	qc::ai_face();
	qc::ZombieFireGrenade(glm::vec3(-12.0f, -19.0f, 29.0f));
}

// orig_mon_zombie.qc:299
void zombie_missile ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_missile, 1);
	float r;
	// droptofloor();
	QBUILTIN(qb::droptofloor);
	// r = random();
	r = qbi::random();
	// if(r < 0.3)
	if (r < 0.300000012f)
	{
		// zombie_atta1();
		qc::zombie_atta1();
		// };
		return;
	}
	// else if(r < 0.6)
	if (r < 0.600000024f)
	{
		// zombie_attb1();
		qc::zombie_attb1();
		// };
		return;
	}
	// zombie_attc1();
	qc::zombie_attc1();
	// };
}

// orig_mon_zombie.qc:322
void zombie_paina1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paina1, 7);
	// void() zombie_paina1    =[    $paina1,    zombie_paina2    ] {sound(self, CHAN_VOICE, "zombie/z_pain.wav", 1, ATTN_NORM);};
	QCPP_STATE(91.0f, G->zombie_paina2);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55620, "zombie/z_pain.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(365278, 5, qct::sound);
}

// orig_mon_zombie.qc:323
void zombie_paina2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paina2, 3);
	// void() zombie_paina2    =[    $paina2,    zombie_paina3    ] {ai_painforward(3);};
	QCPP_STATE(92.0f, G->zombie_paina3);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(365282, 1, qct::ai_painforward);
}

// orig_mon_zombie.qc:324
void zombie_paina3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paina3, 3);
	// void() zombie_paina3    =[    $paina3,    zombie_paina4    ] {ai_painforward(1);};
	QCPP_STATE(93.0f, G->zombie_paina4);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(365286, 1, qct::ai_painforward);
}

// orig_mon_zombie.qc:325
void zombie_paina4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paina4, 3);
	// void() zombie_paina4    =[    $paina4,    zombie_paina5    ] {ai_pain(1);};
	QCPP_STATE(94.0f, G->zombie_paina5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(365290, 1, qct::ai_pain);
}

// orig_mon_zombie.qc:326
void zombie_paina5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paina5, 3);
	// void() zombie_paina5    =[    $paina5,    zombie_paina6    ] {ai_pain(3);};
	QCPP_STATE(95.0f, G->zombie_paina6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(365294, 1, qct::ai_pain);
}

// orig_mon_zombie.qc:327
void zombie_paina6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paina6, 3);
	// void() zombie_paina6    =[    $paina6,    zombie_paina7    ] {ai_pain(1);};
	QCPP_STATE(96.0f, G->zombie_paina7);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(365298, 1, qct::ai_pain);
}

// orig_mon_zombie.qc:328
void zombie_paina7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paina7, 2);
	// void() zombie_paina7    =[    $paina7,    zombie_paina8    ] {};
	QCPP_STATE(97.0f, G->zombie_paina8);
}

// orig_mon_zombie.qc:329
void zombie_paina8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paina8, 2);
	// void() zombie_paina8    =[    $paina8,    zombie_paina9    ] {};
	QCPP_STATE(98.0f, G->zombie_paina9);
}

// orig_mon_zombie.qc:330
void zombie_paina9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paina9, 2);
	// void() zombie_paina9    =[    $paina9,    zombie_paina10    ] {};
	QCPP_STATE(99.0f, G->zombie_paina10);
}

// orig_mon_zombie.qc:331
void zombie_paina10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paina10, 2);
	// void() zombie_paina10    =[    $paina10,    zombie_paina11    ] {};
	QCPP_STATE(100.0f, G->zombie_paina11);
}

// orig_mon_zombie.qc:332
void zombie_paina11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paina11, 2);
	// void() zombie_paina11    =[    $paina11,    zombie_paina12    ] {};
	QCPP_STATE(101.0f, G->zombie_paina12);
}

// orig_mon_zombie.qc:333
void zombie_paina12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paina12, 2);
	// void() zombie_paina12    =[    $paina12,    zombie_run1        ] {};
	QCPP_STATE(102.0f, G->zombie_run1);
}

// orig_mon_zombie.qc:335
void zombie_painb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb1, 7);
	// void() zombie_painb1    =[    $painb1,    zombie_painb2    ] {sound(self, CHAN_VOICE, "zombie/z_pain1.wav", 1, ATTN_NORM);};
	QCPP_STATE(103.0f, G->zombie_painb2);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55621, "zombie/z_pain1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(365318, 5, qct::sound);
}

// orig_mon_zombie.qc:336
void zombie_painb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb2, 3);
	// void() zombie_painb2    =[    $painb2,    zombie_painb3    ] {ai_pain(2);};
	QCPP_STATE(104.0f, G->zombie_painb3);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(365322, 1, qct::ai_pain);
}

// orig_mon_zombie.qc:337
void zombie_painb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb3, 3);
	// void() zombie_painb3    =[    $painb3,    zombie_painb4    ] {ai_pain(8);};
	QCPP_STATE(105.0f, G->zombie_painb4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(365326, 1, qct::ai_pain);
}

// orig_mon_zombie.qc:338
void zombie_painb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb4, 3);
	// void() zombie_painb4    =[    $painb4,    zombie_painb5    ] {ai_pain(6);};
	QCPP_STATE(106.0f, G->zombie_painb5);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(365330, 1, qct::ai_pain);
}

// orig_mon_zombie.qc:339
void zombie_painb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb5, 3);
	// void() zombie_painb5    =[    $painb5,    zombie_painb6    ] {ai_pain(2);};
	QCPP_STATE(107.0f, G->zombie_painb6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(365334, 1, qct::ai_pain);
}

// orig_mon_zombie.qc:340
void zombie_painb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb6, 2);
	// void() zombie_painb6    =[    $painb6,    zombie_painb7    ] {};
	QCPP_STATE(108.0f, G->zombie_painb7);
}

// orig_mon_zombie.qc:341
void zombie_painb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb7, 2);
	// void() zombie_painb7    =[    $painb7,    zombie_painb8    ] {};
	QCPP_STATE(109.0f, G->zombie_painb8);
}

// orig_mon_zombie.qc:342
void zombie_painb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb8, 2);
	// void() zombie_painb8    =[    $painb8,    zombie_painb9    ] {};
	QCPP_STATE(110.0f, G->zombie_painb9);
}

// orig_mon_zombie.qc:343
void zombie_painb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb9, 7);
	const Ent self = game::self ();
	// void() zombie_painb9    =[    $painb9,    zombie_painb10    ] {
	QCPP_STATE(111.0f, G->zombie_painb10);
	// sound(self, CHAN_BODY, "zombie/z_fall.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(55622, "zombie/z_fall.wav"), 1.0f, G->TRUE_);
	// self.wad = ZOMBIE_ONGROUND;
	self.set (&qfields::wad, game::Str (G->ZOMBIE_ONGROUND_));
	// };
}

// orig_mon_zombie.qc:349
void zombie_painb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb10, 2);
	// void() zombie_painb10    =[    $painb10,    zombie_painb11    ] {};
	QCPP_STATE(112.0f, G->zombie_painb11);
}

// orig_mon_zombie.qc:350
void zombie_painb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb11, 2);
	// void() zombie_painb11    =[    $painb11,    zombie_painb12    ] {};
	QCPP_STATE(113.0f, G->zombie_painb12);
}

// orig_mon_zombie.qc:351
void zombie_painb12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb12, 4);
	const Ent self = game::self ();
	// void() zombie_painb12    =[    $painb12,    zombie_painb13    ]
	QCPP_STATE(114.0f, G->zombie_painb13);
	// self.wad = "";
	self.set (&qfields::wad, game::Str (QSTR(53425, "")));
	// };
}

// orig_mon_zombie.qc:356
void zombie_painb13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb13, 2);
	// void() zombie_painb13    =[    $painb13,    zombie_painb14    ] {};
	QCPP_STATE(115.0f, G->zombie_painb14);
}

// orig_mon_zombie.qc:357
void zombie_painb14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb14, 2);
	// void() zombie_painb14    =[    $painb14,    zombie_painb15    ] {};
	QCPP_STATE(116.0f, G->zombie_painb15);
}

// orig_mon_zombie.qc:358
void zombie_painb15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb15, 2);
	// void() zombie_painb15    =[    $painb15,    zombie_painb16    ] {};
	QCPP_STATE(117.0f, G->zombie_painb16);
}

// orig_mon_zombie.qc:359
void zombie_painb16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb16, 2);
	// void() zombie_painb16    =[    $painb16,    zombie_painb17    ] {};
	QCPP_STATE(118.0f, G->zombie_painb17);
}

// orig_mon_zombie.qc:360
void zombie_painb17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb17, 2);
	// void() zombie_painb17    =[    $painb17,    zombie_painb18    ] {};
	QCPP_STATE(119.0f, G->zombie_painb18);
}

// orig_mon_zombie.qc:361
void zombie_painb18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb18, 2);
	// void() zombie_painb18    =[    $painb18,    zombie_painb19    ] {};
	QCPP_STATE(120.0f, G->zombie_painb19);
}

// orig_mon_zombie.qc:362
void zombie_painb19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb19, 2);
	// void() zombie_painb19    =[    $painb19,    zombie_painb20    ] {};
	QCPP_STATE(121.0f, G->zombie_painb20);
}

// orig_mon_zombie.qc:363
void zombie_painb20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb20, 2);
	// void() zombie_painb20    =[    $painb20,    zombie_painb21    ] {};
	QCPP_STATE(122.0f, G->zombie_painb21);
}

// orig_mon_zombie.qc:364
void zombie_painb21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb21, 2);
	// void() zombie_painb21    =[    $painb21,    zombie_painb22    ] {};
	QCPP_STATE(123.0f, G->zombie_painb22);
}

// orig_mon_zombie.qc:365
void zombie_painb22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb22, 2);
	// void() zombie_painb22    =[    $painb22,    zombie_painb23    ] {};
	QCPP_STATE(124.0f, G->zombie_painb23);
}

// orig_mon_zombie.qc:366
void zombie_painb23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb23, 2);
	// void() zombie_painb23    =[    $painb23,    zombie_painb24    ] {};
	QCPP_STATE(125.0f, G->zombie_painb24);
}

// orig_mon_zombie.qc:367
void zombie_painb24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb24, 2);
	// void() zombie_painb24    =[    $painb24,    zombie_painb25    ] {};
	QCPP_STATE(126.0f, G->zombie_painb25);
}

// orig_mon_zombie.qc:368
void zombie_painb25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb25, 3);
	// void() zombie_painb25    =[    $painb25,    zombie_painb26    ] {ai_painforward(1);};
	QCPP_STATE(127.0f, G->zombie_painb26);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(365386, 1, qct::ai_painforward);
}

// orig_mon_zombie.qc:369
void zombie_painb26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb26, 2);
	// void() zombie_painb26    =[    $painb26,    zombie_painb27    ] {};
	QCPP_STATE(128.0f, G->zombie_painb27);
}

// orig_mon_zombie.qc:370
void zombie_painb27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb27, 2);
	// void() zombie_painb27    =[    $painb27,    zombie_painb28    ] {};
	QCPP_STATE(129.0f, G->zombie_painb28);
}

// orig_mon_zombie.qc:371
void zombie_painb28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painb28, 2);
	// void() zombie_painb28    =[    $painb28,    zombie_run1        ] {};
	QCPP_STATE(130.0f, G->zombie_run1);
}

// orig_mon_zombie.qc:373
void zombie_painc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc1, 7);
	// void() zombie_painc1    =[    $painc1,    zombie_painc2    ] {sound(self, CHAN_VOICE, "zombie/z_pain1.wav", 1, ATTN_NORM);};
	QCPP_STATE(131.0f, G->zombie_painc2);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55621, "zombie/z_pain1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(365400, 5, qct::sound);
}

// orig_mon_zombie.qc:374
void zombie_painc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc2, 2);
	// void() zombie_painc2    =[    $painc2,    zombie_painc3    ] {};
	QCPP_STATE(132.0f, G->zombie_painc3);
}

// orig_mon_zombie.qc:375
void zombie_painc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc3, 3);
	// void() zombie_painc3    =[    $painc3,    zombie_painc4    ] {ai_pain(3);};
	QCPP_STATE(133.0f, G->zombie_painc4);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(365406, 1, qct::ai_pain);
}

// orig_mon_zombie.qc:376
void zombie_painc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc4, 3);
	// void() zombie_painc4    =[    $painc4,    zombie_painc5    ] {ai_pain(1);};
	QCPP_STATE(134.0f, G->zombie_painc5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(365410, 1, qct::ai_pain);
}

// orig_mon_zombie.qc:377
void zombie_painc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc5, 2);
	// void() zombie_painc5    =[    $painc5,    zombie_painc6    ] {};
	QCPP_STATE(135.0f, G->zombie_painc6);
}

// orig_mon_zombie.qc:378
void zombie_painc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc6, 2);
	// void() zombie_painc6    =[    $painc6,    zombie_painc7    ] {};
	QCPP_STATE(136.0f, G->zombie_painc7);
}

// orig_mon_zombie.qc:379
void zombie_painc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc7, 2);
	// void() zombie_painc7    =[    $painc7,    zombie_painc8    ] {};
	QCPP_STATE(137.0f, G->zombie_painc8);
}

// orig_mon_zombie.qc:380
void zombie_painc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc8, 2);
	// void() zombie_painc8    =[    $painc8,    zombie_painc9    ] {};
	QCPP_STATE(138.0f, G->zombie_painc9);
}

// orig_mon_zombie.qc:381
void zombie_painc9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc9, 2);
	// void() zombie_painc9    =[    $painc9,    zombie_painc10    ] {};
	QCPP_STATE(139.0f, G->zombie_painc10);
}

// orig_mon_zombie.qc:382
void zombie_painc10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc10, 2);
	// void() zombie_painc10    =[    $painc10,    zombie_painc11    ] {};
	QCPP_STATE(140.0f, G->zombie_painc11);
}

// orig_mon_zombie.qc:383
void zombie_painc11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc11, 3);
	// void() zombie_painc11    =[    $painc11,    zombie_painc12    ] {ai_painforward(1);};
	QCPP_STATE(141.0f, G->zombie_painc12);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(365426, 1, qct::ai_painforward);
}

// orig_mon_zombie.qc:384
void zombie_painc12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc12, 3);
	// void() zombie_painc12    =[    $painc12,    zombie_painc13    ] {ai_painforward(1);};
	QCPP_STATE(142.0f, G->zombie_painc13);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(365430, 1, qct::ai_painforward);
}

// orig_mon_zombie.qc:385
void zombie_painc13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc13, 2);
	// void() zombie_painc13    =[    $painc13,    zombie_painc14    ] {};
	QCPP_STATE(143.0f, G->zombie_painc14);
}

// orig_mon_zombie.qc:386
void zombie_painc14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc14, 2);
	// void() zombie_painc14    =[    $painc14,    zombie_painc15    ] {};
	QCPP_STATE(144.0f, G->zombie_painc15);
}

// orig_mon_zombie.qc:387
void zombie_painc15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc15, 2);
	// void() zombie_painc15    =[    $painc15,    zombie_painc16    ] {};
	QCPP_STATE(145.0f, G->zombie_painc16);
}

// orig_mon_zombie.qc:388
void zombie_painc16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc16, 2);
	// void() zombie_painc16    =[    $painc16,    zombie_painc17    ] {};
	QCPP_STATE(146.0f, G->zombie_painc17);
}

// orig_mon_zombie.qc:389
void zombie_painc17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc17, 2);
	// void() zombie_painc17    =[    $painc17,    zombie_painc18    ] {};
	QCPP_STATE(147.0f, G->zombie_painc18);
}

// orig_mon_zombie.qc:390
void zombie_painc18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_painc18, 2);
	// void() zombie_painc18    =[    $painc18,    zombie_run1    ] {};
	QCPP_STATE(148.0f, G->zombie_run1);
}

// orig_mon_zombie.qc:392
void zombie_paind1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paind1, 7);
	// void() zombie_paind1    =[    $paind1,    zombie_paind2    ]
	QCPP_STATE(149.0f, G->zombie_paind2);
	// sound(self, CHAN_VOICE, "zombie/z_pain.wav", 1, ATTN_NORM);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55620, "zombie/z_pain.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(365450, 5, qct::sound);
	// droptofloor();
	QCPP_BUILTIN(365451, 0, 30); // droptofloor
	// };
}

// orig_mon_zombie.qc:397
void zombie_paind2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paind2, 2);
	// void() zombie_paind2    =[    $paind2,    zombie_paind3    ] {};
	QCPP_STATE(150.0f, G->zombie_paind3);
}

// orig_mon_zombie.qc:398
void zombie_paind3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paind3, 2);
	// void() zombie_paind3    =[    $paind3,    zombie_paind4    ] {};
	QCPP_STATE(151.0f, G->zombie_paind4);
}

// orig_mon_zombie.qc:399
void zombie_paind4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paind4, 2);
	// void() zombie_paind4    =[    $paind4,    zombie_paind5    ] {};
	QCPP_STATE(152.0f, G->zombie_paind5);
}

// orig_mon_zombie.qc:400
void zombie_paind5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paind5, 2);
	// void() zombie_paind5    =[    $paind5,    zombie_paind6    ] {};
	QCPP_STATE(153.0f, G->zombie_paind6);
}

// orig_mon_zombie.qc:401
void zombie_paind6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paind6, 2);
	// void() zombie_paind6    =[    $paind6,    zombie_paind7    ] {};
	QCPP_STATE(154.0f, G->zombie_paind7);
}

// orig_mon_zombie.qc:402
void zombie_paind7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paind7, 2);
	// void() zombie_paind7    =[    $paind7,    zombie_paind8    ] {};
	QCPP_STATE(155.0f, G->zombie_paind8);
}

// orig_mon_zombie.qc:403
void zombie_paind8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paind8, 2);
	// void() zombie_paind8    =[    $paind8,    zombie_paind9    ] {};
	QCPP_STATE(156.0f, G->zombie_paind9);
}

// orig_mon_zombie.qc:404
void zombie_paind9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paind9, 3);
	// void() zombie_paind9    =[    $paind9,    zombie_paind10    ] {ai_pain(1);};
	QCPP_STATE(157.0f, G->zombie_paind10);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(365469, 1, qct::ai_pain);
}

// orig_mon_zombie.qc:405
void zombie_paind10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paind10, 2);
	// void() zombie_paind10    =[    $paind10,    zombie_paind11    ] {};
	QCPP_STATE(158.0f, G->zombie_paind11);
}

// orig_mon_zombie.qc:406
void zombie_paind11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paind11, 2);
	// void() zombie_paind11    =[    $paind11,    zombie_paind12    ] {};
	QCPP_STATE(159.0f, G->zombie_paind12);
}

// orig_mon_zombie.qc:407
void zombie_paind12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paind12, 2);
	// void() zombie_paind12    =[    $paind12,    zombie_paind13    ] {};
	QCPP_STATE(160.0f, G->zombie_paind13);
}

// orig_mon_zombie.qc:408
void zombie_paind13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paind13, 2);
	// void() zombie_paind13    =[    $paind13,    zombie_run1    ] {};
	QCPP_STATE(161.0f, G->zombie_run1);
}

// orig_mon_zombie.qc:410
void mg3_zombie_hang1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mg3_zombie_hang1, 2);
	// void() mg3_zombie_hang1 =[    $paine1,    mg3_zombie_hang1 ] {}; // (Dawn of the Machine's hanging zombie: vr_mg3_bn.qc)
	QCPP_STATE(162.0f, G->mg3_zombie_hang1);
}

// orig_mon_zombie.qc:414
void zombie_lie ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_lie, 4);
	const Ent self = game::self ();
	// setsize(self, '-16 -16 -24', '16 16 -16');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, -16.0f));
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// };
}

// orig_mon_zombie.qc:418
void zombie_paine1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine1, 7);
	const Ent self = game::self ();
	// void() zombie_paine1    =[    $paine1,    zombie_paine2    ]
	QCPP_STATE(162.0f, G->zombie_paine2);
	// sound(self, CHAN_VOICE, "zombie/z_pain.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55620, "zombie/z_pain.wav"), 1.0f, G->TRUE_);
	// self.health = 60;
	self.set (&qfields::health, 60.0f);
	// };
}

// orig_mon_zombie.qc:423
void zombie_paine2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine2, 3);
	// void() zombie_paine2    =[    $paine2,    zombie_paine3    ] {ai_pain(8);};
	QCPP_STATE(163.0f, G->zombie_paine3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(365500, 1, qct::ai_pain);
}

// orig_mon_zombie.qc:424
void zombie_paine3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine3, 3);
	// void() zombie_paine3    =[    $paine3,    zombie_paine4    ] {ai_pain(5);};
	QCPP_STATE(164.0f, G->zombie_paine4);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(365504, 1, qct::ai_pain);
}

// orig_mon_zombie.qc:425
void zombie_paine4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine4, 3);
	// void() zombie_paine4    =[    $paine4,    zombie_paine5    ] {ai_pain(3);};
	QCPP_STATE(165.0f, G->zombie_paine5);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(365508, 1, qct::ai_pain);
}

// orig_mon_zombie.qc:426
void zombie_paine5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine5, 3);
	// void() zombie_paine5    =[    $paine5,    zombie_paine6    ] {ai_pain(1);};
	QCPP_STATE(166.0f, G->zombie_paine6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(365512, 1, qct::ai_pain);
}

// orig_mon_zombie.qc:427
void zombie_paine6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine6, 3);
	// void() zombie_paine6    =[    $paine6,    zombie_paine7    ] {ai_pain(2);};
	QCPP_STATE(167.0f, G->zombie_paine7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(365516, 1, qct::ai_pain);
}

// orig_mon_zombie.qc:428
void zombie_paine7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine7, 3);
	// void() zombie_paine7    =[    $paine7,    zombie_paine8    ] {ai_pain(1);};
	QCPP_STATE(168.0f, G->zombie_paine8);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(365520, 1, qct::ai_pain);
}

// orig_mon_zombie.qc:429
void zombie_paine8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine8, 3);
	// void() zombie_paine8    =[    $paine8,    zombie_paine9    ] {ai_pain(1);};
	QCPP_STATE(169.0f, G->zombie_paine9);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(365524, 1, qct::ai_pain);
}

// orig_mon_zombie.qc:430
void zombie_paine9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine9, 3);
	// void() zombie_paine9    =[    $paine9,    zombie_paine10    ] {ai_pain(2);};
	QCPP_STATE(170.0f, G->zombie_paine10);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(365528, 1, qct::ai_pain);
}

// orig_mon_zombie.qc:431
void zombie_paine10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine10, 7);
	const Ent self = game::self ();
	// void() zombie_paine10    =[    $paine10,    zombie_paine11    ]
	QCPP_STATE(171.0f, G->zombie_paine11);
	// sound(self, CHAN_BODY, "zombie/z_fall.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(55622, "zombie/z_fall.wav"), 1.0f, G->TRUE_);
	// zombie_lie(); // QVR: lying in reach of shots (stock: not solid, only an explosion's blast could reach it)
	qc::zombie_lie();
	// self.wad = ZOMBIE_ONGROUND;
	self.set (&qfields::wad, game::Str (G->ZOMBIE_ONGROUND_));
	// };
}

// orig_mon_zombie.qc:439
void zombie_paine11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine11, 2);
	const Ent self = game::self ();
	// void() zombie_paine11    =[    $paine11,    zombie_paine12    ]
	QCPP_STATE(172.0f, G->zombie_paine12);
	// droptofloor();
	QBUILTIN(qb::droptofloor);
	// self.nextthink = self.nextthink + 5;
	self.set (&qfields::nextthink, self->nextthink + 5.0f);
	// self.health = 60;
	self.set (&qfields::health, 60.0f);
	// };
}

// orig_mon_zombie.qc:445
void zombie_paine12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine12, 2);
	const Ent self = game::self ();
	int t0;
	// void() zombie_paine12    =[    $paine12,    zombie_paine13    ]
	QCPP_STATE(173.0f, G->zombie_paine13);
	// droptofloor();
	QBUILTIN(qb::droptofloor);
	// self.health = 60;
	self.set (&qfields::health, 60.0f);
	// sound(self, CHAN_VOICE, "zombie/z_idle.wav", 1, ATTN_IDLE);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(53636, "zombie/z_idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	// setsize(self, VEC_HULL_MIN, VEC_HULL_MAX);
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if(!walkmove(0, 0))
	t0 = QI(QBUILTINF(qb::walkmove, 0.0f, 0.0f));
	if (!t0)
	{
		// self.think = zombie_paine11;
		self.set (&qfields::think, G->zombie_paine11);
		// zombie_lie(); // QVR: (stock: not solid; it could lie there for good, untouchable)
		qc::zombie_lie();
		// return;
		return;
	}
	// self.wad = "";
	self.set (&qfields::wad, game::Str (QSTR(53425, "")));
	// };
}

// orig_mon_zombie.qc:463
void zombie_paine13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine13, 2);
	// void() zombie_paine13    =[    $paine13,    zombie_paine14    ] {};
	QCPP_STATE(174.0f, G->zombie_paine14);
}

// orig_mon_zombie.qc:464
void zombie_paine14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine14, 2);
	// void() zombie_paine14    =[    $paine14,    zombie_paine15    ] {};
	QCPP_STATE(175.0f, G->zombie_paine15);
}

// orig_mon_zombie.qc:465
void zombie_paine15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine15, 2);
	// void() zombie_paine15    =[    $paine15,    zombie_paine16    ] {};
	QCPP_STATE(176.0f, G->zombie_paine16);
}

// orig_mon_zombie.qc:466
void zombie_paine16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine16, 2);
	// void() zombie_paine16    =[    $paine16,    zombie_paine17    ] {};
	QCPP_STATE(177.0f, G->zombie_paine17);
}

// orig_mon_zombie.qc:467
void zombie_paine17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine17, 2);
	// void() zombie_paine17    =[    $paine17,    zombie_paine18    ] {};
	QCPP_STATE(178.0f, G->zombie_paine18);
}

// orig_mon_zombie.qc:468
void zombie_paine18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine18, 2);
	// void() zombie_paine18    =[    $paine18,    zombie_paine19    ] {};
	QCPP_STATE(179.0f, G->zombie_paine19);
}

// orig_mon_zombie.qc:469
void zombie_paine19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine19, 2);
	// void() zombie_paine19    =[    $paine19,    zombie_paine20    ] {};
	QCPP_STATE(180.0f, G->zombie_paine20);
}

// orig_mon_zombie.qc:470
void zombie_paine20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine20, 2);
	// void() zombie_paine20    =[    $paine20,    zombie_paine21    ] {};
	QCPP_STATE(181.0f, G->zombie_paine21);
}

// orig_mon_zombie.qc:471
void zombie_paine21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine21, 2);
	// void() zombie_paine21    =[    $paine21,    zombie_paine22    ] {};
	QCPP_STATE(182.0f, G->zombie_paine22);
}

// orig_mon_zombie.qc:472
void zombie_paine22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine22, 2);
	// void() zombie_paine22    =[    $paine22,    zombie_paine23    ] {};
	QCPP_STATE(183.0f, G->zombie_paine23);
}

// orig_mon_zombie.qc:473
void zombie_paine23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine23, 2);
	// void() zombie_paine23    =[    $paine23,    zombie_paine24    ] {};
	QCPP_STATE(184.0f, G->zombie_paine24);
}

// orig_mon_zombie.qc:474
void zombie_paine24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine24, 2);
	// void() zombie_paine24    =[    $paine24,    zombie_paine25    ] {};
	QCPP_STATE(185.0f, G->zombie_paine25);
}

// orig_mon_zombie.qc:475
void zombie_paine25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine25, 3);
	// void() zombie_paine25    =[    $paine25,    zombie_paine26    ] {ai_painforward(5);};
	QCPP_STATE(186.0f, G->zombie_paine26);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(365604, 1, qct::ai_painforward);
}

// orig_mon_zombie.qc:476
void zombie_paine26 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine26, 3);
	// void() zombie_paine26    =[    $paine26,    zombie_paine27    ] {ai_painforward(3);};
	QCPP_STATE(187.0f, G->zombie_paine27);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(365608, 1, qct::ai_painforward);
}

// orig_mon_zombie.qc:477
void zombie_paine27 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine27, 3);
	// void() zombie_paine27    =[    $paine27,    zombie_paine28    ] {ai_painforward(1);};
	QCPP_STATE(188.0f, G->zombie_paine28);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(365612, 1, qct::ai_painforward);
}

// orig_mon_zombie.qc:478
void zombie_paine28 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine28, 3);
	// void() zombie_paine28    =[    $paine28,    zombie_paine29    ] {ai_pain(1);};
	QCPP_STATE(189.0f, G->zombie_paine29);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(365616, 1, qct::ai_pain);
}

// orig_mon_zombie.qc:479
void zombie_paine29 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine29, 2);
	// void() zombie_paine29    =[    $paine29,    zombie_paine30    ] {};
	QCPP_STATE(190.0f, G->zombie_paine30);
}

// orig_mon_zombie.qc:480
void zombie_paine30 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_paine30, 2);
	// void() zombie_paine30    =[    $paine30,    zombie_run1        ] {};
	QCPP_STATE(191.0f, G->zombie_run1);
}

// orig_mon_zombie.qc:483
void zombie_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_die, 6);
	const Ent self = game::self ();
	// sound(self, CHAN_VOICE, "zombie/z_gib.wav", 1, ATTN_NORM);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55619, "zombie/z_gib.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(365627, 5, qct::sound);
	// ThrowHead ("progs/h_zombie.mdl", self.health);
	F(OFS_PARM1) = self->health;
	I(OFS_PARM0) = QSTR(53720, "progs/h_zombie.mdl");
	QCPP_CALL(365630, 2, qct::ThrowHead);
	// ThrowGib("progs/gib1.mdl", self.health);
	F(OFS_PARM1) = self->health;
	I(OFS_PARM0) = QSTR(53702, "progs/gib1.mdl");
	QCPP_CALL(365633, 2, qct::ThrowGib);
	// ThrowGib("progs/gib2.mdl", self.health);
	F(OFS_PARM1) = self->health;
	I(OFS_PARM0) = QSTR(53703, "progs/gib2.mdl");
	QCPP_CALL(365636, 2, qct::ThrowGib);
	// ThrowGib("progs/gib3.mdl", self.health);
	F(OFS_PARM1) = self->health;
	I(OFS_PARM0) = QSTR(53704, "progs/gib3.mdl");
	QCPP_CALL(365639, 2, qct::ThrowGib);
	// };
}

// orig_mon_zombie.qc:514
void zombie_fall (int attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_fall, 5);
	const Ent self = game::self ();
	int t0;
	// self.inpain = 2;
	self.set (&qfields::inpain, 2.0f);
	// if(VR_Knockdown_ZombieFall(self, attacker))
	t0 = QI(qc::VR_Knockdown_ZombieFall(G->self.ofs (), attacker) != 0.0f);
	if (t0)
	{
		// sound(self, CHAN_VOICE, "zombie/z_pain.wav", 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55620, "zombie/z_pain.wav"), 1.0f, G->TRUE_);
		// return;
		return;
	}
	// zombie_paine1();
	qc::zombie_paine1();
	// };
}

// orig_mon_zombie.qc:525
void zombie_pain (int attacker, float take)
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_pain, 4);
	const Ent self = game::self ();
	float r;
	if (qc::VR_Cruc_OnWall(self.ofs()))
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
		qc::zombie_fall(attacker);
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
		qc::zombie_fall(attacker);
		// return;
		return;
	}
	// self.inpain = 1;
	self.set (&qfields::inpain, 1.0f);
	// r = random();
	r = qbi::random();
	// if(r < 0.25)
	if (r < 0.25f)
	{
		// zombie_paina1();
		qc::zombie_paina1();
		// };
		return;
	}
	// else if(r <  0.5)
	if (r < 0.5f)
	{
		// zombie_painb1();
		qc::zombie_painb1();
		// };
		return;
	}
	// else if(r <  0.75)
	if (r < 0.75f)
	{
		// zombie_painc1();
		qc::zombie_painc1();
		// };
		return;
	}
	// zombie_paind1();
	qc::zombie_paind1();
	// };
}

// orig_mon_zombie.qc:588
float VR_Zombie_SawDown (int z)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Zombie_SawDown, 3);
	int t1 = I(86279); // (read before written on a path: the VM's slot)
	int t0;
	// return z.classname == "monster_zombie" && z.th_pain == zombie_pain && z.inpain == 2 && z.health > 0;
	t0 = QI(QCPP_SEQ(E(z)->classname, QSTR(53635, "monster_zombie")));
	if (t0)
	{
		t1 = QI(E(z)->th_pain == G->zombie_pain);
	}
	t0 = QI(QF(t0) && QF(t1));
	if (t0)
	{
		t1 = QI(E(z)->inpain == 2.0f);
	}
	t0 = QI(QF(t0) && QF(t1));
	if (t0)
	{
		t1 = QI(E(z)->health > 0.0f);
	}
	return QF(t0) && QF(t1);
}

// orig_mon_zombie.qc:595
float VR_Zombie_SawHurt (int z, float hurt)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Zombie_SawHurt, 3);
	float need, ternary, scale;
	int t1 = I(86279); // (read before written on a path: the VM's slot)
	int ternary_77503, t0;
	// if(z.classname != "monster_zombie" || z.th_pain != zombie_pain || z.health <= 0 || hurt <= 0)
	t0 = QI(QCPP_SNE(E(z)->classname, QSTR(53635, "monster_zombie")));
	if (!t0)
	{
		t1 = QI(E(z)->th_pain != G->zombie_pain);
	}
	t0 = QI(QF(t0) || QF(t1));
	if (!t0)
	{
		t1 = QI(E(z)->health <= 0.0f);
	}
	t0 = QI(QF(t0) || QF(t1));
	if (QF(t0) || (hurt <= 0.0f))
	{
		// return hurt;
		return hurt;
	}
	// if(time > z.vr_saw_zombie_last + VR_SAW_ZOMBIE_GAP)
	if (G->time > (E(z)->vr_saw_zombie_last + G->VR_BLADE_FROM_CLUB_))
	{
		// z.vr_saw_zombie_sum = 0;
		Ent (z).set (&qfields::vr_saw_zombie_sum, 0.0f);
	}
	// z.vr_saw_zombie_last = time;
	Ent (z).set (&qfields::vr_saw_zombie_last, G->time);
	// z.vr_saw_zombie_sum = z.vr_saw_zombie_sum + hurt;
	Ent (z).set (&qfields::vr_saw_zombie_sum, E(z)->vr_saw_zombie_sum + hurt);
	// float need = z.inpain == 2 ? VR_SAW_ZOMBIE_GIB : VR_SAW_ZOMBIE_DOWN;
	if (E(z)->inpain == 2.0f)
	{
		ternary = G->VR_MELEE_TIPJUMP_;
	}
	else
	{
		ternary = G->IID_ROCKETS_;
	}
	need = ternary;
	// if(cvar_hget(cvarh_vr_debug_chainsaw))
	t0 = QI(qbi::cvar_hget(G->cvarh_vr_debug_chainsaw) != 0.0f);
	if (t0)
	{
		// z.inpain == 2 ? "down: gibbed" : "knocked down"));
		if (E(z)->inpain == 2.0f)
		{
			ternary_77503 = QSTR(62088, "down: gibbed");
		}
		else
		{
			ternary_77503 = QSTR(58549, "knocked down");
		}
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(62087, "chainsaw: zombie cut %g of %g (%s)\n"), E(z)->vr_saw_zombie_sum, need, ternary_77503));
	}
	// if(z.vr_saw_zombie_sum < need)
	if (E(z)->vr_saw_zombie_sum < need)
	{
		// return hurt;
		return hurt;
	}
	// z.vr_saw_zombie_sum = 0;
	Ent (z).set (&qfields::vr_saw_zombie_sum, 0.0f);
	// float scale = max(0.01, cvar_hget(cvarh_vr_damage_to_enemies));
	scale = qbi::max_(0.00999999978f, qbi::cvar_hget(G->cvarh_vr_damage_to_enemies));
	// return max(hurt, ceil(need / scale));
	F(OFS_RETURN) = qbi::ceil(need / scale);
	return qbi::max_(hurt, F(OFS_RETURN));
}

// orig_mon_zombie.qc:622
void zombie_sleep ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_sleep, 2);
	// void() zombie_sleep =[ $paine11, zombie_sleep ] { ai_stand(); };
	QCPP_STATE(172.0f, G->zombie_sleep);
	QCPP_CALL(365790, 0, qct::ai_stand);
}

// orig_mon_zombie.qc:625
void zombie_wake ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_wake, 11);
	const Ent self = game::self ();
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
	qc::zombie_paine12();
	// };
}

// orig_mon_zombie.qc:639
void zombie_escape1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape1, 5);
	const Ent self = game::self ();
	// void() zombie_escape1=[ $cruc_1, zombie_escape2 ] {self.nextthink=time+0.20;};
	QCPP_STATE(192.0f, G->zombie_escape2);
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// orig_mon_zombie.qc:640
void zombie_escape2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape2, 5);
	const Ent self = game::self ();
	// void() zombie_escape2=[ $cruc_2, zombie_escape3 ] {self.nextthink=time+0.20;};
	QCPP_STATE(193.0f, G->zombie_escape3);
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// orig_mon_zombie.qc:641
void zombie_escape3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape3, 5);
	const Ent self = game::self ();
	// void() zombie_escape3=[ $cruc_3, zombie_escape4 ] {self.nextthink=time+0.20;};
	QCPP_STATE(194.0f, G->zombie_escape4);
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// orig_mon_zombie.qc:642
void zombie_escape4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape4, 5);
	const Ent self = game::self ();
	// void() zombie_escape4=[ $cruc_4, zombie_escape5 ] {self.nextthink=time+0.20;};
	QCPP_STATE(195.0f, G->zombie_escape5);
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

// orig_mon_zombie.qc:643
void zombie_escape5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape5, 5);
	const Ent self = game::self ();
	// void() zombie_escape5=[ $cruc_5, zombie_escape6 ] {self.nextthink=time+0.15;};
	QCPP_STATE(196.0f, G->zombie_escape6);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// orig_mon_zombie.qc:644
void zombie_escape6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape6, 5);
	const Ent self = game::self ();
	// void() zombie_escape6=[ $cruc_6, zombie_escape7 ] {self.nextthink=time+0.15;};
	QCPP_STATE(197.0f, G->zombie_escape7);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// orig_mon_zombie.qc:645
void zombie_escape7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape7, 5);
	const Ent self = game::self ();
	// void() zombie_escape7=[ $cruc_7, zombie_escape8 ] {self.nextthink=time+0.15;};
	QCPP_STATE(198.0f, G->zombie_escape8);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// orig_mon_zombie.qc:646
void zombie_escape8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape8, 5);
	const Ent self = game::self ();
	// void() zombie_escape8=[ $cruc_8, zombie_escape9 ] {self.nextthink=time+0.15;};
	QCPP_STATE(199.0f, G->zombie_escape9);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// orig_mon_zombie.qc:647
void zombie_escape9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape9, 5);
	const Ent self = game::self ();
	// void() zombie_escape9=[ $cruc_9, zombie_escape10 ] {self.nextthink=time+0.15;};
	QCPP_STATE(200.0f, G->zombie_escape10);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// orig_mon_zombie.qc:648
void zombie_escape10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape10, 5);
	const Ent self = game::self ();
	// void() zombie_escape10=[$cruc_10, zombie_escape11] {self.nextthink=time+0.15;};
	QCPP_STATE(201.0f, G->zombie_escape11);
	self.set (&qfields::nextthink, G->time + 0.150000006f);
}

// orig_mon_zombie.qc:649
void zombie_escape11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape11, 5);
	const Ent self = game::self ();
	// void() zombie_escape11=[$cruc_11, zombie_escape12] {self.nextthink=time+0.10;};
	QCPP_STATE(202.0f, G->zombie_escape12);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// orig_mon_zombie.qc:650
void zombie_escape12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape12, 5);
	const Ent self = game::self ();
	// void() zombie_escape12=[$cruc_12, zombie_escape13] {self.nextthink=time+0.10;};
	QCPP_STATE(203.0f, G->zombie_escape13);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// orig_mon_zombie.qc:651
void zombie_escape13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape13, 5);
	const Ent self = game::self ();
	// void() zombie_escape13=[$cruc_13, zombie_escape14] {self.nextthink=time+0.10;};
	QCPP_STATE(204.0f, G->zombie_escape14);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// orig_mon_zombie.qc:652
void zombie_escape14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape14, 3);
	const Ent self = game::self ();
	// void() zombie_escape14=[$cruc_14, zombie_escape15]
	QCPP_STATE(205.0f, G->zombie_escape15);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// setorigin(self, self.origin + v_forward * 8);
	QBUILTIN(qb::setorigin, G->self, self->origin + (G->v_forward * 8.0f));
	// self.nextthink=time+0.15;
	self.set (&qfields::nextthink, G->time + 0.150000006f);
	// };
}

// orig_mon_zombie.qc:658
void zombie_escape15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape15, 3);
	const Ent self = game::self ();
	// void() zombie_escape15=[ $cruc_15, zombie_escape16]
	QCPP_STATE(206.0f, G->zombie_escape16);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// setorigin(self, self.origin + v_forward * 8);
	QBUILTIN(qb::setorigin, G->self, self->origin + (G->v_forward * 8.0f));
	// self.nextthink=time+0.15;
	self.set (&qfields::nextthink, G->time + 0.150000006f);
	// };
}

// orig_mon_zombie.qc:664
void zombie_escape16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape16, 25);
	const Ent self = game::self ();
	// void() zombie_escape16 = [ $cruc_16, zombie_run1 ]
	QCPP_STATE(207.0f, G->zombie_run1);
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
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(53636, "zombie/z_idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	// droptofloor();
	QBUILTIN(qb::droptofloor);
	// };
}

// orig_mon_zombie.qc:681
void zombie_escape ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_escape, 2);
	const Ent self = game::self ();
	// if(!self.pain_finished)
	if (!QI(self->pain_finished))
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
void zombie_lay12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_lay12, 4);
	const Ent self = game::self ();
	// void() zombie_lay12   =[ $paine12,   zombie_paine13 ]
	QCPP_STATE(173.0f, G->zombie_paine13);
	// {self.th_pain = zombie_pain;};
	self.set (&qfields::th_pain, G->zombie_pain);
}

// orig_mon_zombie.qc:695
void zombie_lay12_pain (int, float)
{
	const FnFrame frame (fnum::zombie_lay12_pain, 1);
	// zombie_lay12();
	qc::zombie_lay12();
	// }
}

// orig_mon_zombie.qc:699
void zombie_lay ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::zombie_lay, 12);
	const Ent self = game::self ();
	int t0;
	// void() zombie_lay   =[ $paine11,   zombie_lay ]
	QCPP_STATE(172.0f, G->zombie_lay);
	// self.th_stand = zombie_stand1;
	self.set (&qfields::th_stand, G->zombie_stand1);
	// self.th_pain = zombie_lay12_pain;
	self.set (&qfields::th_pain, G->zombie_lay12_pain);
	// self.nextthink = self.nextthink + 0.1;
	self.set (&qfields::nextthink, self->nextthink + 0.100000001f);
	// self.health = 60;
	self.set (&qfields::health, 60.0f);
	// if(FindTarget ())
	t0 = QI(qc::FindTarget() != 0.0f);
	if (t0)
	{
		// zombie_lay12();
		qc::zombie_lay12();
		// return;
		return;
	}
	// };
}

// orig_mon_zombie.qc:718
void monster_zombie_precache ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_zombie_precache, 2);
	// precache_model("progs/zombie.mdl");
	I(OFS_PARM0) = QSTR(55615, "progs/zombie.mdl");
	QCPP_BUILTIN(365958, 1, 19); // precache_model
	// precache_model("progs/h_zombie.mdl");
	I(OFS_PARM0) = QSTR(53720, "progs/h_zombie.mdl");
	QCPP_BUILTIN(365960, 1, 19); // precache_model
	// precache_model("progs/zom_gib.mdl");
	I(OFS_PARM0) = QSTR(55616, "progs/zom_gib.mdl");
	QCPP_BUILTIN(365962, 1, 19); // precache_model
	// precache_sound("zombie/z_idle.wav");
	I(OFS_PARM0) = QSTR(53636, "zombie/z_idle.wav");
	QCPP_BUILTIN(365964, 1, 18); // precache_sound
	// precache_sound("zombie/z_idle1.wav");
	I(OFS_PARM0) = QSTR(55617, "zombie/z_idle1.wav");
	QCPP_BUILTIN(365966, 1, 18); // precache_sound
	// precache_sound("zombie/z_shot1.wav");
	I(OFS_PARM0) = QSTR(55618, "zombie/z_shot1.wav");
	QCPP_BUILTIN(365968, 1, 18); // precache_sound
	// precache_sound("zombie/z_gib.wav");
	I(OFS_PARM0) = QSTR(55619, "zombie/z_gib.wav");
	QCPP_BUILTIN(365970, 1, 18); // precache_sound
	// precache_sound("zombie/z_pain.wav");
	I(OFS_PARM0) = QSTR(55620, "zombie/z_pain.wav");
	QCPP_BUILTIN(365972, 1, 18); // precache_sound
	// precache_sound("zombie/z_pain1.wav");
	I(OFS_PARM0) = QSTR(55621, "zombie/z_pain1.wav");
	QCPP_BUILTIN(365974, 1, 18); // precache_sound
	// precache_sound("zombie/z_fall.wav");
	I(OFS_PARM0) = QSTR(55622, "zombie/z_fall.wav");
	QCPP_BUILTIN(365976, 1, 18); // precache_sound
	// precache_sound("zombie/z_miss.wav");
	I(OFS_PARM0) = QSTR(55197, "zombie/z_miss.wav");
	QCPP_BUILTIN(365978, 1, 18); // precache_sound
	// precache_sound("zombie/z_hit.wav");
	I(OFS_PARM0) = QSTR(55623, "zombie/z_hit.wav");
	QCPP_BUILTIN(365980, 1, 18); // precache_sound
	// precache_sound("zombie/idle_w2.wav");
	I(OFS_PARM0) = QSTR(55624, "zombie/idle_w2.wav");
	QCPP_BUILTIN(365982, 1, 18); // precache_sound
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
	const FnFrame frame (fnum::monster_zombie, 1);
	float t1 = F(86279); // (read before written on a path: the VM's slot)
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// VR_Knockdown_SetupOwn(cvarh_vr_knockdown_chance_zombie, $paine12, zombie_paine13); // VR: knocked down (vr_knockdown.qc): lying: paine13 on rises
	qc::VR_Knockdown_SetupOwn(G->cvarh_vr_knockdown_chance_zombie, 173.0f, G->zombie_paine13.num ());
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// monster_zombie_precache();
	qc::monster_zombie_precache();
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
	t0 = qc::MG3_Campaign();
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->VR_HANDGUARD_MAIN_);
	}
	if (t0 && t1)
	{
		// self.th_missile = SUB_Null; // QVR: Dawn of the Machine's spawnflag 128: it throws flesh only up close
		game::self ().set (&qfields::th_missile, G->SUB_Null);
		// self.th_melee = zombie_missile;
		game::self ().set (&qfields::th_melee, G->zombie_missile);
	}
	// monster_add_to_counter();
	qc::monster_add_to_counter();
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)))
	t0 = !qc::VR_OtherFlags();
	if (QI(t0))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_);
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
	QBUILTIN(qb::setmodel, G->self, QSTR(55615, "progs/zombie.mdl"));
	// setsize(self, '-12 -12 -24', '12 12 24');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-12.0f, -12.0f, -24.0f), glm::vec3(12.0f, 12.0f, 24.0f));
	// if(self.spawnflags & SPAWN_CRUCIFIED)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.movetype = MOVETYPE_NONE;
		game::self ().set (&qfields::movetype, 0.0f);
		// zombie_cruc1();
		qc::zombie_cruc1();
		qc::VR_Cruc_Setup(); // QVR: it can be torn off its wall (vr_crucified.cpp)
		// else if(MG3_Campaign() && (self.spawnflags & MG3_ZOMBIE_HANGING))
	}
	else
	{
		t0 = qc::MG3_Campaign();
		t1 = t0 != 0.0f;
		if (QI(t1))
		{
			t1 = (float)((int)E(G->self)->spawnflags & (int)G->IT_LASER_CANNON_);
		}
		if (t0 && t1)
		{
			// self.movetype = MOVETYPE_NONE; // QVR: Dawn of the Machine's hanging zombie: still, in its pain frame
			game::self ().set (&qfields::movetype, 0.0f);
			// setsize(self, '-16 -16 -24', '16 16 40');
			QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 40.0f));
			// mg3_zombie_hang1();
			qc::mg3_zombie_hang1();
			// else if(!VR_OtherFlags() && (self.spawnflags & SPAWN_LYING))
		}
		else
		{
			t0 = !qc::VR_OtherFlags();
			if (QI(t0))
			{
				t1 = (float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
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
				I(OFS_RETURN) = qc::asPainFn(G->zombie_wake.num ());
				game::self ().set (&qfields::th_pain, game::Fn (I(OFS_RETURN)));
				// self.th_missile = zombie_wake;
				game::self ().set (&qfields::th_missile, G->zombie_wake);
				// setsize(self, '-16 -16 -24', '16 16 -16');
				QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, -16.0f));
				// if(!VR_OtherFlags() && (self.spawnflags & SPAWN_AMBUSH))
				t0 = !qc::VR_OtherFlags();
				if (QI(t0))
				{
					t1 = (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				}
				if (t0 && t1)
				{
					// self.spawnflags = SPAWN_LYING;
					game::self ().set (&qfields::spawnflags, G->VR_ATT_DAGGER_);
				}
				// walkmonster_start();
				qc::walkmonster_start();
				// else if(!VR_OtherFlags() && (self.spawnflags & SPAWN_SNEAKY))
			}
			else
			{
				t0 = !qc::VR_OtherFlags();
				if (QI(t0))
				{
					t1 = (float)((int)E(G->self)->spawnflags & (int)G->FL_CLIENT_);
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
					I(OFS_RETURN) = qc::asPainFn(G->zombie_escape.num ());
					game::self ().set (&qfields::th_pain, game::Fn (I(OFS_RETURN)));
					// self.th_missile = zombie_escape;
					game::self ().set (&qfields::th_missile, G->zombie_escape);
					// if(!self.delay)
					if (!QI(E(G->self)->delay))
					{
						// self.delay = 3;
						game::self ().set (&qfields::delay, 3.0f);
					}
					// self.ideal_yaw = self.angles * '0 1 0';
					QSETF(G->self, fld::ideal_yaw, 366148, qdot(E(G->self)->angles, glm::vec3(0.0f, 1.0f, 0.0f)));
					// if(!self.yaw_speed)
					if (!QI(E(G->self)->yaw_speed))
					{
						// self.yaw_speed = 20;
						game::self ().set (&qfields::yaw_speed, 20.0f);
					}
					// self.view_ofs = '0 0 25';
					game::self ().set (&qfields::view_ofs, glm::vec3(0.0f, 0.0f, 25.0f));
					// self.flags = self.flags | FL_MONSTER;
					game::self ().set (&qfields::flags, (float)((int)E(G->self)->flags | (int)G->FL_MONSTER_));
					// self.th_stand ();
					QCALLD(E(G->self)->th_stand);
					// self.nextthink = self.nextthink + random()*0.5;
					t0 = E(G->self)->nextthink;
					t1 = qbi::random() * 0.5f;
					t0 = t0 + t1;
					t1 = QF(QCPP_ADDRESS(G->self, fld::nextthink, 366166));
					QCPP_STOREP(QI(t1), QI(t0));
					// total_monsters = total_monsters + 1;
					G->total_monsters = G->total_monsters + 1.0f;
					// else
					// if(!VR_OtherFlags() && (self.spawnflags & SPAWN_AMBUSH))
				}
				else
				{
					if (!qc::VR_OtherFlags() && (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))
					{
						// self.spawnflags = SPAWN_LYING;
						game::self ().set (&qfields::spawnflags, G->VR_ATT_DAGGER_);
					}
					// walkmonster_start();
					qc::walkmonster_start();
					// if(!VR_OtherFlags() && (self.spawnflags & SPAWN_LYINGDOWN))
				}
			}
		}
	}
	if (!qc::VR_OtherFlags() && (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_))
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
	float *const qg = qcvm->globals;
	qc::zombie_stand1 ();
	QCPP_DONEG();
}
void zombie_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_stand2 ();
	QCPP_DONEG();
}
void zombie_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_stand3 ();
	QCPP_DONEG();
}
void zombie_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_stand4 ();
	QCPP_DONEG();
}
void zombie_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_stand5 ();
	QCPP_DONEG();
}
void zombie_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_stand6 ();
	QCPP_DONEG();
}
void zombie_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_stand7 ();
	QCPP_DONEG();
}
void zombie_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_stand8 ();
	QCPP_DONEG();
}
void zombie_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_stand9 ();
	QCPP_DONEG();
}
void zombie_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_stand10 ();
	QCPP_DONEG();
}
void zombie_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_stand11 ();
	QCPP_DONEG();
}
void zombie_stand12 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_stand12 ();
	QCPP_DONEG();
}
void zombie_stand13 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_stand13 ();
	QCPP_DONEG();
}
void zombie_stand14 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_stand14 ();
	QCPP_DONEG();
}
void zombie_stand15 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_stand15 ();
	QCPP_DONEG();
}
void zombie_lurk ()
{
	float *const qg = qcvm->globals;
	qc::zombie_lurk ();
	QCPP_DONEG();
}
void zombie_cruc1 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_cruc1 ();
	QCPP_DONEG();
}
void zombie_cruc2 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_cruc2 ();
	QCPP_DONEG();
}
void zombie_cruc3 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_cruc3 ();
	QCPP_DONEG();
}
void zombie_cruc4 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_cruc4 ();
	QCPP_DONEG();
}
void zombie_cruc5 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_cruc5 ();
	QCPP_DONEG();
}
void zombie_cruc6 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_cruc6 ();
	QCPP_DONEG();
}
void zombie_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_walk1 ();
	QCPP_DONEG();
}
void zombie_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_walk2 ();
	QCPP_DONEG();
}
void zombie_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_walk3 ();
	QCPP_DONEG();
}
void zombie_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_walk4 ();
	QCPP_DONEG();
}
void zombie_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_walk5 ();
	QCPP_DONEG();
}
void zombie_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_walk6 ();
	QCPP_DONEG();
}
void zombie_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_walk7 ();
	QCPP_DONEG();
}
void zombie_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_walk8 ();
	QCPP_DONEG();
}
void zombie_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_walk9 ();
	QCPP_DONEG();
}
void zombie_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_walk10 ();
	QCPP_DONEG();
}
void zombie_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_walk11 ();
	QCPP_DONEG();
}
void zombie_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_walk12 ();
	QCPP_DONEG();
}
void zombie_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_walk13 ();
	QCPP_DONEG();
}
void zombie_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_walk14 ();
	QCPP_DONEG();
}
void zombie_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_walk15 ();
	QCPP_DONEG();
}
void zombie_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_walk16 ();
	QCPP_DONEG();
}
void zombie_walk17 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_walk17 ();
	QCPP_DONEG();
}
void zombie_walk18 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_walk18 ();
	QCPP_DONEG();
}
void zombie_walk19 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_walk19 ();
	QCPP_DONEG();
}
void zombie_run1 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_run1 ();
	QCPP_DONEG();
}
void zombie_run2 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_run2 ();
	QCPP_DONEG();
}
void zombie_run3 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_run3 ();
	QCPP_DONEG();
}
void zombie_run4 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_run4 ();
	QCPP_DONEG();
}
void zombie_run5 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_run5 ();
	QCPP_DONEG();
}
void zombie_run6 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_run6 ();
	QCPP_DONEG();
}
void zombie_run7 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_run7 ();
	QCPP_DONEG();
}
void zombie_run8 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_run8 ();
	QCPP_DONEG();
}
void zombie_run9 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_run9 ();
	QCPP_DONEG();
}
void zombie_run10 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_run10 ();
	QCPP_DONEG();
}
void zombie_run11 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_run11 ();
	QCPP_DONEG();
}
void zombie_run12 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_run12 ();
	QCPP_DONEG();
}
void zombie_run13 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_run13 ();
	QCPP_DONEG();
}
void zombie_run14 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_run14 ();
	QCPP_DONEG();
}
void zombie_run15 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_run15 ();
	QCPP_DONEG();
}
void zombie_run16 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_run16 ();
	QCPP_DONEG();
}
void zombie_run17 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_run17 ();
	QCPP_DONEG();
}
void zombie_run18 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_run18 ();
	QCPP_DONEG();
}
void ZombieGrenadeTouch ()
{
	float *const qg = qcvm->globals;
	qc::ZombieGrenadeTouch ();
	QCPP_DONEG();
}
void ZombieFireGrenade ()
{
	float *const qg = qcvm->globals;
	qc::ZombieFireGrenade (QV(OFS_PARM0));
	QCPP_DONEG();
}
void zombie_atta1 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_atta1 ();
	QCPP_DONEG();
}
void zombie_atta2 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_atta2 ();
	QCPP_DONEG();
}
void zombie_atta3 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_atta3 ();
	QCPP_DONEG();
}
void zombie_atta4 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_atta4 ();
	QCPP_DONEG();
}
void zombie_atta5 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_atta5 ();
	QCPP_DONEG();
}
void zombie_atta6 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_atta6 ();
	QCPP_DONEG();
}
void zombie_atta7 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_atta7 ();
	QCPP_DONEG();
}
void zombie_atta8 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_atta8 ();
	QCPP_DONEG();
}
void zombie_atta9 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_atta9 ();
	QCPP_DONEG();
}
void zombie_atta10 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_atta10 ();
	QCPP_DONEG();
}
void zombie_atta11 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_atta11 ();
	QCPP_DONEG();
}
void zombie_atta12 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_atta12 ();
	QCPP_DONEG();
}
void zombie_atta13 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_atta13 ();
	QCPP_DONEG();
}
void zombie_attb1 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_attb1 ();
	QCPP_DONEG();
}
void zombie_attb2 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_attb2 ();
	QCPP_DONEG();
}
void zombie_attb3 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_attb3 ();
	QCPP_DONEG();
}
void zombie_attb4 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_attb4 ();
	QCPP_DONEG();
}
void zombie_attb5 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_attb5 ();
	QCPP_DONEG();
}
void zombie_attb6 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_attb6 ();
	QCPP_DONEG();
}
void zombie_attb7 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_attb7 ();
	QCPP_DONEG();
}
void zombie_attb8 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_attb8 ();
	QCPP_DONEG();
}
void zombie_attb9 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_attb9 ();
	QCPP_DONEG();
}
void zombie_attb10 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_attb10 ();
	QCPP_DONEG();
}
void zombie_attb11 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_attb11 ();
	QCPP_DONEG();
}
void zombie_attb12 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_attb12 ();
	QCPP_DONEG();
}
void zombie_attb13 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_attb13 ();
	QCPP_DONEG();
}
void zombie_attb14 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_attb14 ();
	QCPP_DONEG();
}
void zombie_attc1 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_attc1 ();
	QCPP_DONEG();
}
void zombie_attc2 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_attc2 ();
	QCPP_DONEG();
}
void zombie_attc3 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_attc3 ();
	QCPP_DONEG();
}
void zombie_attc4 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_attc4 ();
	QCPP_DONEG();
}
void zombie_attc5 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_attc5 ();
	QCPP_DONEG();
}
void zombie_attc6 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_attc6 ();
	QCPP_DONEG();
}
void zombie_attc7 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_attc7 ();
	QCPP_DONEG();
}
void zombie_attc8 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_attc8 ();
	QCPP_DONEG();
}
void zombie_attc9 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_attc9 ();
	QCPP_DONEG();
}
void zombie_attc10 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_attc10 ();
	QCPP_DONEG();
}
void zombie_attc11 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_attc11 ();
	QCPP_DONEG();
}
void zombie_attc12 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_attc12 ();
	QCPP_DONEG();
}
void zombie_missile ()
{
	float *const qg = qcvm->globals;
	qc::zombie_missile ();
	QCPP_DONEG();
}
void zombie_paina1 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paina1 ();
	QCPP_DONEG();
}
void zombie_paina2 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paina2 ();
	QCPP_DONEG();
}
void zombie_paina3 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paina3 ();
	QCPP_DONEG();
}
void zombie_paina4 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paina4 ();
	QCPP_DONEG();
}
void zombie_paina5 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paina5 ();
	QCPP_DONEG();
}
void zombie_paina6 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paina6 ();
	QCPP_DONEG();
}
void zombie_paina7 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paina7 ();
	QCPP_DONEG();
}
void zombie_paina8 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paina8 ();
	QCPP_DONEG();
}
void zombie_paina9 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paina9 ();
	QCPP_DONEG();
}
void zombie_paina10 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paina10 ();
	QCPP_DONEG();
}
void zombie_paina11 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paina11 ();
	QCPP_DONEG();
}
void zombie_paina12 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paina12 ();
	QCPP_DONEG();
}
void zombie_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painb1 ();
	QCPP_DONEG();
}
void zombie_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painb2 ();
	QCPP_DONEG();
}
void zombie_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painb3 ();
	QCPP_DONEG();
}
void zombie_painb4 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painb4 ();
	QCPP_DONEG();
}
void zombie_painb5 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painb5 ();
	QCPP_DONEG();
}
void zombie_painb6 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painb6 ();
	QCPP_DONEG();
}
void zombie_painb7 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painb7 ();
	QCPP_DONEG();
}
void zombie_painb8 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painb8 ();
	QCPP_DONEG();
}
void zombie_painb9 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painb9 ();
	QCPP_DONEG();
}
void zombie_painb10 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painb10 ();
	QCPP_DONEG();
}
void zombie_painb11 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painb11 ();
	QCPP_DONEG();
}
void zombie_painb12 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painb12 ();
	QCPP_DONEG();
}
void zombie_painb13 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painb13 ();
	QCPP_DONEG();
}
void zombie_painb14 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painb14 ();
	QCPP_DONEG();
}
void zombie_painb15 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painb15 ();
	QCPP_DONEG();
}
void zombie_painb16 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painb16 ();
	QCPP_DONEG();
}
void zombie_painb17 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painb17 ();
	QCPP_DONEG();
}
void zombie_painb18 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painb18 ();
	QCPP_DONEG();
}
void zombie_painb19 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painb19 ();
	QCPP_DONEG();
}
void zombie_painb20 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painb20 ();
	QCPP_DONEG();
}
void zombie_painb21 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painb21 ();
	QCPP_DONEG();
}
void zombie_painb22 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painb22 ();
	QCPP_DONEG();
}
void zombie_painb23 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painb23 ();
	QCPP_DONEG();
}
void zombie_painb24 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painb24 ();
	QCPP_DONEG();
}
void zombie_painb25 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painb25 ();
	QCPP_DONEG();
}
void zombie_painb26 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painb26 ();
	QCPP_DONEG();
}
void zombie_painb27 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painb27 ();
	QCPP_DONEG();
}
void zombie_painb28 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painb28 ();
	QCPP_DONEG();
}
void zombie_painc1 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painc1 ();
	QCPP_DONEG();
}
void zombie_painc2 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painc2 ();
	QCPP_DONEG();
}
void zombie_painc3 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painc3 ();
	QCPP_DONEG();
}
void zombie_painc4 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painc4 ();
	QCPP_DONEG();
}
void zombie_painc5 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painc5 ();
	QCPP_DONEG();
}
void zombie_painc6 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painc6 ();
	QCPP_DONEG();
}
void zombie_painc7 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painc7 ();
	QCPP_DONEG();
}
void zombie_painc8 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painc8 ();
	QCPP_DONEG();
}
void zombie_painc9 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painc9 ();
	QCPP_DONEG();
}
void zombie_painc10 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painc10 ();
	QCPP_DONEG();
}
void zombie_painc11 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painc11 ();
	QCPP_DONEG();
}
void zombie_painc12 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painc12 ();
	QCPP_DONEG();
}
void zombie_painc13 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painc13 ();
	QCPP_DONEG();
}
void zombie_painc14 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painc14 ();
	QCPP_DONEG();
}
void zombie_painc15 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painc15 ();
	QCPP_DONEG();
}
void zombie_painc16 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painc16 ();
	QCPP_DONEG();
}
void zombie_painc17 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painc17 ();
	QCPP_DONEG();
}
void zombie_painc18 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_painc18 ();
	QCPP_DONEG();
}
void zombie_paind1 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paind1 ();
	QCPP_DONEG();
}
void zombie_paind2 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paind2 ();
	QCPP_DONEG();
}
void zombie_paind3 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paind3 ();
	QCPP_DONEG();
}
void zombie_paind4 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paind4 ();
	QCPP_DONEG();
}
void zombie_paind5 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paind5 ();
	QCPP_DONEG();
}
void zombie_paind6 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paind6 ();
	QCPP_DONEG();
}
void zombie_paind7 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paind7 ();
	QCPP_DONEG();
}
void zombie_paind8 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paind8 ();
	QCPP_DONEG();
}
void zombie_paind9 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paind9 ();
	QCPP_DONEG();
}
void zombie_paind10 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paind10 ();
	QCPP_DONEG();
}
void zombie_paind11 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paind11 ();
	QCPP_DONEG();
}
void zombie_paind12 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paind12 ();
	QCPP_DONEG();
}
void zombie_paind13 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paind13 ();
	QCPP_DONEG();
}
void mg3_zombie_hang1 ()
{
	float *const qg = qcvm->globals;
	qc::mg3_zombie_hang1 ();
	QCPP_DONEG();
}
void zombie_lie ()
{
	float *const qg = qcvm->globals;
	qc::zombie_lie ();
	QCPP_DONEG();
}
void zombie_paine1 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine1 ();
	QCPP_DONEG();
}
void zombie_paine2 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine2 ();
	QCPP_DONEG();
}
void zombie_paine3 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine3 ();
	QCPP_DONEG();
}
void zombie_paine4 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine4 ();
	QCPP_DONEG();
}
void zombie_paine5 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine5 ();
	QCPP_DONEG();
}
void zombie_paine6 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine6 ();
	QCPP_DONEG();
}
void zombie_paine7 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine7 ();
	QCPP_DONEG();
}
void zombie_paine8 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine8 ();
	QCPP_DONEG();
}
void zombie_paine9 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine9 ();
	QCPP_DONEG();
}
void zombie_paine10 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine10 ();
	QCPP_DONEG();
}
void zombie_paine11 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine11 ();
	QCPP_DONEG();
}
void zombie_paine12 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine12 ();
	QCPP_DONEG();
}
void zombie_paine13 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine13 ();
	QCPP_DONEG();
}
void zombie_paine14 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine14 ();
	QCPP_DONEG();
}
void zombie_paine15 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine15 ();
	QCPP_DONEG();
}
void zombie_paine16 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine16 ();
	QCPP_DONEG();
}
void zombie_paine17 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine17 ();
	QCPP_DONEG();
}
void zombie_paine18 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine18 ();
	QCPP_DONEG();
}
void zombie_paine19 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine19 ();
	QCPP_DONEG();
}
void zombie_paine20 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine20 ();
	QCPP_DONEG();
}
void zombie_paine21 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine21 ();
	QCPP_DONEG();
}
void zombie_paine22 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine22 ();
	QCPP_DONEG();
}
void zombie_paine23 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine23 ();
	QCPP_DONEG();
}
void zombie_paine24 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine24 ();
	QCPP_DONEG();
}
void zombie_paine25 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine25 ();
	QCPP_DONEG();
}
void zombie_paine26 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine26 ();
	QCPP_DONEG();
}
void zombie_paine27 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine27 ();
	QCPP_DONEG();
}
void zombie_paine28 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine28 ();
	QCPP_DONEG();
}
void zombie_paine29 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine29 ();
	QCPP_DONEG();
}
void zombie_paine30 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_paine30 ();
	QCPP_DONEG();
}
void zombie_die ()
{
	float *const qg = qcvm->globals;
	qc::zombie_die ();
	QCPP_DONEG();
}
void zombie_fall ()
{
	float *const qg = qcvm->globals;
	qc::zombie_fall (I(OFS_PARM0));
	QCPP_DONEG();
}
void zombie_pain ()
{
	float *const qg = qcvm->globals;
	qc::zombie_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void VR_Zombie_SawDown ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Zombie_SawDown (I(OFS_PARM0));
}
void VR_Zombie_SawHurt ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_Zombie_SawHurt (I(OFS_PARM0), F(OFS_PARM1));
}
void zombie_sleep ()
{
	float *const qg = qcvm->globals;
	qc::zombie_sleep ();
	QCPP_DONEG();
}
void zombie_wake ()
{
	float *const qg = qcvm->globals;
	qc::zombie_wake ();
	QCPP_DONEG();
}
void zombie_escape1 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_escape1 ();
	QCPP_DONEG();
}
void zombie_escape2 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_escape2 ();
	QCPP_DONEG();
}
void zombie_escape3 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_escape3 ();
	QCPP_DONEG();
}
void zombie_escape4 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_escape4 ();
	QCPP_DONEG();
}
void zombie_escape5 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_escape5 ();
	QCPP_DONEG();
}
void zombie_escape6 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_escape6 ();
	QCPP_DONEG();
}
void zombie_escape7 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_escape7 ();
	QCPP_DONEG();
}
void zombie_escape8 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_escape8 ();
	QCPP_DONEG();
}
void zombie_escape9 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_escape9 ();
	QCPP_DONEG();
}
void zombie_escape10 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_escape10 ();
	QCPP_DONEG();
}
void zombie_escape11 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_escape11 ();
	QCPP_DONEG();
}
void zombie_escape12 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_escape12 ();
	QCPP_DONEG();
}
void zombie_escape13 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_escape13 ();
	QCPP_DONEG();
}
void zombie_escape14 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_escape14 ();
	QCPP_DONEG();
}
void zombie_escape15 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_escape15 ();
	QCPP_DONEG();
}
void zombie_escape16 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_escape16 ();
	QCPP_DONEG();
}
void zombie_escape ()
{
	float *const qg = qcvm->globals;
	qc::zombie_escape ();
	QCPP_DONEG();
}
void zombie_lay12 ()
{
	float *const qg = qcvm->globals;
	qc::zombie_lay12 ();
	QCPP_DONEG();
}
void zombie_lay12_pain ()
{
	float *const qg = qcvm->globals;
	qc::zombie_lay12_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void zombie_lay ()
{
	float *const qg = qcvm->globals;
	qc::zombie_lay ();
	QCPP_DONEG();
}
void monster_zombie_precache ()
{
	float *const qg = qcvm->globals;
	qc::monster_zombie_precache ();
	QCPP_DONEG();
}
void monster_zombie ()
{
	float *const qg = qcvm->globals;
	qc::monster_zombie ();
	QCPP_DONEG();
}
} // namespace qct
