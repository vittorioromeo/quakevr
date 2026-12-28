// vr_mg3_ghost.cpp -- the game code of QuakeC's vr_mg3_ghost.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_mg3.h"
#include "decls/base.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "gview/vr_mg3_ghost.h"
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
constexpr int mg3_ghost_alpha = 8708;
constexpr int ghost_die = 8709;
constexpr int ghost_step = 8710;
constexpr int ghost_stand1 = 8711;
constexpr int ghost_stand2 = 8712;
constexpr int ghost_stand3 = 8713;
constexpr int ghost_stand4 = 8714;
constexpr int ghost_stand5 = 8715;
constexpr int ghost_run1 = 8716;
constexpr int ghost_run2 = 8717;
constexpr int ghost_run3 = 8718;
constexpr int ghost_run4 = 8719;
constexpr int ghost_run5 = 8720;
constexpr int ghost_run6 = 8721;
constexpr int ghost_diea1 = 8722;
constexpr int ghost_diea2 = 8723;
constexpr int ghost_diea3 = 8724;
constexpr int ghost_diea4 = 8725;
constexpr int ghost_diea5 = 8726;
constexpr int ghost_diea6 = 8727;
constexpr int ghost_diea7 = 8728;
constexpr int ghost_diea8 = 8729;
constexpr int ghost_diea9 = 8730;
constexpr int ghost_diea10 = 8731;
constexpr int ghost_diea11 = 8732;
constexpr int ghost_dieb1 = 8733;
constexpr int ghost_dieb2 = 8734;
constexpr int ghost_dieb3 = 8735;
constexpr int ghost_dieb4 = 8736;
constexpr int ghost_dieb5 = 8737;
constexpr int ghost_dieb6 = 8738;
constexpr int ghost_dieb7 = 8739;
constexpr int ghost_dieb8 = 8740;
constexpr int ghost_dieb9 = 8741;
constexpr int ghost_diec1 = 8742;
constexpr int ghost_diec2 = 8743;
constexpr int ghost_diec3 = 8744;
constexpr int ghost_diec4 = 8745;
constexpr int ghost_diec5 = 8746;
constexpr int ghost_diec6 = 8747;
constexpr int ghost_diec7 = 8748;
constexpr int ghost_diec8 = 8749;
constexpr int ghost_diec9 = 8750;
constexpr int ghost_diec10 = 8751;
constexpr int ghost_diec11 = 8752;
constexpr int ghost_diec12 = 8753;
constexpr int ghost_diec13 = 8754;
constexpr int ghost_diec14 = 8755;
constexpr int ghost_diec15 = 8756;
constexpr int ghost_died1 = 8757;
constexpr int ghost_died2 = 8758;
constexpr int ghost_died3 = 8759;
constexpr int ghost_died4 = 8760;
constexpr int ghost_died5 = 8761;
constexpr int ghost_died6 = 8762;
constexpr int ghost_died7 = 8763;
constexpr int ghost_died8 = 8764;
constexpr int ghost_died9 = 8765;
constexpr int ghost_diee1 = 8766;
constexpr int ghost_diee2 = 8767;
constexpr int ghost_diee3 = 8768;
constexpr int ghost_diee4 = 8769;
constexpr int ghost_diee5 = 8770;
constexpr int ghost_diee6 = 8771;
constexpr int ghost_diee7 = 8772;
constexpr int ghost_diee8 = 8773;
constexpr int ghost_diee9 = 8774;
constexpr int mg3_ghost_touch = 8775;
constexpr int monster_ghost = 8776;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_player_mdl {55482}; // "progs/player.mdl"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_mg3_ghost.qc:52
void mg3_ghost_alpha (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::mg3_ghost_alpha);
	float a, ternary;
	// float a = cvar_hget(cvarh_vr_mg3_ghost_alpha);
	a = qbi::cvar_hget (G->cvarh_vr_mg3_ghost_alpha);
	// self.alpha = a >= 1 ? 0 : max(0.05, a); // (0: Quake's default, opaque, with its shadow)
	if (a >= 1.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = qbi::max_ (0.0500000007f, a);
	}
	self.set (&qfields::alpha, ternary);
	// };
}

