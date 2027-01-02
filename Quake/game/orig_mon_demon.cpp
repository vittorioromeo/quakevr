// orig_mon_demon.cpp -- the game code of QuakeC's orig_mon_demon.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/orig_mon_demon.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/weapons.h"
#include "gview/orig_mon_demon.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// orig_mon_demon.qc:48
static void demon1_walk1_act (Ent)
{
	QCPP_VM ();
	// void()    demon1_walk1    =[    $walk1,        demon1_walk2    ] {
	if (qbi::random () < 0.200000003f)
	{
		qc::sound (G->self, qk::CHAN_VOICE, QS ("demon/idle1.wav"), 1.0f, qk::ATTN_IDLE);
	}
	qc::ai_walk (8.0f);
}

// orig_mon_demon.qc:61
static void demon1_run1_act (Ent)
{
	QCPP_VM ();
	// void()    demon1_run1    =[    $run1,        demon1_run2    ] {
	if (qbi::random () < 0.200000003f)
	{
		qc::sound (G->self, qk::CHAN_VOICE, QS ("demon/idle1.wav"), 1.0f, qk::ATTN_IDLE);
	}
	qc::ai_run (20.0f);
}

// orig_mon_demon.qc:74
static void demon1_jump4_act (Ent self)
{
	QCPP_VM ();
	// void()    demon1_jump4    =[    $leap4,        demon1_jump5    ]
	qc::ai_face (self);
	self.set (&qfields::touch, game::Fn (fnum::Demon_JumpTouch));
	bi::makevectors (self->angles);
	QSETF (self, fld::origin_z, 354883, self->origin.z + 1.0f);
	self.set (&qfields::velocity, (G->v_forward * 600.0f) + glm::vec3 (0.0f, 0.0f, 250.0f));
	if ((float)((int)self->flags & (int)qk::FL_ONGROUND) != 0.0f)
	{
		self.set (&qfields::flags, self->flags - qk::FL_ONGROUND);
	}
}

// orig_mon_demon.qc:123
void demon1_pain (Ent self, Ent, float damage)
{
	QCPP_FN (demon1_pain);
	if (self->touch == game::Fn (fnum::Demon_JumpTouch))
	{
		return;
	}
	if (self->pain_finished > G->time)
	{
		return;
	}
	self.set (&qfields::pain_finished, G->time + 1.0f);
	qc::sound (self, qk::CHAN_VOICE, QS ("demon/dpain1.wav"), 1.0f, qk::ATTN_NORM);
	if ((qbi::random () * 200.0f) > damage)
	{
		// didn't flinch
		return;
	}
	game::playFrame (game::Fn (fnum::demon1_pain1));
}

// orig_mon_demon.qc:152
void demon_die (Ent self)
{
	QCPP_FN (demon_die);
	if (self->health < -80.0f)
	{
		qc::sound (self, qk::CHAN_VOICE, QS ("player/udeath.wav"), 1.0f, qk::ATTN_NORM);
		qc::ThrowHead (self, QS ("progs/h_demon.mdl"), self->health);
		qc::ThrowGib (self, QS ("progs/gib1.mdl"), self->health);
		qc::ThrowGib (self, QS ("progs/gib1.mdl"), self->health);
		qc::ThrowGib (self, QS ("progs/gib1.mdl"), self->health);
		return;
	}
	game::playFrame (game::Fn (fnum::demon1_die1), self);
}

// orig_mon_demon.qc:170
void Demon_MeleeAttack ()
{
	QCPP_FN (Demon_MeleeAttack);
	game::playFrame (game::Fn (fnum::demon1_atta1));
}

