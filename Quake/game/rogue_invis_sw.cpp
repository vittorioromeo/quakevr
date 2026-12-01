// rogue_invis_sw.cpp -- the game code of QuakeC's rogue_invis_sw.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "gview/rogue_invis_sw.h"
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
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int sword_stand1 = 7350;
constexpr int sword_run1 = 7351;
constexpr int sword_run2 = 7352;
constexpr int sword_run3 = 7353;
constexpr int sword_run4 = 7354;
constexpr int sword_run5 = 7355;
constexpr int sword_run6 = 7356;
constexpr int sword_run7 = 7357;
constexpr int sword_run8 = 7358;
constexpr int sword_atk1 = 7359;
constexpr int sword_atk2 = 7360;
constexpr int sword_atk3 = 7361;
constexpr int sword_atk4 = 7362;
constexpr int sword_atk5 = 7363;
constexpr int sword_atk6 = 7364;
constexpr int sword_atk7 = 7365;
constexpr int sword_atk8 = 7366;
constexpr int sword_atk9 = 7367;
constexpr int sword_atk10 = 7368;
constexpr int sword_die1 = 7369;
constexpr int sword_die2 = 7370;
constexpr int sword_die3 = 7371;
constexpr int sword_die4 = 7372;
constexpr int sword_die5 = 7373;
constexpr int sword_die6 = 7374;
constexpr int sword_die7 = 7375;
constexpr int sword_die8 = 7376;
constexpr int sword_die9 = 7377;
constexpr int sword_die10 = 7378;
constexpr int sword_dieb1 = 7379;
constexpr int sword_dieb2 = 7380;
constexpr int sword_dieb3 = 7381;
constexpr int sword_dieb4 = 7382;
constexpr int sword_dieb5 = 7383;
constexpr int sword_dieb6 = 7384;
constexpr int sword_dieb7 = 7385;
constexpr int sword_dieb8 = 7386;
constexpr int sword_dieb9 = 7387;
constexpr int sword_dieb10 = 7388;
constexpr int sword_dieb11 = 7389;
constexpr int sword_die = 7390;
constexpr int sword_pause = 7391;
constexpr int sword_pain = 7392;
constexpr int monster_sword = 7393;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm knight_ksight_wav {53629}; // "knight/ksight.wav"
constexpr game::StrImm knight_sword1_wav {54513}; // "knight/sword1.wav"
constexpr game::StrImm player_axhit2_wav {53747}; // "player/axhit2.wav"
constexpr game::StrImm progs_sword_mdl {53587}; // "progs/sword.mdl"
constexpr game::StrImm rogue {62305}; // "Rogue"
constexpr game::StrImm sound_knight_ksight_wav {62393}; // "sound/knight/ksight.wav"
constexpr game::StrImm sound_knight_sword1_wav {62394}; // "sound/knight/sword1.wav"
constexpr game::StrImm sound_player_axhit2_wav {62395}; // "sound/player/axhit2.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_invis_sw.qc:48
void sword_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_stand1);
	// void()    sword_stand1    =[    $stand1,    sword_stand1    ] {ai_stand();};
	game::self ().state (0.0f, G->sword_stand1);
	qc::ai_stand ();
}

// rogue_invis_sw.qc:67
void sword_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_run1);
	// void()    sword_run1    =[    $runb1,        sword_run2    ]
	game::self ().state (1.0f, G->sword_run2);
	// {self.effects = EF_DIMLIGHT; ai_run(14);};
	game::self ().set (&qfields::effects, G->FL_CLIENT_);
	qc::ai_run (14.0f);
}

// rogue_invis_sw.qc:69
void sword_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_run2);
	// void()  sword_run2  =[  $runb2,     sword_run3  ] {ai_run(14);};
	game::self ().state (2.0f, G->sword_run3);
	qc::ai_run (14.0f);
}

// rogue_invis_sw.qc:70
void sword_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_run3);
	// void()  sword_run3  =[  $runb3,     sword_run4  ] {ai_run(14);};
	game::self ().state (3.0f, G->sword_run4);
	qc::ai_run (14.0f);
}

