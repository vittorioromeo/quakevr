// orig_mon_fish.cpp -- the game code of QuakeC's orig_mon_fish.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/orig_mon_fish.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "gview/orig_mon_fish.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// orig_mon_fish.qc:59
static void f_run1_act (Ent)
{
	QCPP_VM ();
	// void() f_run1  =[      $swim1, f_run2 ] {ai_run(12);
	qc::ai_run (12.0f);
	if (qbi::random () < 0.5f)
	{
		qc::sound (G->self, qk::CHAN_VOICE, QS ("fish/idle.wav"), 1.0f, qk::ATTN_NORM);
	}
}

// orig_mon_fish.qc:73
void fish_melee ()
{
	QCPP_FN (fish_melee);
	[[maybe_unused]] glm::vec3 delta;
	if (!E (G->self)->enemy)
	{
		// removed before stroke
		return;
	}
	delta = E (E (G->self)->enemy)->origin - E (G->self)->origin;
	if (!QI (qc::VR_MeleeBlow_Near (game::self (), 60.0f, 0.0f, 0.0f)))
	{
		// QVR: (reach, melee arc: fight.qc VR_MeleeBlow)
		return;
	}
	qc::sound (G->self, qk::CHAN_VOICE, QS ("fish/bite.wav"), 1.0f, qk::ATTN_NORM);
	int t0 = QI (qbi::random ());
	float ldmg = (QF (t0) + qbi::random ()) * 3.0f;
	qc::T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ldmg);
}

// orig_mon_fish.qc:138
void fish_die (Ent self)
{
	QCPP_FN (fish_die);
	if (self->health < -20.0f)
	{
		qc::sound (self, qk::CHAN_VOICE, QS ("player/udeath.wav"), 1.0f, qk::ATTN_NORM);
		qc::ThrowGib (self, QS ("progs/gib1.mdl"), self->health);
		qc::ThrowGib (self, QS ("progs/gib2.mdl"), self->health);
		qc::ThrowGib (self, QS ("progs/gib3.mdl"), self->health);
		self.set (&qfields::think, game::Fn (fnum::SUB_Remove));
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		return;
	}
	game::playFrame (game::Fn (fnum::f_death1), self);
}

// orig_mon_fish.qc:166
void fish_pain (Ent, float)
{
	QCPP_FN (fish_pain);
	game::playFrame (game::Fn (fnum::f_pain1));
}

