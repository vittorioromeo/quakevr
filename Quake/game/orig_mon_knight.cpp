// orig_mon_knight.cpp -- the game code of QuakeC's orig_mon_knight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/orig_mon_knight.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_util.h"
#include "decls/weapons.h"
#include "gview/orig_mon_knight.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
using game::Ent;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// orig_mon_knight.qc:61
void kn_idle_sound (Ent self)
{
	QCPP_FN (kn_idle_sound);
	if (qbi::random () < 0.200000003f)
	{
		// statue
		if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)2.0f))
		{
			qc::sound (self, qk::CHAN_VOICE, qc::VR_StatueFile (QS ("statue/idle.wav"), QS ("knight/idle.wav")), 1.0f, qk::ATTN_IDLE);
			return;
		}
		qc::sound (self, qk::CHAN_VOICE, QS ("knight/idle.wav"), 1.0f, qk::ATTN_IDLE);
	}
}

// orig_mon_knight.qc:99
static void knight_runatk1_act (Ent self)
{
	QCPP_VM ();
	// void()    knight_runatk1    =[    $runattack1,        knight_runatk2    ]
	if (qbi::random () > 0.5f)
	{
		qc::VR_SoundVaried (self, qk::CHAN_WEAPON, QS ("knight/sword2.wav"), 1.0f, qk::ATTN_NORM);
	}
	else
	{
		qc::VR_SoundVaried (self, qk::CHAN_WEAPON, QS ("knight/sword1.wav"), 1.0f, qk::ATTN_NORM);
	}
	qc::ai_charge (self, 20.0f);
}

// orig_mon_knight.qc:118
static void knight_atk1_act (Ent self)
{
	QCPP_VM ();
	// void()    knight_atk1    =[    $attackb1,        knight_atk2    ]
	qc::VR_SoundVaried (self, qk::CHAN_WEAPON, QS ("knight/sword1.wav"), 1.0f, qk::ATTN_NORM);
	qc::ai_charge (self, 0.0f);
}

// orig_mon_knight.qc:156
void knight_pain (Ent self, Ent, float)
{
	QCPP_FN (knight_pain);
	if (self->pain_finished > G->time)
	{
		return;
	}
	float r = qbi::random ();
	// statue
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)2.0f))
	{
		qc::sound (self, qk::CHAN_VOICE, qc::VR_StatueFile (QS ("statue/pain.wav"), QS ("knight/khurt.wav")), 1.0f, qk::ATTN_NORM);
	}
	else
	{
		qc::sound (self, qk::CHAN_VOICE, QS ("knight/khurt.wav"), 1.0f, qk::ATTN_NORM);
	}
	if (r < 0.850000024f)
	{
		game::playFrame (game::Fn (fnum::knight_pain1));
		self.set (&qfields::pain_finished, G->time + 1.0f);
		return;
	}
	game::playFrame (game::Fn (fnum::knight_painb1), self);
	self.set (&qfields::pain_finished, G->time + 1.0f);
}

// orig_mon_knight.qc:227
void knight_die ()
{
	QCPP_FN (knight_die);
	const Ent self = game::self ();
	if (!qc::VR_AG_Dying () && !(!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)2.0f)))
	{
		qc::VR_DropKnightSword (self, 0.0f);
	}
	if (self->health < -40.0f)
	{
		qc::sound (G->self, qk::CHAN_VOICE, QS ("player/udeath.wav"), 1.0f, qk::ATTN_NORM);
		// (adhead: an armed AD knight's own head, the Death Guard's, the Crossbow Knight's: VR_AM_HeadOf)
		qc::ThrowHead (self, qc::VR_AM_HeadOf (self, QS ("progs/h_knight.mdl")), self->health);
		// statue
		if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)2.0f))
		{
			int t90 = qc::VR_StatueFile (QS ("progs/statgib1.mdl"), QS ("progs/vr_rock1.mdl")).id ();
			qc::ThrowGib (self, Str (t90), self->health);
			int t91 = qc::VR_StatueFile (QS ("progs/statgib2.mdl"), QS ("progs/vr_rock2.mdl")).id ();
			qc::ThrowGib (self, Str (t91), self->health);
			int t92 = qc::VR_StatueFile (QS ("progs/statgib3.mdl"), QS ("progs/vr_rock3.mdl")).id ();
			qc::ThrowGib (self, Str (t92), self->health);
			return;
		}
		qc::ThrowGib (self, QS ("progs/gib1.mdl"), self->health);
		qc::ThrowGib (self, QS ("progs/gib2.mdl"), self->health);
		qc::ThrowGib (self, QS ("progs/gib3.mdl"), self->health);
		return;
	}
	// statue
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)2.0f))
	{
		int t93 = qc::VR_StatueFile (QS ("statue/death.wav"), QS ("knight/kdeath.wav")).id ();
		qc::sound (G->self, qk::CHAN_VOICE, Str (t93), 1.0f, qk::ATTN_NORM);
	}
	else
	{
		qc::sound (G->self, qk::CHAN_VOICE, QS ("knight/kdeath.wav"), 1.0f, qk::ATTN_NORM);
	}
	if (qbi::random () < 0.5f)
	{
		game::playFrame (game::Fn (fnum::knight_die1));
		return;
	}
	game::playFrame (game::Fn (fnum::knight_dieb1));
}

