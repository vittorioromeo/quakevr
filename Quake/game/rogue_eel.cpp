// rogue_eel.cpp -- the game code of QuakeC's rogue_eel.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "gview/rogue_eel.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int angles_x = 19;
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
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int eel_pitch_change = 7253;
constexpr int eel_stand1 = 7254;
constexpr int eel_stand2 = 7255;
constexpr int eel_stand3 = 7256;
constexpr int eel_stand4 = 7257;
constexpr int eel_stand5 = 7258;
constexpr int eel_stand6 = 7259;
constexpr int eel_walk1 = 7260;
constexpr int eel_walk2 = 7261;
constexpr int eel_walk3 = 7262;
constexpr int eel_walk4 = 7263;
constexpr int eel_walk5 = 7264;
constexpr int eel_walk6 = 7265;
constexpr int eel_run1 = 7266;
constexpr int eel_run2 = 7267;
constexpr int eel_run3 = 7268;
constexpr int eel_run4 = 7269;
constexpr int eel_run5 = 7270;
constexpr int eel_run6 = 7271;
constexpr int eel_melee = 7272;
constexpr int eel_attack1 = 7273;
constexpr int eel_attack2 = 7274;
constexpr int eel_attack3 = 7275;
constexpr int eel_attack4 = 7276;
constexpr int eel_attack5 = 7277;
constexpr int eel_attack6 = 7278;
constexpr int eel_attack7 = 7279;
constexpr int eel_attack8 = 7280;
constexpr int eel_attack9 = 7281;
constexpr int eel_attack10 = 7282;
constexpr int eel_attack11 = 7283;
constexpr int eel_attack12 = 7284;
constexpr int eel_death1 = 7285;
constexpr int eel_death2 = 7286;
constexpr int eel_death3 = 7287;
constexpr int eel_death4 = 7288;
constexpr int eel_death5 = 7289;
constexpr int eel_death6 = 7290;
constexpr int eel_death7 = 7291;
constexpr int eel_death8 = 7292;
constexpr int eel_death9 = 7293;
constexpr int eel_death10 = 7294;
constexpr int eel_death11 = 7295;
constexpr int eel_death12 = 7296;
constexpr int eel_death13 = 7297;
constexpr int eel_death14 = 7298;
constexpr int eel_death15 = 7299;
constexpr int eel_death16 = 7300;
constexpr int eel_death = 7301;
constexpr int eel_pain = 7302;
constexpr int eel_pain1 = 7303;
constexpr int eel_pain2 = 7304;
constexpr int eel_pain3 = 7305;
constexpr int eel_pain4 = 7306;
constexpr int eel_pain5 = 7307;
constexpr int eel_pain6 = 7308;
constexpr int eel_pain7 = 7309;
constexpr int monster_eel = 7310;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// rogue_eel.qc:11
void eel_pitch_change ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_pitch_change, 2);
	// if(pointcontents(self.origin) != CONTENT_WATER)
	QBUILTIN(qb::pointcontents, E(G->self)->origin);
	if (F(OFS_RETURN) != G->CONTENT_WATER_)
	{
		// droptofloor();
		QBUILTIN(qb::droptofloor);
		// T_Damage(self, world, world, 6);
		qc::T_Damage(G->self.ofs (), G->world.ofs (), G->world.ofs (), 6.0f);
		// return;
		return;
	}
	// if(time < self.delay)
	if (G->time < E(G->self)->delay)
	{
		// return;
		return;
	}
	// if(self.weapon > 10)
	if (E(G->self)->weapon > 10.0f)
	{
		// self.weapon = -10;
		game::self ().set (&qfields::weapon, -10.0f);
	}
	// if(self.weapon < 0)
	if (E(G->self)->weapon < 0.0f)
	{
		// self.angles_x = self.angles_x - 1.5;
		QSETF(G->self, fld::angles_x, 381144, E(G->self)->angles.x - 1.5f);
		// else if(self.weapon > 0)
	}
	else if (E(G->self)->weapon > 0.0f)
	{
		// self.angles_x = self.angles_x + 1.5;
		QSETF(G->self, fld::angles_x, 381152, E(G->self)->angles.x + 1.5f);
	}
	// self.weapon = self.weapon + 1;
	game::self ().set (&qfields::weapon, E(G->self)->weapon + 1.0f);
	// };
}