/*QUAKED monster_demon1 (1 0 0) (-32 -32 -24) (32 32 64) Ambush

*/
// orig_mon_demon.qc:179
void monster_demon1 (Ent self)
{
	QCPP_FN (monster_demon1);
	// VR_Knockdown_SetupReverse(vr_knockdown_chance_demon, $death9, $death1, -1, -1); // VR: knocked down (vr_knockdown.qc): its death backwards
	qc::VR_Knockdown_SetupReverse (self, 53.0f, 45.0f, -1.0f, -1.0f);
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	// (the ruleset's coop bits, as every other monster's: it had none)
	if (qc::VR_SF_SpawnInhibited (self) != 0.0f)
	{
		return;
	}
	bi::precache_model (QS ("progs/demon.mdl"));
	bi::precache_model (QS ("progs/h_demon.mdl"));
	bi::precache_sound (QS ("demon/ddeath.wav"));
	bi::precache_sound (QS ("demon/dhit2.wav"));
	bi::precache_sound (QS ("demon/djump.wav"));
	bi::precache_sound (QS ("demon/dpain1.wav"));
	bi::precache_sound (QS ("demon/idle1.wav"));
	bi::precache_sound (QS ("demon/sight2.wav"));
	if ((!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)) && !self->cnt)
	{
		self.set (&qfields::cnt, -1.0f);
	}
	self.set (&qfields::health, 300.0f);
	self.set (&qfields::th_stand, game::Fn (fnum::demon1_stand1));
	self.set (&qfields::th_walk, game::Fn (fnum::demon1_walk1));
	self.set (&qfields::th_run, game::Fn (fnum::demon1_run1));
	self.set (&qfields::th_die, game::Fn (fnum::demon_die));
	// one of two attacks
	self.set (&qfields::th_melee, game::Fn (fnum::Demon_MeleeAttack));
	// jump attack
	self.set (&qfields::th_missile, game::Fn (fnum::demon1_jump1));
	self.set (&qfields::th_pain, game::Fn (fnum::demon1_pain));
	qc::monster_add_to_counter (self);
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN))
	{
		self.set (&qfields::use, game::Fn (fnum::demon1_start));
		return;
	}
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	bi::setmodel (self, QS ("progs/demon.mdl"));
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 24.0f));
	qc::walkmonster_start (self);
}

// A ledge can hide the player's waist even though the head and shoulders
// are within claw reach. Trace to a point inside the exposed part of the
// hull, both when choosing the attack and when the animation strikes.
static bool fiendCanReachDown (Ent self)
{
	QCPP_VM ();
	const Ent foe = self->enemy;
	if (!foe || !(int (foe->flags) & int (qk::FL_CLIENT)))
		return false;
	const float feet = self->origin.z + self->mins.z;
	const float top = foe->origin.z + foe->maxs.z;
	if (foe->origin.z >= feet || top <= feet || qbi::vlen (foe->origin - self->origin) > qc::VR_MeleeReach (self, 100.0f))
		return false;
	glm::vec3 at = foe->origin;
	at.z = top - 1.0f;
	bi::traceline (self->origin, at, 1.0f, self);
	return !G->trace_startsolid && G->trace_fraction == 1.0f;
}

// orig_mon_demon.qc:247
float CheckDemonMelee (Ent self)
{
	QCPP_FN (CheckDemonMelee);
	// (you on a ledge over its head: its claws never get there, and it stood below and struck at the air for good)
	const Ent foe = self->enemy;
	if ((foe->origin.z + foe->mins.z) - (self->origin.z + self->mins.z) > 96.0f)
	{
		return 0.0f;
	}
	// (nor down to you from a ledge over your head: it leaps down, vr_foeai_climb_down.cpp)
	if ((self->origin.z + self->mins.z) > foe->origin.z + foe->maxs.z &&
	    qbi::vlen (foe->origin - self->origin) > qc::VR_MeleeReach (self, 100.0f))
	{
		return 0.0f;
	}
	// Prefer a reachable swipe over a route around the recess.
	if (G->enemy_range == qk::RANGE_MELEE && (!qc::VR_NAV_MeleeOff (self) || fiendCanReachDown (self)))
	{
		self.set (&qfields::attack_state, qk::AS_MELEE);
		return 1.0f;
	}
	return 0.0f;
}

// orig_mon_demon.qc:263
float CheckDemonJump (Ent self)
{
	QCPP_FN (CheckDemonJump);
	if ((self->origin.z + self->mins.z) >
	    ((E (self->enemy)->origin.z + E (self->enemy)->mins.z) + (0.75f * E (self->enemy)->size.z)))
	{
		return 0.0f;
	}
	if ((self->origin.z + self->maxs.z) <
	    ((E (self->enemy)->origin.z + E (self->enemy)->mins.z) + (0.25f * E (self->enemy)->size.z)))
	{
		return 0.0f;
	}
	glm::vec3 dist = E (self->enemy)->origin - self->origin;
	dist.z = 0.0f;
	float d = qbi::vlen (dist);
	if (d < 100.0f)
	{
		return 0.0f;
	}
	if (d > 200.0f)
	{
		if (qbi::random () < 0.899999976f)
		{
			return 0.0f;
		}
	}
	return 1.0f;
}