// orig_mon_knight.qc:269
void knight_pause (Ent self)
{
	QCPP_FN (knight_pause);
	qc::sound (self, qk::CHAN_VOICE, qc::VR_StatueFile (QS ("statue/see.wav"), QS ("knight/ksight.wav")), 1.0f, qk::ATTN_NORM);
	self.set (&qfields::takedamage, qk::DAMAGE_AIM);
	self.set (&qfields::th_stand, game::Fn (fnum::knight_stand1));
	self.set (&qfields::th_walk, game::Fn (fnum::knight_walk1));
	self.set (&qfields::th_run, game::Fn (fnum::knight_run1));
	self.set (&qfields::th_melee, game::Fn (fnum::knight_atk1));
	self.set (&qfields::th_pain, game::Fn (fnum::knight_pain));
	self.set (&qfields::th_die, game::Fn (fnum::knight_die));
	self.set (&qfields::use, game::Fn (fnum::SUB_Null));
	self.set (&qfields::think, game::Fn (fnum::knight_run1));
	self.set (&qfields::enemy, G->activator);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::think, game::Fn (fnum::FoundTarget));
	self.set (&qfields::delay, 0.0f);
}

// orig_mon_knight.qc:291
void knight_pause1 (Ent self)
{
	QCPP_FN (knight_pause1);
	self.set (&qfields::takedamage, qk::DAMAGE_NO);
	self.set (&qfields::use, game::Fn (fnum::knight_pause));
	self.set (&qfields::think, game::Fn (fnum::knight_pause1));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

/*QUAKED monster_knight (1 0 0) (-16 -16 -24) (16 16 40) Ambush Statue

Statue - select this to use the stone skin and have him frozen in place.

delay: time from sight to attack (default 5)
frame: frame to be frozen in. (default 44)
*/
// orig_mon_knight.qc:306
void monster_knight ()
{
	QCPP_FN (monster_knight);
	// VR: its armed version, a sword in its hand (vr_agknight: vr_armedrepl.qc)
	if (qc::VR_AKN_Replace () != 0.0f)
	{
		return;
	}
	if (qc::VR_SF_SpawnInhibited (game::self ()) != 0.0f)
	{
		return;
	}
	// VR_Knockdown_SetupOwn(cvarh_vr_knockdown_chance_knight, $painb9, knight_painb9); // VR: knocked down (vr_knockdown.qc): low: painb9 on rises
	qc::VR_Knockdown_SetupOwn (game::self (), G->cvarh_vr_knockdown_chance_knight, 39.0f, game::Fn (fnum::knight_painb9));
	if (G->deathmatch != 0.0f)
	{
		bi::remove (G->self);
		return;
	}
	bi::precache_model (QS ("progs/knight.mdl"));
	bi::precache_model (QS ("progs/h_knight.mdl"));
	// statue
	if (!qc::VR_OtherFlags () && (float)((int)E (G->self)->spawnflags & (int)2.0f))
	{
		bi::precache_model (Str (QI (qc::VR_StatueFile (QS ("progs/statgib1.mdl"), QS ("progs/vr_rock1.mdl")).bits ())));
		bi::precache_model (Str (QI (qc::VR_StatueFile (QS ("progs/statgib2.mdl"), QS ("progs/vr_rock2.mdl")).bits ())));
		bi::precache_model (Str (QI (qc::VR_StatueFile (QS ("progs/statgib3.mdl"), QS ("progs/vr_rock3.mdl")).bits ())));
		bi::precache_sound (Str (QI (qc::VR_StatueFile (QS ("statue/see.wav"), QS ("knight/ksight.wav")).bits ())));
		bi::precache_sound (Str (QI (qc::VR_StatueFile (QS ("statue/idle.wav"), QS ("knight/idle.wav")).bits ())));
		bi::precache_sound (Str (QI (qc::VR_StatueFile (QS ("statue/pain.wav"), QS ("knight/khurt.wav")).bits ())));
		bi::precache_sound (Str (QI (qc::VR_StatueFile (QS ("statue/death.wav"), QS ("knight/kdeath.wav")).bits ())));
	}
	else
	{
		bi::precache_sound (QS ("knight/kdeath.wav"));
		bi::precache_sound (QS ("knight/khurt.wav"));
		bi::precache_sound (QS ("knight/ksight.wav"));
		bi::precache_sound (QS ("knight/idle.wav"));
	}
	bi::precache_sound (QS ("knight/sword1.wav"));
	bi::precache_sound (QS ("knight/sword2.wav"));
	if ((!qc::VR_OtherFlags () && (float)((int)E (G->self)->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)) &&
	    !E (G->self)->cnt)
	{
		game::self ().set (&qfields::cnt, -1.0f);
	}
	game::self ().set (&qfields::health, 75.0f);
	qc::monster_add_to_counter (game::self ());
	if (!qc::VR_OtherFlags () && (float)((int)E (G->self)->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN))
	{
		game::self ().set (&qfields::use, game::Fn (fnum::knight_start));
		return;
	}
	game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
	game::self ().set (&qfields::movetype, qk::MOVETYPE_STEP);
	bi::setmodel (G->self, QS ("progs/knight.mdl"));
	bi::setsize (G->self, glm::vec3 (-12.0f, -12.0f, -24.0f), glm::vec3 (12.0f, 12.0f, 26.0f));
	// statue
	if (!qc::VR_OtherFlags () && (float)((int)E (G->self)->spawnflags & (int)2.0f))
	{
		if (E (G->self)->frame == 0.0f)
		{
			game::self ().set (&qfields::frame, 44.0f);
		}
		game::self ().set (&qfields::skin, 1.0f);
		if (QCPP_SNOT (E (G->self)->targetname))
		{
			bi::dprint (QS ("statue not targeted\n"));
			bi::dprint (E (G->self)->classname);
			bi::dprint (QS (" at "));
			bi::dprint (bi::vtos (E (G->self)->origin));
			bi::dprint (QS ("\n"));
			return;
		}
		game::self ().set (&qfields::use, game::Fn (fnum::knight_pause));
		game::self ().set (&qfields::th_stand, game::Fn (fnum::knight_pause1));
		game::self ().set (&qfields::th_walk, game::Fn (fnum::knight_pause1));
		game::self ().set (&qfields::th_run, game::Fn (fnum::knight_pause1));
		qc::walkmonster_start (game::self ());
		return;
	}
	game::self ().set (&qfields::th_stand, game::Fn (fnum::knight_stand1));
	game::self ().set (&qfields::th_walk, game::Fn (fnum::knight_walk1));
	game::self ().set (&qfields::th_run, game::Fn (fnum::knight_run1));
	game::self ().set (&qfields::th_melee, game::Fn (fnum::knight_atk1));
	game::self ().set (&qfields::th_pain, game::Fn (fnum::knight_pain));
	game::self ().set (&qfields::th_die, game::Fn (fnum::knight_die));
	qc::walkmonster_start (game::self ());
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_orig_mon_knight[] = {
	// orig_mon_knight.qc:50
	{fnum::knight_stand1, 0, fnum::knight_stand2, [] (Ent) { qc::ai_stand (); }}, // $stand1
	{fnum::knight_stand2, 1, fnum::knight_stand3, [] (Ent) { qc::ai_stand (); }}, // $stand2
	{fnum::knight_stand3, 2, fnum::knight_stand4, [] (Ent) { qc::ai_stand (); }}, // $stand3
	{fnum::knight_stand4, 3, fnum::knight_stand5, [] (Ent) { qc::ai_stand (); }}, // $stand4
	{fnum::knight_stand5, 4, fnum::knight_stand6, [] (Ent) { qc::ai_stand (); }}, // $stand5
	{fnum::knight_stand6, 5, fnum::knight_stand7, [] (Ent) { qc::ai_stand (); }}, // $stand6
	{fnum::knight_stand7, 6, fnum::knight_stand8, [] (Ent) { qc::ai_stand (); }}, // $stand7
	{fnum::knight_stand8, 7, fnum::knight_stand9, [] (Ent) { qc::ai_stand (); }}, // $stand8
	{fnum::knight_stand9, 8, fnum::knight_stand1, [] (Ent) { qc::ai_stand (); }}, // $stand9

	// orig_mon_knight.qc:71
	{fnum::knight_walk1, 52, fnum::knight_walk2, [] (Ent self) { qc::kn_idle_sound (self); qc::ai_walk (3.0f); }}, // $walk1
	{fnum::knight_walk2, 53, fnum::knight_walk3, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk2
	{fnum::knight_walk3, 54, fnum::knight_walk4, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk3
	{fnum::knight_walk4, 55, fnum::knight_walk5, [] (Ent) { qc::ai_walk (4.0f); }}, // $walk4
	{fnum::knight_walk5, 56, fnum::knight_walk6, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk5
	{fnum::knight_walk6, 57, fnum::knight_walk7, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk6
	{fnum::knight_walk7, 58, fnum::knight_walk8, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk7
	{fnum::knight_walk8, 59, fnum::knight_walk9, [] (Ent) { qc::ai_walk (4.0f); }}, // $walk8
	{fnum::knight_walk9, 60, fnum::knight_walk10, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk9
	{fnum::knight_walk10, 61, fnum::knight_walk11, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk10
	{fnum::knight_walk11, 62, fnum::knight_walk12, [] (Ent) { qc::ai_walk (2.0f); }}, // $walk11
	{fnum::knight_walk12, 63, fnum::knight_walk13, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk12
	{fnum::knight_walk13, 64, fnum::knight_walk14, [] (Ent) { qc::ai_walk (4.0f); }}, // $walk13
	{fnum::knight_walk14, 65, fnum::knight_walk1, [] (Ent) { qc::ai_walk (3.0f); }}, // $walk14

	// orig_mon_knight.qc:88
	{fnum::knight_run1, 9, fnum::knight_run2, [] (Ent self) { qc::kn_idle_sound (self); qc::ai_run (16.0f); }}, // $runb1
	{fnum::knight_run2, 10, fnum::knight_run3, [] (Ent) { qc::ai_run (20.0f); }}, // $runb2
	{fnum::knight_run3, 11, fnum::knight_run4, [] (Ent) { qc::ai_run (13.0f); }}, // $runb3
	{fnum::knight_run4, 12, fnum::knight_run5, [] (Ent) { qc::ai_run (7.0f); }}, // $runb4
	{fnum::knight_run5, 13, fnum::knight_run6, [] (Ent) { qc::ai_run (16.0f); }}, // $runb5
	{fnum::knight_run6, 14, fnum::knight_run7, [] (Ent) { qc::ai_run (20.0f); }}, // $runb6
	{fnum::knight_run7, 15, fnum::knight_run8, [] (Ent) { qc::ai_run (14.0f); }}, // $runb7
	{fnum::knight_run8, 16, fnum::knight_run1, [] (Ent) { qc::ai_run (6.0f); }}, // $runb8

	// orig_mon_knight.qc:99
	{fnum::knight_runatk1, 17, fnum::knight_runatk2, knight_runatk1_act}, // $runattack1
	{fnum::knight_runatk2, 18, fnum::knight_runatk3, [] (Ent self) { qc::ai_charge_side (self); }}, // $runattack2
	{fnum::knight_runatk3, 19, fnum::knight_runatk4, [] (Ent self) { qc::ai_charge_side (self); }}, // $runattack3
	{fnum::knight_runatk4, 20, fnum::knight_runatk5, [] (Ent self) { qc::ai_charge_side (self); }}, // $runattack4
	{fnum::knight_runatk5, 21, fnum::knight_runatk6, [] (Ent) { qc::ai_melee_side (); }}, // $runattack5
	{fnum::knight_runatk6, 22, fnum::knight_runatk7, [] (Ent) { qc::ai_melee_side (); }}, // $runattack6
	{fnum::knight_runatk7, 23, fnum::knight_runatk8, [] (Ent) { qc::ai_melee_side (); }}, // $runattack7
	{fnum::knight_runatk8, 24, fnum::knight_runatk9, [] (Ent) { qc::ai_melee_side (); }}, // $runattack8
	{fnum::knight_runatk9, 25, fnum::knight_runatk10, [] (Ent) { qc::ai_melee_side (); }}, // $runattack9
	{fnum::knight_runatk10, 26, fnum::knight_runatk11, [] (Ent self) { qc::ai_charge_side (self); }}, // $runattack10
	{fnum::knight_runatk11, 27, fnum::knight_run1, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $runattack11

	// orig_mon_knight.qc:118
	{fnum::knight_atk1, 42, fnum::knight_atk2, knight_atk1_act}, // $attackb1
	{fnum::knight_atk2, 43, fnum::knight_atk3, [] (Ent self) { qc::ai_charge (self, 7.0f); }}, // $attackb2
	{fnum::knight_atk3, 44, fnum::knight_atk4, [] (Ent self) { qc::ai_charge (self, 4.0f); }}, // $attackb3
	{fnum::knight_atk4, 45, fnum::knight_atk5, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $attackb4
	{fnum::knight_atk5, 46, fnum::knight_atk6, [] (Ent self) { qc::ai_charge (self, 3.0f); }}, // $attackb5
	{fnum::knight_atk6, 47, fnum::knight_atk7, [] (Ent self) { qc::ai_charge (self, 4.0f); qc::ai_melee (); }}, // $attackb6
	{fnum::knight_atk7, 48, fnum::knight_atk8, [] (Ent self) { qc::ai_charge (self, 1.0f); qc::ai_melee (); }}, // $attackb7
	{fnum::knight_atk8, 49, fnum::knight_atk9, [] (Ent self) { qc::ai_charge (self, 3.0f); qc::ai_melee (); }}, // $attackb8
	{fnum::knight_atk9, 50, fnum::knight_atk10, [] (Ent self) { qc::ai_charge (self, 1.0f); }}, // $attackb9
	{fnum::knight_atk10, 51, fnum::knight_run1, [] (Ent self) { qc::ai_charge (self, 5.0f); }}, // $attackb10

	// orig_mon_knight.qc:139
	{fnum::knight_pain1, 28, fnum::knight_pain2}, // $pain1
	{fnum::knight_pain2, 29, fnum::knight_pain3}, // $pain2
	{fnum::knight_pain3, 30, fnum::knight_run1}, // $pain3

	// orig_mon_knight.qc:143
	{fnum::knight_painb1, 31, fnum::knight_painb2, [] (Ent self) { qc::ai_painforward (self, 0.0f); }}, // $painb1
	{fnum::knight_painb2, 32, fnum::knight_painb3, [] (Ent self) { qc::ai_painforward (self, 3.0f); }}, // $painb2
	{fnum::knight_painb3, 33, fnum::knight_painb4}, // $painb3
	{fnum::knight_painb4, 34, fnum::knight_painb5}, // $painb4
	{fnum::knight_painb5, 35, fnum::knight_painb6, [] (Ent self) { qc::ai_painforward (self, 2.0f); }}, // $painb5
	{fnum::knight_painb6, 36, fnum::knight_painb7, [] (Ent self) { qc::ai_painforward (self, 4.0f); }}, // $painb6
	{fnum::knight_painb7, 37, fnum::knight_painb8, [] (Ent self) { qc::ai_painforward (self, 2.0f); }}, // $painb7
	{fnum::knight_painb8, 38, fnum::knight_painb9, [] (Ent self) { qc::ai_painforward (self, 5.0f); }}, // $painb8
	{fnum::knight_painb9, 39, fnum::knight_painb10, [] (Ent self) { qc::ai_painforward (self, 5.0f); }}, // $painb9
	{fnum::knight_painb10, 40, fnum::knight_painb11, [] (Ent self) { qc::ai_painforward (self, 0.0f); }}, // $painb10
	{fnum::knight_painb11, 41, fnum::knight_run1}, // $painb11

	// orig_mon_knight.qc:184
	{fnum::knight_bow1, 66, fnum::knight_bow2, [] (Ent) { qc::ai_turn (); }}, // $kneel1
	{fnum::knight_bow2, 67, fnum::knight_bow3, [] (Ent) { qc::ai_turn (); }}, // $kneel2
	{fnum::knight_bow3, 68, fnum::knight_bow4, [] (Ent) { qc::ai_turn (); }}, // $kneel3
	{fnum::knight_bow4, 69, fnum::knight_bow5, [] (Ent) { qc::ai_turn (); }}, // $kneel4
	{fnum::knight_bow5, 70, fnum::knight_bow5, [] (Ent) { qc::ai_turn (); }}, // $kneel5
	{fnum::knight_bow6, 69, fnum::knight_bow7, [] (Ent) { qc::ai_turn (); }}, // $kneel4
	{fnum::knight_bow7, 68, fnum::knight_bow8, [] (Ent) { qc::ai_turn (); }}, // $kneel3
	{fnum::knight_bow8, 67, fnum::knight_bow9, [] (Ent) { qc::ai_turn (); }}, // $kneel2
	{fnum::knight_bow9, 66, fnum::knight_bow10, [] (Ent) { qc::ai_turn (); }}, // $kneel1
	{fnum::knight_bow10, 52, fnum::knight_walk1, [] (Ent) { qc::ai_turn (); }}, // $walk1

	// orig_mon_knight.qc:199
	{fnum::knight_die1, 75, fnum::knight_die2}, // $death1
	{fnum::knight_die2, 76, fnum::knight_die3}, // $death2
	{fnum::knight_die3, 77, fnum::knight_die4, [] (Ent self) { self.set (&qfields::solid, 0.0f); }}, // $death3
	{fnum::knight_die4, 78, fnum::knight_die5}, // $death4
	{fnum::knight_die5, 79, fnum::knight_die6}, // $death5
	{fnum::knight_die6, 80, fnum::knight_die7}, // $death6
	{fnum::knight_die7, 81, fnum::knight_die8}, // $death7
	{fnum::knight_die8, 82, fnum::knight_die9}, // $death8
	{fnum::knight_die9, 83, fnum::knight_die10}, // $death9
	{fnum::knight_die10, 84, fnum::knight_die10, [] (Ent) { qc::monster_check_remove_corpse (); }}, // $death10

	// orig_mon_knight.qc:212
	{fnum::knight_dieb1, 85, fnum::knight_dieb2}, // $deathb1
	{fnum::knight_dieb2, 86, fnum::knight_dieb3}, // $deathb2
	{fnum::knight_dieb3, 87, fnum::knight_dieb4, [] (Ent self) { self.set (&qfields::solid, 0.0f); }}, // $deathb3
	{fnum::knight_dieb4, 88, fnum::knight_dieb5}, // $deathb4
	{fnum::knight_dieb5, 89, fnum::knight_dieb6}, // $deathb5
	{fnum::knight_dieb6, 90, fnum::knight_dieb7}, // $deathb6
	{fnum::knight_dieb7, 91, fnum::knight_dieb8}, // $deathb7
	{fnum::knight_dieb8, 92, fnum::knight_dieb9}, // $deathb8
	{fnum::knight_dieb9, 93, fnum::knight_dieb10}, // $deathb9
	{fnum::knight_dieb10, 94, fnum::knight_dieb11}, // $deathb10
	{fnum::knight_dieb11, 95, fnum::knight_dieb11, [] (Ent) { qc::monster_check_remove_corpse (); }}, // $deathb11
};
// clang-format on
extern const game::FrameTable orig_mon_knight_frames {frames_orig_mon_knight, (int)Q_COUNTOF (frames_orig_mon_knight)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