// rogue_eel.qc:33
void eel_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_stand1, 2);
	// void() eel_stand1  =[ $eelswim1, eel_stand2 ]
	QCPP_STATE(0.0f, G->eel_stand2);
	// { ai_stand(); eel_pitch_change();} ;
	QCPP_CALL(381160, 0, qct::ai_stand);
	QCPP_CALL(381161, 0, qct::eel_pitch_change);
}

// rogue_eel.qc:35
void eel_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_stand2, 2);
	// void() eel_stand2  =[ $eelswim2, eel_stand3 ]
	QCPP_STATE(1.0f, G->eel_stand3);
	// { ai_stand(); eel_pitch_change();};
	QCPP_CALL(381164, 0, qct::ai_stand);
	QCPP_CALL(381165, 0, qct::eel_pitch_change);
}

// rogue_eel.qc:37
void eel_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_stand3, 2);
	// void() eel_stand3  =[ $eelswim3, eel_stand4 ]
	QCPP_STATE(2.0f, G->eel_stand4);
	// { ai_stand(); eel_pitch_change();};
	QCPP_CALL(381168, 0, qct::ai_stand);
	QCPP_CALL(381169, 0, qct::eel_pitch_change);
}

// rogue_eel.qc:39
void eel_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_stand4, 2);
	// void() eel_stand4  =[ $eelswim4, eel_stand5 ]
	QCPP_STATE(3.0f, G->eel_stand5);
	// { ai_stand(); eel_pitch_change();};
	QCPP_CALL(381172, 0, qct::ai_stand);
	QCPP_CALL(381173, 0, qct::eel_pitch_change);
}

// rogue_eel.qc:41
void eel_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_stand5, 2);
	// void() eel_stand5  =[ $eelswim5, eel_stand6 ]
	QCPP_STATE(4.0f, G->eel_stand6);
	// { ai_stand(); eel_pitch_change();};
	QCPP_CALL(381176, 0, qct::ai_stand);
	QCPP_CALL(381177, 0, qct::eel_pitch_change);
}

// rogue_eel.qc:43
void eel_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_stand6, 2);
	// void() eel_stand6  =[ $eelswim6, eel_stand1 ]
	QCPP_STATE(5.0f, G->eel_stand1);
	// { ai_stand(); eel_pitch_change();};
	QCPP_CALL(381180, 0, qct::ai_stand);
	QCPP_CALL(381181, 0, qct::eel_pitch_change);
}

// rogue_eel.qc:46
void eel_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_walk1, 2);
	bool t0;
	// void() eel_walk1  =[ $eelswim1, eel_walk2 ]
	QCPP_STATE(0.0f, G->eel_walk2);
	// if(random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "eel/eactive1.wav", 1, ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(62365, "eel/eactive1.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// ai_walk(6);
	qc::ai_walk(6.0f);
	// eel_pitch_change();
	qc::eel_pitch_change();
	// };
}

// rogue_eel.qc:53
void eel_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_walk2, 3);
	// void() eel_walk2  =[ $eelswim2, eel_walk3 ] {ai_walk(6);eel_pitch_change();};
	QCPP_STATE(1.0f, G->eel_walk3);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(381199, 1, qct::ai_walk);
	QCPP_CALL(381200, 0, qct::eel_pitch_change);
}

// rogue_eel.qc:54
void eel_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_walk3, 3);
	// void() eel_walk3  =[ $eelswim3, eel_walk4 ] {ai_walk(6);eel_pitch_change();};
	QCPP_STATE(2.0f, G->eel_walk4);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(381204, 1, qct::ai_walk);
	QCPP_CALL(381205, 0, qct::eel_pitch_change);
}