// rogue_invis_sw.qc:71
void sword_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_run4);
	// void()  sword_run4  =[  $runb4,     sword_run5  ] {ai_run(14);};
	game::self ().state (4.0f, G->sword_run5);
	qc::ai_run (14.0f);
}

// rogue_invis_sw.qc:72
void sword_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_run5);
	// void()  sword_run5  =[  $runb5,     sword_run6  ] {ai_run(14);};
	game::self ().state (5.0f, G->sword_run6);
	qc::ai_run (14.0f);
}

// rogue_invis_sw.qc:73
void sword_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_run6);
	// void()  sword_run6  =[  $runb6,     sword_run7  ] {ai_run(14);};
	game::self ().state (6.0f, G->sword_run7);
	qc::ai_run (14.0f);
}

// rogue_invis_sw.qc:74
void sword_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_run7);
	// void()  sword_run7  =[  $runb7,     sword_run8  ] {ai_run(14);};
	game::self ().state (7.0f, G->sword_run8);
	qc::ai_run (14.0f);
}

// rogue_invis_sw.qc:75
void sword_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_run8);
	// void()  sword_run8  =[  $runb8,     sword_run1  ] {ai_run(14);};
	game::self ().state (8.0f, G->sword_run1);
	qc::ai_run (14.0f);
}

// rogue_invis_sw.qc:77
void sword_atk1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_atk1);
	// void()    sword_atk1    =[    $attackb1,        sword_atk2    ]
	self.state (9.0f, G->sword_atk2);
	// {sound(self,0,"knight/sword1.wav", 1, 1);ai_charge(14);};
	qc::sound (self, 0.0f, qstr::knight_sword1_wav, 1.0f, 1.0f);
	qc::ai_charge (self, 14.0f);
}

// rogue_invis_sw.qc:79
void sword_atk2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_atk2);
	// void()  sword_atk2  =[  $attackb2,      sword_atk3  ] {ai_charge(14);};
	self.state (10.0f, G->sword_atk3);
	qc::ai_charge (self, 14.0f);
}

// rogue_invis_sw.qc:80
void sword_atk3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_atk3);
	// void()  sword_atk3  =[  $attackb3,      sword_atk4  ] {ai_charge(14);};
	self.state (11.0f, G->sword_atk4);
	qc::ai_charge (self, 14.0f);
}

// rogue_invis_sw.qc:81
void sword_atk4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_atk4);
	// void()  sword_atk4  =[  $attackb4,      sword_atk5  ] {ai_charge(14);};
	self.state (12.0f, G->sword_atk5);
	qc::ai_charge (self, 14.0f);
}

// rogue_invis_sw.qc:82
void sword_atk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_atk5);
	// void()    sword_atk5    =[    $attackb5,        sword_atk6    ] {ai_melee();};
	game::self ().state (13.0f, G->sword_atk6);
	qc::ai_melee ();
}

// rogue_invis_sw.qc:83
void sword_atk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_atk6);
	// void()    sword_atk6    =[    $attackb6,        sword_atk7    ] {ai_melee();};
	game::self ().state (14.0f, G->sword_atk7);
	qc::ai_melee ();
}

// rogue_invis_sw.qc:84
void sword_atk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_atk7);
	// void()    sword_atk7    =[    $attackb7,        sword_atk8    ] {ai_melee();};
	game::self ().state (15.0f, G->sword_atk8);
	qc::ai_melee ();
}

// rogue_invis_sw.qc:85
void sword_atk8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_atk8);
	// void()  sword_atk8  =[  $attackb8,      sword_atk9  ] {ai_charge(14);};
	self.state (16.0f, G->sword_atk9);
	qc::ai_charge (self, 14.0f);
}

// rogue_invis_sw.qc:86
void sword_atk9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_atk9);
	// void()  sword_atk9  =[  $attackb9,      sword_atk10] {ai_charge(14);};
	self.state (17.0f, G->sword_atk10);
	qc::ai_charge (self, 14.0f);
}

