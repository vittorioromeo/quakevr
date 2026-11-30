// rogue_invis_sw.cpp -- the game code of QuakeC's rogue_invis_sw.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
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
constexpr int solid = 9;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int th_run = 464;
constexpr int delay = 512;
constexpr int th_pain = 467;
constexpr int movetype = 8;
constexpr int health = 48;
constexpr int th_stand = 462;
constexpr int th_walk = 463;
constexpr int th_melee = 466;
constexpr int th_die = 468;
} // namespace fld
namespace qb
{
constexpr int setmodel = 4;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int setsize = 5;
} // namespace qb
} // namespace

namespace qc
{

// rogue_invis_sw.qc:48
void sword_stand1 ()
{
	QCPP_ENTERF(7350, 2);
	// void()    sword_stand1    =[    $stand1,    sword_stand1    ] {ai_stand();};
	QCPP_STATE(0.0f, G->sword_stand1);
	QCPP_CALL(382277, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:67
void sword_run1 ()
{
	QCPP_ENTERF(7351, 5);
	// void()    sword_run1    =[    $runb1,        sword_run2    ]
	QCPP_STATE(1.0f, G->sword_run2);
	// {self.effects = EF_DIMLIGHT; ai_run(14);};
	QSETF(G->self, fld::effects, 382280, G->FL_CLIENT_);
	qc::ai_run(14.0f);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:69
void sword_run2 ()
{
	QCPP_ENTERF(7352, 3);
	// void()  sword_run2  =[  $runb2,     sword_run3  ] {ai_run(14);};
	QCPP_STATE(2.0f, G->sword_run3);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(382287, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:70
void sword_run3 ()
{
	QCPP_ENTERF(7353, 3);
	// void()  sword_run3  =[  $runb3,     sword_run4  ] {ai_run(14);};
	QCPP_STATE(3.0f, G->sword_run4);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(382291, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:71
void sword_run4 ()
{
	QCPP_ENTERF(7354, 3);
	// void()  sword_run4  =[  $runb4,     sword_run5  ] {ai_run(14);};
	QCPP_STATE(4.0f, G->sword_run5);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(382295, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:72
void sword_run5 ()
{
	QCPP_ENTERF(7355, 3);
	// void()  sword_run5  =[  $runb5,     sword_run6  ] {ai_run(14);};
	QCPP_STATE(5.0f, G->sword_run6);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(382299, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:73
void sword_run6 ()
{
	QCPP_ENTERF(7356, 3);
	// void()  sword_run6  =[  $runb6,     sword_run7  ] {ai_run(14);};
	QCPP_STATE(6.0f, G->sword_run7);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(382303, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:74
void sword_run7 ()
{
	QCPP_ENTERF(7357, 3);
	// void()  sword_run7  =[  $runb7,     sword_run8  ] {ai_run(14);};
	QCPP_STATE(7.0f, G->sword_run8);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(382307, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:75
void sword_run8 ()
{
	QCPP_ENTERF(7358, 3);
	// void()  sword_run8  =[  $runb8,     sword_run1  ] {ai_run(14);};
	QCPP_STATE(8.0f, G->sword_run1);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(382311, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:77
void sword_atk1 ()
{
	QCPP_ENTERF(7359, 7);
	// void()    sword_atk1    =[    $attackb1,        sword_atk2    ]
	QCPP_STATE(9.0f, G->sword_atk2);
	// {sound(self,0,"knight/sword1.wav", 1, 1);ai_charge(14);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 0.0f;
	I(OFS_PARM2) = QSTR(54513, "knight/sword1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = 1.0f;
	QCPP_CALL(382319, 5, qct::sound);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(382321, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:79
void sword_atk2 ()
{
	QCPP_ENTERF(7360, 3);
	// void()  sword_atk2  =[  $attackb2,      sword_atk3  ] {ai_charge(14);};
	QCPP_STATE(10.0f, G->sword_atk3);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(382325, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:80
void sword_atk3 ()
{
	QCPP_ENTERF(7361, 3);
	// void()  sword_atk3  =[  $attackb3,      sword_atk4  ] {ai_charge(14);};
	QCPP_STATE(11.0f, G->sword_atk4);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(382329, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:81
void sword_atk4 ()
{
	QCPP_ENTERF(7362, 3);
	// void()  sword_atk4  =[  $attackb4,      sword_atk5  ] {ai_charge(14);};
	QCPP_STATE(12.0f, G->sword_atk5);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(382333, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:82
void sword_atk5 ()
{
	QCPP_ENTERF(7363, 2);
	// void()    sword_atk5    =[    $attackb5,        sword_atk6    ] {ai_melee();};
	QCPP_STATE(13.0f, G->sword_atk6);
	QCPP_CALL(382336, 0, qct::ai_melee);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:83
void sword_atk6 ()
{
	QCPP_ENTERF(7364, 2);
	// void()    sword_atk6    =[    $attackb6,        sword_atk7    ] {ai_melee();};
	QCPP_STATE(14.0f, G->sword_atk7);
	QCPP_CALL(382339, 0, qct::ai_melee);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:84
void sword_atk7 ()
{
	QCPP_ENTERF(7365, 2);
	// void()    sword_atk7    =[    $attackb7,        sword_atk8    ] {ai_melee();};
	QCPP_STATE(15.0f, G->sword_atk8);
	QCPP_CALL(382342, 0, qct::ai_melee);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:85
void sword_atk8 ()
{
	QCPP_ENTERF(7366, 3);
	// void()  sword_atk8  =[  $attackb8,      sword_atk9  ] {ai_charge(14);};
	QCPP_STATE(16.0f, G->sword_atk9);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(382346, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:86
void sword_atk9 ()
{
	QCPP_ENTERF(7367, 3);
	// void()  sword_atk9  =[  $attackb9,      sword_atk10] {ai_charge(14);};
	QCPP_STATE(17.0f, G->sword_atk10);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(382350, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:87
void sword_atk10 ()
{
	QCPP_ENTERF(7368, 3);
	// void()  sword_atk10=[   $attackb10,     sword_run1  ] {ai_charge(14);};
	QCPP_STATE(18.0f, G->sword_run1);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(382354, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:91
void sword_die1 ()
{
	QCPP_ENTERF(7369, 2);
	// void()    sword_die1    =[    $death1,    sword_die2    ] {};
	QCPP_STATE(19.0f, G->sword_die2);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:92
void sword_die2 ()
{
	QCPP_ENTERF(7370, 2);
	// void()    sword_die2    =[    $death2,    sword_die3    ] {};
	QCPP_STATE(20.0f, G->sword_die3);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:93
void sword_die3 ()
{
	QCPP_ENTERF(7371, 4);
	// void()  sword_die3  =[  $death3,    sword_die4  ]
	QCPP_STATE(21.0f, G->sword_die4);
	// {self.solid = SOLID_NOT;};
	QSETF(G->self, fld::solid, 382361, 0.0f);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:95
void sword_die4 ()
{
	QCPP_ENTERF(7372, 2);
	// void()    sword_die4    =[    $death4,    sword_die5    ] {};
	QCPP_STATE(22.0f, G->sword_die5);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:96
void sword_die5 ()
{
	QCPP_ENTERF(7373, 2);
	// void()    sword_die5    =[    $death5,    sword_die6    ] {};
	QCPP_STATE(23.0f, G->sword_die6);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:97
void sword_die6 ()
{
	QCPP_ENTERF(7374, 2);
	// void()    sword_die6    =[    $death6,    sword_die7    ] {};
	QCPP_STATE(24.0f, G->sword_die7);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:98
void sword_die7 ()
{
	QCPP_ENTERF(7375, 7);
	// void()    sword_die7    =[    $death7,    sword_die8    ]
	QCPP_STATE(25.0f, G->sword_die8);
	// { sound(self, 1, "player/axhit2.wav", 0.5, ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 1.0f;
	I(OFS_PARM2) = QSTR(53747, "player/axhit2.wav");
	F(OFS_PARM3) = 0.5f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(382376, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:100
void sword_die8 ()
{
	QCPP_ENTERF(7376, 2);
	// void()    sword_die8    =[    $death8,    sword_die9    ] {};
	QCPP_STATE(26.0f, G->sword_die9);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:101
void sword_die9 ()
{
	QCPP_ENTERF(7377, 2);
	// void()    sword_die9    =[    $death9,    sword_die10] {};
	QCPP_STATE(27.0f, G->sword_die10);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:102
void sword_die10 ()
{
	QCPP_ENTERF(7378, 2);
	// void()  sword_die10=[   $death10,   sword_die10] {};
	QCPP_STATE(28.0f, G->sword_die10);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:104
void sword_dieb1 ()
{
	QCPP_ENTERF(7379, 2);
	// void()    sword_dieb1    =[    $deathb1,    sword_dieb2    ] {};
	QCPP_STATE(29.0f, G->sword_dieb2);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:105
void sword_dieb2 ()
{
	QCPP_ENTERF(7380, 2);
	// void()    sword_dieb2    =[    $deathb2,    sword_dieb3    ] {};
	QCPP_STATE(30.0f, G->sword_dieb3);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:106
void sword_dieb3 ()
{
	QCPP_ENTERF(7381, 4);
	// void()  sword_dieb3 =[  $deathb3,   sword_dieb4 ]
	QCPP_STATE(31.0f, G->sword_dieb4);
	// {self.solid = SOLID_NOT;};
	QSETF(G->self, fld::solid, 382389, 0.0f);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:108
void sword_dieb4 ()
{
	QCPP_ENTERF(7382, 2);
	// void()    sword_dieb4    =[    $deathb4,    sword_dieb5    ] {};
	QCPP_STATE(32.0f, G->sword_dieb5);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:109
void sword_dieb5 ()
{
	QCPP_ENTERF(7383, 2);
	// void()    sword_dieb5    =[    $deathb5,    sword_dieb6    ] {};
	QCPP_STATE(33.0f, G->sword_dieb6);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:110
void sword_dieb6 ()
{
	QCPP_ENTERF(7384, 2);
	// void()    sword_dieb6    =[    $deathb6,    sword_dieb7    ] {};
	QCPP_STATE(34.0f, G->sword_dieb7);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:111
void sword_dieb7 ()
{
	QCPP_ENTERF(7385, 7);
	// void()    sword_dieb7    =[    $deathb7,    sword_dieb8    ]
	QCPP_STATE(35.0f, G->sword_dieb8);
	// { sound(self, 1, "player/axhit2.wav", 0.5, ATTN_NORM); };
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = 1.0f;
	I(OFS_PARM2) = QSTR(53747, "player/axhit2.wav");
	F(OFS_PARM3) = 0.5f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(382404, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:113
void sword_dieb8 ()
{
	QCPP_ENTERF(7386, 2);
	// void()    sword_dieb8    =[    $deathb8,    sword_dieb9    ] {};
	QCPP_STATE(36.0f, G->sword_dieb9);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:114
void sword_dieb9 ()
{
	QCPP_ENTERF(7387, 2);
	// void()    sword_dieb9    =[    $deathb9,    sword_dieb10] {};
	QCPP_STATE(37.0f, G->sword_dieb10);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:115
void sword_dieb10 ()
{
	QCPP_ENTERF(7388, 2);
	// void()    sword_dieb10 = [ $deathb10,    sword_dieb11] {};
	QCPP_STATE(38.0f, G->sword_dieb11);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:116
void sword_dieb11 ()
{
	QCPP_ENTERF(7389, 2);
	// void()    sword_dieb11 = [ $deathb11,    sword_dieb11] {};
	QCPP_STATE(39.0f, G->sword_dieb11);
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:119
void sword_die ()
{
	QCPP_ENTERF(7390, 3);
	int t0;
	// self.effects=0;
	QSETF(G->self, fld::effects, 382414, 0.0f);
	// if(VR_ADMelee_PhantomDrop())
	t0 = QI(qc::VR_ADMelee_PhantomDrop() != 0.0f);
	if (t0)
	{
		// self.solid = SOLID_NOT;
		QSETF(G->self, fld::solid, 382419, 0.0f);
		// setmodel(self, "");
		QBUILTIN(qb::setmodel, G->self, QSTR(53425, ""));
		// self.think = SUB_Remove;
		QSETI(G->self, fld::think, 382424, G->SUB_Remove);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 382427, G->time + 0.100000001f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(random() < 0.5)
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		// sword_die1();
		qc::sword_die1();
		// };
		QCPP_LEAVE(); return;
	}
	// sword_dieb1();
	qc::sword_dieb1();
	// };
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:138
void sword_pause ()
{
	QCPP_ENTERF(7391, 11);
	// self.th_run = sword_run1;
	QSETI(G->self, fld::th_run, 382437, G->sword_run1);
	// self.think = sword_run1;
	QSETI(G->self, fld::think, 382439, G->sword_run1);
	// self.nextthink = time + self.delay;
	QSETF(G->self, fld::nextthink, 382443, G->time + E(G->self)->delay);
	// self.delay = 0;
	QSETF(G->self, fld::delay, 382445, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_invis_sw.qc:146
void sword_pain (int, float)
{
	QCPP_ENTERF(7392, 12);
	// self.th_run = sword_run1;
	QSETI(G->self, fld::th_run, 382448, G->sword_run1);
	// self.think = sword_run1;
	QSETI(G->self, fld::think, 382450, G->sword_run1);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 382453, G->time + 0.100000001f);
	// self.delay = 0;
	QSETF(G->self, fld::delay, 382455, 0.0f);
	// self.th_pain = SUB_NullPain;
	QSETI(G->self, fld::th_pain, 382457, G->SUB_NullPain);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED monster_sword (1 0 0) (-16 -16 -24) (16 16 40) Ambush
The Invisible Swordsman

delay - seconds after first sighting before it attacks (default 10)
*/
// rogue_invis_sw.qc:160
void monster_sword ()
{
	QCPP_ENTERF(7393, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/sword.mdl", "sound/knight/ksight.wav", "sound/knight/sword1.wav", "sound/player/axhit2.wav"), "Rogue")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(53587, "progs/sword.mdl"), QSTR(62393, "sound/knight/ksight.wav"), QSTR(62394, "sound/knight/sword1.wav"), QSTR(62395, "sound/player/axhit2.wav")), QSTR(62305, "Rogue"));
	if (!QI(t0))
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
	// precache_model("progs/sword.mdl");
	QBUILTIN(qb::precache_model, QSTR(53587, "progs/sword.mdl"));
	// precache_sound("knight/sword1.wav");
	QBUILTIN(qb::precache_sound, QSTR(54513, "knight/sword1.wav"));
	// precache_sound("knight/ksight.wav");
	QBUILTIN(qb::precache_sound, QSTR(53629, "knight/ksight.wav"));
	// precache_sound("player/axhit2.wav");
	QBUILTIN(qb::precache_sound, QSTR(53747, "player/axhit2.wav"));
	// if(cvar_hget(cvarh_vr_admelee_drops))
	t0 = qbi::cvar_hget(G->cvarh_vr_admelee_drops) != 0.0f;
	if (QI(t0))
	{
		// VR_ADMelee_Ensure(VR_ADMELEE_PHANTOM); // (the sword it falls as: made and precached now)
		qc::VR_ADMelee_Ensure(G->AID_PLASMA_);
	}
	// monster_add_to_counter();
	qc::monster_add_to_counter();
	// self.solid = SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 382491, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 382493, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/sword.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(53587, "progs/sword.mdl"));
	// setsize(self, '-16 -16 -24', '16 16 40');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 40.0f));
	// self.health = 150;  // 75;
	QSETF(G->self, fld::health, 382502, 150.0f);
	// if(!self.delay)
	if (!QI(E(G->self)->delay))
	{
		// self.delay = 10;
		QSETF(G->self, fld::delay, 382506, 10.0f);
	}
	// self.th_stand = sword_stand1;
	QSETI(G->self, fld::th_stand, 382508, G->sword_stand1);
	// self.th_walk = sword_stand1;
	QSETI(G->self, fld::th_walk, 382510, G->sword_stand1);
	// self.th_run = sword_pause;
	QSETI(G->self, fld::th_run, 382512, G->sword_pause);
	// self.th_melee = sword_atk1;
	QSETI(G->self, fld::th_melee, 382514, G->sword_atk1);
	// self.th_die = sword_die;
	QSETI(G->self, fld::th_die, 382516, G->sword_die);
	// self.th_pain = sword_pain;
	QSETI(G->self, fld::th_pain, 382518, G->sword_pain);
	// walkmonster_start();
	qc::walkmonster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void sword_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::sword_stand1 ();
	QCPP_DONEG();
}
void sword_run1 ()
{
	float *const qg = qcvm->globals;
	qc::sword_run1 ();
	QCPP_DONEG();
}
void sword_run2 ()
{
	float *const qg = qcvm->globals;
	qc::sword_run2 ();
	QCPP_DONEG();
}
void sword_run3 ()
{
	float *const qg = qcvm->globals;
	qc::sword_run3 ();
	QCPP_DONEG();
}
void sword_run4 ()
{
	float *const qg = qcvm->globals;
	qc::sword_run4 ();
	QCPP_DONEG();
}
void sword_run5 ()
{
	float *const qg = qcvm->globals;
	qc::sword_run5 ();
	QCPP_DONEG();
}
void sword_run6 ()
{
	float *const qg = qcvm->globals;
	qc::sword_run6 ();
	QCPP_DONEG();
}
void sword_run7 ()
{
	float *const qg = qcvm->globals;
	qc::sword_run7 ();
	QCPP_DONEG();
}
void sword_run8 ()
{
	float *const qg = qcvm->globals;
	qc::sword_run8 ();
	QCPP_DONEG();
}
void sword_atk1 ()
{
	float *const qg = qcvm->globals;
	qc::sword_atk1 ();
	QCPP_DONEG();
}
void sword_atk2 ()
{
	float *const qg = qcvm->globals;
	qc::sword_atk2 ();
	QCPP_DONEG();
}
void sword_atk3 ()
{
	float *const qg = qcvm->globals;
	qc::sword_atk3 ();
	QCPP_DONEG();
}
void sword_atk4 ()
{
	float *const qg = qcvm->globals;
	qc::sword_atk4 ();
	QCPP_DONEG();
}
void sword_atk5 ()
{
	float *const qg = qcvm->globals;
	qc::sword_atk5 ();
	QCPP_DONEG();
}
void sword_atk6 ()
{
	float *const qg = qcvm->globals;
	qc::sword_atk6 ();
	QCPP_DONEG();
}
void sword_atk7 ()
{
	float *const qg = qcvm->globals;
	qc::sword_atk7 ();
	QCPP_DONEG();
}
void sword_atk8 ()
{
	float *const qg = qcvm->globals;
	qc::sword_atk8 ();
	QCPP_DONEG();
}
void sword_atk9 ()
{
	float *const qg = qcvm->globals;
	qc::sword_atk9 ();
	QCPP_DONEG();
}
void sword_atk10 ()
{
	float *const qg = qcvm->globals;
	qc::sword_atk10 ();
	QCPP_DONEG();
}
void sword_die1 ()
{
	float *const qg = qcvm->globals;
	qc::sword_die1 ();
	QCPP_DONEG();
}
void sword_die2 ()
{
	float *const qg = qcvm->globals;
	qc::sword_die2 ();
	QCPP_DONEG();
}
void sword_die3 ()
{
	float *const qg = qcvm->globals;
	qc::sword_die3 ();
	QCPP_DONEG();
}
void sword_die4 ()
{
	float *const qg = qcvm->globals;
	qc::sword_die4 ();
	QCPP_DONEG();
}
void sword_die5 ()
{
	float *const qg = qcvm->globals;
	qc::sword_die5 ();
	QCPP_DONEG();
}
void sword_die6 ()
{
	float *const qg = qcvm->globals;
	qc::sword_die6 ();
	QCPP_DONEG();
}
void sword_die7 ()
{
	float *const qg = qcvm->globals;
	qc::sword_die7 ();
	QCPP_DONEG();
}
void sword_die8 ()
{
	float *const qg = qcvm->globals;
	qc::sword_die8 ();
	QCPP_DONEG();
}
void sword_die9 ()
{
	float *const qg = qcvm->globals;
	qc::sword_die9 ();
	QCPP_DONEG();
}
void sword_die10 ()
{
	float *const qg = qcvm->globals;
	qc::sword_die10 ();
	QCPP_DONEG();
}
void sword_dieb1 ()
{
	float *const qg = qcvm->globals;
	qc::sword_dieb1 ();
	QCPP_DONEG();
}
void sword_dieb2 ()
{
	float *const qg = qcvm->globals;
	qc::sword_dieb2 ();
	QCPP_DONEG();
}
void sword_dieb3 ()
{
	float *const qg = qcvm->globals;
	qc::sword_dieb3 ();
	QCPP_DONEG();
}
void sword_dieb4 ()
{
	float *const qg = qcvm->globals;
	qc::sword_dieb4 ();
	QCPP_DONEG();
}
void sword_dieb5 ()
{
	float *const qg = qcvm->globals;
	qc::sword_dieb5 ();
	QCPP_DONEG();
}
void sword_dieb6 ()
{
	float *const qg = qcvm->globals;
	qc::sword_dieb6 ();
	QCPP_DONEG();
}
void sword_dieb7 ()
{
	float *const qg = qcvm->globals;
	qc::sword_dieb7 ();
	QCPP_DONEG();
}
void sword_dieb8 ()
{
	float *const qg = qcvm->globals;
	qc::sword_dieb8 ();
	QCPP_DONEG();
}
void sword_dieb9 ()
{
	float *const qg = qcvm->globals;
	qc::sword_dieb9 ();
	QCPP_DONEG();
}
void sword_dieb10 ()
{
	float *const qg = qcvm->globals;
	qc::sword_dieb10 ();
	QCPP_DONEG();
}
void sword_dieb11 ()
{
	float *const qg = qcvm->globals;
	qc::sword_dieb11 ();
	QCPP_DONEG();
}
void sword_die ()
{
	float *const qg = qcvm->globals;
	qc::sword_die ();
	QCPP_DONEG();
}
void sword_pause ()
{
	float *const qg = qcvm->globals;
	qc::sword_pause ();
	QCPP_DONEG();
}
void sword_pain ()
{
	float *const qg = qcvm->globals;
	qc::sword_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void monster_sword ()
{
	float *const qg = qcvm->globals;
	qc::monster_sword ();
	QCPP_DONEG();
}
} // namespace qct