// rogue_eel.qc:55
void eel_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_walk4, 3);
	// void() eel_walk4  =[ $eelswim4, eel_walk5 ] {ai_walk(6);eel_pitch_change();};
	QCPP_STATE(3.0f, G->eel_walk5);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(381209, 1, qct::ai_walk);
	QCPP_CALL(381210, 0, qct::eel_pitch_change);
}

// rogue_eel.qc:56
void eel_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_walk5, 3);
	// void() eel_walk5  =[ $eelswim5, eel_walk6 ] {ai_walk(6);eel_pitch_change();};
	QCPP_STATE(4.0f, G->eel_walk6);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(381214, 1, qct::ai_walk);
	QCPP_CALL(381215, 0, qct::eel_pitch_change);
}

// rogue_eel.qc:57
void eel_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_walk6, 3);
	// void() eel_walk6  =[ $eelswim6, eel_walk1 ] {ai_walk(6);eel_pitch_change();};
	QCPP_STATE(5.0f, G->eel_walk1);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(381219, 1, qct::ai_walk);
	QCPP_CALL(381220, 0, qct::eel_pitch_change);
}

// rogue_eel.qc:59
void eel_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_run1, 2);
	bool t0;
	// void() eel_run1  =[      $eelswim1, eel_run2 ]
	QCPP_STATE(0.0f, G->eel_run2);
	// if(random() < 0.4)
	t0 = qbi::random() < 0.400000006f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "eel/eactive1.wav", 1, ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(62365, "eel/eactive1.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// ai_run(10);
	qc::ai_run(10.0f);
	// eel_pitch_change();
	qc::eel_pitch_change();
	// };
}

// rogue_eel.qc:66
void eel_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_run2, 3);
	// void() eel_run2  =[ $eelswim2, eel_run3 ] {ai_run(10);eel_pitch_change();};
	QCPP_STATE(1.0f, G->eel_run3);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(381238, 1, qct::ai_run);
	QCPP_CALL(381239, 0, qct::eel_pitch_change);
}

// rogue_eel.qc:67
void eel_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_run3, 3);
	// void() eel_run3  =[ $eelswim3, eel_run4 ] {ai_run(10);eel_pitch_change();};
	QCPP_STATE(2.0f, G->eel_run4);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(381243, 1, qct::ai_run);
	QCPP_CALL(381244, 0, qct::eel_pitch_change);
}

// rogue_eel.qc:68
void eel_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_run4, 3);
	// void() eel_run4  =[ $eelswim4, eel_run5 ] {ai_run(10);eel_pitch_change();};
	QCPP_STATE(3.0f, G->eel_run5);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(381248, 1, qct::ai_run);
	QCPP_CALL(381249, 0, qct::eel_pitch_change);
}

// rogue_eel.qc:69
void eel_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_run5, 3);
	// void() eel_run5  =[ $eelswim5, eel_run6 ] {ai_run(10);eel_pitch_change();};
	QCPP_STATE(4.0f, G->eel_run6);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(381253, 1, qct::ai_run);
	QCPP_CALL(381254, 0, qct::eel_pitch_change);
}

// rogue_eel.qc:70
void eel_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_run6, 3);
	// void() eel_run6  =[ $eelswim6, eel_run1 ] {ai_run(10);eel_pitch_change();};
	QCPP_STATE(5.0f, G->eel_run1);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(381258, 1, qct::ai_run);
	QCPP_CALL(381259, 0, qct::eel_pitch_change);
}

// rogue_eel.qc:73
void eel_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_melee, 7);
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
		qc::T_EELZap(G->self.ofs (), G->self.ofs (), 45.0f);
	}
	// self.skin=0;
	game::self ().set (&qfields::skin, 0.0f);
	// self.effects=0;
	game::self ().set (&qfields::effects, 0.0f);
	// };
}

