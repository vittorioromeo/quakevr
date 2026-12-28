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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm eel_eactive1_wav {62365}; // "eel/eactive1.wav"
constexpr game::StrImm eel_eatt1_wav {62366}; // "eel/eatt1.wav"
constexpr game::StrImm eel_edie3r_wav {62367}; // "eel/edie3r.wav"
constexpr game::StrImm eel_eelc5_wav {53643}; // "eel/eelc5.wav"
constexpr game::StrImm eel_epain3_wav {62368}; // "eel/epain3.wav"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm progs_eel2_mdl {57105}; // "progs/eel2.mdl"
constexpr game::StrImm progs_eelgib_mdl {53723}; // "progs/eelgib.mdl"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm rogue {62305}; // "Rogue"
constexpr game::StrImm sound_eel_eactive1_wav {62369}; // "sound/eel/eactive1.wav"
constexpr game::StrImm sound_eel_eatt1_wav {62370}; // "sound/eel/eatt1.wav"
constexpr game::StrImm sound_eel_edie3r_wav {62371}; // "sound/eel/edie3r.wav"
constexpr game::StrImm sound_eel_eelc5_wav {62372}; // "sound/eel/eelc5.wav"
constexpr game::StrImm sound_eel_epain3_wav {62373}; // "sound/eel/epain3.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// rogue_eel.qc:11
void eel_pitch_change ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_pitch_change);
	// if(pointcontents(self.origin) != CONTENT_WATER)
	if (bi::pointcontents (E (G->self)->origin) != G->CONTENT_WATER_)
	{
		// droptofloor();
		bi::droptofloor ();
		// T_Damage(self, world, world, 6);
		qc::T_Damage (G->self, G->world, G->world, 6.0f);
		// return;
		return;
	}
	// if(time < self.delay)
	if (G->time < E (G->self)->delay)
	{
		// return;
		return;
	}
	// if(self.weapon > 10)
	if (E (G->self)->weapon > 10.0f)
	{
		// self.weapon = -10;
		game::self ().set (&qfields::weapon, -10.0f);
	}
	// if(self.weapon < 0)
	if (E (G->self)->weapon < 0.0f)
	{
		// self.angles_x = self.angles_x - 1.5;
		QSETF (G->self, fld::angles_x, 381144, E (G->self)->angles.x - 1.5f);
		// else if(self.weapon > 0)
	}
	else if (E (G->self)->weapon > 0.0f)
	{
		// self.angles_x = self.angles_x + 1.5;
		QSETF (G->self, fld::angles_x, 381152, E (G->self)->angles.x + 1.5f);
	}
	// self.weapon = self.weapon + 1;
	game::self ().set (&qfields::weapon, E (G->self)->weapon + 1.0f);
	// };
}

// rogue_eel.qc:46
static void eel_walk1_act (Ent)
{
	QCPP_VM ();
	// void() eel_walk1  =[ $eelswim1, eel_walk2 ]
	bool t0;
	// if(random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "eel/eactive1.wav", 1, ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::eel_eactive1_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// ai_walk(6);
	qc::ai_walk (6.0f);
	// eel_pitch_change();
	qc::eel_pitch_change ();
	// };
}

// rogue_eel.qc:59
static void eel_run1_act (Ent)
{
	QCPP_VM ();
	// void() eel_run1  =[      $eelswim1, eel_run2 ]
	bool t0;
	// if(random() < 0.4)
	t0 = qbi::random () < 0.400000006f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "eel/eactive1.wav", 1, ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::eel_eactive1_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// ai_run(10);
	qc::ai_run (10.0f);
	// eel_pitch_change();
	qc::eel_pitch_change ();
	// };
}

// rogue_eel.qc:73
void eel_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_melee);
	float attackOK;
	// attackOK = 1;
	attackOK = 1.0f;
	// traceline (self.origin, self.enemy.origin, FALSE, self);
	bi::traceline (E (G->self)->origin, E (E (G->self)->enemy)->origin, G->cVR_OffHand, G->self);
	// if(trace_ent != self.enemy)
	if (G->trace_ent != E (G->self)->enemy)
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
		qc::T_EELZap (G->self, G->self, 45.0f);
	}
	// self.skin=0;
	game::self ().set (&qfields::skin, 0.0f);
	// self.effects=0;
	game::self ().set (&qfields::effects, 0.0f);
	// };
}