/*QUAKED monster_fish (1 0 0) (-16 -16 -24) (16 16 24) Ambush
*/
// orig_mon_fish.qc:177
void monster_fish (Ent self)
{
	QCPP_FN (monster_fish);
	if (qc::VR_SF_SpawnInhibited (self) != 0.0f)
	{
		return;
	}
	if (G->deathmatch != 0.0f)
	{
		bi::remove (self);
		return;
	}
	bi::precache_model2 (QS ("progs/fish.mdl"));
	bi::precache_sound2 (QS ("fish/death.wav"));
	bi::precache_sound2 (QS ("fish/bite.wav"));
	bi::precache_sound2 (QS ("fish/idle.wav"));
	if ((!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)) && !self->cnt)
	{
		self.set (&qfields::cnt, -1.0f);
	}
	self.set (&qfields::health, 25.0f);
	self.set (&qfields::th_stand, game::Fn (fnum::f_stand1));
	self.set (&qfields::th_walk, game::Fn (fnum::f_walk1));
	self.set (&qfields::th_run, game::Fn (fnum::f_run1));
	self.set (&qfields::th_die, game::Fn (fnum::fish_die));
	self.set (&qfields::th_pain, game::Fn (fnum::fish_pain));
	self.set (&qfields::th_melee, game::Fn (fnum::f_attack1));
	qc::monster_add_to_counter (self);
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN))
	{
		self.set (&qfields::use, game::Fn (fnum::fish_start));
		return;
	}
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	bi::setmodel (self, QS ("progs/fish.mdl"));
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 24.0f));
	qc::swimmonster_start (self);
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_orig_mon_fish[] = {
	// orig_mon_fish.qc:21
	{fnum::f_stand1, 39, fnum::f_stand2, [] (Ent) { qc::ai_stand (); }}, // $swim1
	{fnum::f_stand2, 40, fnum::f_stand3, [] (Ent) { qc::ai_stand (); }}, // $swim2
	{fnum::f_stand3, 41, fnum::f_stand4, [] (Ent) { qc::ai_stand (); }}, // $swim3
	{fnum::f_stand4, 42, fnum::f_stand5, [] (Ent) { qc::ai_stand (); }}, // $swim4
	{fnum::f_stand5, 43, fnum::f_stand6, [] (Ent) { qc::ai_stand (); }}, // $swim5
	{fnum::f_stand6, 44, fnum::f_stand7, [] (Ent) { qc::ai_stand (); }}, // $swim6
	{fnum::f_stand7, 45, fnum::f_stand8, [] (Ent) { qc::ai_stand (); }}, // $swim7
	{fnum::f_stand8, 46, fnum::f_stand9, [] (Ent) { qc::ai_stand (); }}, // $swim8
	{fnum::f_stand9, 47, fnum::f_stand10, [] (Ent) { qc::ai_stand (); }}, // $swim9
	{fnum::f_stand10, 48, fnum::f_stand11, [] (Ent) { qc::ai_stand (); }}, // $swim10
	{fnum::f_stand11, 49, fnum::f_stand12, [] (Ent) { qc::ai_stand (); }}, // $swim11
	{fnum::f_stand12, 50, fnum::f_stand13, [] (Ent) { qc::ai_stand (); }}, // $swim12
	{fnum::f_stand13, 51, fnum::f_stand14, [] (Ent) { qc::ai_stand (); }}, // $swim13
	{fnum::f_stand14, 52, fnum::f_stand15, [] (Ent) { qc::ai_stand (); }}, // $swim14
	{fnum::f_stand15, 53, fnum::f_stand16, [] (Ent) { qc::ai_stand (); }}, // $swim15
	{fnum::f_stand16, 54, fnum::f_stand17, [] (Ent) { qc::ai_stand (); }}, // $swim16
	{fnum::f_stand17, 55, fnum::f_stand18, [] (Ent) { qc::ai_stand (); }}, // $swim17
	{fnum::f_stand18, 56, fnum::f_stand1, [] (Ent) { qc::ai_stand (); }}, // $swim18

	// orig_mon_fish.qc:40
	{fnum::f_walk1, 39, fnum::f_walk2, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim1
	{fnum::f_walk2, 40, fnum::f_walk3, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim2
	{fnum::f_walk3, 41, fnum::f_walk4, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim3
	{fnum::f_walk4, 42, fnum::f_walk5, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim4
	{fnum::f_walk5, 43, fnum::f_walk6, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim5
	{fnum::f_walk6, 44, fnum::f_walk7, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim6
	{fnum::f_walk7, 45, fnum::f_walk8, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim7
	{fnum::f_walk8, 46, fnum::f_walk9, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim8
	{fnum::f_walk9, 47, fnum::f_walk10, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim9
	{fnum::f_walk10, 48, fnum::f_walk11, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim10
	{fnum::f_walk11, 49, fnum::f_walk12, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim11
	{fnum::f_walk12, 50, fnum::f_walk13, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim12
	{fnum::f_walk13, 51, fnum::f_walk14, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim13
	{fnum::f_walk14, 52, fnum::f_walk15, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim14
	{fnum::f_walk15, 53, fnum::f_walk16, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim15
	{fnum::f_walk16, 54, fnum::f_walk17, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim16
	{fnum::f_walk17, 55, fnum::f_walk18, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim17
	{fnum::f_walk18, 56, fnum::f_walk1, [] (Ent) { qc::ai_walk (8.0f); }}, // $swim18

	// orig_mon_fish.qc:59
	{fnum::f_run1, 39, fnum::f_run2, f_run1_act}, // $swim1
	{fnum::f_run2, 41, fnum::f_run3, [] (Ent) { qc::ai_run (12.0f); }}, // $swim3
	{fnum::f_run3, 43, fnum::f_run4, [] (Ent) { qc::ai_run (12.0f); }}, // $swim5
	{fnum::f_run4, 45, fnum::f_run5, [] (Ent) { qc::ai_run (12.0f); }}, // $swim7
	{fnum::f_run5, 47, fnum::f_run6, [] (Ent) { qc::ai_run (12.0f); }}, // $swim9
	{fnum::f_run6, 49, fnum::f_run7, [] (Ent) { qc::ai_run (12.0f); }}, // $swim11
	{fnum::f_run7, 51, fnum::f_run8, [] (Ent) { qc::ai_run (12.0f); }}, // $swim13
	{fnum::f_run8, 53, fnum::f_run9, [] (Ent) { qc::ai_run (12.0f); }}, // $swim15
	{fnum::f_run9, 55, fnum::f_run1, [] (Ent) { qc::ai_run (12.0f); }}, // $swim17

	// orig_mon_fish.qc:90
	{fnum::f_attack1, 0, fnum::f_attack2, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack1
	{fnum::f_attack2, 1, fnum::f_attack3, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack2
	{fnum::f_attack3, 2, fnum::f_attack4, [] (Ent) { qc::fish_melee (); }}, // $attack3
	{fnum::f_attack4, 3, fnum::f_attack5, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack4
	{fnum::f_attack5, 4, fnum::f_attack6, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack5
	{fnum::f_attack6, 5, fnum::f_attack7, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack6
	{fnum::f_attack7, 6, fnum::f_attack8, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack7
	{fnum::f_attack8, 7, fnum::f_attack9, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack8
	{fnum::f_attack9, 8, fnum::f_attack10, [] (Ent) { qc::fish_melee (); }}, // $attack9
	{fnum::f_attack10, 9, fnum::f_attack11, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack10
	{fnum::f_attack11, 10, fnum::f_attack12, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack11
	{fnum::f_attack12, 11, fnum::f_attack13, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack12
	{fnum::f_attack13, 12, fnum::f_attack14, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack13
	{fnum::f_attack14, 13, fnum::f_attack15, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack14
	{fnum::f_attack15, 14, fnum::f_attack16, [] (Ent) { qc::fish_melee (); }}, // $attack15
	{fnum::f_attack16, 15, fnum::f_attack17, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack16
	{fnum::f_attack17, 16, fnum::f_attack18, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack17
	{fnum::f_attack18, 17, fnum::f_run1, [] (Ent self) { qc::ai_charge (self, 10.0f); }}, // $attack18

	// orig_mon_fish.qc:109
	{fnum::f_death1, 18, fnum::f_death2, [] (Ent self) { qc::sound (self, qk::CHAN_VOICE, QS ("fish/death.wav"), 1.0f, qk::ATTN_NORM); }}, // $death1
	{fnum::f_death2, 19, fnum::f_death3}, // $death2
	{fnum::f_death3, 20, fnum::f_death4}, // $death3
	{fnum::f_death4, 21, fnum::f_death5}, // $death4
	{fnum::f_death5, 22, fnum::f_death6, [] (Ent self) { self.set (&qfields::solid, 0.0f); }}, // $death5
	{fnum::f_death6, 23, fnum::f_death7}, // $death6
	{fnum::f_death7, 24, fnum::f_death8}, // $death7
	{fnum::f_death8, 25, fnum::f_death9}, // $death8
	{fnum::f_death9, 26, fnum::f_death10}, // $death9
	{fnum::f_death10, 27, fnum::f_death11}, // $death10
	{fnum::f_death11, 28, fnum::f_death12}, // $death11
	{fnum::f_death12, 29, fnum::f_death13}, // $death12
	{fnum::f_death13, 30, fnum::f_death14}, // $death13
	{fnum::f_death14, 31, fnum::f_death15}, // $death14
	{fnum::f_death15, 32, fnum::f_death16}, // $death15
	{fnum::f_death16, 33, fnum::f_death17}, // $death16
	{fnum::f_death17, 34, fnum::f_death18}, // $death17
	{fnum::f_death18, 35, fnum::f_death19}, // $death18
	{fnum::f_death19, 36, fnum::f_death20}, // $death19
	{fnum::f_death20, 37, fnum::f_death21}, // $death20
	{fnum::f_death21, 38, fnum::f_death21, [] (Ent) { qc::monster_check_remove_corpse (); }}, // $death21

	// orig_mon_fish.qc:155
	{fnum::f_pain1, 57, fnum::f_pain2}, // $pain1
	{fnum::f_pain2, 58, fnum::f_pain3, [] (Ent self) { qc::ai_pain (self, 6.0f); }}, // $pain2
	{fnum::f_pain3, 59, fnum::f_pain4, [] (Ent self) { qc::ai_pain (self, 6.0f); }}, // $pain3
	{fnum::f_pain4, 60, fnum::f_pain5, [] (Ent self) { qc::ai_pain (self, 6.0f); }}, // $pain4
	{fnum::f_pain5, 61, fnum::f_pain6, [] (Ent self) { qc::ai_pain (self, 6.0f); }}, // $pain5
	{fnum::f_pain6, 62, fnum::f_pain7, [] (Ent self) { qc::ai_pain (self, 6.0f); }}, // $pain6
	{fnum::f_pain7, 63, fnum::f_pain8, [] (Ent self) { qc::ai_pain (self, 6.0f); }}, // $pain7
	{fnum::f_pain8, 64, fnum::f_pain9, [] (Ent self) { qc::ai_pain (self, 6.0f); }}, // $pain8
	{fnum::f_pain9, 65, fnum::f_run1, [] (Ent self) { qc::ai_pain (self, 6.0f); }}, // $pain9
};
// clang-format on
extern const game::FrameTable orig_mon_fish_frames {frames_orig_mon_fish, (int)Q_COUNTOF (frames_orig_mon_fish)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