// rogue_eel.qc:91
void eel_attack1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_attack1, 3);
	// void() eel_attack1 =[ $eelswim1, eel_attack2 ]
	QCPP_STATE(0.0f, G->eel_attack2);
	// { ai_charge(8); eel_pitch_change();};
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(381289, 1, qct::ai_charge);
	QCPP_CALL(381290, 0, qct::eel_pitch_change);
}

// rogue_eel.qc:93
void eel_attack2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_attack2, 3);
	// void() eel_attack2 =[ $eelswim2, eel_attack3 ]
	QCPP_STATE(1.0f, G->eel_attack3);
	// { ai_charge(8); eel_pitch_change();};
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(381294, 1, qct::ai_charge);
	QCPP_CALL(381295, 0, qct::eel_pitch_change);
}

// rogue_eel.qc:95
void eel_attack3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_attack3, 3);
	// void() eel_attack3 =[ $eelswim3, eel_attack4 ]
	QCPP_STATE(2.0f, G->eel_attack4);
	// { ai_charge(8); eel_pitch_change();};
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(381299, 1, qct::ai_charge);
	QCPP_CALL(381300, 0, qct::eel_pitch_change);
}

// rogue_eel.qc:97
void eel_attack4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_attack4, 3);
	// void() eel_attack4 =[ $eelswim4, eel_attack5 ]
	QCPP_STATE(3.0f, G->eel_attack5);
	// { ai_charge(8); eel_pitch_change();};
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(381304, 1, qct::ai_charge);
	QCPP_CALL(381305, 0, qct::eel_pitch_change);
}

// rogue_eel.qc:99
void eel_attack5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_attack5, 3);
	// void() eel_attack5 =[ $eelswim5, eel_attack6 ]
	QCPP_STATE(4.0f, G->eel_attack6);
	// { ai_charge(8); eel_pitch_change();};
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(381309, 1, qct::ai_charge);
	QCPP_CALL(381310, 0, qct::eel_pitch_change);
}

// rogue_eel.qc:101
void eel_attack6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_attack6, 3);
	// void() eel_attack6 =[ $eelswim6, eel_attack7 ]
	QCPP_STATE(5.0f, G->eel_attack7);
	// { ai_charge(8); eel_pitch_change();};
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(381314, 1, qct::ai_charge);
	QCPP_CALL(381315, 0, qct::eel_pitch_change);
}

// rogue_eel.qc:103
void eel_attack7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_attack7, 3);
	// void() eel_attack7 =[ $eelswim1, eel_attack8 ]
	QCPP_STATE(0.0f, G->eel_attack8);
	// { ai_charge(8); eel_pitch_change();};
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(381319, 1, qct::ai_charge);
	QCPP_CALL(381320, 0, qct::eel_pitch_change);
}

// rogue_eel.qc:105
void eel_attack8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_attack8, 7);
	// void() eel_attack8 =[ $eelswim2, eel_attack9 ]
	QCPP_STATE(1.0f, G->eel_attack9);
	// self.effects = EF_DIMLIGHT;
	game::self ().set (&qfields::effects, G->FL_CLIENT_);
	// self.skin=1;
	game::self ().set (&qfields::skin, 1.0f);
	// ai_charge(8);
	qc::ai_charge(8.0f);
	// eel_pitch_change();
	qc::eel_pitch_change();
	// sound(self, CHAN_WEAPON, "eel/eatt1.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(62366, "eel/eatt1.wav"), 1.0f, G->TRUE_);
	// };
}

// rogue_eel.qc:113
void eel_attack9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_attack9, 5);
	// void() eel_attack9 =[ $eelswim3, eel_attack10 ]
	QCPP_STATE(2.0f, G->eel_attack10);
	// { self.skin=2;ai_charge(8);eel_pitch_change(); };
	game::self ().set (&qfields::skin, 2.0f);
	qc::ai_charge(8.0f);
	qc::eel_pitch_change();
}