// rogue_eel.qc:105
static void eel_attack8_act (Ent)
{
	QCPP_VM ();
	// void() eel_attack8 =[ $eelswim2, eel_attack9 ]
	// self.effects = EF_DIMLIGHT;
	game::self ().set (&qfields::effects, G->FL_CLIENT_);
	// self.skin=1;
	game::self ().set (&qfields::skin, 1.0f);
	// ai_charge(8);
	qc::ai_charge (game::self (), 8.0f);
	// eel_pitch_change();
	qc::eel_pitch_change ();
	// sound(self, CHAN_WEAPON, "eel/eatt1.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->TRUE_, qstr::eel_eatt1_wav, 1.0f, G->TRUE_);
	// };
}

// rogue_eel.qc:117
static void eel_attack11_act (Ent)
{
	QCPP_VM ();
	// void() eel_attack11=[ $eelswim5, eel_attack12 ]
	// { self.effects = EF_BRIGHTLIGHT; self.skin=4;ai_charge(8);eel_pitch_change();};
	game::self ().set (&qfields::effects, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	game::self ().set (&qfields::skin, 4.0f);
	qc::ai_charge (game::self (), 8.0f);
	qc::eel_pitch_change ();
}

// rogue_eel.qc:122
static void eel_death1_act (Ent self)
{
	QCPP_VM ();
	// void() eel_death1 =[    $eeldth1,    eel_death2    ]
	// self.skin = 0;
	self.set (&qfields::skin, 0.0f);
	// self.effects = 0;
	self.set (&qfields::effects, 0.0f);
	// sound(self, CHAN_VOICE, "eel/edie3r.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::eel_edie3r_wav, 1.0f, G->TRUE_);
	// };
}

// rogue_eel.qc:145
void eel_death (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_death);
	// self.flags = self.flags + FL_SWIM;
	self.set (&qfields::flags, self->flags + G->VR_ATT_DAGGER_);
	// setsize(self, '0 0 0', '0 0 0');
	bi::setsize (self, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
	// if(self.health < -12)
	if (self->health < -12.0f)
	{
		// self.skin = 0;
		self.set (&qfields::skin, 0.0f);
		// self.effects = 0;
		self.set (&qfields::effects, 0.0f);
		// ThrowHead ("progs/eelgib.mdl", self.health);
		qc::ThrowHead (self, qstr::progs_eelgib_mdl, self->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib1_mdl, self->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib1_mdl, self->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib1_mdl, self->health);
		// return;
		return;
	}
	// eel_death1();
	game::playFrame (G->eel_death1, self);
	// };
}

// rogue_eel.qc:167
void eel_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::eel_pain);
	// eel_pain1();
	game::playFrame (G->eel_pain1, self);
	// }
}

// rogue_eel.qc:171
static void eel_pain1_act (Ent self)
{
	QCPP_VM ();
	// void() eel_pain1  =[    $eeldth1, eel_pain2 ]
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// self.pain_finished = time + 1;
	self.set (&qfields::pain_finished, G->time + 1.0f);
	// sound(self, CHAN_VOICE, "eel/epain3.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::eel_epain3_wav, 1.0f, G->TRUE_);
	// self.skin=0;
	self.set (&qfields::skin, 0.0f);
	// };
}