// vr_mg3_ghost.qc:61
void ghost_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_die);
	// spawn_tfog(self.origin);
	qc::spawn_tfog (self->origin);
	// mg3_ghosts_gone = mg3_ghosts_gone + 1;
	G->mg3_ghosts_gone = G->mg3_ghosts_gone + 1.0f;
	// remove(self);
	bi::remove (self);
	// };
}

// vr_mg3_ghost.qc:68
void ghost_step (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_step);
	glm::vec3 vec;
	// vector vec = self.dest2 - self.origin;
	vec = self->dest2 - self->origin;
	// vec_z = 0;
	vec.z = 0.0f;
	// vec = normalize(vec);
	vec = qbi::normalize (vec);
	// self.angles = vectoangles(vec);
	self.set (&qfields::angles, bi::vectoangles (vec));
	// self.velocity = vec * 150;
	self.set (&qfields::velocity, vec * 150.0f);
	// };
}

// vr_mg3_ghost.qc:80
static void ghost_stand5_act (Ent self)
{
	QCPP_VM ();
	// void() ghost_stand5 = [$stand5, ghost_stand1]
	float t0;
	glm::vec3 v0;
	// self.count = self.count - 1;
	self.set (&qfields::count, self->count - 1.0f);
	// if(!self.count)
	if (!QI (self->count))
	{
		// self.think = ghost_run1;
		self.set (&qfields::think, G->ghost_run1);
		// makevectors(random() * 360 * '0 1 0');
		t0 = qbi::random () * 360.0f;
		bi::makevectors (t0 * glm::vec3 (0.0f, 1.0f, 0.0f));
		// self.dest2 = self.dest1 + v_forward * self.wait;
		v0 = self->dest1 + (G->v_forward * self->wait);
		self.set (&qfields::dest2, v0);
	}
	// };
}

// vr_mg3_ghost.qc:96
static void ghost_run6_act (Ent self)
{
	// void() ghost_run6 = [$rockrun6, ghost_stand1] {self.count = floor(random() * 5 + 0.5) + 3;};
	float t0;
	t0 = qbi::random () * 5.0f;
	t0 = qbi::floor (t0 + 0.5f) + 3.0f;
	self.set (&qfields::count, t0);
}

// vr_mg3_ghost.qc:159
void mg3_ghost_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::mg3_ghost_touch);
	float t1 = F (86367); // (read before written on a path: the VM's slot)
	float t0;
	// if(!other || !other.health || self.health <= 0)
	t0 = QCPP_ENOT (G->other);
	if (!QI (t0))
	{
		t1 = !E (G->other)->health;
	}
	if ((t0 || t1) || E (G->self)->health <= 0.0f)
	{
		// return; // (dying already: a blow, or a touch before)
		return;
	}
	// if(self.pain_finished > time)
	if (E (G->self)->pain_finished > G->time)
	{
		// return;
		return;
	}
	// if(other.classname == "player")
	if (QCPP_SEQ (E (G->other)->classname, qstr::player))
	{
		// self.touch = SUB_Null;
		game::self ().set (&qfields::touch, G->SUB_Null);
		// self.handtouch = SUB_Null;
		game::self ().set (&qfields::handtouch, G->SUB_Null);
		// self.takedamage = DAMAGE_NO;
		game::self ().set (&qfields::takedamage, 0.0f);
		// self.health = 0;
		game::self ().set (&qfields::health, 0.0f);
		// self.th_die();
		QCALLD (E (G->self)->th_die);
	}
	// };
}