// rogue_invis_sw.qc:87
void sword_atk10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_atk10);
	// void()  sword_atk10=[   $attackb10,     sword_run1  ] {ai_charge(14);};
	self.state (18.0f, G->sword_run1);
	qc::ai_charge (self, 14.0f);
}

// rogue_invis_sw.qc:91
void sword_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_die1);
	// void()    sword_die1    =[    $death1,    sword_die2    ] {};
	game::self ().state (19.0f, G->sword_die2);
}

// rogue_invis_sw.qc:92
void sword_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_die2);
	// void()    sword_die2    =[    $death2,    sword_die3    ] {};
	game::self ().state (20.0f, G->sword_die3);
}

// rogue_invis_sw.qc:93
void sword_die3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_die3);
	// void()  sword_die3  =[  $death3,    sword_die4  ]
	self.state (21.0f, G->sword_die4);
	// {self.solid = SOLID_NOT;};
	self.set (&qfields::solid, 0.0f);
}

// rogue_invis_sw.qc:95
void sword_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_die4);
	// void()    sword_die4    =[    $death4,    sword_die5    ] {};
	game::self ().state (22.0f, G->sword_die5);
}

// rogue_invis_sw.qc:96
void sword_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_die5);
	// void()    sword_die5    =[    $death5,    sword_die6    ] {};
	game::self ().state (23.0f, G->sword_die6);
}

// rogue_invis_sw.qc:97
void sword_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_die6);
	// void()    sword_die6    =[    $death6,    sword_die7    ] {};
	game::self ().state (24.0f, G->sword_die7);
}

// rogue_invis_sw.qc:98
void sword_die7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_die7);
	// void()    sword_die7    =[    $death7,    sword_die8    ]
	self.state (25.0f, G->sword_die8);
	// { sound(self, 1, "player/axhit2.wav", 0.5, ATTN_NORM);};
	qc::sound (self, 1.0f, qstr::player_axhit2_wav, 0.5f, G->TRUE_);
}

// rogue_invis_sw.qc:100
void sword_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_die8);
	// void()    sword_die8    =[    $death8,    sword_die9    ] {};
	game::self ().state (26.0f, G->sword_die9);
}

// rogue_invis_sw.qc:101
void sword_die9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_die9);
	// void()    sword_die9    =[    $death9,    sword_die10] {};
	game::self ().state (27.0f, G->sword_die10);
}

// rogue_invis_sw.qc:102
void sword_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_die10);
	// void()  sword_die10=[   $death10,   sword_die10] {};
	game::self ().state (28.0f, G->sword_die10);
}

// rogue_invis_sw.qc:104
void sword_dieb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_dieb1);
	// void()    sword_dieb1    =[    $deathb1,    sword_dieb2    ] {};
	game::self ().state (29.0f, G->sword_dieb2);
}

// rogue_invis_sw.qc:105
void sword_dieb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_dieb2);
	// void()    sword_dieb2    =[    $deathb2,    sword_dieb3    ] {};
	game::self ().state (30.0f, G->sword_dieb3);
}

// rogue_invis_sw.qc:106
void sword_dieb3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_dieb3);
	// void()  sword_dieb3 =[  $deathb3,   sword_dieb4 ]
	self.state (31.0f, G->sword_dieb4);
	// {self.solid = SOLID_NOT;};
	self.set (&qfields::solid, 0.0f);
}

// rogue_invis_sw.qc:108
void sword_dieb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_dieb4);
	// void()    sword_dieb4    =[    $deathb4,    sword_dieb5    ] {};
	game::self ().state (32.0f, G->sword_dieb5);
}

// rogue_invis_sw.qc:109
void sword_dieb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_dieb5);
	// void()    sword_dieb5    =[    $deathb5,    sword_dieb6    ] {};
	game::self ().state (33.0f, G->sword_dieb6);
}

// rogue_invis_sw.qc:110
void sword_dieb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_dieb6);
	// void()    sword_dieb6    =[    $deathb6,    sword_dieb7    ] {};
	game::self ().state (34.0f, G->sword_dieb7);
}