/*QUAKED monster_eel (1 0 0) (-16 -16 -24) (16 16 32) Ambush
*/
// rogue_eel.qc:190
void monster_eel (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_eel);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/eel2.mdl", "progs/eelgib.mdl", "sound/eel/eactive1.wav", "sound/eel/eatt1.wav") && VR_Has4("sound/eel/edie3r.wav", "soun
	t0 = qc::VR_Has4 (qstr::progs_eel2_mdl, qstr::progs_eelgib_mdl, qstr::sound_eel_eactive1_wav, qstr::sound_eel_eatt1_wav);
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Has4 (qstr::sound_eel_edie3r_wav,
		                              qstr::sound_eel_eelc5_wav,
		                              qstr::sound_eel_epain3_wav,
		                              qstr::empty);
	}
	t0 = qc::VR_Pack_RequireSpawn (self, float (t0 && F (OFS_RETURN)), qstr::rogue);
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
	// precache_model("progs/eel2.mdl");
	bi::precache_model (qstr::progs_eel2_mdl);
	// precache_model("progs/eelgib.mdl");
	bi::precache_model (qstr::progs_eelgib_mdl);
	// precache_model("progs/gib1.mdl");
	bi::precache_model (qstr::progs_gib1_mdl);
	// precache_sound("eel/edie3r.wav");
	bi::precache_sound (qstr::eel_edie3r_wav);
	// precache_sound("eel/epain3.wav");
	bi::precache_sound (qstr::eel_epain3_wav);
	// precache_sound("eel/eactive1.wav");
	bi::precache_sound (qstr::eel_eactive1_wav);
	// precache_sound("eel/eatt1.wav");
	bi::precache_sound (qstr::eel_eatt1_wav);
	// precache_sound("eel/eelc5.wav");
	bi::precache_sound (qstr::eel_eelc5_wav);
	// monster_add_to_counter();
	qc::monster_add_to_counter (self);
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/eel2.mdl");
	bi::setmodel (self, qstr::progs_eel2_mdl);
	// setsize(self, VEC_HULL_MIN, VEC_HULL_MAX);
	bi::setsize (self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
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
	t0 = qbi::random () * 6.0f;
	self.set (&qfields::delay, G->time + t0);
	// self.weapon = 0;
	self.set (&qfields::weapon, 0.0f);
	// swimmonster_start();
	qc::swimmonster_start (self);
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_rogue_eel[] = {
	// rogue_eel.qc:33
	{fnum::eel_stand1, 0, fnum::eel_stand2, [] (Ent) { qc::ai_stand (); qc::eel_pitch_change (); }}, // $eelswim1
	{fnum::eel_stand2, 1, fnum::eel_stand3, [] (Ent) { qc::ai_stand (); qc::eel_pitch_change (); }}, // $eelswim2
	{fnum::eel_stand3, 2, fnum::eel_stand4, [] (Ent) { qc::ai_stand (); qc::eel_pitch_change (); }}, // $eelswim3
	{fnum::eel_stand4, 3, fnum::eel_stand5, [] (Ent) { qc::ai_stand (); qc::eel_pitch_change (); }}, // $eelswim4
	{fnum::eel_stand5, 4, fnum::eel_stand6, [] (Ent) { qc::ai_stand (); qc::eel_pitch_change (); }}, // $eelswim5
	{fnum::eel_stand6, 5, fnum::eel_stand1, [] (Ent) { qc::ai_stand (); qc::eel_pitch_change (); }}, // $eelswim6

	// rogue_eel.qc:46
	{fnum::eel_walk1, 0, fnum::eel_walk2, eel_walk1_act}, // $eelswim1
	{fnum::eel_walk2, 1, fnum::eel_walk3, [] (Ent) { qc::ai_walk (6.0f); qc::eel_pitch_change (); }}, // $eelswim2
	{fnum::eel_walk3, 2, fnum::eel_walk4, [] (Ent) { qc::ai_walk (6.0f); qc::eel_pitch_change (); }}, // $eelswim3
	{fnum::eel_walk4, 3, fnum::eel_walk5, [] (Ent) { qc::ai_walk (6.0f); qc::eel_pitch_change (); }}, // $eelswim4
	{fnum::eel_walk5, 4, fnum::eel_walk6, [] (Ent) { qc::ai_walk (6.0f); qc::eel_pitch_change (); }}, // $eelswim5
	{fnum::eel_walk6, 5, fnum::eel_walk1, [] (Ent) { qc::ai_walk (6.0f); qc::eel_pitch_change (); }}, // $eelswim6

	// rogue_eel.qc:59
	{fnum::eel_run1, 0, fnum::eel_run2, eel_run1_act}, // $eelswim1
	{fnum::eel_run2, 1, fnum::eel_run3, [] (Ent) { qc::ai_run (10.0f); qc::eel_pitch_change (); }}, // $eelswim2
	{fnum::eel_run3, 2, fnum::eel_run4, [] (Ent) { qc::ai_run (10.0f); qc::eel_pitch_change (); }}, // $eelswim3
	{fnum::eel_run4, 3, fnum::eel_run5, [] (Ent) { qc::ai_run (10.0f); qc::eel_pitch_change (); }}, // $eelswim4
	{fnum::eel_run5, 4, fnum::eel_run6, [] (Ent) { qc::ai_run (10.0f); qc::eel_pitch_change (); }}, // $eelswim5
	{fnum::eel_run6, 5, fnum::eel_run1, [] (Ent) { qc::ai_run (10.0f); qc::eel_pitch_change (); }}, // $eelswim6

	// rogue_eel.qc:91
	{fnum::eel_attack1, 0, fnum::eel_attack2, [] (Ent self) { qc::ai_charge (self, 8.0f); qc::eel_pitch_change (); }}, // $eelswim1
	{fnum::eel_attack2, 1, fnum::eel_attack3, [] (Ent self) { qc::ai_charge (self, 8.0f); qc::eel_pitch_change (); }}, // $eelswim2
	{fnum::eel_attack3, 2, fnum::eel_attack4, [] (Ent self) { qc::ai_charge (self, 8.0f); qc::eel_pitch_change (); }}, // $eelswim3
	{fnum::eel_attack4, 3, fnum::eel_attack5, [] (Ent self) { qc::ai_charge (self, 8.0f); qc::eel_pitch_change (); }}, // $eelswim4
	{fnum::eel_attack5, 4, fnum::eel_attack6, [] (Ent self) { qc::ai_charge (self, 8.0f); qc::eel_pitch_change (); }}, // $eelswim5
	{fnum::eel_attack6, 5, fnum::eel_attack7, [] (Ent self) { qc::ai_charge (self, 8.0f); qc::eel_pitch_change (); }}, // $eelswim6
	{fnum::eel_attack7, 0, fnum::eel_attack8, [] (Ent self) { qc::ai_charge (self, 8.0f); qc::eel_pitch_change (); }}, // $eelswim1
	{fnum::eel_attack8, 1, fnum::eel_attack9, eel_attack8_act}, // $eelswim2
	{fnum::eel_attack9, 2, fnum::eel_attack10, [] (Ent self) { self.set (&qfields::skin, 2.0f); qc::ai_charge (game::self (), 8.0f); qc::eel_pitch_change (); }}, // $eelswim3
	{fnum::eel_attack10, 3, fnum::eel_attack11, [] (Ent self) { self.set (&qfields::skin, 3.0f); qc::ai_charge (game::self (), 8.0f); qc::eel_pitch_change (); }}, // $eelswim4
	{fnum::eel_attack11, 4, fnum::eel_attack12, eel_attack11_act}, // $eelswim5
	{fnum::eel_attack12, 5, fnum::eel_run1, [] (Ent self) { self.set (&qfields::skin, 5.0f); qc::eel_melee (); }}, // $eelswim6

	// rogue_eel.qc:122
	{fnum::eel_death1, 6, fnum::eel_death2, eel_death1_act}, // $eeldth1
	{fnum::eel_death2, 7, fnum::eel_death3}, // $eeldth2
	{fnum::eel_death3, 8, fnum::eel_death4}, // $eeldth3
	{fnum::eel_death4, 9, fnum::eel_death5}, // $eeldth4
	{fnum::eel_death5, 8, fnum::eel_death6}, // $eeldth3
	{fnum::eel_death6, 7, fnum::eel_death7}, // $eeldth2
	{fnum::eel_death7, 6, fnum::eel_death8}, // $eeldth1
	{fnum::eel_death8, 7, fnum::eel_death9}, // $eeldth2
	{fnum::eel_death9, 8, fnum::eel_death10}, // $eeldth3
	{fnum::eel_death10, 9, fnum::eel_death11}, // $eeldth4
	{fnum::eel_death11, 10, fnum::eel_death12, [] (Ent self) { QCPP_VM (); self.set (&qfields::flags, self->flags - G->VR_ATT_DAGGER_); }}, // $eeldth5
	{fnum::eel_death12, 11, fnum::eel_death13}, // $eeldth6
	{fnum::eel_death13, 12, fnum::eel_death14}, // $eeldth7
	{fnum::eel_death14, 13, fnum::eel_death15}, // $eeldth8
	{fnum::eel_death15, 14, fnum::eel_death16, [] (Ent) { bi::droptofloor (); }}, // $eeldth9
	{fnum::eel_death16, 15, fnum::eel_death16, [] (Ent self) { self.set (&qfields::solid, 0.0f); }}, // $eeldth10

	// rogue_eel.qc:171
	{fnum::eel_pain1, 6, fnum::eel_pain2, eel_pain1_act}, // $eeldth1
	{fnum::eel_pain2, 7, fnum::eel_pain3}, // $eeldth2
	{fnum::eel_pain3, 8, fnum::eel_pain4}, // $eeldth3
	{fnum::eel_pain4, 9, fnum::eel_pain5}, // $eeldth4
	{fnum::eel_pain5, 8, fnum::eel_pain6}, // $eeldth3
	{fnum::eel_pain6, 7, fnum::eel_pain7}, // $eeldth2
	{fnum::eel_pain7, 6, fnum::eel_run1}, // $eeldth1
};
// clang-format on
extern const game::FrameTable rogue_eel_frames {frames_rogue_eel, (int)Q_COUNTOF (frames_rogue_eel)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void eel_pitch_change ()
{
	float* const qg = qcvm->globals;
	qc::eel_pitch_change ();
	QCPP_DONEG ();
}
void eel_melee ()
{
	float* const qg = qcvm->globals;
	qc::eel_melee ();
	QCPP_DONEG ();
}
void eel_death ()
{
	float* const qg = qcvm->globals;
	qc::eel_death (game::self ());
	QCPP_DONEG ();
}
void eel_pain ()
{
	float* const qg = qcvm->globals;
	qc::eel_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void monster_eel ()
{
	float* const qg = qcvm->globals;
	qc::monster_eel (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