// rogue_eel.qc:115
void eel_attack10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_attack10, 5);
	// void() eel_attack10=[ $eelswim4, eel_attack11 ]
	QCPP_STATE(3.0f, G->eel_attack11);
	// { self.skin=3;ai_charge(8);eel_pitch_change(); };
	game::self ().set (&qfields::skin, 3.0f);
	qc::ai_charge(8.0f);
	qc::eel_pitch_change();
}

// rogue_eel.qc:117
void eel_attack11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_attack11, 7);
	// void() eel_attack11=[ $eelswim5, eel_attack12 ]
	QCPP_STATE(4.0f, G->eel_attack12);
	// { self.effects = EF_BRIGHTLIGHT; self.skin=4;ai_charge(8);eel_pitch_change();};
	game::self ().set (&qfields::effects, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	game::self ().set (&qfields::skin, 4.0f);
	qc::ai_charge(8.0f);
	qc::eel_pitch_change();
}

// rogue_eel.qc:119
void eel_attack12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_attack12, 4);
	// void() eel_attack12=[ $eelswim6, eel_run1 ]
	QCPP_STATE(5.0f, G->eel_run1);
	// { self.skin=5;eel_melee(); };
	game::self ().set (&qfields::skin, 5.0f);
	qc::eel_melee();
}

// rogue_eel.qc:122
void eel_death1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_death1, 11);
	const Ent self = game::self ();
	// void() eel_death1 =[    $eeldth1,    eel_death2    ]
	QCPP_STATE(6.0f, G->eel_death2);
	// self.skin = 0;
	self.set (&qfields::skin, 0.0f);
	// self.effects = 0;
	self.set (&qfields::effects, 0.0f);
	// sound(self, CHAN_VOICE, "eel/edie3r.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(62367, "eel/edie3r.wav"), 1.0f, G->TRUE_);
	// };
}

// rogue_eel.qc:128
void eel_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_death2, 2);
	// void() eel_death2 =[    $eeldth2,    eel_death3    ] {};
	QCPP_STATE(7.0f, G->eel_death3);
}

// rogue_eel.qc:129
void eel_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_death3, 2);
	// void() eel_death3 =[    $eeldth3,    eel_death4    ] {};
	QCPP_STATE(8.0f, G->eel_death4);
}

// rogue_eel.qc:130
void eel_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_death4, 2);
	// void() eel_death4 =[    $eeldth4,    eel_death5    ] {};
	QCPP_STATE(9.0f, G->eel_death5);
}

// rogue_eel.qc:131
void eel_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_death5, 2);
	// void() eel_death5 =[    $eeldth3,    eel_death6    ] {};
	QCPP_STATE(8.0f, G->eel_death6);
}

// rogue_eel.qc:132
void eel_death6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_death6, 2);
	// void() eel_death6 =[    $eeldth2,    eel_death7    ] {};
	QCPP_STATE(7.0f, G->eel_death7);
}

// rogue_eel.qc:133
void eel_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_death7, 2);
	// void() eel_death7 =[    $eeldth1,    eel_death8    ] {};
	QCPP_STATE(6.0f, G->eel_death8);
}

// rogue_eel.qc:134
void eel_death8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_death8, 2);
	// void() eel_death8 =[    $eeldth2,    eel_death9    ] {};
	QCPP_STATE(7.0f, G->eel_death9);
}

// rogue_eel.qc:135
void eel_death9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_death9, 2);
	// void() eel_death9 =[    $eeldth3,    eel_death10    ] {};
	QCPP_STATE(8.0f, G->eel_death10);
}

// rogue_eel.qc:136
void eel_death10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_death10, 2);
	// void() eel_death10 =[    $eeldth4,    eel_death11    ] {};
	QCPP_STATE(9.0f, G->eel_death11);
}

// rogue_eel.qc:137
void eel_death11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_death11, 6);
	const Ent self = game::self ();
	// void() eel_death11 =[    $eeldth5,    eel_death12    ] {    self.flags = self.flags - FL_SWIM; };
	QCPP_STATE(10.0f, G->eel_death12);
	self.set (&qfields::flags, self->flags - G->VR_ATT_DAGGER_);
}

