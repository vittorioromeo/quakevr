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
		game::playFrame (G->sword_die1);
		// };
		return;
	}
	// sword_dieb1();
	game::playFrame (G->sword_dieb1);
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

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_rogue_invis_sw[] = {
	// rogue_invis_sw.qc:48
	{fnum::sword_stand1, 0, fnum::sword_stand1, [] (Ent) { qc::ai_stand (); }}, // $stand1

	// rogue_invis_sw.qc:67
	{fnum::sword_run1, 1, fnum::sword_run2, [] (Ent self) { QCPP_VM (); self.set (&qfields::effects, G->FL_CLIENT_); qc::ai_run (14.0f); }}, // $runb1
	{fnum::sword_run2, 2, fnum::sword_run3, [] (Ent) { qc::ai_run (14.0f); }}, // $runb2
	{fnum::sword_run3, 3, fnum::sword_run4, [] (Ent) { qc::ai_run (14.0f); }}, // $runb3
	{fnum::sword_run4, 4, fnum::sword_run5, [] (Ent) { qc::ai_run (14.0f); }}, // $runb4
	{fnum::sword_run5, 5, fnum::sword_run6, [] (Ent) { qc::ai_run (14.0f); }}, // $runb5
	{fnum::sword_run6, 6, fnum::sword_run7, [] (Ent) { qc::ai_run (14.0f); }}, // $runb6
	{fnum::sword_run7, 7, fnum::sword_run8, [] (Ent) { qc::ai_run (14.0f); }}, // $runb7
	{fnum::sword_run8, 8, fnum::sword_run1, [] (Ent) { qc::ai_run (14.0f); }}, // $runb8

	// rogue_invis_sw.qc:77
	{fnum::sword_atk1, 9, fnum::sword_atk2, [] (Ent self) { qc::sound (self, 0.0f, qstr::knight_sword1_wav, 1.0f, 1.0f); qc::ai_charge (self, 14.0f); }}, // $attackb1
	{fnum::sword_atk2, 10, fnum::sword_atk3, [] (Ent self) { qc::ai_charge (self, 14.0f); }}, // $attackb2
	{fnum::sword_atk3, 11, fnum::sword_atk4, [] (Ent self) { qc::ai_charge (self, 14.0f); }}, // $attackb3
	{fnum::sword_atk4, 12, fnum::sword_atk5, [] (Ent self) { qc::ai_charge (self, 14.0f); }}, // $attackb4
	{fnum::sword_atk5, 13, fnum::sword_atk6, [] (Ent) { qc::ai_melee (); }}, // $attackb5
	{fnum::sword_atk6, 14, fnum::sword_atk7, [] (Ent) { qc::ai_melee (); }}, // $attackb6
	{fnum::sword_atk7, 15, fnum::sword_atk8, [] (Ent) { qc::ai_melee (); }}, // $attackb7
	{fnum::sword_atk8, 16, fnum::sword_atk9, [] (Ent self) { qc::ai_charge (self, 14.0f); }}, // $attackb8
	{fnum::sword_atk9, 17, fnum::sword_atk10, [] (Ent self) { qc::ai_charge (self, 14.0f); }}, // $attackb9
	{fnum::sword_atk10, 18, fnum::sword_run1, [] (Ent self) { qc::ai_charge (self, 14.0f); }}, // $attackb10

	// rogue_invis_sw.qc:91
	{fnum::sword_die1, 19, fnum::sword_die2}, // $death1
	{fnum::sword_die2, 20, fnum::sword_die3}, // $death2
	{fnum::sword_die3, 21, fnum::sword_die4, [] (Ent self) { self.set (&qfields::solid, 0.0f); }}, // $death3
	{fnum::sword_die4, 22, fnum::sword_die5}, // $death4
	{fnum::sword_die5, 23, fnum::sword_die6}, // $death5
	{fnum::sword_die6, 24, fnum::sword_die7}, // $death6
	{fnum::sword_die7, 25, fnum::sword_die8, [] (Ent self) { QCPP_VM (); qc::sound (self, 1.0f, qstr::player_axhit2_wav, 0.5f, G->TRUE_); }}, // $death7
	{fnum::sword_die8, 26, fnum::sword_die9}, // $death8
	{fnum::sword_die9, 27, fnum::sword_die10}, // $death9
	{fnum::sword_die10, 28, fnum::sword_die10}, // $death10

	// rogue_invis_sw.qc:104
	{fnum::sword_dieb1, 29, fnum::sword_dieb2}, // $deathb1
	{fnum::sword_dieb2, 30, fnum::sword_dieb3}, // $deathb2
	{fnum::sword_dieb3, 31, fnum::sword_dieb4, [] (Ent self) { self.set (&qfields::solid, 0.0f); }}, // $deathb3
	{fnum::sword_dieb4, 32, fnum::sword_dieb5}, // $deathb4
	{fnum::sword_dieb5, 33, fnum::sword_dieb6}, // $deathb5
	{fnum::sword_dieb6, 34, fnum::sword_dieb7}, // $deathb6
	{fnum::sword_dieb7, 35, fnum::sword_dieb8, [] (Ent self) { QCPP_VM (); qc::sound (self, 1.0f, qstr::player_axhit2_wav, 0.5f, G->TRUE_); }}, // $deathb7
	{fnum::sword_dieb8, 36, fnum::sword_dieb9}, // $deathb8
	{fnum::sword_dieb9, 37, fnum::sword_dieb10}, // $deathb9
	{fnum::sword_dieb10, 38, fnum::sword_dieb11}, // $deathb10
	{fnum::sword_dieb11, 39, fnum::sword_dieb11}, // $deathb11
};
// clang-format on
extern const game::FrameTable rogue_invis_sw_frames {frames_rogue_invis_sw, (int)Q_COUNTOF (frames_rogue_invis_sw)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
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