// rogue_invis_sw.qc:111
void sword_dieb7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_dieb7);
	// void()    sword_dieb7    =[    $deathb7,    sword_dieb8    ]
	self.state (35.0f, G->sword_dieb8);
	// { sound(self, 1, "player/axhit2.wav", 0.5, ATTN_NORM); };
	qc::sound (self, 1.0f, qstr::player_axhit2_wav, 0.5f, G->TRUE_);
}

// rogue_invis_sw.qc:113
void sword_dieb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_dieb8);
	// void()    sword_dieb8    =[    $deathb8,    sword_dieb9    ] {};
	game::self ().state (36.0f, G->sword_dieb9);
}

// rogue_invis_sw.qc:114
void sword_dieb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_dieb9);
	// void()    sword_dieb9    =[    $deathb9,    sword_dieb10] {};
	game::self ().state (37.0f, G->sword_dieb10);
}

// rogue_invis_sw.qc:115
void sword_dieb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_dieb10);
	// void()    sword_dieb10 = [ $deathb10,    sword_dieb11] {};
	game::self ().state (38.0f, G->sword_dieb11);
}

// rogue_invis_sw.qc:116
void sword_dieb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_dieb11);
	// void()    sword_dieb11 = [ $deathb11,    sword_dieb11] {};
	game::self ().state (39.0f, G->sword_dieb11);
}

// rogue_invis_sw.qc:119
void sword_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_die);
	int t0;
	// self.effects=0;
	self.set (&qfields::effects, 0.0f);
	// if(VR_ADMelee_PhantomDrop())
	t0 = QI (qc::VR_ADMelee_PhantomDrop (self) != 0.0f);
	if (t0)
	{
		// self.solid = SOLID_NOT;
		self.set (&qfields::solid, 0.0f);
		// setmodel(self, "");
		bi::setmodel (self, qstr::empty);
		// self.think = SUB_Remove;
		self.set (&qfields::think, G->SUB_Remove);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// return;
		return;
	}
	// if(random() < 0.5)
	t0 = QI (qbi::random () < 0.5f);
	if (t0)
	{
		// sword_die1();
		qc::sword_die1 ();
		// };
		return;
	}
	// sword_dieb1();
	qc::sword_dieb1 ();
	// };
}

// rogue_invis_sw.qc:138
void sword_pause (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_pause);
	// self.th_run = sword_run1;
	self.set (&qfields::th_run, G->sword_run1);
	// self.think = sword_run1;
	self.set (&qfields::think, G->sword_run1);
	// self.nextthink = time + self.delay;
	self.set (&qfields::nextthink, G->time + self->delay);
	// self.delay = 0;
	self.set (&qfields::delay, 0.0f);
	// };
}

// rogue_invis_sw.qc:146
void sword_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sword_pain);
	// self.th_run = sword_run1;
	self.set (&qfields::th_run, G->sword_run1);
	// self.think = sword_run1;
	self.set (&qfields::think, G->sword_run1);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.delay = 0;
	self.set (&qfields::delay, 0.0f);
	// self.th_pain = SUB_NullPain;
	self.set (&qfields::th_pain, G->SUB_NullPain);
	// };
}