// rogue_eel.qc:138
void eel_death12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_death12, 2);
	// void() eel_death12 =[    $eeldth6,    eel_death13    ] {};
	QCPP_STATE(11.0f, G->eel_death13);
}

// rogue_eel.qc:139
void eel_death13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_death13, 2);
	// void() eel_death13 =[    $eeldth7,    eel_death14    ] {};
	QCPP_STATE(12.0f, G->eel_death14);
}

// rogue_eel.qc:140
void eel_death14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_death14, 2);
	// void() eel_death14 =[    $eeldth8,    eel_death15    ] {};
	QCPP_STATE(13.0f, G->eel_death15);
}

// rogue_eel.qc:141
void eel_death15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_death15, 2);
	// void() eel_death15 =[    $eeldth9,    eel_death16    ] {droptofloor();};
	QCPP_STATE(14.0f, G->eel_death16);
	QCPP_BUILTIN(381408, 0, 30); // droptofloor
}

// rogue_eel.qc:142
void eel_death16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_death16, 4);
	const Ent self = game::self ();
	// void() eel_death16 =[    $eeldth10,    eel_death16    ] {self.solid = SOLID_NOT;};
	QCPP_STATE(15.0f, G->eel_death16);
	self.set (&qfields::solid, 0.0f);
}

// rogue_eel.qc:145
void eel_death ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_death, 8);
	const Ent self = game::self ();
	// self.flags = self.flags + FL_SWIM;
	self.set (&qfields::flags, self->flags + G->VR_ATT_DAGGER_);
	// setsize(self, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, G->self, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// if(self.health < -12)
	if (self->health < -12.0f)
	{
		// self.skin = 0;
		self.set (&qfields::skin, 0.0f);
		// self.effects = 0;
		self.set (&qfields::effects, 0.0f);
		// ThrowHead ("progs/eelgib.mdl", self.health);
		qc::ThrowHead(QSTR(53723, "progs/eelgib.mdl"), self->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib(QSTR(53702, "progs/gib1.mdl"), self->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib(QSTR(53702, "progs/gib1.mdl"), self->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib(QSTR(53702, "progs/gib1.mdl"), self->health);
		// return;
		return;
	}
	// eel_death1();
	qc::eel_death1();
	// };
}

// rogue_eel.qc:167
void eel_pain (int, float)
{
	const FnFrame frame (fnum::eel_pain, 1);
	// eel_pain1();
	qc::eel_pain1();
	// }
}

// rogue_eel.qc:171
void eel_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_pain1, 4);
	const Ent self = game::self ();
	// void() eel_pain1  =[    $eeldth1, eel_pain2 ]
	QCPP_STATE(6.0f, G->eel_pain2);
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// self.pain_finished = time + 1;
	self.set (&qfields::pain_finished, G->time + 1.0f);
	// sound(self, CHAN_VOICE, "eel/epain3.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(62368, "eel/epain3.wav"), 1.0f, G->TRUE_);
	// self.skin=0;
	self.set (&qfields::skin, 0.0f);
	// };
}

// rogue_eel.qc:180
void eel_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_pain2, 2);
	// void() eel_pain2  =[    $eeldth2, eel_pain3 ] {};
	QCPP_STATE(7.0f, G->eel_pain3);
}

// rogue_eel.qc:181
void eel_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_pain3, 2);
	// void() eel_pain3  =[    $eeldth3, eel_pain4 ] {};
	QCPP_STATE(8.0f, G->eel_pain4);
}

// rogue_eel.qc:182
void eel_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_pain4, 2);
	// void() eel_pain4  =[    $eeldth4, eel_pain5 ] {};
	QCPP_STATE(9.0f, G->eel_pain5);
}

// rogue_eel.qc:183
void eel_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_pain5, 2);
	// void() eel_pain5  =[    $eeldth3, eel_pain6 ] {};
	QCPP_STATE(8.0f, G->eel_pain6);
}

