// orig_mon_knight.cpp -- the game code of QuakeC's orig_mon_knight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/orig_mon_knight.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_util.h"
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
constexpr int pain_finished = 476;
constexpr int solid = 9;
constexpr int takedamage = 59;
constexpr int th_stand = 462;
constexpr int th_walk = 463;
constexpr int th_run = 464;
constexpr int th_melee = 466;
constexpr int th_pain = 467;
constexpr int th_die = 468;
constexpr int use = 43;
constexpr int think = 44;
constexpr int enemy = 75;
constexpr int nextthink = 46;
constexpr int delay = 512;
constexpr int cnt = 519;
constexpr int health = 48;
constexpr int movetype = 8;
constexpr int frame = 30;
constexpr int skin = 31;
} // namespace fld
namespace qb
{
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int dprint = 22;
constexpr int vtos = 24;
} // namespace qb
} // namespace

namespace qc
{

// orig_mon_knight.qc:50
void knight_stand1 ()
{
	QCPP_ENTERF(5502, 2);
	// void()    knight_stand1    =[    $stand1,    knight_stand2    ] {ai_stand();};
	QCPP_STATE(0.0f, G->knight_stand2);
	QCPP_CALL(358372, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:51
void knight_stand2 ()
{
	QCPP_ENTERF(5503, 2);
	// void()    knight_stand2    =[    $stand2,    knight_stand3    ] {ai_stand();};
	QCPP_STATE(1.0f, G->knight_stand3);
	QCPP_CALL(358375, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:52
void knight_stand3 ()
{
	QCPP_ENTERF(5504, 2);
	// void()    knight_stand3    =[    $stand3,    knight_stand4    ] {ai_stand();};
	QCPP_STATE(2.0f, G->knight_stand4);
	QCPP_CALL(358378, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:53
void knight_stand4 ()
{
	QCPP_ENTERF(5505, 2);
	// void()    knight_stand4    =[    $stand4,    knight_stand5    ] {ai_stand();};
	QCPP_STATE(3.0f, G->knight_stand5);
	QCPP_CALL(358381, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:54
void knight_stand5 ()
{
	QCPP_ENTERF(5506, 2);
	// void()    knight_stand5    =[    $stand5,    knight_stand6    ] {ai_stand();};
	QCPP_STATE(4.0f, G->knight_stand6);
	QCPP_CALL(358384, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:55
void knight_stand6 ()
{
	QCPP_ENTERF(5507, 2);
	// void()    knight_stand6    =[    $stand6,    knight_stand7    ] {ai_stand();};
	QCPP_STATE(5.0f, G->knight_stand7);
	QCPP_CALL(358387, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:56
void knight_stand7 ()
{
	QCPP_ENTERF(5508, 2);
	// void()    knight_stand7    =[    $stand7,    knight_stand8    ] {ai_stand();};
	QCPP_STATE(6.0f, G->knight_stand8);
	QCPP_CALL(358390, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:57
void knight_stand8 ()
{
	QCPP_ENTERF(5509, 2);
	// void()    knight_stand8    =[    $stand8,    knight_stand9    ] {ai_stand();};
	QCPP_STATE(7.0f, G->knight_stand9);
	QCPP_CALL(358393, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:58
void knight_stand9 ()
{
	QCPP_ENTERF(5510, 2);
	// void()    knight_stand9    =[    $stand9,    knight_stand1    ] {ai_stand();};
	QCPP_STATE(8.0f, G->knight_stand1);
	QCPP_CALL(358396, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:61
void kn_idle_sound ()
{
	QCPP_ENTERF(5511, 1);
	bool t0;
	// if(random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
		if (!qc::VR_OtherFlags() && (float)((int)E(G->self)->spawnflags & (int)2.0f))
		{
			// sound(self, CHAN_VOICE, VR_StatueFile("statue/idle.wav", "knight/idle.wav"), 1, ATTN_IDLE);
			I(OFS_RETURN) = qc::VR_StatueFile(QSTR(61984, "statue/idle.wav"), QSTR(55559, "knight/idle.wav"));
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(F(OFS_RETURN)), 1.0f, G->VR_ATT_DAGGER_);
			// };
			QCPP_LEAVE(); return;
		}
		// sound(self, CHAN_VOICE, "knight/idle.wav", 1, ATTN_IDLE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55559, "knight/idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:71
void knight_walk1 ()
{
	QCPP_ENTERF(5512, 2);
	// void()    knight_walk1    =[    $walk1,        knight_walk2    ]
	QCPP_STATE(52.0f, G->knight_walk2);
	// { kn_idle_sound();    ai_walk(3);};
	QCPP_CALL(358426, 0, qct::kn_idle_sound);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(358428, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:73
void knight_walk2 ()
{
	QCPP_ENTERF(5513, 3);
	// void()    knight_walk2    =[    $walk2,        knight_walk3    ] {ai_walk(2);};
	QCPP_STATE(53.0f, G->knight_walk3);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(358432, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:74
void knight_walk3 ()
{
	QCPP_ENTERF(5514, 3);
	// void()    knight_walk3    =[    $walk3,        knight_walk4    ] {ai_walk(3);};
	QCPP_STATE(54.0f, G->knight_walk4);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(358436, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:75
void knight_walk4 ()
{
	QCPP_ENTERF(5515, 3);
	// void()    knight_walk4    =[    $walk4,        knight_walk5    ] {ai_walk(4);};
	QCPP_STATE(55.0f, G->knight_walk5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(358440, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:76
void knight_walk5 ()
{
	QCPP_ENTERF(5516, 3);
	// void()    knight_walk5    =[    $walk5,        knight_walk6    ] {ai_walk(3);};
	QCPP_STATE(56.0f, G->knight_walk6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(358444, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:77
void knight_walk6 ()
{
	QCPP_ENTERF(5517, 3);
	// void()    knight_walk6    =[    $walk6,        knight_walk7    ] {ai_walk(3);};
	QCPP_STATE(57.0f, G->knight_walk7);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(358448, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:78
void knight_walk7 ()
{
	QCPP_ENTERF(5518, 3);
	// void()    knight_walk7    =[    $walk7,        knight_walk8    ] {ai_walk(3);};
	QCPP_STATE(58.0f, G->knight_walk8);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(358452, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:79
void knight_walk8 ()
{
	QCPP_ENTERF(5519, 3);
	// void()    knight_walk8    =[    $walk8,        knight_walk9    ] {ai_walk(4);};
	QCPP_STATE(59.0f, G->knight_walk9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(358456, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:80
void knight_walk9 ()
{
	QCPP_ENTERF(5520, 3);
	// void()    knight_walk9    =[    $walk9,        knight_walk10    ] {ai_walk(3);};
	QCPP_STATE(60.0f, G->knight_walk10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(358460, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:81
void knight_walk10 ()
{
	QCPP_ENTERF(5521, 3);
	// void()    knight_walk10    =[    $walk10,    knight_walk11    ] {ai_walk(3);};
	QCPP_STATE(61.0f, G->knight_walk11);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(358464, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:82
void knight_walk11 ()
{
	QCPP_ENTERF(5522, 3);
	// void()    knight_walk11    =[    $walk11,    knight_walk12    ] {ai_walk(2);};
	QCPP_STATE(62.0f, G->knight_walk12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(358468, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:83
void knight_walk12 ()
{
	QCPP_ENTERF(5523, 3);
	// void()    knight_walk12    =[    $walk12,    knight_walk13    ] {ai_walk(3);};
	QCPP_STATE(63.0f, G->knight_walk13);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(358472, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:84
void knight_walk13 ()
{
	QCPP_ENTERF(5524, 3);
	// void()    knight_walk13    =[    $walk13,    knight_walk14    ] {ai_walk(4);};
	QCPP_STATE(64.0f, G->knight_walk14);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(358476, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:85
void knight_walk14 ()
{
	QCPP_ENTERF(5525, 3);
	// void()    knight_walk14    =[    $walk14,    knight_walk1    ] {ai_walk(3);};
	QCPP_STATE(65.0f, G->knight_walk1);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(358480, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:88
void knight_run1 ()
{
	QCPP_ENTERF(5526, 2);
	// void()    knight_run1    =[    $runb1,        knight_run2    ]
	QCPP_STATE(9.0f, G->knight_run2);
	// { kn_idle_sound(); ai_run(16); };
	QCPP_CALL(358483, 0, qct::kn_idle_sound);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(358485, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:90
void knight_run2 ()
{
	QCPP_ENTERF(5527, 3);
	// void()    knight_run2    =[    $runb2,        knight_run3    ] {ai_run(20);};
	QCPP_STATE(10.0f, G->knight_run3);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(358489, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:91
void knight_run3 ()
{
	QCPP_ENTERF(5528, 3);
	// void()    knight_run3    =[    $runb3,        knight_run4    ] {ai_run(13);};
	QCPP_STATE(11.0f, G->knight_run4);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(358493, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:92
void knight_run4 ()
{
	QCPP_ENTERF(5529, 3);
	// void()    knight_run4    =[    $runb4,        knight_run5    ] {ai_run(7);};
	QCPP_STATE(12.0f, G->knight_run5);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(358497, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:93
void knight_run5 ()
{
	QCPP_ENTERF(5530, 3);
	// void()    knight_run5    =[    $runb5,        knight_run6    ] {ai_run(16);};
	QCPP_STATE(13.0f, G->knight_run6);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(358501, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:94
void knight_run6 ()
{
	QCPP_ENTERF(5531, 3);
	// void()    knight_run6    =[    $runb6,        knight_run7    ] {ai_run(20);};
	QCPP_STATE(14.0f, G->knight_run7);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(358505, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:95
void knight_run7 ()
{
	QCPP_ENTERF(5532, 3);
	// void()    knight_run7    =[    $runb7,        knight_run8    ] {ai_run(14);};
	QCPP_STATE(15.0f, G->knight_run8);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(358509, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:96
void knight_run8 ()
{
	QCPP_ENTERF(5533, 3);
	// void()    knight_run8    =[    $runb8,        knight_run1    ] {ai_run(6);};
	QCPP_STATE(16.0f, G->knight_run1);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(358513, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:99
void knight_runatk1 ()
{
	QCPP_ENTERF(5534, 2);
	bool t0;
	// void()    knight_runatk1    =[    $runattack1,        knight_runatk2    ]
	QCPP_STATE(17.0f, G->knight_runatk2);
	// if(random() > 0.5)
	t0 = qbi::random() > 0.5f;
	if (t0)
	{
		// VR_SoundVaried(self, CHAN_WEAPON, "knight/sword2.wav", 1, ATTN_NORM);
		qc::VR_SoundVaried(G->self, G->TRUE_, QSTR(54237, "knight/sword2.wav"), 1.0f, G->TRUE_);
		// else
		// VR_SoundVaried(self, CHAN_WEAPON, "knight/sword1.wav", 1, ATTN_NORM);
	}
	else
	{
		qc::VR_SoundVaried(G->self, G->TRUE_, QSTR(54513, "knight/sword1.wav"), 1.0f, G->TRUE_);
		// ai_charge(20);
	}
	qc::ai_charge(20.0f);
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:107
void knight_runatk2 ()
{
	QCPP_ENTERF(5535, 2);
	// void()    knight_runatk2    =[    $runattack2,    knight_runatk3    ] {ai_charge_side();};
	QCPP_STATE(18.0f, G->knight_runatk3);
	QCPP_CALL(358536, 0, qct::ai_charge_side);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:108
void knight_runatk3 ()
{
	QCPP_ENTERF(5536, 2);
	// void()    knight_runatk3    =[    $runattack3,    knight_runatk4    ] {ai_charge_side();};
	QCPP_STATE(19.0f, G->knight_runatk4);
	QCPP_CALL(358539, 0, qct::ai_charge_side);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:109
void knight_runatk4 ()
{
	QCPP_ENTERF(5537, 2);
	// void()    knight_runatk4    =[    $runattack4,    knight_runatk5    ] {ai_charge_side();};
	QCPP_STATE(20.0f, G->knight_runatk5);
	QCPP_CALL(358542, 0, qct::ai_charge_side);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:110
void knight_runatk5 ()
{
	QCPP_ENTERF(5538, 2);
	// void()    knight_runatk5    =[    $runattack5,    knight_runatk6    ] {ai_melee_side();};
	QCPP_STATE(21.0f, G->knight_runatk6);
	QCPP_CALL(358545, 0, qct::ai_melee_side);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:111
void knight_runatk6 ()
{
	QCPP_ENTERF(5539, 2);
	// void()    knight_runatk6    =[    $runattack6,    knight_runatk7    ] {ai_melee_side();};
	QCPP_STATE(22.0f, G->knight_runatk7);
	QCPP_CALL(358548, 0, qct::ai_melee_side);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:112
void knight_runatk7 ()
{
	QCPP_ENTERF(5540, 2);
	// void()    knight_runatk7    =[    $runattack7,    knight_runatk8    ] {ai_melee_side();};
	QCPP_STATE(23.0f, G->knight_runatk8);
	QCPP_CALL(358551, 0, qct::ai_melee_side);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:113
void knight_runatk8 ()
{
	QCPP_ENTERF(5541, 2);
	// void()    knight_runatk8    =[    $runattack8,    knight_runatk9    ] {ai_melee_side();};
	QCPP_STATE(24.0f, G->knight_runatk9);
	QCPP_CALL(358554, 0, qct::ai_melee_side);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:114
void knight_runatk9 ()
{
	QCPP_ENTERF(5542, 2);
	// void()    knight_runatk9    =[    $runattack9,    knight_runatk10    ] {ai_melee_side();};
	QCPP_STATE(25.0f, G->knight_runatk10);
	QCPP_CALL(358557, 0, qct::ai_melee_side);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:115
void knight_runatk10 ()
{
	QCPP_ENTERF(5543, 2);
	// void()    knight_runatk10    =[    $runattack10,    knight_runatk11    ] {ai_charge_side();};
	QCPP_STATE(26.0f, G->knight_runatk11);
	QCPP_CALL(358560, 0, qct::ai_charge_side);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:116
void knight_runatk11 ()
{
	QCPP_ENTERF(5544, 3);
	// void()    knight_runatk11    =[    $runattack11,    knight_run1    ] {ai_charge(10);};
	QCPP_STATE(27.0f, G->knight_run1);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(358564, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:118
void knight_atk1 ()
{
	QCPP_ENTERF(5545, 7);
	// void()    knight_atk1    =[    $attackb1,        knight_atk2    ]
	QCPP_STATE(42.0f, G->knight_atk2);
	// VR_SoundVaried(self, CHAN_WEAPON, "knight/sword1.wav", 1, ATTN_NORM);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(54513, "knight/sword1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(358572, 5, qct::VR_SoundVaried);
	// ai_charge(0);};
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(358574, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:122
void knight_atk2 ()
{
	QCPP_ENTERF(5546, 3);
	// void()    knight_atk2    =[    $attackb2,        knight_atk3    ] {ai_charge(7);};
	QCPP_STATE(43.0f, G->knight_atk3);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(358578, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:123
void knight_atk3 ()
{
	QCPP_ENTERF(5547, 3);
	// void()    knight_atk3    =[    $attackb3,        knight_atk4    ] {ai_charge(4);};
	QCPP_STATE(44.0f, G->knight_atk4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(358582, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:124
void knight_atk4 ()
{
	QCPP_ENTERF(5548, 3);
	// void()    knight_atk4    =[    $attackb4,        knight_atk5    ] {ai_charge(0);};
	QCPP_STATE(45.0f, G->knight_atk5);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(358586, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:125
void knight_atk5 ()
{
	QCPP_ENTERF(5549, 3);
	// void()    knight_atk5    =[    $attackb5,        knight_atk6    ] {ai_charge(3);};
	QCPP_STATE(46.0f, G->knight_atk6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(358590, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:126
void knight_atk6 ()
{
	QCPP_ENTERF(5550, 3);
	// void()    knight_atk6    =[    $attackb6,        knight_atk7    ] {ai_charge(4); ai_melee();};
	QCPP_STATE(47.0f, G->knight_atk7);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(358594, 1, qct::ai_charge);
	QCPP_CALL(358595, 0, qct::ai_melee);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:127
void knight_atk7 ()
{
	QCPP_ENTERF(5551, 3);
	// void()    knight_atk7    =[    $attackb7,        knight_atk8    ] {ai_charge(1); ai_melee();};
	QCPP_STATE(48.0f, G->knight_atk8);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(358599, 1, qct::ai_charge);
	QCPP_CALL(358600, 0, qct::ai_melee);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:128
void knight_atk8 ()
{
	QCPP_ENTERF(5552, 3);
	// void()    knight_atk8    =[    $attackb8,        knight_atk9    ] {ai_charge(3);
	QCPP_STATE(49.0f, G->knight_atk9);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(358604, 1, qct::ai_charge);
	// ai_melee();};
	QCPP_CALL(358605, 0, qct::ai_melee);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:130
void knight_atk9 ()
{
	QCPP_ENTERF(5553, 3);
	// void()    knight_atk9    =[    $attackb9,        knight_atk10] {ai_charge(1);};
	QCPP_STATE(50.0f, G->knight_atk10);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(358609, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:131
void knight_atk10 ()
{
	QCPP_ENTERF(5554, 3);
	// void()    knight_atk10=[    $attackb10,        knight_run1    ] {ai_charge(5);};
	QCPP_STATE(51.0f, G->knight_run1);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(358613, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:139
void knight_pain1 ()
{
	QCPP_ENTERF(5555, 2);
	// void()    knight_pain1    =[    $pain1,        knight_pain2    ] {};
	QCPP_STATE(28.0f, G->knight_pain2);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:140
void knight_pain2 ()
{
	QCPP_ENTERF(5556, 2);
	// void()    knight_pain2    =[    $pain2,        knight_pain3    ] {};
	QCPP_STATE(29.0f, G->knight_pain3);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:141
void knight_pain3 ()
{
	QCPP_ENTERF(5557, 2);
	// void()    knight_pain3    =[    $pain3,        knight_run1    ] {};
	QCPP_STATE(30.0f, G->knight_run1);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:143
void knight_painb1 ()
{
	QCPP_ENTERF(5558, 3);
	// void()    knight_painb1    =[    $painb1,    knight_painb2    ] {ai_painforward(0);};
	QCPP_STATE(31.0f, G->knight_painb2);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(358623, 1, qct::ai_painforward);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:144
void knight_painb2 ()
{
	QCPP_ENTERF(5559, 3);
	// void()    knight_painb2    =[    $painb2,    knight_painb3    ] {ai_painforward(3);};
	QCPP_STATE(32.0f, G->knight_painb3);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(358627, 1, qct::ai_painforward);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:145
void knight_painb3 ()
{
	QCPP_ENTERF(5560, 2);
	// void()    knight_painb3    =[    $painb3,    knight_painb4    ] {};
	QCPP_STATE(33.0f, G->knight_painb4);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:146
void knight_painb4 ()
{
	QCPP_ENTERF(5561, 2);
	// void()    knight_painb4    =[    $painb4,    knight_painb5    ] {};
	QCPP_STATE(34.0f, G->knight_painb5);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:147
void knight_painb5 ()
{
	QCPP_ENTERF(5562, 3);
	// void()    knight_painb5    =[    $painb5,    knight_painb6    ] {ai_painforward(2);};
	QCPP_STATE(35.0f, G->knight_painb6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(358635, 1, qct::ai_painforward);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:148
void knight_painb6 ()
{
	QCPP_ENTERF(5563, 3);
	// void()    knight_painb6    =[    $painb6,    knight_painb7    ] {ai_painforward(4);};
	QCPP_STATE(36.0f, G->knight_painb7);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(358639, 1, qct::ai_painforward);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:149
void knight_painb7 ()
{
	QCPP_ENTERF(5564, 3);
	// void()    knight_painb7    =[    $painb7,    knight_painb8    ] {ai_painforward(2);};
	QCPP_STATE(37.0f, G->knight_painb8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(358643, 1, qct::ai_painforward);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:150
void knight_painb8 ()
{
	QCPP_ENTERF(5565, 3);
	// void()    knight_painb8    =[    $painb8,    knight_painb9    ] {ai_painforward(5);};
	QCPP_STATE(38.0f, G->knight_painb9);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(358647, 1, qct::ai_painforward);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:151
void knight_painb9 ()
{
	QCPP_ENTERF(5566, 3);
	// void()    knight_painb9    =[    $painb9,    knight_painb10    ] {ai_painforward(5);};
	QCPP_STATE(39.0f, G->knight_painb10);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(358651, 1, qct::ai_painforward);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:152
void knight_painb10 ()
{
	QCPP_ENTERF(5567, 3);
	// void()    knight_painb10    =[    $painb10,    knight_painb11    ] {ai_painforward(0);};
	QCPP_STATE(40.0f, G->knight_painb11);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(358655, 1, qct::ai_painforward);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:153
void knight_painb11 ()
{
	QCPP_ENTERF(5568, 2);
	// void()    knight_painb11    =[    $painb11,    knight_run1    ] {};
	QCPP_STATE(41.0f, G->knight_run1);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:156
void knight_pain (int, float)
{
	QCPP_ENTERF(5569, 3);
	float r;
	// if(self.pain_finished > time)
	if (E(G->self)->pain_finished > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// r = random();
	r = qbi::random();
	// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
	if (!qc::VR_OtherFlags() && (float)((int)E(G->self)->spawnflags & (int)2.0f))
	{
		// sound(self, CHAN_VOICE, VR_StatueFile("statue/pain.wav", "knight/khurt.wav"), 1, ATTN_NORM);
		I(OFS_RETURN) = qc::VR_StatueFile(QSTR(61968, "statue/pain.wav"), QSTR(55558, "knight/khurt.wav"));
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(F(OFS_RETURN)), 1.0f, G->TRUE_);
		// else
		// sound(self, CHAN_VOICE, "knight/khurt.wav", 1, ATTN_NORM);
	}
	else
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55558, "knight/khurt.wav"), 1.0f, G->TRUE_);
		// if(r < 0.85)
	}
	if (r < 0.850000024f)
	{
		// knight_pain1();
		qc::knight_pain1();
		// self.pain_finished = time + 1;
		QSETF(G->self, fld::pain_finished, 358692, G->time + 1.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// knight_painb1();
	qc::knight_painb1();
	// self.pain_finished = time + 1;
	QSETF(G->self, fld::pain_finished, 358697, G->time + 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:184
void knight_bow1 ()
{
	QCPP_ENTERF(5570, 2);
	// void()    knight_bow1    =[    $kneel1,        knight_bow2    ] {ai_turn();};
	QCPP_STATE(66.0f, G->knight_bow2);
	QCPP_CALL(358701, 0, qct::ai_turn);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:185
void knight_bow2 ()
{
	QCPP_ENTERF(5571, 2);
	// void()    knight_bow2    =[    $kneel2,        knight_bow3    ] {ai_turn();};
	QCPP_STATE(67.0f, G->knight_bow3);
	QCPP_CALL(358704, 0, qct::ai_turn);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:186
void knight_bow3 ()
{
	QCPP_ENTERF(5572, 2);
	// void()    knight_bow3    =[    $kneel3,        knight_bow4    ] {ai_turn();};
	QCPP_STATE(68.0f, G->knight_bow4);
	QCPP_CALL(358707, 0, qct::ai_turn);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:187
void knight_bow4 ()
{
	QCPP_ENTERF(5573, 2);
	// void()    knight_bow4    =[    $kneel4,        knight_bow5    ] {ai_turn();};
	QCPP_STATE(69.0f, G->knight_bow5);
	QCPP_CALL(358710, 0, qct::ai_turn);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:189
void knight_bow5 ()
{
	QCPP_ENTERF(5574, 2);
	// void()    knight_bow5    =[    $kneel5,        knight_bow5    ] {ai_turn();};
	QCPP_STATE(70.0f, G->knight_bow5);
	QCPP_CALL(358713, 0, qct::ai_turn);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:191
void knight_bow6 ()
{
	QCPP_ENTERF(5575, 2);
	// void()    knight_bow6    =[    $kneel4,        knight_bow7    ] {ai_turn();};
	QCPP_STATE(69.0f, G->knight_bow7);
	QCPP_CALL(358716, 0, qct::ai_turn);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:192
void knight_bow7 ()
{
	QCPP_ENTERF(5576, 2);
	// void()    knight_bow7    =[    $kneel3,        knight_bow8    ] {ai_turn();};
	QCPP_STATE(68.0f, G->knight_bow8);
	QCPP_CALL(358719, 0, qct::ai_turn);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:193
void knight_bow8 ()
{
	QCPP_ENTERF(5577, 2);
	// void()    knight_bow8    =[    $kneel2,        knight_bow9    ] {ai_turn();};
	QCPP_STATE(67.0f, G->knight_bow9);
	QCPP_CALL(358722, 0, qct::ai_turn);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:194
void knight_bow9 ()
{
	QCPP_ENTERF(5578, 2);
	// void()    knight_bow9    =[    $kneel1,        knight_bow10    ] {ai_turn();};
	QCPP_STATE(66.0f, G->knight_bow10);
	QCPP_CALL(358725, 0, qct::ai_turn);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:195
void knight_bow10 ()
{
	QCPP_ENTERF(5579, 2);
	// void()    knight_bow10    =[    $walk1,        knight_walk1    ] {ai_turn();};
	QCPP_STATE(52.0f, G->knight_walk1);
	QCPP_CALL(358728, 0, qct::ai_turn);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:199
void knight_die1 ()
{
	QCPP_ENTERF(5580, 2);
	// void()    knight_die1    =[    $death1,    knight_die2    ] {};
	QCPP_STATE(75.0f, G->knight_die2);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:200
void knight_die2 ()
{
	QCPP_ENTERF(5581, 2);
	// void()    knight_die2    =[    $death2,    knight_die3    ] {};
	QCPP_STATE(76.0f, G->knight_die3);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:201
void knight_die3 ()
{
	QCPP_ENTERF(5582, 4);
	// void()    knight_die3    =[    $death3,    knight_die4    ]
	QCPP_STATE(77.0f, G->knight_die4);
	// {self.solid = SOLID_NOT;};
	QSETF(G->self, fld::solid, 358735, 0.0f);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:203
void knight_die4 ()
{
	QCPP_ENTERF(5583, 2);
	// void()    knight_die4    =[    $death4,    knight_die5    ] {};
	QCPP_STATE(78.0f, G->knight_die5);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:204
void knight_die5 ()
{
	QCPP_ENTERF(5584, 2);
	// void()    knight_die5    =[    $death5,    knight_die6    ] {};
	QCPP_STATE(79.0f, G->knight_die6);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:205
void knight_die6 ()
{
	QCPP_ENTERF(5585, 2);
	// void()    knight_die6    =[    $death6,    knight_die7    ] {};
	QCPP_STATE(80.0f, G->knight_die7);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:206
void knight_die7 ()
{
	QCPP_ENTERF(5586, 2);
	// void()    knight_die7    =[    $death7,    knight_die8    ] {};
	QCPP_STATE(81.0f, G->knight_die8);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:207
void knight_die8 ()
{
	QCPP_ENTERF(5587, 2);
	// void()    knight_die8    =[    $death8,    knight_die9    ] {};
	QCPP_STATE(82.0f, G->knight_die9);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:208
void knight_die9 ()
{
	QCPP_ENTERF(5588, 2);
	// void()    knight_die9    =[    $death9,    knight_die10] {};
	QCPP_STATE(83.0f, G->knight_die10);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:209
void knight_die10 ()
{
	QCPP_ENTERF(5589, 2);
	// void()    knight_die10=[    $death10,    knight_die10] {monster_check_remove_corpse();};
	QCPP_STATE(84.0f, G->knight_die10);
	QCPP_CALL(358751, 0, qct::monster_check_remove_corpse);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:212
void knight_dieb1 ()
{
	QCPP_ENTERF(5590, 2);
	// void()    knight_dieb1    =[    $deathb1,    knight_dieb2    ] {};
	QCPP_STATE(85.0f, G->knight_dieb2);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:213
void knight_dieb2 ()
{
	QCPP_ENTERF(5591, 2);
	// void()    knight_dieb2    =[    $deathb2,    knight_dieb3    ] {};
	QCPP_STATE(86.0f, G->knight_dieb3);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:214
void knight_dieb3 ()
{
	QCPP_ENTERF(5592, 4);
	// void()    knight_dieb3    =[    $deathb3,    knight_dieb4    ]
	QCPP_STATE(87.0f, G->knight_dieb4);
	// {self.solid = SOLID_NOT;};
	QSETF(G->self, fld::solid, 358758, 0.0f);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:216
void knight_dieb4 ()
{
	QCPP_ENTERF(5593, 2);
	// void()    knight_dieb4    =[    $deathb4,    knight_dieb5    ] {};
	QCPP_STATE(88.0f, G->knight_dieb5);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:217
void knight_dieb5 ()
{
	QCPP_ENTERF(5594, 2);
	// void()    knight_dieb5    =[    $deathb5,    knight_dieb6    ] {};
	QCPP_STATE(89.0f, G->knight_dieb6);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:218
void knight_dieb6 ()
{
	QCPP_ENTERF(5595, 2);
	// void()    knight_dieb6    =[    $deathb6,    knight_dieb7    ] {};
	QCPP_STATE(90.0f, G->knight_dieb7);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:219
void knight_dieb7 ()
{
	QCPP_ENTERF(5596, 2);
	// void()    knight_dieb7    =[    $deathb7,    knight_dieb8    ] {};
	QCPP_STATE(91.0f, G->knight_dieb8);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:220
void knight_dieb8 ()
{
	QCPP_ENTERF(5597, 2);
	// void()    knight_dieb8    =[    $deathb8,    knight_dieb9    ] {};
	QCPP_STATE(92.0f, G->knight_dieb9);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:221
void knight_dieb9 ()
{
	QCPP_ENTERF(5598, 2);
	// void()    knight_dieb9    =[    $deathb9,    knight_dieb10] {};
	QCPP_STATE(93.0f, G->knight_dieb10);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:222
void knight_dieb10 ()
{
	QCPP_ENTERF(5599, 2);
	// void()    knight_dieb10 = [    $deathb10,    knight_dieb11] {};
	QCPP_STATE(94.0f, G->knight_dieb11);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:223
void knight_dieb11 ()
{
	QCPP_ENTERF(5600, 2);
	// void()    knight_dieb11 = [    $deathb11,    knight_dieb11] {monster_check_remove_corpse();};
	QCPP_STATE(95.0f, G->knight_dieb11);
	QCPP_CALL(358776, 0, qct::monster_check_remove_corpse);
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:227
void knight_die ()
{
	QCPP_ENTERF(5601, 1);
	float t1 = F(86274); // (read before written on a path: the VM's slot)
	float t2 = F(86275); // (read before written on a path: the VM's slot)
	float t0;
	// if(!VR_AG_Dying() && !(!VR_OtherFlags() && (self.spawnflags & 2)))
	t0 = !qc::VR_AG_Dying();
	if (QI(t0))
	{
		t1 = !qc::VR_OtherFlags();
		if (QI(t1))
		{
			t2 = (float)((int)E(G->self)->spawnflags & (int)2.0f);
		}
		t1 = !(t1 && t2);
	}
	if (t0 && t1)
	{
		// VR_DropKnightSword(FALSE);
		qc::VR_DropKnightSword(G->cVR_OffHand);
	}
	// if(self.health < -40)
	if (E(G->self)->health < -40.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53745, "player/udeath.wav"), 1.0f, G->TRUE_);
		// ThrowHead ("progs/h_knight.mdl", self.health);
		qc::ThrowHead(QSTR(53711, "progs/h_knight.mdl"), E(G->self)->health);
		// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
		if (!qc::VR_OtherFlags() && (float)((int)E(G->self)->spawnflags & (int)2.0f))
		{
			// ThrowGib(VR_StatueFile("progs/statgib1.mdl", "progs/vr_rock1.mdl"), self.health);
			I(OFS_RETURN) = qc::VR_StatueFile(QSTR(53452, "progs/statgib1.mdl"), QSTR(53712, "progs/vr_rock1.mdl"));
			qc::ThrowGib(QI(F(OFS_RETURN)), E(G->self)->health);
			// ThrowGib(VR_StatueFile("progs/statgib2.mdl", "progs/vr_rock2.mdl"), self.health);
			I(OFS_RETURN) = qc::VR_StatueFile(QSTR(53453, "progs/statgib2.mdl"), QSTR(53713, "progs/vr_rock2.mdl"));
			qc::ThrowGib(QI(F(OFS_RETURN)), E(G->self)->health);
			// ThrowGib(VR_StatueFile("progs/statgib3.mdl", "progs/vr_rock3.mdl"), self.health);
			I(OFS_RETURN) = qc::VR_StatueFile(QSTR(53454, "progs/statgib3.mdl"), QSTR(53714, "progs/vr_rock3.mdl"));
			qc::ThrowGib(QI(F(OFS_RETURN)), E(G->self)->health);
			// return;
			QCPP_LEAVE(); return;
		}
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib(QSTR(53702, "progs/gib1.mdl"), E(G->self)->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib(QSTR(53703, "progs/gib2.mdl"), E(G->self)->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib(QSTR(53704, "progs/gib3.mdl"), E(G->self)->health);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
	if (!qc::VR_OtherFlags() && (float)((int)E(G->self)->spawnflags & (int)2.0f))
	{
		// sound(self, CHAN_VOICE, VR_StatueFile("statue/death.wav", "knight/kdeath.wav"), 1, ATTN_NORM);
		I(OFS_RETURN) = qc::VR_StatueFile(QSTR(61969, "statue/death.wav"), QSTR(55557, "knight/kdeath.wav"));
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(F(OFS_RETURN)), 1.0f, G->TRUE_);
		// else
		// sound(self, CHAN_VOICE, "knight/kdeath.wav", 1, ATTN_NORM);
	}
	else
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55557, "knight/kdeath.wav"), 1.0f, G->TRUE_);
		// if(random() < 0.5)
	}
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		// knight_die1();
		qc::knight_die1();
		// };
		QCPP_LEAVE(); return;
	}
	// knight_dieb1();
	qc::knight_dieb1();
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:269
void knight_pause ()
{
	QCPP_ENTERF(5602, 3);
	// sound(self, CHAN_VOICE, VR_StatueFile("statue/see.wav", "knight/ksight.wav"), 1, ATTN_NORM);
	I(OFS_RETURN) = qc::VR_StatueFile(QSTR(61985, "statue/see.wav"), QSTR(53629, "knight/ksight.wav"));
	qc::sound(G->self, G->VR_ATT_DAGGER_, QI(F(OFS_RETURN)), 1.0f, G->TRUE_);
	// self.takedamage = DAMAGE_AIM;
	QSETF(G->self, fld::takedamage, 358879, G->VR_ATT_DAGGER_);
	// self.th_stand = knight_stand1;
	QSETI(G->self, fld::th_stand, 358881, G->knight_stand1);
	// self.th_walk = knight_walk1;
	QSETI(G->self, fld::th_walk, 358883, G->knight_walk1);
	// self.th_run = knight_run1;
	QSETI(G->self, fld::th_run, 358885, G->knight_run1);
	// self.th_melee = knight_atk1;
	QSETI(G->self, fld::th_melee, 358887, G->knight_atk1);
	// self.th_pain = knight_pain;
	QSETI(G->self, fld::th_pain, 358889, G->knight_pain);
	// self.th_die = knight_die;
	QSETI(G->self, fld::th_die, 358891, G->knight_die);
	// self.use = SUB_Null;
	QSETI(G->self, fld::use, 358893, G->SUB_Null);
	// self.think = knight_run1;
	QSETI(G->self, fld::think, 358895, G->knight_run1);
	// self.enemy = activator;
	QSETI(G->self, fld::enemy, 358897, G->activator);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 358900, G->time + 0.100000001f);
	// self.think = FoundTarget;
	QSETI(G->self, fld::think, 358902, G->FoundTarget);
	// self.delay = 0;
	QSETF(G->self, fld::delay, 358904, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_knight.qc:291
void knight_pause1 ()
{
	QCPP_ENTERF(5603, 10);
	// self.takedamage = DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 358907, 0.0f);
	// self.use = knight_pause;
	QSETI(G->self, fld::use, 358909, G->knight_pause);
	// self.think = knight_pause1;
	QSETI(G->self, fld::think, 358911, G->knight_pause1);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 358914, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED monster_knight (1 0 0) (-16 -16 -24) (16 16 40) Ambush Statue

Statue - select this to use the stone skin and have him frozen in place.

delay: time from sight to attack (default 5)
frame: frame to be frozen in. (default 44)
*/
// orig_mon_knight.qc:306
void monster_knight ()
{
	QCPP_ENTERF(5604, 1);
	float t1 = F(86274); // (read before written on a path: the VM's slot)
	float t0;
	// if(VR_AKN_Replace()) return; // VR: its armed version, a sword in its hand (vr_agknight: vr_armedrepl.qc)
	t0 = qc::VR_AKN_Replace() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// VR_Knockdown_SetupOwn(cvarh_vr_knockdown_chance_knight, $painb9, knight_painb9); // VR: knocked down (vr_knockdown.qc): low: painb9 on rises
	qc::VR_Knockdown_SetupOwn(G->cvarh_vr_knockdown_chance_knight, 39.0f, G->knight_painb9);
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// precache_model("progs/knight.mdl");
	QBUILTIN(qb::precache_model, QSTR(55473, "progs/knight.mdl"));
	// precache_model("progs/h_knight.mdl");
	QBUILTIN(qb::precache_model, QSTR(53711, "progs/h_knight.mdl"));
	// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
	t0 = !qc::VR_OtherFlags();
	if (QI(t0))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)2.0f);
	}
	if (t0 && t1)
	{
		// precache_model(VR_StatueFile("progs/statgib1.mdl", "progs/vr_rock1.mdl"));
		QBUILTIN(qb::precache_model, QF(qc::VR_StatueFile(QSTR(53452, "progs/statgib1.mdl"), QSTR(53712, "progs/vr_rock1.mdl"))));
		// precache_model(VR_StatueFile("progs/statgib2.mdl", "progs/vr_rock2.mdl"));
		QBUILTIN(qb::precache_model, QF(qc::VR_StatueFile(QSTR(53453, "progs/statgib2.mdl"), QSTR(53713, "progs/vr_rock2.mdl"))));
		// precache_model(VR_StatueFile("progs/statgib3.mdl", "progs/vr_rock3.mdl"));
		QBUILTIN(qb::precache_model, QF(qc::VR_StatueFile(QSTR(53454, "progs/statgib3.mdl"), QSTR(53714, "progs/vr_rock3.mdl"))));
		// precache_sound(VR_StatueFile("statue/see.wav", "knight/ksight.wav"));
		QBUILTIN(qb::precache_sound, QF(qc::VR_StatueFile(QSTR(61985, "statue/see.wav"), QSTR(53629, "knight/ksight.wav"))));
		// precache_sound(VR_StatueFile("statue/idle.wav", "knight/idle.wav"));
		QBUILTIN(qb::precache_sound, QF(qc::VR_StatueFile(QSTR(61984, "statue/idle.wav"), QSTR(55559, "knight/idle.wav"))));
		// precache_sound(VR_StatueFile("statue/pain.wav", "knight/khurt.wav"));
		QBUILTIN(qb::precache_sound, QF(qc::VR_StatueFile(QSTR(61968, "statue/pain.wav"), QSTR(55558, "knight/khurt.wav"))));
		// precache_sound(VR_StatueFile("statue/death.wav", "knight/kdeath.wav"));
		QBUILTIN(qb::precache_sound, QF(qc::VR_StatueFile(QSTR(61969, "statue/death.wav"), QSTR(55557, "knight/kdeath.wav"))));
		// else
		// precache_sound("knight/kdeath.wav");
	}
	else
	{
		QBUILTIN(qb::precache_sound, QSTR(55557, "knight/kdeath.wav"));
		// precache_sound("knight/khurt.wav");
		QBUILTIN(qb::precache_sound, QSTR(55558, "knight/khurt.wav"));
		// precache_sound("knight/ksight.wav");
		QBUILTIN(qb::precache_sound, QSTR(53629, "knight/ksight.wav"));
		// precache_sound("knight/idle.wav");
		QBUILTIN(qb::precache_sound, QSTR(55559, "knight/idle.wav"));
		// precache_sound("knight/sword1.wav");
	}
	QBUILTIN(qb::precache_sound, QSTR(54513, "knight/sword1.wav"));
	// precache_sound("knight/sword2.wav");
	QBUILTIN(qb::precache_sound, QSTR(54237, "knight/sword2.wav"));
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)) && !self.cnt) {
	t0 = !qc::VR_OtherFlags();
	if (QI(t0))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->FL_FORCEGRABBABLE_);
	}
	if ((t0 && t1) && !E(G->self)->cnt)
	{
		// self.cnt = -1;
		QSETF(G->self, fld::cnt, 359004, -1.0f);
	}
	// self.health = 75;
	QSETF(G->self, fld::health, 359006, 75.0f);
	// monster_add_to_counter();
	qc::monster_add_to_counter();
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)))
	if (!qc::VR_OtherFlags() && (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_))
	{
		// self.use = knight_start;
		QSETI(G->self, fld::use, 359016, G->knight_start);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.solid = SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 359019, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 359021, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/knight.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55473, "progs/knight.mdl"));
	// setsize(self, '-12 -12 -24', '12 12 26');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-12.0f, -12.0f, -24.0f), glm::vec3(12.0f, 12.0f, 26.0f));
	// if(!VR_OtherFlags() && (self.spawnflags & 2)) // statue
	if (!qc::VR_OtherFlags() && (float)((int)E(G->self)->spawnflags & (int)2.0f))
	{
		// if(self.frame == 0)
		if (E(G->self)->frame == 0.0f)
		{
			// self.frame = 44;
			QSETF(G->self, fld::frame, 359040, 44.0f);
		}
		// self.skin = 1;
		QSETF(G->self, fld::skin, 359042, 1.0f);
		// if(!self.targetname)
		if (QCPP_SNOT(E(G->self)->targetname))
		{
			// dprint("statue not targeted\n");
			QBUILTIN(qb::dprint, QSTR(61989, "statue not targeted\n"));
			// dprint(self.classname);
			QBUILTIN(qb::dprint, QF(E(G->self)->classname));
			// dprint(" at ");
			QBUILTIN(qb::dprint, QSTR(53810, " at "));
			// dprint(vtos(self.origin));
			QBUILTIN(qb::dprint, QBUILTINF(qb::vtos, E(G->self)->origin));
			// dprint("\n");
			QBUILTIN(qb::dprint, QSTR(53510, "\n"));
			// return;
			QCPP_LEAVE(); return;
		}
		// self.use = knight_pause;
		QSETI(G->self, fld::use, 359060, G->knight_pause);
		// self.th_stand = knight_pause1;
		QSETI(G->self, fld::th_stand, 359062, G->knight_pause1);
		// self.th_walk = knight_pause1;
		QSETI(G->self, fld::th_walk, 359064, G->knight_pause1);
		// self.th_run = knight_pause1;
		QSETI(G->self, fld::th_run, 359066, G->knight_pause1);
		// walkmonster_start();
		qc::walkmonster_start();
		// };
		QCPP_LEAVE(); return;
	}
	// self.th_stand = knight_stand1;
	QSETI(G->self, fld::th_stand, 359070, G->knight_stand1);
	// self.th_walk = knight_walk1;
	QSETI(G->self, fld::th_walk, 359072, G->knight_walk1);
	// self.th_run = knight_run1;
	QSETI(G->self, fld::th_run, 359074, G->knight_run1);
	// self.th_melee = knight_atk1;
	QSETI(G->self, fld::th_melee, 359076, G->knight_atk1);
	// self.th_pain = knight_pain;
	QSETI(G->self, fld::th_pain, 359078, G->knight_pain);
	// self.th_die = knight_die;
	QSETI(G->self, fld::th_die, 359080, G->knight_die);
	// walkmonster_start();
	qc::walkmonster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void knight_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::knight_stand1 ();
	QCPP_DONEG();
}
void knight_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::knight_stand2 ();
	QCPP_DONEG();
}
void knight_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::knight_stand3 ();
	QCPP_DONEG();
}
void knight_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::knight_stand4 ();
	QCPP_DONEG();
}
void knight_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::knight_stand5 ();
	QCPP_DONEG();
}
void knight_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::knight_stand6 ();
	QCPP_DONEG();
}
void knight_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::knight_stand7 ();
	QCPP_DONEG();
}
void knight_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::knight_stand8 ();
	QCPP_DONEG();
}
void knight_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::knight_stand9 ();
	QCPP_DONEG();
}
void kn_idle_sound ()
{
	float *const qg = qcvm->globals;
	qc::kn_idle_sound ();
	QCPP_DONEG();
}
void knight_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::knight_walk1 ();
	QCPP_DONEG();
}
void knight_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::knight_walk2 ();
	QCPP_DONEG();
}
void knight_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::knight_walk3 ();
	QCPP_DONEG();
}
void knight_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::knight_walk4 ();
	QCPP_DONEG();
}
void knight_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::knight_walk5 ();
	QCPP_DONEG();
}
void knight_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::knight_walk6 ();
	QCPP_DONEG();
}
void knight_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::knight_walk7 ();
	QCPP_DONEG();
}
void knight_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::knight_walk8 ();
	QCPP_DONEG();
}
void knight_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::knight_walk9 ();
	QCPP_DONEG();
}
void knight_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::knight_walk10 ();
	QCPP_DONEG();
}
void knight_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::knight_walk11 ();
	QCPP_DONEG();
}
void knight_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::knight_walk12 ();
	QCPP_DONEG();
}
void knight_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::knight_walk13 ();
	QCPP_DONEG();
}
void knight_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::knight_walk14 ();
	QCPP_DONEG();
}
void knight_run1 ()
{
	float *const qg = qcvm->globals;
	qc::knight_run1 ();
	QCPP_DONEG();
}
void knight_run2 ()
{
	float *const qg = qcvm->globals;
	qc::knight_run2 ();
	QCPP_DONEG();
}
void knight_run3 ()
{
	float *const qg = qcvm->globals;
	qc::knight_run3 ();
	QCPP_DONEG();
}
void knight_run4 ()
{
	float *const qg = qcvm->globals;
	qc::knight_run4 ();
	QCPP_DONEG();
}
void knight_run5 ()
{
	float *const qg = qcvm->globals;
	qc::knight_run5 ();
	QCPP_DONEG();
}
void knight_run6 ()
{
	float *const qg = qcvm->globals;
	qc::knight_run6 ();
	QCPP_DONEG();
}
void knight_run7 ()
{
	float *const qg = qcvm->globals;
	qc::knight_run7 ();
	QCPP_DONEG();
}
void knight_run8 ()
{
	float *const qg = qcvm->globals;
	qc::knight_run8 ();
	QCPP_DONEG();
}
void knight_runatk1 ()
{
	float *const qg = qcvm->globals;
	qc::knight_runatk1 ();
	QCPP_DONEG();
}
void knight_runatk2 ()
{
	float *const qg = qcvm->globals;
	qc::knight_runatk2 ();
	QCPP_DONEG();
}
void knight_runatk3 ()
{
	float *const qg = qcvm->globals;
	qc::knight_runatk3 ();
	QCPP_DONEG();
}
void knight_runatk4 ()
{
	float *const qg = qcvm->globals;
	qc::knight_runatk4 ();
	QCPP_DONEG();
}
void knight_runatk5 ()
{
	float *const qg = qcvm->globals;
	qc::knight_runatk5 ();
	QCPP_DONEG();
}
void knight_runatk6 ()
{
	float *const qg = qcvm->globals;
	qc::knight_runatk6 ();
	QCPP_DONEG();
}
void knight_runatk7 ()
{
	float *const qg = qcvm->globals;
	qc::knight_runatk7 ();
	QCPP_DONEG();
}
void knight_runatk8 ()
{
	float *const qg = qcvm->globals;
	qc::knight_runatk8 ();
	QCPP_DONEG();
}
void knight_runatk9 ()
{
	float *const qg = qcvm->globals;
	qc::knight_runatk9 ();
	QCPP_DONEG();
}
void knight_runatk10 ()
{
	float *const qg = qcvm->globals;
	qc::knight_runatk10 ();
	QCPP_DONEG();
}
void knight_runatk11 ()
{
	float *const qg = qcvm->globals;
	qc::knight_runatk11 ();
	QCPP_DONEG();
}
void knight_atk1 ()
{
	float *const qg = qcvm->globals;
	qc::knight_atk1 ();
	QCPP_DONEG();
}
void knight_atk2 ()
{
	float *const qg = qcvm->globals;
	qc::knight_atk2 ();
	QCPP_DONEG();
}
void knight_atk3 ()
{
	float *const qg = qcvm->globals;
	qc::knight_atk3 ();
	QCPP_DONEG();
}
void knight_atk4 ()
{
	float *const qg = qcvm->globals;
	qc::knight_atk4 ();
	QCPP_DONEG();
}
void knight_atk5 ()
{
	float *const qg = qcvm->globals;
	qc::knight_atk5 ();
	QCPP_DONEG();
}
void knight_atk6 ()
{
	float *const qg = qcvm->globals;
	qc::knight_atk6 ();
	QCPP_DONEG();
}
void knight_atk7 ()
{
	float *const qg = qcvm->globals;
	qc::knight_atk7 ();
	QCPP_DONEG();
}
void knight_atk8 ()
{
	float *const qg = qcvm->globals;
	qc::knight_atk8 ();
	QCPP_DONEG();
}
void knight_atk9 ()
{
	float *const qg = qcvm->globals;
	qc::knight_atk9 ();
	QCPP_DONEG();
}
void knight_atk10 ()
{
	float *const qg = qcvm->globals;
	qc::knight_atk10 ();
	QCPP_DONEG();
}
void knight_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::knight_pain1 ();
	QCPP_DONEG();
}
void knight_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::knight_pain2 ();
	QCPP_DONEG();
}
void knight_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::knight_pain3 ();
	QCPP_DONEG();
}
void knight_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::knight_painb1 ();
	QCPP_DONEG();
}
void knight_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::knight_painb2 ();
	QCPP_DONEG();
}
void knight_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::knight_painb3 ();
	QCPP_DONEG();
}
void knight_painb4 ()
{
	float *const qg = qcvm->globals;
	qc::knight_painb4 ();
	QCPP_DONEG();
}
void knight_painb5 ()
{
	float *const qg = qcvm->globals;
	qc::knight_painb5 ();
	QCPP_DONEG();
}
void knight_painb6 ()
{
	float *const qg = qcvm->globals;
	qc::knight_painb6 ();
	QCPP_DONEG();
}
void knight_painb7 ()
{
	float *const qg = qcvm->globals;
	qc::knight_painb7 ();
	QCPP_DONEG();
}
void knight_painb8 ()
{
	float *const qg = qcvm->globals;
	qc::knight_painb8 ();
	QCPP_DONEG();
}
void knight_painb9 ()
{
	float *const qg = qcvm->globals;
	qc::knight_painb9 ();
	QCPP_DONEG();
}
void knight_painb10 ()
{
	float *const qg = qcvm->globals;
	qc::knight_painb10 ();
	QCPP_DONEG();
}
void knight_painb11 ()
{
	float *const qg = qcvm->globals;
	qc::knight_painb11 ();
	QCPP_DONEG();
}
void knight_pain ()
{
	float *const qg = qcvm->globals;
	qc::knight_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void knight_bow1 ()
{
	float *const qg = qcvm->globals;
	qc::knight_bow1 ();
	QCPP_DONEG();
}
void knight_bow2 ()
{
	float *const qg = qcvm->globals;
	qc::knight_bow2 ();
	QCPP_DONEG();
}
void knight_bow3 ()
{
	float *const qg = qcvm->globals;
	qc::knight_bow3 ();
	QCPP_DONEG();
}
void knight_bow4 ()
{
	float *const qg = qcvm->globals;
	qc::knight_bow4 ();
	QCPP_DONEG();
}
void knight_bow5 ()
{
	float *const qg = qcvm->globals;
	qc::knight_bow5 ();
	QCPP_DONEG();
}
void knight_bow6 ()
{
	float *const qg = qcvm->globals;
	qc::knight_bow6 ();
	QCPP_DONEG();
}
void knight_bow7 ()
{
	float *const qg = qcvm->globals;
	qc::knight_bow7 ();
	QCPP_DONEG();
}
void knight_bow8 ()
{
	float *const qg = qcvm->globals;
	qc::knight_bow8 ();
	QCPP_DONEG();
}
void knight_bow9 ()
{
	float *const qg = qcvm->globals;
	qc::knight_bow9 ();
	QCPP_DONEG();
}
void knight_bow10 ()
{
	float *const qg = qcvm->globals;
	qc::knight_bow10 ();
	QCPP_DONEG();
}
void knight_die1 ()
{
	float *const qg = qcvm->globals;
	qc::knight_die1 ();
	QCPP_DONEG();
}
void knight_die2 ()
{
	float *const qg = qcvm->globals;
	qc::knight_die2 ();
	QCPP_DONEG();
}
void knight_die3 ()
{
	float *const qg = qcvm->globals;
	qc::knight_die3 ();
	QCPP_DONEG();
}
void knight_die4 ()
{
	float *const qg = qcvm->globals;
	qc::knight_die4 ();
	QCPP_DONEG();
}
void knight_die5 ()
{
	float *const qg = qcvm->globals;
	qc::knight_die5 ();
	QCPP_DONEG();
}
void knight_die6 ()
{
	float *const qg = qcvm->globals;
	qc::knight_die6 ();
	QCPP_DONEG();
}
void knight_die7 ()
{
	float *const qg = qcvm->globals;
	qc::knight_die7 ();
	QCPP_DONEG();
}
void knight_die8 ()
{
	float *const qg = qcvm->globals;
	qc::knight_die8 ();
	QCPP_DONEG();
}
void knight_die9 ()
{
	float *const qg = qcvm->globals;
	qc::knight_die9 ();
	QCPP_DONEG();
}
void knight_die10 ()
{
	float *const qg = qcvm->globals;
	qc::knight_die10 ();
	QCPP_DONEG();
}
void knight_dieb1 ()
{
	float *const qg = qcvm->globals;
	qc::knight_dieb1 ();
	QCPP_DONEG();
}
void knight_dieb2 ()
{
	float *const qg = qcvm->globals;
	qc::knight_dieb2 ();
	QCPP_DONEG();
}
void knight_dieb3 ()
{
	float *const qg = qcvm->globals;
	qc::knight_dieb3 ();
	QCPP_DONEG();
}
void knight_dieb4 ()
{
	float *const qg = qcvm->globals;
	qc::knight_dieb4 ();
	QCPP_DONEG();
}
void knight_dieb5 ()
{
	float *const qg = qcvm->globals;
	qc::knight_dieb5 ();
	QCPP_DONEG();
}
void knight_dieb6 ()
{
	float *const qg = qcvm->globals;
	qc::knight_dieb6 ();
	QCPP_DONEG();
}
void knight_dieb7 ()
{
	float *const qg = qcvm->globals;
	qc::knight_dieb7 ();
	QCPP_DONEG();
}
void knight_dieb8 ()
{
	float *const qg = qcvm->globals;
	qc::knight_dieb8 ();
	QCPP_DONEG();
}
void knight_dieb9 ()
{
	float *const qg = qcvm->globals;
	qc::knight_dieb9 ();
	QCPP_DONEG();
}
void knight_dieb10 ()
{
	float *const qg = qcvm->globals;
	qc::knight_dieb10 ();
	QCPP_DONEG();
}
void knight_dieb11 ()
{
	float *const qg = qcvm->globals;
	qc::knight_dieb11 ();
	QCPP_DONEG();
}
void knight_die ()
{
	float *const qg = qcvm->globals;
	qc::knight_die ();
	QCPP_DONEG();
}
void knight_pause ()
{
	float *const qg = qcvm->globals;
	qc::knight_pause ();
	QCPP_DONEG();
}
void knight_pause1 ()
{
	float *const qg = qcvm->globals;
	qc::knight_pause1 ();
	QCPP_DONEG();
}
void monster_knight ()
{
	float *const qg = qcvm->globals;
	qc::monster_knight ();
	QCPP_DONEG();
}
} // namespace qct