// orig_mon_demon.qc:293
float DemonCheckAttack (Ent self)
{
	QCPP_FN (DemonCheckAttack);
	if (qc::CheckDemonMelee (self) != 0.0f)
	{
		self.set (&qfields::attack_state, qk::AS_MELEE);
		return 1.0f;
	}
	if (qc::CheckDemonJump (self) != 0.0f)
	{
		self.set (&qfields::attack_state, qk::AS_MISSILE);
		qc::sound (self, qk::CHAN_VOICE, QS ("demon/djump.wav"), 1.0f, qk::ATTN_NORM);
		return 1.0f;
	}
	return 0.0f;
}

// orig_mon_demon.qc:315
void Demon_Melee (float side)
{
	QCPP_FN (Demon_Melee);
	[[maybe_unused]] glm::vec3 delta;
	// QVR: (melee arc: fight.qc)
	qc::VR_MeleeArc_Face (game::self ());
	// allow a little closing
	bi::walkmove (E (G->self)->ideal_yaw, 12.0f);
	delta = E (E (G->self)->enemy)->origin - E (G->self)->origin;
	const bool exposed = fiendCanReachDown (game::self ());
	if (!QI (qc::VR_MeleeBlow_Near (game::self (), 100.0f, 0.0f, exposed ? 0.0f : 1.0f)))
	{
		// QVR: (reach, melee arc, CanDamage: fight.qc VR_MeleeBlow)
		return;
	}
	qc::sound (G->self, qk::CHAN_WEAPON, QS ("demon/dhit2.wav"), 1.0f, qk::ATTN_NORM);
	float ldmg = 10.0f + (5.0f * qbi::random ());
	qc::T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ldmg);
	bi::makevectors (E (G->self)->angles);
	qc::SpawnMeatSpray (game::self (), E (G->self)->origin + (G->v_forward * 16.0f), side * G->v_right);
}

