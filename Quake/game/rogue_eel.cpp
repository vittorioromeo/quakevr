// rogue_eel.cpp -- the game code of QuakeC's rogue_eel.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_funcs.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int weapon = 50;
constexpr int angles_x = 19;
constexpr int skin = 31;
constexpr int effects = 32;
constexpr int flags = 76;
constexpr int solid = 9;
constexpr int pain_finished = 476;
constexpr int movetype = 8;
constexpr int health = 48;
constexpr int th_stand = 462;
constexpr int th_walk = 463;
constexpr int th_run = 464;
constexpr int th_die = 468;
constexpr int th_pain = 467;
constexpr int th_melee = 466;
constexpr int delay = 512;
} // namespace fld
namespace qb
{
constexpr int pointcontents = 36;
constexpr int droptofloor = 30;
constexpr int traceline = 15;
constexpr int setsize = 5;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int setmodel = 4;
} // namespace qb
} // namespace

namespace qc
{

// rogue_eel.qc:11
void eel_pitch_change ()
{
	QCPP_ENTERF(7253, 2);
	// if(pointcontents(self.origin) != CONTENT_WATER)
	QBUILTIN(qb::pointcontents, E(G->self)->origin);
	if (F(OFS_RETURN) != G->CONTENT_WATER_)
	{
		// droptofloor();
		QBUILTIN(qb::droptofloor);
		// T_Damage(self, world, world, 6);
		qc::T_Damage(G->self, G->world, G->world, 6.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(time < self.delay)
	if (G->time < E(G->self)->delay)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.weapon > 10)
	if (E(G->self)->weapon > 10.0f)
	{
		// self.weapon = -10;
		QSETF(G->self, fld::weapon, 381128, -10.0f);
	}
	// if(self.weapon < 0)
	if (E(G->self)->weapon < 0.0f)
	{
		// self.angles_x = self.angles_x - 1.5;
		QSETF(G->self, fld::angles_x, 381135, E(G->self)->angles.x - 1.5f);
		// else if(self.weapon > 0)
	}
	else if (E(G->self)->weapon > 0.0f)
	{
		// self.angles_x = self.angles_x + 1.5;
		QSETF(G->self, fld::angles_x, 381143, E(G->self)->angles.x + 1.5f);
	}
	// self.weapon = self.weapon + 1;
	QSETF(G->self, fld::weapon, 381147, E(G->self)->weapon + 1.0f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:33
void eel_stand1 ()
{
	QCPP_ENTERF(7254, 2);
	// void() eel_stand1  =[ $eelswim1, eel_stand2 ]
	QCPP_STATE(0.0f, G->eel_stand2);
	// { ai_stand(); eel_pitch_change();} ;
	QCPP_CALL(381151, 0, qct::ai_stand);
	QCPP_CALL(381152, 0, qct::eel_pitch_change);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:35
void eel_stand2 ()
{
	QCPP_ENTERF(7255, 2);
	// void() eel_stand2  =[ $eelswim2, eel_stand3 ]
	QCPP_STATE(1.0f, G->eel_stand3);
	// { ai_stand(); eel_pitch_change();};
	QCPP_CALL(381155, 0, qct::ai_stand);
	QCPP_CALL(381156, 0, qct::eel_pitch_change);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:37
void eel_stand3 ()
{
	QCPP_ENTERF(7256, 2);
	// void() eel_stand3  =[ $eelswim3, eel_stand4 ]
	QCPP_STATE(2.0f, G->eel_stand4);
	// { ai_stand(); eel_pitch_change();};
	QCPP_CALL(381159, 0, qct::ai_stand);
	QCPP_CALL(381160, 0, qct::eel_pitch_change);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:39
void eel_stand4 ()
{
	QCPP_ENTERF(7257, 2);
	// void() eel_stand4  =[ $eelswim4, eel_stand5 ]
	QCPP_STATE(3.0f, G->eel_stand5);
	// { ai_stand(); eel_pitch_change();};
	QCPP_CALL(381163, 0, qct::ai_stand);
	QCPP_CALL(381164, 0, qct::eel_pitch_change);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:41
void eel_stand5 ()
{
	QCPP_ENTERF(7258, 2);
	// void() eel_stand5  =[ $eelswim5, eel_stand6 ]
	QCPP_STATE(4.0f, G->eel_stand6);
	// { ai_stand(); eel_pitch_change();};
	QCPP_CALL(381167, 0, qct::ai_stand);
	QCPP_CALL(381168, 0, qct::eel_pitch_change);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:43
void eel_stand6 ()
{
	QCPP_ENTERF(7259, 2);
	// void() eel_stand6  =[ $eelswim6, eel_stand1 ]
	QCPP_STATE(5.0f, G->eel_stand1);
	// { ai_stand(); eel_pitch_change();};
	QCPP_CALL(381171, 0, qct::ai_stand);
	QCPP_CALL(381172, 0, qct::eel_pitch_change);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:46
void eel_walk1 ()
{
	QCPP_ENTERF(7260, 2);
	bool t0;
	// void() eel_walk1  =[ $eelswim1, eel_walk2 ]
	QCPP_STATE(0.0f, G->eel_walk2);
	// if(random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "eel/eactive1.wav", 1, ATTN_IDLE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62358, "eel/eactive1.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// ai_walk(6);
	qc::ai_walk(6.0f);
	// eel_pitch_change();
	qc::eel_pitch_change();
	// };
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:53
void eel_walk2 ()
{
	QCPP_ENTERF(7261, 3);
	// void() eel_walk2  =[ $eelswim2, eel_walk3 ] {ai_walk(6);eel_pitch_change();};
	QCPP_STATE(1.0f, G->eel_walk3);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(381190, 1, qct::ai_walk);
	QCPP_CALL(381191, 0, qct::eel_pitch_change);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:54
void eel_walk3 ()
{
	QCPP_ENTERF(7262, 3);
	// void() eel_walk3  =[ $eelswim3, eel_walk4 ] {ai_walk(6);eel_pitch_change();};
	QCPP_STATE(2.0f, G->eel_walk4);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(381195, 1, qct::ai_walk);
	QCPP_CALL(381196, 0, qct::eel_pitch_change);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:55
void eel_walk4 ()
{
	QCPP_ENTERF(7263, 3);
	// void() eel_walk4  =[ $eelswim4, eel_walk5 ] {ai_walk(6);eel_pitch_change();};
	QCPP_STATE(3.0f, G->eel_walk5);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(381200, 1, qct::ai_walk);
	QCPP_CALL(381201, 0, qct::eel_pitch_change);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:56
void eel_walk5 ()
{
	QCPP_ENTERF(7264, 3);
	// void() eel_walk5  =[ $eelswim5, eel_walk6 ] {ai_walk(6);eel_pitch_change();};
	QCPP_STATE(4.0f, G->eel_walk6);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(381205, 1, qct::ai_walk);
	QCPP_CALL(381206, 0, qct::eel_pitch_change);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:57
void eel_walk6 ()
{
	QCPP_ENTERF(7265, 3);
	// void() eel_walk6  =[ $eelswim6, eel_walk1 ] {ai_walk(6);eel_pitch_change();};
	QCPP_STATE(5.0f, G->eel_walk1);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(381210, 1, qct::ai_walk);
	QCPP_CALL(381211, 0, qct::eel_pitch_change);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:59
void eel_run1 ()
{
	QCPP_ENTERF(7266, 2);
	bool t0;
	// void() eel_run1  =[      $eelswim1, eel_run2 ]
	QCPP_STATE(0.0f, G->eel_run2);
	// if(random() < 0.4)
	t0 = qbi::random() < 0.400000006f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "eel/eactive1.wav", 1, ATTN_IDLE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62358, "eel/eactive1.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// ai_run(10);
	qc::ai_run(10.0f);
	// eel_pitch_change();
	qc::eel_pitch_change();
	// };
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:66
void eel_run2 ()
{
	QCPP_ENTERF(7267, 3);
	// void() eel_run2  =[ $eelswim2, eel_run3 ] {ai_run(10);eel_pitch_change();};
	QCPP_STATE(1.0f, G->eel_run3);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(381229, 1, qct::ai_run);
	QCPP_CALL(381230, 0, qct::eel_pitch_change);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:67
void eel_run3 ()
{
	QCPP_ENTERF(7268, 3);
	// void() eel_run3  =[ $eelswim3, eel_run4 ] {ai_run(10);eel_pitch_change();};
	QCPP_STATE(2.0f, G->eel_run4);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(381234, 1, qct::ai_run);
	QCPP_CALL(381235, 0, qct::eel_pitch_change);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:68
void eel_run4 ()
{
	QCPP_ENTERF(7269, 3);
	// void() eel_run4  =[ $eelswim4, eel_run5 ] {ai_run(10);eel_pitch_change();};
	QCPP_STATE(3.0f, G->eel_run5);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(381239, 1, qct::ai_run);
	QCPP_CALL(381240, 0, qct::eel_pitch_change);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:69
void eel_run5 ()
{
	QCPP_ENTERF(7270, 3);
	// void() eel_run5  =[ $eelswim5, eel_run6 ] {ai_run(10);eel_pitch_change();};
	QCPP_STATE(4.0f, G->eel_run6);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(381244, 1, qct::ai_run);
	QCPP_CALL(381245, 0, qct::eel_pitch_change);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:70
void eel_run6 ()
{
	QCPP_ENTERF(7271, 3);
	// void() eel_run6  =[ $eelswim6, eel_run1 ] {ai_run(10);eel_pitch_change();};
	QCPP_STATE(5.0f, G->eel_run1);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(381249, 1, qct::ai_run);
	QCPP_CALL(381250, 0, qct::eel_pitch_change);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:73
void eel_melee ()
{
	QCPP_ENTERF(7272, 7);
	float attackOK;
	// attackOK = 1;
	attackOK = 1.0f;
	// traceline (self.origin, self.enemy.origin, FALSE, self);
	QBUILTIN(qb::traceline, E(G->self)->origin, E(E(G->self)->enemy)->origin, G->cVR_OffHand, G->self);
	// if(trace_ent != self.enemy)
	if (G->trace_ent != E(G->self)->enemy)
	{
		// attackOK = FALSE;       // don't have a clear shot
		attackOK = G->cVR_OffHand;
	}
	// if(trace_inopen && trace_inwater)
	if (G->trace_inopen && G->trace_inwater)
	{
		// attackOK = FALSE;           // sight line crossed contents
		attackOK = G->cVR_OffHand;
	}
	// if(attackOK)
	if (attackOK != 0.0f)
	{
		// T_EELZap (self, self, 45);
		qc::T_EELZap(G->self, G->self, 45.0f);
	}
	// self.skin=0;
	QSETF(G->self, fld::skin, 381273, 0.0f);
	// self.effects=0;
	QSETF(G->self, fld::effects, 381275, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:91
void eel_attack1 ()
{
	QCPP_ENTERF(7273, 3);
	// void() eel_attack1 =[ $eelswim1, eel_attack2 ]
	QCPP_STATE(0.0f, G->eel_attack2);
	// { ai_charge(8); eel_pitch_change();};
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(381280, 1, qct::ai_charge);
	QCPP_CALL(381281, 0, qct::eel_pitch_change);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:93
void eel_attack2 ()
{
	QCPP_ENTERF(7274, 3);
	// void() eel_attack2 =[ $eelswim2, eel_attack3 ]
	QCPP_STATE(1.0f, G->eel_attack3);
	// { ai_charge(8); eel_pitch_change();};
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(381285, 1, qct::ai_charge);
	QCPP_CALL(381286, 0, qct::eel_pitch_change);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:95
void eel_attack3 ()
{
	QCPP_ENTERF(7275, 3);
	// void() eel_attack3 =[ $eelswim3, eel_attack4 ]
	QCPP_STATE(2.0f, G->eel_attack4);
	// { ai_charge(8); eel_pitch_change();};
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(381290, 1, qct::ai_charge);
	QCPP_CALL(381291, 0, qct::eel_pitch_change);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:97
void eel_attack4 ()
{
	QCPP_ENTERF(7276, 3);
	// void() eel_attack4 =[ $eelswim4, eel_attack5 ]
	QCPP_STATE(3.0f, G->eel_attack5);
	// { ai_charge(8); eel_pitch_change();};
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(381295, 1, qct::ai_charge);
	QCPP_CALL(381296, 0, qct::eel_pitch_change);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:99
void eel_attack5 ()
{
	QCPP_ENTERF(7277, 3);
	// void() eel_attack5 =[ $eelswim5, eel_attack6 ]
	QCPP_STATE(4.0f, G->eel_attack6);
	// { ai_charge(8); eel_pitch_change();};
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(381300, 1, qct::ai_charge);
	QCPP_CALL(381301, 0, qct::eel_pitch_change);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:101
void eel_attack6 ()
{
	QCPP_ENTERF(7278, 3);
	// void() eel_attack6 =[ $eelswim6, eel_attack7 ]
	QCPP_STATE(5.0f, G->eel_attack7);
	// { ai_charge(8); eel_pitch_change();};
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(381305, 1, qct::ai_charge);
	QCPP_CALL(381306, 0, qct::eel_pitch_change);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:103
void eel_attack7 ()
{
	QCPP_ENTERF(7279, 3);
	// void() eel_attack7 =[ $eelswim1, eel_attack8 ]
	QCPP_STATE(0.0f, G->eel_attack8);
	// { ai_charge(8); eel_pitch_change();};
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(381310, 1, qct::ai_charge);
	QCPP_CALL(381311, 0, qct::eel_pitch_change);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:105
void eel_attack8 ()
{
	QCPP_ENTERF(7280, 7);
	// void() eel_attack8 =[ $eelswim2, eel_attack9 ]
	QCPP_STATE(1.0f, G->eel_attack9);
	// self.effects = EF_DIMLIGHT;
	QSETF(G->self, fld::effects, 381314, G->FL_CLIENT_);
	// self.skin=1;
	QSETF(G->self, fld::skin, 381316, 1.0f);
	// ai_charge(8);
	qc::ai_charge(8.0f);
	// eel_pitch_change();
	qc::eel_pitch_change();
	// sound(self, CHAN_WEAPON, "eel/eatt1.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(62359, "eel/eatt1.wav"), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:113
void eel_attack9 ()
{
	QCPP_ENTERF(7281, 5);
	// void() eel_attack9 =[ $eelswim3, eel_attack10 ]
	QCPP_STATE(2.0f, G->eel_attack10);
	// { self.skin=2;ai_charge(8);eel_pitch_change(); };
	QSETF(G->self, fld::skin, 381329, 2.0f);
	qc::ai_charge(8.0f);
	qc::eel_pitch_change();
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:115
void eel_attack10 ()
{
	QCPP_ENTERF(7282, 5);
	// void() eel_attack10=[ $eelswim4, eel_attack11 ]
	QCPP_STATE(3.0f, G->eel_attack11);
	// { self.skin=3;ai_charge(8);eel_pitch_change(); };
	QSETF(G->self, fld::skin, 381336, 3.0f);
	qc::ai_charge(8.0f);
	qc::eel_pitch_change();
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:117
void eel_attack11 ()
{
	QCPP_ENTERF(7283, 7);
	// void() eel_attack11=[ $eelswim5, eel_attack12 ]
	QCPP_STATE(4.0f, G->eel_attack12);
	// { self.effects = EF_BRIGHTLIGHT; self.skin=4;ai_charge(8);eel_pitch_change();};
	QSETF(G->self, fld::effects, 381343, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QSETF(G->self, fld::skin, 381345, 4.0f);
	qc::ai_charge(8.0f);
	qc::eel_pitch_change();
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:119
void eel_attack12 ()
{
	QCPP_ENTERF(7284, 4);
	// void() eel_attack12=[ $eelswim6, eel_run1 ]
	QCPP_STATE(5.0f, G->eel_run1);
	// { self.skin=5;eel_melee(); };
	QSETF(G->self, fld::skin, 381352, 5.0f);
	qc::eel_melee();
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:122
void eel_death1 ()
{
	QCPP_ENTERF(7285, 11);
	// void() eel_death1 =[    $eeldth1,    eel_death2    ]
	QCPP_STATE(6.0f, G->eel_death2);
	// self.skin = 0;
	QSETF(G->self, fld::skin, 381357, 0.0f);
	// self.effects = 0;
	QSETF(G->self, fld::effects, 381359, 0.0f);
	// sound(self, CHAN_VOICE, "eel/edie3r.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62360, "eel/edie3r.wav"), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:128
void eel_death2 ()
{
	QCPP_ENTERF(7286, 2);
	// void() eel_death2 =[    $eeldth2,    eel_death3    ] {};
	QCPP_STATE(7.0f, G->eel_death3);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:129
void eel_death3 ()
{
	QCPP_ENTERF(7287, 2);
	// void() eel_death3 =[    $eeldth3,    eel_death4    ] {};
	QCPP_STATE(8.0f, G->eel_death4);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:130
void eel_death4 ()
{
	QCPP_ENTERF(7288, 2);
	// void() eel_death4 =[    $eeldth4,    eel_death5    ] {};
	QCPP_STATE(9.0f, G->eel_death5);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:131
void eel_death5 ()
{
	QCPP_ENTERF(7289, 2);
	// void() eel_death5 =[    $eeldth3,    eel_death6    ] {};
	QCPP_STATE(8.0f, G->eel_death6);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:132
void eel_death6 ()
{
	QCPP_ENTERF(7290, 2);
	// void() eel_death6 =[    $eeldth2,    eel_death7    ] {};
	QCPP_STATE(7.0f, G->eel_death7);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:133
void eel_death7 ()
{
	QCPP_ENTERF(7291, 2);
	// void() eel_death7 =[    $eeldth1,    eel_death8    ] {};
	QCPP_STATE(6.0f, G->eel_death8);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:134
void eel_death8 ()
{
	QCPP_ENTERF(7292, 2);
	// void() eel_death8 =[    $eeldth2,    eel_death9    ] {};
	QCPP_STATE(7.0f, G->eel_death9);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:135
void eel_death9 ()
{
	QCPP_ENTERF(7293, 2);
	// void() eel_death9 =[    $eeldth3,    eel_death10    ] {};
	QCPP_STATE(8.0f, G->eel_death10);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:136
void eel_death10 ()
{
	QCPP_ENTERF(7294, 2);
	// void() eel_death10 =[    $eeldth4,    eel_death11    ] {};
	QCPP_STATE(9.0f, G->eel_death11);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:137
void eel_death11 ()
{
	QCPP_ENTERF(7295, 6);
	// void() eel_death11 =[    $eeldth5,    eel_death12    ] {    self.flags = self.flags - FL_SWIM; };
	QCPP_STATE(10.0f, G->eel_death12);
	QSETF(G->self, fld::flags, 381389, E(G->self)->flags - G->VR_ATT_DAGGER_);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:138
void eel_death12 ()
{
	QCPP_ENTERF(7296, 2);
	// void() eel_death12 =[    $eeldth6,    eel_death13    ] {};
	QCPP_STATE(11.0f, G->eel_death13);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:139
void eel_death13 ()
{
	QCPP_ENTERF(7297, 2);
	// void() eel_death13 =[    $eeldth7,    eel_death14    ] {};
	QCPP_STATE(12.0f, G->eel_death14);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:140
void eel_death14 ()
{
	QCPP_ENTERF(7298, 2);
	// void() eel_death14 =[    $eeldth8,    eel_death15    ] {};
	QCPP_STATE(13.0f, G->eel_death15);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:141
void eel_death15 ()
{
	QCPP_ENTERF(7299, 2);
	// void() eel_death15 =[    $eeldth9,    eel_death16    ] {droptofloor();};
	QCPP_STATE(14.0f, G->eel_death16);
	QCPP_BUILTIN(381399, 0, 30); // droptofloor
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:142
void eel_death16 ()
{
	QCPP_ENTERF(7300, 4);
	// void() eel_death16 =[    $eeldth10,    eel_death16    ] {self.solid = SOLID_NOT;};
	QCPP_STATE(15.0f, G->eel_death16);
	QSETF(G->self, fld::solid, 381402, 0.0f);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:145
void eel_death ()
{
	QCPP_ENTERF(7301, 8);
	// self.flags = self.flags + FL_SWIM;
	QSETF(G->self, fld::flags, 381407, E(G->self)->flags + G->VR_ATT_DAGGER_);
	// setsize(self, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, G->self, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// if(self.health < -12)
	if (E(G->self)->health < -12.0f)
	{
		// self.skin = 0;
		QSETF(G->self, fld::skin, 381416, 0.0f);
		// self.effects = 0;
		QSETF(G->self, fld::effects, 381418, 0.0f);
		// ThrowHead ("progs/eelgib.mdl", self.health);
		qc::ThrowHead(QSTR(53716, "progs/eelgib.mdl"), E(G->self)->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib(QSTR(53695, "progs/gib1.mdl"), E(G->self)->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib(QSTR(53695, "progs/gib1.mdl"), E(G->self)->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib(QSTR(53695, "progs/gib1.mdl"), E(G->self)->health);
		// return;
		QCPP_LEAVE(); return;
	}
	// eel_death1();
	qc::eel_death1();
	// };
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:167
void eel_pain (int, float)
{
	QCPP_ENTERF(7302, 1);
	// eel_pain1();
	qc::eel_pain1();
	// }
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:171
void eel_pain1 ()
{
	QCPP_ENTERF(7303, 4);
	// void() eel_pain1  =[    $eeldth1, eel_pain2 ]
	QCPP_STATE(6.0f, G->eel_pain2);
	// if(self.pain_finished > time)
	if (E(G->self)->pain_finished > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.pain_finished = time + 1;
	QSETF(G->self, fld::pain_finished, 381443, G->time + 1.0f);
	// sound(self, CHAN_VOICE, "eel/epain3.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62361, "eel/epain3.wav"), 1.0f, G->TRUE_);
	// self.skin=0;
	QSETF(G->self, fld::skin, 381451, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:180
void eel_pain2 ()
{
	QCPP_ENTERF(7304, 2);
	// void() eel_pain2  =[    $eeldth2, eel_pain3 ] {};
	QCPP_STATE(7.0f, G->eel_pain3);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:181
void eel_pain3 ()
{
	QCPP_ENTERF(7305, 2);
	// void() eel_pain3  =[    $eeldth3, eel_pain4 ] {};
	QCPP_STATE(8.0f, G->eel_pain4);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:182
void eel_pain4 ()
{
	QCPP_ENTERF(7306, 2);
	// void() eel_pain4  =[    $eeldth4, eel_pain5 ] {};
	QCPP_STATE(9.0f, G->eel_pain5);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:183
void eel_pain5 ()
{
	QCPP_ENTERF(7307, 2);
	// void() eel_pain5  =[    $eeldth3, eel_pain6 ] {};
	QCPP_STATE(8.0f, G->eel_pain6);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:184
void eel_pain6 ()
{
	QCPP_ENTERF(7308, 2);
	// void() eel_pain6  =[    $eeldth2, eel_pain7 ] {};
	QCPP_STATE(7.0f, G->eel_pain7);
	QCPP_LEAVE(); return;
}

// rogue_eel.qc:185
void eel_pain7 ()
{
	QCPP_ENTERF(7309, 2);
	// void() eel_pain7  =[    $eeldth1, eel_run1 ] {};
	QCPP_STATE(6.0f, G->eel_run1);
	QCPP_LEAVE(); return;
}

/*QUAKED monster_eel (1 0 0) (-16 -16 -24) (16 16 32) Ambush
*/
// rogue_eel.qc:190
void monster_eel ()
{
	QCPP_ENTERF(7310, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/eel2.mdl", "progs/eelgib.mdl", "sound/eel/eactive1.wav", "sound/eel/eatt1.wav") && VR_Has4("sound/eel/edie3r.wav", "soun
	t0 = qc::VR_Has4(QSTR(57098, "progs/eel2.mdl"), QSTR(53716, "progs/eelgib.mdl"), QSTR(62362, "sound/eel/eactive1.wav"), QSTR(62363, "sound/eel/eatt1.wav"));
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_Has4(QSTR(62364, "sound/eel/edie3r.wav"), QSTR(62365, "sound/eel/eelc5.wav"), QSTR(62366, "sound/eel/epain3.wav"), QSTR(53418, ""));
	}
	t0 = qc::VR_Pack_RequireSpawn(float(t0 && F(OFS_RETURN)), QSTR(62298, "Rogue"));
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
	// precache_model("progs/eel2.mdl");
	QBUILTIN(qb::precache_model, QSTR(57098, "progs/eel2.mdl"));
	// precache_model("progs/eelgib.mdl");
	QBUILTIN(qb::precache_model, QSTR(53716, "progs/eelgib.mdl"));
	// precache_model("progs/gib1.mdl");
	QBUILTIN(qb::precache_model, QSTR(53695, "progs/gib1.mdl"));
	// precache_sound("eel/edie3r.wav");
	QBUILTIN(qb::precache_sound, QSTR(62360, "eel/edie3r.wav"));
	// precache_sound("eel/epain3.wav");
	QBUILTIN(qb::precache_sound, QSTR(62361, "eel/epain3.wav"));
	// precache_sound("eel/eactive1.wav");
	QBUILTIN(qb::precache_sound, QSTR(62358, "eel/eactive1.wav"));
	// precache_sound("eel/eatt1.wav");
	QBUILTIN(qb::precache_sound, QSTR(62359, "eel/eatt1.wav"));
	// precache_sound("eel/eelc5.wav");
	QBUILTIN(qb::precache_sound, QSTR(53636, "eel/eelc5.wav"));
	// monster_add_to_counter();
	qc::monster_add_to_counter();
	// self.solid = SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 381507, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 381509, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/eel2.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(57098, "progs/eel2.mdl"));
	// setsize(self, VEC_HULL_MIN, VEC_HULL_MAX);
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// self.health = 60;
	QSETF(G->self, fld::health, 381518, 60.0f);
	// self.th_stand = eel_stand1;
	QSETI(G->self, fld::th_stand, 381520, G->eel_stand1);
	// self.th_walk = eel_walk1;
	QSETI(G->self, fld::th_walk, 381522, G->eel_walk1);
	// self.th_run = eel_run1;
	QSETI(G->self, fld::th_run, 381524, G->eel_run1);
	// self.th_die = eel_death;
	QSETI(G->self, fld::th_die, 381526, G->eel_death);
	// self.th_pain = eel_pain;
	QSETI(G->self, fld::th_pain, 381528, G->eel_pain);
	// self.th_melee = eel_attack1;
	QSETI(G->self, fld::th_melee, 381530, G->eel_attack1);
	// self.delay = time + random() * 6;
	t0 = qbi::random() * 6.0f;
	QSETF(G->self, fld::delay, 381535, G->time + t0);
	// self.weapon = 0;
	QSETF(G->self, fld::weapon, 381537, 0.0f);
	// swimmonster_start();
	qc::swimmonster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void eel_pitch_change ()
{
	float *const qg = qcvm->globals;
	qc::eel_pitch_change ();
	QCPP_DONEG();
}
void eel_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::eel_stand1 ();
	QCPP_DONEG();
}
void eel_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::eel_stand2 ();
	QCPP_DONEG();
}
void eel_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::eel_stand3 ();
	QCPP_DONEG();
}
void eel_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::eel_stand4 ();
	QCPP_DONEG();
}
void eel_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::eel_stand5 ();
	QCPP_DONEG();
}
void eel_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::eel_stand6 ();
	QCPP_DONEG();
}
void eel_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::eel_walk1 ();
	QCPP_DONEG();
}
void eel_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::eel_walk2 ();
	QCPP_DONEG();
}
void eel_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::eel_walk3 ();
	QCPP_DONEG();
}
void eel_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::eel_walk4 ();
	QCPP_DONEG();
}
void eel_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::eel_walk5 ();
	QCPP_DONEG();
}
void eel_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::eel_walk6 ();
	QCPP_DONEG();
}
void eel_run1 ()
{
	float *const qg = qcvm->globals;
	qc::eel_run1 ();
	QCPP_DONEG();
}
void eel_run2 ()
{
	float *const qg = qcvm->globals;
	qc::eel_run2 ();
	QCPP_DONEG();
}
void eel_run3 ()
{
	float *const qg = qcvm->globals;
	qc::eel_run3 ();
	QCPP_DONEG();
}
void eel_run4 ()
{
	float *const qg = qcvm->globals;
	qc::eel_run4 ();
	QCPP_DONEG();
}
void eel_run5 ()
{
	float *const qg = qcvm->globals;
	qc::eel_run5 ();
	QCPP_DONEG();
}
void eel_run6 ()
{
	float *const qg = qcvm->globals;
	qc::eel_run6 ();
	QCPP_DONEG();
}
void eel_melee ()
{
	float *const qg = qcvm->globals;
	qc::eel_melee ();
	QCPP_DONEG();
}
void eel_attack1 ()
{
	float *const qg = qcvm->globals;
	qc::eel_attack1 ();
	QCPP_DONEG();
}
void eel_attack2 ()
{
	float *const qg = qcvm->globals;
	qc::eel_attack2 ();
	QCPP_DONEG();
}
void eel_attack3 ()
{
	float *const qg = qcvm->globals;
	qc::eel_attack3 ();
	QCPP_DONEG();
}
void eel_attack4 ()
{
	float *const qg = qcvm->globals;
	qc::eel_attack4 ();
	QCPP_DONEG();
}
void eel_attack5 ()
{
	float *const qg = qcvm->globals;
	qc::eel_attack5 ();
	QCPP_DONEG();
}
void eel_attack6 ()
{
	float *const qg = qcvm->globals;
	qc::eel_attack6 ();
	QCPP_DONEG();
}
void eel_attack7 ()
{
	float *const qg = qcvm->globals;
	qc::eel_attack7 ();
	QCPP_DONEG();
}
void eel_attack8 ()
{
	float *const qg = qcvm->globals;
	qc::eel_attack8 ();
	QCPP_DONEG();
}
void eel_attack9 ()
{
	float *const qg = qcvm->globals;
	qc::eel_attack9 ();
	QCPP_DONEG();
}
void eel_attack10 ()
{
	float *const qg = qcvm->globals;
	qc::eel_attack10 ();
	QCPP_DONEG();
}
void eel_attack11 ()
{
	float *const qg = qcvm->globals;
	qc::eel_attack11 ();
	QCPP_DONEG();
}
void eel_attack12 ()
{
	float *const qg = qcvm->globals;
	qc::eel_attack12 ();
	QCPP_DONEG();
}
void eel_death1 ()
{
	float *const qg = qcvm->globals;
	qc::eel_death1 ();
	QCPP_DONEG();
}
void eel_death2 ()
{
	float *const qg = qcvm->globals;
	qc::eel_death2 ();
	QCPP_DONEG();
}
void eel_death3 ()
{
	float *const qg = qcvm->globals;
	qc::eel_death3 ();
	QCPP_DONEG();
}
void eel_death4 ()
{
	float *const qg = qcvm->globals;
	qc::eel_death4 ();
	QCPP_DONEG();
}
void eel_death5 ()
{
	float *const qg = qcvm->globals;
	qc::eel_death5 ();
	QCPP_DONEG();
}
void eel_death6 ()
{
	float *const qg = qcvm->globals;
	qc::eel_death6 ();
	QCPP_DONEG();
}
void eel_death7 ()
{
	float *const qg = qcvm->globals;
	qc::eel_death7 ();
	QCPP_DONEG();
}
void eel_death8 ()
{
	float *const qg = qcvm->globals;
	qc::eel_death8 ();
	QCPP_DONEG();
}
void eel_death9 ()
{
	float *const qg = qcvm->globals;
	qc::eel_death9 ();
	QCPP_DONEG();
}
void eel_death10 ()
{
	float *const qg = qcvm->globals;
	qc::eel_death10 ();
	QCPP_DONEG();
}
void eel_death11 ()
{
	float *const qg = qcvm->globals;
	qc::eel_death11 ();
	QCPP_DONEG();
}
void eel_death12 ()
{
	float *const qg = qcvm->globals;
	qc::eel_death12 ();
	QCPP_DONEG();
}
void eel_death13 ()
{
	float *const qg = qcvm->globals;
	qc::eel_death13 ();
	QCPP_DONEG();
}
void eel_death14 ()
{
	float *const qg = qcvm->globals;
	qc::eel_death14 ();
	QCPP_DONEG();
}
void eel_death15 ()
{
	float *const qg = qcvm->globals;
	qc::eel_death15 ();
	QCPP_DONEG();
}
void eel_death16 ()
{
	float *const qg = qcvm->globals;
	qc::eel_death16 ();
	QCPP_DONEG();
}
void eel_death ()
{
	float *const qg = qcvm->globals;
	qc::eel_death ();
	QCPP_DONEG();
}
void eel_pain ()
{
	float *const qg = qcvm->globals;
	qc::eel_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void eel_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::eel_pain1 ();
	QCPP_DONEG();
}
void eel_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::eel_pain2 ();
	QCPP_DONEG();
}
void eel_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::eel_pain3 ();
	QCPP_DONEG();
}
void eel_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::eel_pain4 ();
	QCPP_DONEG();
}
void eel_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::eel_pain5 ();
	QCPP_DONEG();
}
void eel_pain6 ()
{
	float *const qg = qcvm->globals;
	qc::eel_pain6 ();
	QCPP_DONEG();
}
void eel_pain7 ()
{
	float *const qg = qcvm->globals;
	qc::eel_pain7 ();
	QCPP_DONEG();
}
void monster_eel ()
{
	float *const qg = qcvm->globals;
	qc::monster_eel ();
	QCPP_DONEG();
}
} // namespace qct