/*QUAKED monster_sword (1 0 0) (-16 -16 -24) (16 16 40) Ambush
The Invisible Swordsman

delay - seconds after first sighting before it attacks (default 10)
*/
// rogue_invis_sw.qc:160
void monster_sword (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_sword);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/sword.mdl", "sound/knight/ksight.wav", "sound/knight/sword1.wav", "sound/player/axhit2.wav"), "Rogue")) { return; }
	t0 = qc::VR_Pack_RequireSpawn (self,
	                               qc::VR_Has4 (qstr::progs_sword_mdl,
	                                            qstr::sound_knight_ksight_wav,
	                                            qstr::sound_knight_sword1_wav,
	                                            qstr::sound_player_axhit2_wav),
	                               qstr::rogue);
	if (!QI (t0))
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// precache_model("progs/sword.mdl");
	bi::precache_model (qstr::progs_sword_mdl);
	// precache_sound("knight/sword1.wav");
	bi::precache_sound (qstr::knight_sword1_wav);
	// precache_sound("knight/ksight.wav");
	bi::precache_sound (qstr::knight_ksight_wav);
	// precache_sound("player/axhit2.wav");
	bi::precache_sound (qstr::player_axhit2_wav);
	// if(cvar_hget(cvarh_vr_admelee_drops))
	t0 = qbi::cvar_hget (G->cvarh_vr_admelee_drops) != 0.0f;
	if (QI (t0))
	{
		// VR_ADMelee_Ensure(VR_ADMELEE_PHANTOM); // (the sword it falls as: made and precached now)
		qc::VR_ADMelee_Ensure (G->AID_PLASMA_);
	}
	// monster_add_to_counter();
	qc::monster_add_to_counter (self);
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/sword.mdl");
	bi::setmodel (self, qstr::progs_sword_mdl);
	// setsize(self, '-16 -16 -24', '16 16 40');
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 40.0f));
	// self.health = 150;  // 75;
	self.set (&qfields::health, 150.0f);
	// if(!self.delay)
	if (!QI (self->delay))
	{
		// self.delay = 10;
		self.set (&qfields::delay, 10.0f);
	}
	// self.th_stand = sword_stand1;
	self.set (&qfields::th_stand, G->sword_stand1);
	// self.th_walk = sword_stand1;
	self.set (&qfields::th_walk, G->sword_stand1);
	// self.th_run = sword_pause;
	self.set (&qfields::th_run, G->sword_pause);
	// self.th_melee = sword_atk1;
	self.set (&qfields::th_melee, G->sword_atk1);
	// self.th_die = sword_die;
	self.set (&qfields::th_die, G->sword_die);
	// self.th_pain = sword_pain;
	self.set (&qfields::th_pain, G->sword_pain);
	// walkmonster_start();
	qc::walkmonster_start (self);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void sword_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::sword_stand1 ();
	QCPP_DONEG ();
}
void sword_run1 ()
{
	float* const qg = qcvm->globals;
	qc::sword_run1 ();
	QCPP_DONEG ();
}
void sword_run2 ()
{
	float* const qg = qcvm->globals;
	qc::sword_run2 ();
	QCPP_DONEG ();
}
void sword_run3 ()
{
	float* const qg = qcvm->globals;
	qc::sword_run3 ();
	QCPP_DONEG ();
}
void sword_run4 ()
{
	float* const qg = qcvm->globals;
	qc::sword_run4 ();
	QCPP_DONEG ();
}
void sword_run5 ()
{
	float* const qg = qcvm->globals;
	qc::sword_run5 ();
	QCPP_DONEG ();
}
void sword_run6 ()
{
	float* const qg = qcvm->globals;
	qc::sword_run6 ();
	QCPP_DONEG ();
}
void sword_run7 ()
{
	float* const qg = qcvm->globals;
	qc::sword_run7 ();
	QCPP_DONEG ();
}
void sword_run8 ()
{
	float* const qg = qcvm->globals;
	qc::sword_run8 ();
	QCPP_DONEG ();
}
void sword_atk1 ()
{
	float* const qg = qcvm->globals;
	qc::sword_atk1 (game::self ());
	QCPP_DONEG ();
}
void sword_atk2 ()
{
	float* const qg = qcvm->globals;
	qc::sword_atk2 (game::self ());
	QCPP_DONEG ();
}
void sword_atk3 ()
{
	float* const qg = qcvm->globals;
	qc::sword_atk3 (game::self ());
	QCPP_DONEG ();
}
void sword_atk4 ()
{
	float* const qg = qcvm->globals;
	qc::sword_atk4 (game::self ());
	QCPP_DONEG ();
}
void sword_atk5 ()
{
	float* const qg = qcvm->globals;
	qc::sword_atk5 ();
	QCPP_DONEG ();
}
void sword_atk6 ()
{
	float* const qg = qcvm->globals;
	qc::sword_atk6 ();
	QCPP_DONEG ();
}
void sword_atk7 ()
{
	float* const qg = qcvm->globals;
	qc::sword_atk7 ();
	QCPP_DONEG ();
}
void sword_atk8 ()
{
	float* const qg = qcvm->globals;
	qc::sword_atk8 (game::self ());
	QCPP_DONEG ();
}
void sword_atk9 ()
{
	float* const qg = qcvm->globals;
	qc::sword_atk9 (game::self ());
	QCPP_DONEG ();
}
void sword_atk10 ()
{
	float* const qg = qcvm->globals;
	qc::sword_atk10 (game::self ());
	QCPP_DONEG ();
}
void sword_die1 ()
{
	float* const qg = qcvm->globals;
	qc::sword_die1 ();
	QCPP_DONEG ();
}
void sword_die2 ()
{
	float* const qg = qcvm->globals;
	qc::sword_die2 ();
	QCPP_DONEG ();
}
void sword_die3 ()
{
	float* const qg = qcvm->globals;
	qc::sword_die3 (game::self ());
	QCPP_DONEG ();
}
void sword_die4 ()
{
	float* const qg = qcvm->globals;
	qc::sword_die4 ();
	QCPP_DONEG ();
}
void sword_die5 ()
{
	float* const qg = qcvm->globals;
	qc::sword_die5 ();
	QCPP_DONEG ();
}
void sword_die6 ()
{
	float* const qg = qcvm->globals;
	qc::sword_die6 ();
	QCPP_DONEG ();
}
void sword_die7 ()
{
	float* const qg = qcvm->globals;
	qc::sword_die7 (game::self ());
	QCPP_DONEG ();
}
void sword_die8 ()
{
	float* const qg = qcvm->globals;
	qc::sword_die8 ();
	QCPP_DONEG ();
}
void sword_die9 ()
{
	float* const qg = qcvm->globals;
	qc::sword_die9 ();
	QCPP_DONEG ();
}
void sword_die10 ()
{
	float* const qg = qcvm->globals;
	qc::sword_die10 ();
	QCPP_DONEG ();
}
void sword_dieb1 ()
{
	float* const qg = qcvm->globals;
	qc::sword_dieb1 ();
	QCPP_DONEG ();
}
void sword_dieb2 ()
{
	float* const qg = qcvm->globals;
	qc::sword_dieb2 ();
	QCPP_DONEG ();
}
void sword_dieb3 ()
{
	float* const qg = qcvm->globals;
	qc::sword_dieb3 (game::self ());
	QCPP_DONEG ();
}
void sword_dieb4 ()
{
	float* const qg = qcvm->globals;
	qc::sword_dieb4 ();
	QCPP_DONEG ();
}
void sword_dieb5 ()
{
	float* const qg = qcvm->globals;
	qc::sword_dieb5 ();
	QCPP_DONEG ();
}
void sword_dieb6 ()
{
	float* const qg = qcvm->globals;
	qc::sword_dieb6 ();
	QCPP_DONEG ();
}
void sword_dieb7 ()
{
	float* const qg = qcvm->globals;
	qc::sword_dieb7 (game::self ());
	QCPP_DONEG ();
}
void sword_dieb8 ()
{
	float* const qg = qcvm->globals;
	qc::sword_dieb8 ();
	QCPP_DONEG ();
}
void sword_dieb9 ()
{
	float* const qg = qcvm->globals;
	qc::sword_dieb9 ();
	QCPP_DONEG ();
}
void sword_dieb10 ()
{
	float* const qg = qcvm->globals;
	qc::sword_dieb10 ();
	QCPP_DONEG ();
}
void sword_dieb11 ()
{
	float* const qg = qcvm->globals;
	qc::sword_dieb11 ();
	QCPP_DONEG ();
}
void sword_die ()
{
	float* const qg = qcvm->globals;
	qc::sword_die (game::self ());
	QCPP_DONEG ();
}
void sword_pause ()
{
	float* const qg = qcvm->globals;
	qc::sword_pause (game::self ());
	QCPP_DONEG ();
}
void sword_pain ()
{
	float* const qg = qcvm->globals;
	qc::sword_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void monster_sword ()
{
	float* const qg = qcvm->globals;
	qc::monster_sword (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