/*QUAKED monster_ghost (1 0 0) (-16 -16 -24) (16 16 32)
Dawn of the Machine's ghost: a player's ghost drifting about where it stands ('wait': how far, 128 by default). It vanishes at a living player's touch or a blow (10 health); not a monster (not counted).
*/
// vr_mg3_ghost.qc:178
void monster_ghost ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_ghost);
	float r, t0;
	glm::vec3 v0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (game::self ()) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// precache_model("progs/player.mdl");
	bi::precache_model (qstr::progs_player_mdl);
	// float r = random() * 5;
	r = qbi::random () * 5.0f;
	// self.th_stand = ghost_stand1;
	game::self ().set (&qfields::th_stand, G->ghost_stand1);
	// self.th_walk = ghost_run1;
	game::self ().set (&qfields::th_walk, G->ghost_run1);
	// self.th_run = ghost_run1;
	game::self ().set (&qfields::th_run, G->ghost_run1);
	// if(!self.wait)
	if (!QI (E (G->self)->wait))
	{
		// self.wait = 128;
		game::self ().set (&qfields::wait, 128.0f);
	}
	// if(r < 1)
	if (r < 1.0f)
	{
		// self.th_die = ghost_diea1;
		game::self ().set (&qfields::th_die, G->ghost_diea1);
		// else if(r < 2)
	}
	else if (r < 2.0f)
	{
		// self.th_die = ghost_dieb1;
		game::self ().set (&qfields::th_die, G->ghost_dieb1);
		// else if(r < 3)
	}
	else if (r < 3.0f)
	{
		// self.th_die = ghost_diec1;
		game::self ().set (&qfields::th_die, G->ghost_diec1);
		// else if(r < 4)
	}
	else if (r < 4.0f)
	{
		// self.th_die = ghost_died1;
		game::self ().set (&qfields::th_die, G->ghost_died1);
		// else
		// self.th_die = ghost_diee1;
	}
	else
	{
		game::self ().set (&qfields::th_die, G->ghost_diee1);
		// self.health = 10;
	}
	game::self ().set (&qfields::health, 10.0f);
	// self.solid = SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/player.mdl");
	bi::setmodel (G->self, qstr::progs_player_mdl);
	// mg3_ghost_alpha();
	qc::mg3_ghost_alpha (game::self ());
	// setsize(self, VEC_HULL_MIN, VEC_HULL_MAX);
	bi::setsize (G->self, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX);
	// self.takedamage = DAMAGE_YES;
	game::self ().set (&qfields::takedamage, qk::DAMAGE_YES);
	// self.touch = mg3_ghost_touch;
	game::self ().set (&qfields::touch, G->mg3_ghost_touch);
	// self.handtouch = mg3_ghost_touch;
	game::self ().set (&qfields::handtouch, G->mg3_ghost_touch);
	// self.movetype = MOVETYPE_FLY;
	game::self ().set (&qfields::movetype, qk::MOVETYPE_FLY);
	// self.dest1 = self.origin; // home
	game::self ().set (&qfields::dest1, E (G->self)->origin);
	// makevectors(random() * 360 * '0 1 0');
	t0 = qbi::random () * 360.0f;
	bi::makevectors (t0 * glm::vec3 (0.0f, 1.0f, 0.0f));
	// self.dest2 = self.dest1 + v_forward * self.wait;
	v0 = E (G->self)->dest1 + (G->v_forward * E (G->self)->wait);
	game::self ().set (&qfields::dest2, v0);
	// self.th_stand();
	QCALLD (E (G->self)->th_stand);
	// self.count = floor(random() * 5 + 0.5) + 3; // stand loops before the next move
	t0 = qbi::random () * 5.0f;
	t0 = qbi::floor (t0 + 0.5f) + 3.0f;
	game::self ().set (&qfields::count, t0);
	// };
}