// rogue_eel.qc:184
void eel_pain6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_pain6, 2);
	// void() eel_pain6  =[    $eeldth2, eel_pain7 ] {};
	QCPP_STATE(7.0f, G->eel_pain7);
}

// rogue_eel.qc:185
void eel_pain7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_pain7, 2);
	// void() eel_pain7  =[    $eeldth1, eel_run1 ] {};
	QCPP_STATE(6.0f, G->eel_run1);
}

/*QUAKED monster_eel (1 0 0) (-16 -16 -24) (16 16 32) Ambush
*/
// rogue_eel.qc:190
void monster_eel ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_eel, 5);
	const Ent self = game::self ();
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/eel2.mdl", "progs/eelgib.mdl", "sound/eel/eactive1.wav", "sound/eel/eatt1.wav") && VR_Has4("sound/eel/edie3r.wav", "soun
	t0 = qc::VR_Has4(QSTR(57105, "progs/eel2.mdl"), QSTR(53723, "progs/eelgib.mdl"), QSTR(62369, "sound/eel/eactive1.wav"), QSTR(62370, "sound/eel/eatt1.wav"));
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::VR_Has4(QSTR(62371, "sound/eel/edie3r.wav"), QSTR(62372, "sound/eel/eelc5.wav"), QSTR(62373, "sound/eel/epain3.wav"), QSTR(53425, ""));
	}
	t0 = qc::VR_Pack_RequireSpawn(float(t0 && F(OFS_RETURN)), QSTR(62305, "Rogue"));
	if (!QI(t0))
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
	// precache_model("progs/eel2.mdl");
	QBUILTIN(qb::precache_model, QSTR(57105, "progs/eel2.mdl"));
	// precache_model("progs/eelgib.mdl");
	QBUILTIN(qb::precache_model, QSTR(53723, "progs/eelgib.mdl"));
	// precache_model("progs/gib1.mdl");
	QBUILTIN(qb::precache_model, QSTR(53702, "progs/gib1.mdl"));
	// precache_sound("eel/edie3r.wav");
	QBUILTIN(qb::precache_sound, QSTR(62367, "eel/edie3r.wav"));
	// precache_sound("eel/epain3.wav");
	QBUILTIN(qb::precache_sound, QSTR(62368, "eel/epain3.wav"));
	// precache_sound("eel/eactive1.wav");
	QBUILTIN(qb::precache_sound, QSTR(62365, "eel/eactive1.wav"));
	// precache_sound("eel/eatt1.wav");
	QBUILTIN(qb::precache_sound, QSTR(62366, "eel/eatt1.wav"));
	// precache_sound("eel/eelc5.wav");
	QBUILTIN(qb::precache_sound, QSTR(53643, "eel/eelc5.wav"));
	// monster_add_to_counter();
	qc::monster_add_to_counter();
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/eel2.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(57105, "progs/eel2.mdl"));
	// setsize(self, VEC_HULL_MIN, VEC_HULL_MAX);
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// self.health = 60;
	self.set (&qfields::health, 60.0f);
	// self.th_stand = eel_stand1;
	self.set (&qfields::th_stand, G->eel_stand1);
	// self.th_walk = eel_walk1;
	self.set (&qfields::th_walk, G->eel_walk1);
	// self.th_run = eel_run1;
	self.set (&qfields::th_run, G->eel_run1);
	// self.th_die = eel_death;
	self.set (&qfields::th_die, G->eel_death);
	// self.th_pain = eel_pain;
	self.set (&qfields::th_pain, G->eel_pain);
	// self.th_melee = eel_attack1;
	self.set (&qfields::th_melee, G->eel_attack1);
	// self.delay = time + random() * 6;
	t0 = qbi::random() * 6.0f;
	self.set (&qfields::delay, G->time + t0);
	// self.weapon = 0;
	self.set (&qfields::weapon, 0.0f);
	// swimmonster_start();
	qc::swimmonster_start();
	// };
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