// orig_mon_demon.qc:337
void Demon_JumpTouch ()
{
	QCPP_FN (Demon_JumpTouch);
	if (E (G->self)->health <= 0.0f)
	{
		return;
	}
	if (E (G->other)->takedamage != 0.0f)
	{
		if (qbi::vlen (E (G->self)->velocity) > 400.0f)
		{
			float ldmg = 40.0f + (10.0f * qbi::random ());
			// QVR: (printed: vr_enemy_melee_arc_debug)
			qc::VR_MeleeBlow_Leap (game::self ());
			qc::T_Damage (G->other, G->self, G->self, ldmg);
			if (qc::VR_Leap_BlowEnded (game::self ()) != 0.0f)
			{
				// a parry owns the recovery think, its death its dying (VR_Leap_BlowEnded)
				return;
			}
		}
	}
	if (!QI (bi::checkbottom (G->self)))
	{
		if ((float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND) != 0.0f)
		{
			game::self ().set (&qfields::touch, game::Fn (fnum::SUB_Null));
			game::self ().set (&qfields::think, game::Fn (fnum::demon1_jump1));
			game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
		}
		// not on ground yet
		return;
	}
	game::self ().set (&qfields::touch, game::Fn (fnum::SUB_Null));
	game::self ().set (&qfields::think, game::Fn (fnum::demon1_jump11));
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f);
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_orig_mon_demon[] = {
	// orig_mon_demon.qc:34
	{fnum::demon1_stand1, 0, fnum::demon1_stand2, [] (Ent) { qc::ai_stand (); }}, // $stand1
	{fnum::demon1_stand2, 1, fnum::demon1_stand3, [] (Ent) { qc::ai_stand (); }}, // $stand2
	{fnum::demon1_stand3, 2, fnum::demon1_stand4, [] (Ent) { qc::ai_stand (); }}, // $stand3
	{fnum::demon1_stand4, 3, fnum::demon1_stand5, [] (Ent) { qc::ai_stand (); }}, // $stand4
	{fnum::demon1_stand5, 4, fnum::demon1_stand6, [] (Ent) { qc::ai_stand (); }}, // $stand5
	{fnum::demon1_stand6, 5, fnum::demon1_stand7, [] (Ent) { qc::ai_stand (); }}, // $stand6
	{fnum::demon1_stand7, 6, fnum::demon1_stand8, [] (Ent) { qc::ai_stand (); }}, // $stand7
	{fnum::demon1_stand8, 7, fnum::demon1_stand9, [] (Ent) { qc::ai_stand (); }}, // $stand8
	{fnum::demon1_stand9, 8, fnum::demon1_stand10, [] (Ent) { qc::ai_stand (); }}, // $stand9
	{fnum::demon1_stand10, 9, fnum::demon1_stand11, [] (Ent) { qc::ai_stand (); }}, // $stand10
	{fnum::demon1_stand11, 10, fnum::demon1_stand12, [] (Ent) { qc::ai_stand (); }}, // $stand11
	{fnum::demon1_stand12, 11, fnum::demon1_stand13, [] (Ent) { qc::ai_stand (); }}, // $stand12
	{fnum::demon1_stand13, 12, fnum::demon1_stand1, [] (Ent) { qc::ai_stand (); }}, // $stand13

	// orig_mon_demon.qc:48
	{fnum::demon1_walk1, 13, fnum::demon1_walk2, demon1_walk1_act}, // $walk1
	{fnum::demon1_walk2, 14, fnum::demon1_walk3, [] (Ent) { qc::ai_walk (6.0f); }}, // $walk2
	{fnum::demon1_walk3, 15, fnum::demon1_walk4, [] (Ent) { qc::ai_walk (6.0f); }}, // $walk3
	{fnum::demon1_walk4, 16, fnum::demon1_walk5, [] (Ent) { qc::ai_walk (7.0f); }}, // $walk4
	{fnum::demon1_walk5, 17, fnum::demon1_walk6, [] (Ent) { qc::ai_walk (4.0f); }}, // $walk5
	{fnum::demon1_walk6, 18, fnum::demon1_walk7, [] (Ent) { qc::ai_walk (6.0f); }}, // $walk6
	{fnum::demon1_walk7, 19, fnum::demon1_walk8, [] (Ent) { qc::ai_walk (10.0f); }}, // $walk7
	{fnum::demon1_walk8, 20, fnum::demon1_walk1, [] (Ent) { qc::ai_walk (10.0f); }}, // $walk8

	// orig_mon_demon.qc:61
	{fnum::demon1_run1, 21, fnum::demon1_run2, demon1_run1_act}, // $run1
	{fnum::demon1_run2, 22, fnum::demon1_run3, [] (Ent) { qc::ai_run (15.0f); }}, // $run2
	{fnum::demon1_run3, 23, fnum::demon1_run4, [] (Ent) { qc::ai_run (36.0f); }}, // $run3
	{fnum::demon1_run4, 24, fnum::demon1_run5, [] (Ent) { qc::ai_run (20.0f); }}, // $run4
	{fnum::demon1_run5, 25, fnum::demon1_run6, [] (Ent) { qc::ai_run (15.0f); }}, // $run5
	{fnum::demon1_run6, 26, fnum::demon1_run1, [] (Ent) { qc::ai_run (36.0f); }}, // $run6

	// orig_mon_demon.qc:71
	{fnum::demon1_jump1, 27, fnum::demon1_jump2, [] (Ent self) { qc::ai_face (self); }}, // $leap1
	{fnum::demon1_jump2, 28, fnum::demon1_jump3, [] (Ent self) { qc::ai_face (self); }}, // $leap2
	{fnum::demon1_jump3, 29, fnum::demon1_jump4, [] (Ent self) { qc::ai_face (self); }}, // $leap3
	{fnum::demon1_jump4, 30, fnum::demon1_jump5, demon1_jump4_act}, // $leap4
	{fnum::demon1_jump5, 31, fnum::demon1_jump6}, // $leap5
	{fnum::demon1_jump6, 32, fnum::demon1_jump7}, // $leap6
	{fnum::demon1_jump7, 33, fnum::demon1_jump8}, // $leap7
	{fnum::demon1_jump8, 34, fnum::demon1_jump9}, // $leap8
	{fnum::demon1_jump9, 35, fnum::demon1_jump10}, // $leap9
	{fnum::demon1_jump10, 36, fnum::demon1_jump1, [] (Ent self) { QCPP_VM (); self.set (&qfields::nextthink, G->time + 3.0f); }}, // $leap10
	{fnum::demon1_jump11, 37, fnum::demon1_jump12}, // $leap11
	{fnum::demon1_jump12, 38, fnum::demon1_run1}, // $leap12

	// orig_mon_demon.qc:99
	{fnum::demon1_atta1, 54, fnum::demon1_atta2, [] (Ent self) { qc::ai_charge (self, 4.0f); }}, // $attacka1
	{fnum::demon1_atta2, 55, fnum::demon1_atta3, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $attacka2
	{fnum::demon1_atta3, 56, fnum::demon1_atta4, [] (Ent self) { qc::ai_charge (self, 0.0f); }}, // $attacka3
	{fnum::demon1_atta4, 57, fnum::demon1_atta5, [] (Ent self) { qc::ai_charge (self, 1.0f); }}, // $attacka4
	{fnum::demon1_atta5, 58, fnum::demon1_atta6, [] (Ent self) { qc::ai_charge (self, 2.0f); qc::Demon_Melee (200.0f); }}, // $attacka5
	{fnum::demon1_atta6, 59, fnum::demon1_atta7, [] (Ent self) { qc::ai_charge (self, 1.0f); }}, // $attacka6
	{fnum::demon1_atta7, 60, fnum::demon1_atta8, [] (Ent self) { qc::ai_charge (self, 6.0f); }}, // $attacka7
	{fnum::demon1_atta8, 61, fnum::demon1_atta9, [] (Ent self) { qc::ai_charge (self, 8.0f); }}, // $attacka8
	{fnum::demon1_atta9, 62, fnum::demon1_atta10, [] (Ent self) { qc::ai_charge (self, 4.0f); }}, // $attacka9
	{fnum::demon1_atta10, 63, fnum::demon1_atta11, [] (Ent self) { qc::ai_charge (self, 2.0f); }}, // $attacka10
	{fnum::demon1_atta11, 64, fnum::demon1_atta12, [] (Ent) { qc::Demon_Melee (-200.0f); }}, // $attacka11
	{fnum::demon1_atta12, 65, fnum::demon1_atta13, [] (Ent self) { qc::ai_charge (self, 5.0f); }}, // $attacka12
	{fnum::demon1_atta13, 66, fnum::demon1_atta14, [] (Ent self) { qc::ai_charge (self, 8.0f); }}, // $attacka13
	{fnum::demon1_atta14, 67, fnum::demon1_atta15, [] (Ent self) { qc::ai_charge (self, 4.0f); }}, // $attacka14
	{fnum::demon1_atta15, 68, fnum::demon1_run1, [] (Ent self) { qc::ai_charge (self, 4.0f); }}, // $attacka15

	// orig_mon_demon.qc:115
	{fnum::demon1_pain1, 39, fnum::demon1_pain2}, // $pain1
	{fnum::demon1_pain2, 40, fnum::demon1_pain3}, // $pain2
	{fnum::demon1_pain3, 41, fnum::demon1_pain4}, // $pain3
	{fnum::demon1_pain4, 42, fnum::demon1_pain5}, // $pain4
	{fnum::demon1_pain5, 43, fnum::demon1_pain6}, // $pain5
	{fnum::demon1_pain6, 44, fnum::demon1_run1}, // $pain6

	// orig_mon_demon.qc:139
	{fnum::demon1_die1, 45, fnum::demon1_die2, [] (Ent self) { qc::sound (self, qk::CHAN_VOICE, QS ("demon/ddeath.wav"), 1.0f, qk::ATTN_NORM); }}, // $death1
	{fnum::demon1_die2, 46, fnum::demon1_die3}, // $death2
	{fnum::demon1_die3, 47, fnum::demon1_die4}, // $death3
	{fnum::demon1_die4, 48, fnum::demon1_die5}, // $death4
	{fnum::demon1_die5, 49, fnum::demon1_die6}, // $death5
	{fnum::demon1_die6, 50, fnum::demon1_die7, [] (Ent self) { self.set (&qfields::solid, 0.0f); }}, // $death6
	{fnum::demon1_die7, 51, fnum::demon1_die8}, // $death7
	{fnum::demon1_die8, 52, fnum::demon1_die9}, // $death8
	{fnum::demon1_die9, 53, fnum::demon1_die9, [] (Ent) { qc::monster_check_remove_corpse (); }}, // $death9
};
// clang-format on
extern const game::FrameTable orig_mon_demon_frames {frames_orig_mon_demon, (int)Q_COUNTOF (frames_orig_mon_demon)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