// the frames: each shows its model frame for 0.1 s, sets the next one and does its action (game_ent.h's Frame)
// clang-format off
static constexpr game::Frame frames_vr_mg3_ghost[] = {
	// vr_mg3_ghost.qc:76
	{fnum::ghost_stand1, 12, fnum::ghost_stand2, [] (Ent self) { self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f)); qc::mg3_ghost_alpha (self); }}, // $stand1
	{fnum::ghost_stand2, 13, fnum::ghost_stand3}, // $stand2
	{fnum::ghost_stand3, 14, fnum::ghost_stand4}, // $stand3
	{fnum::ghost_stand4, 15, fnum::ghost_stand5}, // $stand4
	{fnum::ghost_stand5, 16, fnum::ghost_stand1, ghost_stand5_act}, // $stand5

	// vr_mg3_ghost.qc:91
	{fnum::ghost_run1, 6, fnum::ghost_run2, [] (Ent self) { qc::ghost_step (self); qc::mg3_ghost_alpha (self); }}, // $rockrun1
	{fnum::ghost_run2, 7, fnum::ghost_run3}, // $rockrun2
	{fnum::ghost_run3, 8, fnum::ghost_run4}, // $rockrun3
	{fnum::ghost_run4, 9, fnum::ghost_run5}, // $rockrun4
	{fnum::ghost_run5, 10, fnum::ghost_run6}, // $rockrun5
	{fnum::ghost_run6, 11, fnum::ghost_stand1, ghost_run6_act}, // $rockrun6

	// vr_mg3_ghost.qc:98
	{fnum::ghost_diea1, 50, fnum::ghost_diea2, [] (Ent self) { qc::DeathSound (self); self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f)); }}, // $deatha1
	{fnum::ghost_diea2, 51, fnum::ghost_diea3}, // $deatha2
	{fnum::ghost_diea3, 52, fnum::ghost_diea4}, // $deatha3
	{fnum::ghost_diea4, 53, fnum::ghost_diea5}, // $deatha4
	{fnum::ghost_diea5, 54, fnum::ghost_diea6}, // $deatha5
	{fnum::ghost_diea6, 55, fnum::ghost_diea7}, // $deatha6
	{fnum::ghost_diea7, 56, fnum::ghost_diea8}, // $deatha7
	{fnum::ghost_diea8, 57, fnum::ghost_diea9}, // $deatha8
	{fnum::ghost_diea9, 58, fnum::ghost_diea10}, // $deatha9
	{fnum::ghost_diea10, 59, fnum::ghost_diea11}, // $deatha10
	{fnum::ghost_diea11, 60, fnum::ghost_diea11, [] (Ent self) { qc::ghost_die (self); }}, // $deatha11

	// vr_mg3_ghost.qc:110
	{fnum::ghost_dieb1, 61, fnum::ghost_dieb2, [] (Ent self) { qc::DeathSound (self); self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f)); }}, // $deathb1
	{fnum::ghost_dieb2, 62, fnum::ghost_dieb3}, // $deathb2
	{fnum::ghost_dieb3, 63, fnum::ghost_dieb4}, // $deathb3
	{fnum::ghost_dieb4, 64, fnum::ghost_dieb5}, // $deathb4
	{fnum::ghost_dieb5, 65, fnum::ghost_dieb6}, // $deathb5
	{fnum::ghost_dieb6, 66, fnum::ghost_dieb7}, // $deathb6
	{fnum::ghost_dieb7, 67, fnum::ghost_dieb8}, // $deathb7
	{fnum::ghost_dieb8, 68, fnum::ghost_dieb9}, // $deathb8
	{fnum::ghost_dieb9, 69, fnum::ghost_dieb9, [] (Ent self) { qc::ghost_die (self); }}, // $deathb9

	// vr_mg3_ghost.qc:120
	{fnum::ghost_diec1, 70, fnum::ghost_diec2, [] (Ent self) { qc::DeathSound (self); self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f)); }}, // $deathc1
	{fnum::ghost_diec2, 71, fnum::ghost_diec3}, // $deathc2
	{fnum::ghost_diec3, 72, fnum::ghost_diec4}, // $deathc3
	{fnum::ghost_diec4, 73, fnum::ghost_diec5}, // $deathc4
	{fnum::ghost_diec5, 74, fnum::ghost_diec6}, // $deathc5
	{fnum::ghost_diec6, 75, fnum::ghost_diec7}, // $deathc6
	{fnum::ghost_diec7, 76, fnum::ghost_diec8}, // $deathc7
	{fnum::ghost_diec8, 77, fnum::ghost_diec9}, // $deathc8
	{fnum::ghost_diec9, 78, fnum::ghost_diec10}, // $deathc9
	{fnum::ghost_diec10, 79, fnum::ghost_diec11}, // $deathc10
	{fnum::ghost_diec11, 80, fnum::ghost_diec12}, // $deathc11
	{fnum::ghost_diec12, 81, fnum::ghost_diec13}, // $deathc12
	{fnum::ghost_diec13, 82, fnum::ghost_diec14}, // $deathc13
	{fnum::ghost_diec14, 83, fnum::ghost_diec15}, // $deathc14
	{fnum::ghost_diec15, 84, fnum::ghost_diec15, [] (Ent self) { qc::ghost_die (self); }}, // $deathc15

	// vr_mg3_ghost.qc:136
	{fnum::ghost_died1, 85, fnum::ghost_died2, [] (Ent self) { qc::DeathSound (self); self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f)); }}, // $deathd1
	{fnum::ghost_died2, 86, fnum::ghost_died3}, // $deathd2
	{fnum::ghost_died3, 87, fnum::ghost_died4}, // $deathd3
	{fnum::ghost_died4, 88, fnum::ghost_died5}, // $deathd4
	{fnum::ghost_died5, 89, fnum::ghost_died6}, // $deathd5
	{fnum::ghost_died6, 90, fnum::ghost_died7}, // $deathd6
	{fnum::ghost_died7, 91, fnum::ghost_died8}, // $deathd7
	{fnum::ghost_died8, 92, fnum::ghost_died9}, // $deathd8
	{fnum::ghost_died9, 93, fnum::ghost_died9, [] (Ent self) { qc::ghost_die (self); }}, // $deathd9

	// vr_mg3_ghost.qc:147
	{fnum::ghost_diee1, 94, fnum::ghost_diee2, [] (Ent self) { qc::DeathSound (self); self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f)); }}, // $deathe1
	{fnum::ghost_diee2, 95, fnum::ghost_diee3}, // $deathe2
	{fnum::ghost_diee3, 96, fnum::ghost_diee4}, // $deathe3
	{fnum::ghost_diee4, 97, fnum::ghost_diee5}, // $deathe4
	{fnum::ghost_diee5, 98, fnum::ghost_diee6}, // $deathe5
	{fnum::ghost_diee6, 99, fnum::ghost_diee7}, // $deathe6
	{fnum::ghost_diee7, 100, fnum::ghost_diee8}, // $deathe7
	{fnum::ghost_diee8, 101, fnum::ghost_diee9}, // $deathe8
	{fnum::ghost_diee9, 93, fnum::ghost_diee9, [] (Ent self) { qc::ghost_die (self); }}, // $deathd9
};
// clang-format on
extern const game::FrameTable vr_mg3_ghost_frames {frames_vr_mg3_ghost, (int)Q_COUNTOF (frames_vr_mg3_ghost)};

} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void mg3_ghost_alpha ()
{
	float* const qg = qcvm->globals;
	qc::mg3_ghost_alpha (game::self ());
	QCPP_DONEG ();
}
void ghost_die ()
{
	float* const qg = qcvm->globals;
	qc::ghost_die (game::self ());
	QCPP_DONEG ();
}
void ghost_step ()
{
	float* const qg = qcvm->globals;
	qc::ghost_step (game::self ());
	QCPP_DONEG ();
}
void mg3_ghost_touch ()
{
	float* const qg = qcvm->globals;
	qc::mg3_ghost_touch ();
	QCPP_DONEG ();
}
void monster_ghost ()
{
	float* const qg = qcvm->globals;
	qc::monster_ghost ();
	QCPP_DONEG ();
}
} // namespace qct
