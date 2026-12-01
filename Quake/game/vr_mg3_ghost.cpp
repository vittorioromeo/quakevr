// vr_mg3_ghost.cpp -- the game code of QuakeC's vr_mg3_ghost.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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

// vr_mg3_ghost.qc:76
void ghost_stand1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_stand1);
	// void() ghost_stand1 = [$stand1, ghost_stand2] {self.velocity = '0 0 0'; mg3_ghost_alpha();};
	self.state (12.0f, G->ghost_stand2);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	qc::mg3_ghost_alpha (self);
}

// vr_mg3_ghost.qc:77
void ghost_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_stand2);
	// void() ghost_stand2 = [$stand2, ghost_stand3] {};
	game::self ().state (13.0f, G->ghost_stand3);
}

// vr_mg3_ghost.qc:78
void ghost_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_stand3);
	// void() ghost_stand3 = [$stand3, ghost_stand4] {};
	game::self ().state (14.0f, G->ghost_stand4);
}

// vr_mg3_ghost.qc:79
void ghost_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_stand4);
	// void() ghost_stand4 = [$stand4, ghost_stand5] {};
	game::self ().state (15.0f, G->ghost_stand5);
}

// vr_mg3_ghost.qc:80
void ghost_stand5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_stand5);
	float t0;
	glm::vec3 v0;
	// void() ghost_stand5 = [$stand5, ghost_stand1]
	self.state (16.0f, G->ghost_stand1);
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

// vr_mg3_ghost.qc:91
void ghost_run1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_run1);
	// void() ghost_run1 = [$rockrun1, ghost_run2] {ghost_step(); mg3_ghost_alpha();};
	self.state (6.0f, G->ghost_run2);
	qc::ghost_step (self);
	qc::mg3_ghost_alpha (self);
}

// vr_mg3_ghost.qc:92
void ghost_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_run2);
	// void() ghost_run2 = [$rockrun2, ghost_run3] {};
	game::self ().state (7.0f, G->ghost_run3);
}

// vr_mg3_ghost.qc:93
void ghost_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_run3);
	// void() ghost_run3 = [$rockrun3, ghost_run4] {};
	game::self ().state (8.0f, G->ghost_run4);
}

// vr_mg3_ghost.qc:94
void ghost_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_run4);
	// void() ghost_run4 = [$rockrun4, ghost_run5] {};
	game::self ().state (9.0f, G->ghost_run5);
}

// vr_mg3_ghost.qc:95
void ghost_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_run5);
	// void() ghost_run5 = [$rockrun5, ghost_run6] {};
	game::self ().state (10.0f, G->ghost_run6);
}

// vr_mg3_ghost.qc:96
void ghost_run6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_run6);
	float t0;
	// void() ghost_run6 = [$rockrun6, ghost_stand1] {self.count = floor(random() * 5 + 0.5) + 3;};
	self.state (11.0f, G->ghost_stand1);
	t0 = qbi::random () * 5.0f;
	t0 = qbi::floor (t0 + 0.5f) + 3.0f;
	self.set (&qfields::count, t0);
}

// vr_mg3_ghost.qc:98
void ghost_diea1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diea1);
	// void() ghost_diea1 = [$deatha1, ghost_diea2] {DeathSound(); self.velocity = '0 0 0';};
	self.state (50.0f, G->ghost_diea2);
	qc::DeathSound (self);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// vr_mg3_ghost.qc:99
void ghost_diea2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diea2);
	// void() ghost_diea2 = [$deatha2, ghost_diea3] {};
	game::self ().state (51.0f, G->ghost_diea3);
}

// vr_mg3_ghost.qc:100
void ghost_diea3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diea3);
	// void() ghost_diea3 = [$deatha3, ghost_diea4] {};
	game::self ().state (52.0f, G->ghost_diea4);
}

// vr_mg3_ghost.qc:101
void ghost_diea4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diea4);
	// void() ghost_diea4 = [$deatha4, ghost_diea5] {};
	game::self ().state (53.0f, G->ghost_diea5);
}

// vr_mg3_ghost.qc:102
void ghost_diea5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diea5);
	// void() ghost_diea5 = [$deatha5, ghost_diea6] {};
	game::self ().state (54.0f, G->ghost_diea6);
}

// vr_mg3_ghost.qc:103
void ghost_diea6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diea6);
	// void() ghost_diea6 = [$deatha6, ghost_diea7] {};
	game::self ().state (55.0f, G->ghost_diea7);
}

// vr_mg3_ghost.qc:104
void ghost_diea7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diea7);
	// void() ghost_diea7 = [$deatha7, ghost_diea8] {};
	game::self ().state (56.0f, G->ghost_diea8);
}

// vr_mg3_ghost.qc:105
void ghost_diea8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diea8);
	// void() ghost_diea8 = [$deatha8, ghost_diea9] {};
	game::self ().state (57.0f, G->ghost_diea9);
}

// vr_mg3_ghost.qc:106
void ghost_diea9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diea9);
	// void() ghost_diea9 = [$deatha9, ghost_diea10] {};
	game::self ().state (58.0f, G->ghost_diea10);
}

// vr_mg3_ghost.qc:107
void ghost_diea10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diea10);
	// void() ghost_diea10 = [$deatha10, ghost_diea11] {};
	game::self ().state (59.0f, G->ghost_diea11);
}

// vr_mg3_ghost.qc:108
void ghost_diea11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diea11);
	// void() ghost_diea11 = [$deatha11, ghost_diea11] {ghost_die();};
	self.state (60.0f, G->ghost_diea11);
	qc::ghost_die (self);
}

// vr_mg3_ghost.qc:110
void ghost_dieb1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_dieb1);
	// void() ghost_dieb1 = [$deathb1, ghost_dieb2] {DeathSound(); self.velocity = '0 0 0';};
	self.state (61.0f, G->ghost_dieb2);
	qc::DeathSound (self);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// vr_mg3_ghost.qc:111
void ghost_dieb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_dieb2);
	// void() ghost_dieb2 = [$deathb2, ghost_dieb3] {};
	game::self ().state (62.0f, G->ghost_dieb3);
}

// vr_mg3_ghost.qc:112
void ghost_dieb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_dieb3);
	// void() ghost_dieb3 = [$deathb3, ghost_dieb4] {};
	game::self ().state (63.0f, G->ghost_dieb4);
}

// vr_mg3_ghost.qc:113
void ghost_dieb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_dieb4);
	// void() ghost_dieb4 = [$deathb4, ghost_dieb5] {};
	game::self ().state (64.0f, G->ghost_dieb5);
}

// vr_mg3_ghost.qc:114
void ghost_dieb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_dieb5);
	// void() ghost_dieb5 = [$deathb5, ghost_dieb6] {};
	game::self ().state (65.0f, G->ghost_dieb6);
}

// vr_mg3_ghost.qc:115
void ghost_dieb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_dieb6);
	// void() ghost_dieb6 = [$deathb6, ghost_dieb7] {};
	game::self ().state (66.0f, G->ghost_dieb7);
}

// vr_mg3_ghost.qc:116
void ghost_dieb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_dieb7);
	// void() ghost_dieb7 = [$deathb7, ghost_dieb8] {};
	game::self ().state (67.0f, G->ghost_dieb8);
}

// vr_mg3_ghost.qc:117
void ghost_dieb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_dieb8);
	// void() ghost_dieb8 = [$deathb8, ghost_dieb9] {};
	game::self ().state (68.0f, G->ghost_dieb9);
}

// vr_mg3_ghost.qc:118
void ghost_dieb9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_dieb9);
	// void() ghost_dieb9 = [$deathb9, ghost_dieb9] {ghost_die();};
	self.state (69.0f, G->ghost_dieb9);
	qc::ghost_die (self);
}

// vr_mg3_ghost.qc:120
void ghost_diec1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diec1);
	// void() ghost_diec1 = [$deathc1, ghost_diec2] {DeathSound(); self.velocity = '0 0 0';};
	self.state (70.0f, G->ghost_diec2);
	qc::DeathSound (self);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// vr_mg3_ghost.qc:121
void ghost_diec2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diec2);
	// void() ghost_diec2 = [$deathc2, ghost_diec3] {};
	game::self ().state (71.0f, G->ghost_diec3);
}

// vr_mg3_ghost.qc:122
void ghost_diec3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diec3);
	// void() ghost_diec3 = [$deathc3, ghost_diec4] {};
	game::self ().state (72.0f, G->ghost_diec4);
}

// vr_mg3_ghost.qc:123
void ghost_diec4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diec4);
	// void() ghost_diec4 = [$deathc4, ghost_diec5] {};
	game::self ().state (73.0f, G->ghost_diec5);
}

// vr_mg3_ghost.qc:124
void ghost_diec5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diec5);
	// void() ghost_diec5 = [$deathc5, ghost_diec6] {};
	game::self ().state (74.0f, G->ghost_diec6);
}

// vr_mg3_ghost.qc:125
void ghost_diec6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diec6);
	// void() ghost_diec6 = [$deathc6, ghost_diec7] {};
	game::self ().state (75.0f, G->ghost_diec7);
}

// vr_mg3_ghost.qc:126
void ghost_diec7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diec7);
	// void() ghost_diec7 = [$deathc7, ghost_diec8] {};
	game::self ().state (76.0f, G->ghost_diec8);
}

// vr_mg3_ghost.qc:127
void ghost_diec8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diec8);
	// void() ghost_diec8 = [$deathc8, ghost_diec9] {};
	game::self ().state (77.0f, G->ghost_diec9);
}

// vr_mg3_ghost.qc:128
void ghost_diec9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diec9);
	// void() ghost_diec9 = [$deathc9, ghost_diec10] {};
	game::self ().state (78.0f, G->ghost_diec10);
}

// vr_mg3_ghost.qc:129
void ghost_diec10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diec10);
	// void() ghost_diec10 = [$deathc10, ghost_diec11] {};
	game::self ().state (79.0f, G->ghost_diec11);
}

// vr_mg3_ghost.qc:130
void ghost_diec11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diec11);
	// void() ghost_diec11 = [$deathc11, ghost_diec12] {};
	game::self ().state (80.0f, G->ghost_diec12);
}

// vr_mg3_ghost.qc:131
void ghost_diec12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diec12);
	// void() ghost_diec12 = [$deathc12, ghost_diec13] {};
	game::self ().state (81.0f, G->ghost_diec13);
}

// vr_mg3_ghost.qc:132
void ghost_diec13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diec13);
	// void() ghost_diec13 = [$deathc13, ghost_diec14] {};
	game::self ().state (82.0f, G->ghost_diec14);
}

// vr_mg3_ghost.qc:133
void ghost_diec14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diec14);
	// void() ghost_diec14 = [$deathc14, ghost_diec15] {};
	game::self ().state (83.0f, G->ghost_diec15);
}

// vr_mg3_ghost.qc:134
void ghost_diec15 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diec15);
	// void() ghost_diec15 = [$deathc15, ghost_diec15] {ghost_die();};
	self.state (84.0f, G->ghost_diec15);
	qc::ghost_die (self);
}

// vr_mg3_ghost.qc:136
void ghost_died1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_died1);
	// void() ghost_died1 = [$deathd1, ghost_died2] {DeathSound(); self.velocity = '0 0 0';};
	self.state (85.0f, G->ghost_died2);
	qc::DeathSound (self);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// vr_mg3_ghost.qc:137
void ghost_died2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_died2);
	// void() ghost_died2 = [$deathd2, ghost_died3] {};
	game::self ().state (86.0f, G->ghost_died3);
}

// vr_mg3_ghost.qc:138
void ghost_died3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_died3);
	// void() ghost_died3 = [$deathd3, ghost_died4] {};
	game::self ().state (87.0f, G->ghost_died4);
}

// vr_mg3_ghost.qc:139
void ghost_died4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_died4);
	// void() ghost_died4 = [$deathd4, ghost_died5] {};
	game::self ().state (88.0f, G->ghost_died5);
}

// vr_mg3_ghost.qc:140
void ghost_died5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_died5);
	// void() ghost_died5 = [$deathd5, ghost_died6] {};
	game::self ().state (89.0f, G->ghost_died6);
}

// vr_mg3_ghost.qc:141
void ghost_died6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_died6);
	// void() ghost_died6 = [$deathd6, ghost_died7] {};
	game::self ().state (90.0f, G->ghost_died7);
}

// vr_mg3_ghost.qc:142
void ghost_died7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_died7);
	// void() ghost_died7 = [$deathd7, ghost_died8] {};
	game::self ().state (91.0f, G->ghost_died8);
}

// vr_mg3_ghost.qc:143
void ghost_died8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_died8);
	// void() ghost_died8 = [$deathd8, ghost_died9] {};
	game::self ().state (92.0f, G->ghost_died9);
}

// vr_mg3_ghost.qc:144
void ghost_died9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_died9);
	// void() ghost_died9 = [$deathd9, ghost_died9] {ghost_die();};
	self.state (93.0f, G->ghost_died9);
	qc::ghost_die (self);
}

// vr_mg3_ghost.qc:147
void ghost_diee1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diee1);
	// void() ghost_diee1 = [$deathe1, ghost_diee2] {DeathSound(); self.velocity = '0 0 0';};
	self.state (94.0f, G->ghost_diee2);
	qc::DeathSound (self);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// vr_mg3_ghost.qc:148
void ghost_diee2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diee2);
	// void() ghost_diee2 = [$deathe2, ghost_diee3] {};
	game::self ().state (95.0f, G->ghost_diee3);
}

// vr_mg3_ghost.qc:149
void ghost_diee3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diee3);
	// void() ghost_diee3 = [$deathe3, ghost_diee4] {};
	game::self ().state (96.0f, G->ghost_diee4);
}

// vr_mg3_ghost.qc:150
void ghost_diee4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diee4);
	// void() ghost_diee4 = [$deathe4, ghost_diee5] {};
	game::self ().state (97.0f, G->ghost_diee5);
}

// vr_mg3_ghost.qc:151
void ghost_diee5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diee5);
	// void() ghost_diee5 = [$deathe5, ghost_diee6] {};
	game::self ().state (98.0f, G->ghost_diee6);
}

// vr_mg3_ghost.qc:152
void ghost_diee6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diee6);
	// void() ghost_diee6 = [$deathe6, ghost_diee7] {};
	game::self ().state (99.0f, G->ghost_diee7);
}

// vr_mg3_ghost.qc:153
void ghost_diee7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diee7);
	// void() ghost_diee7 = [$deathe7, ghost_diee8] {};
	game::self ().state (100.0f, G->ghost_diee8);
}

// vr_mg3_ghost.qc:154
void ghost_diee8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diee8);
	// void() ghost_diee8 = [$deathe8, ghost_diee9] {};
	game::self ().state (101.0f, G->ghost_diee9);
}

// vr_mg3_ghost.qc:155
void ghost_diee9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ghost_diee9);
	// void() ghost_diee9 = [$deathd9, ghost_diee9] {ghost_die();};
	self.state (93.0f, G->ghost_diee9);
	qc::ghost_die (self);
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
	bi::setsize (G->self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// self.takedamage = DAMAGE_YES;
	game::self ().set (&qfields::takedamage, G->TRUE_);
	// self.touch = mg3_ghost_touch;
	game::self ().set (&qfields::touch, G->mg3_ghost_touch);
	// self.handtouch = mg3_ghost_touch;
	game::self ().set (&qfields::handtouch, G->mg3_ghost_touch);
	// self.movetype = MOVETYPE_FLY;
	game::self ().set (&qfields::movetype, G->AID_LAVA_NAILS_);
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
void ghost_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_stand1 (game::self ());
	QCPP_DONEG ();
}
void ghost_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_stand2 ();
	QCPP_DONEG ();
}
void ghost_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_stand3 ();
	QCPP_DONEG ();
}
void ghost_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_stand4 ();
	QCPP_DONEG ();
}
void ghost_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_stand5 (game::self ());
	QCPP_DONEG ();
}
void ghost_run1 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_run1 (game::self ());
	QCPP_DONEG ();
}
void ghost_run2 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_run2 ();
	QCPP_DONEG ();
}
void ghost_run3 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_run3 ();
	QCPP_DONEG ();
}
void ghost_run4 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_run4 ();
	QCPP_DONEG ();
}
void ghost_run5 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_run5 ();
	QCPP_DONEG ();
}
void ghost_run6 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_run6 (game::self ());
	QCPP_DONEG ();
}
void ghost_diea1 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diea1 (game::self ());
	QCPP_DONEG ();
}
void ghost_diea2 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diea2 ();
	QCPP_DONEG ();
}
void ghost_diea3 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diea3 ();
	QCPP_DONEG ();
}
void ghost_diea4 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diea4 ();
	QCPP_DONEG ();
}
void ghost_diea5 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diea5 ();
	QCPP_DONEG ();
}
void ghost_diea6 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diea6 ();
	QCPP_DONEG ();
}
void ghost_diea7 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diea7 ();
	QCPP_DONEG ();
}
void ghost_diea8 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diea8 ();
	QCPP_DONEG ();
}
void ghost_diea9 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diea9 ();
	QCPP_DONEG ();
}
void ghost_diea10 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diea10 ();
	QCPP_DONEG ();
}
void ghost_diea11 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diea11 (game::self ());
	QCPP_DONEG ();
}
void ghost_dieb1 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_dieb1 (game::self ());
	QCPP_DONEG ();
}
void ghost_dieb2 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_dieb2 ();
	QCPP_DONEG ();
}
void ghost_dieb3 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_dieb3 ();
	QCPP_DONEG ();
}
void ghost_dieb4 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_dieb4 ();
	QCPP_DONEG ();
}
void ghost_dieb5 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_dieb5 ();
	QCPP_DONEG ();
}
void ghost_dieb6 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_dieb6 ();
	QCPP_DONEG ();
}
void ghost_dieb7 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_dieb7 ();
	QCPP_DONEG ();
}
void ghost_dieb8 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_dieb8 ();
	QCPP_DONEG ();
}
void ghost_dieb9 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_dieb9 (game::self ());
	QCPP_DONEG ();
}
void ghost_diec1 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diec1 (game::self ());
	QCPP_DONEG ();
}
void ghost_diec2 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diec2 ();
	QCPP_DONEG ();
}
void ghost_diec3 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diec3 ();
	QCPP_DONEG ();
}
void ghost_diec4 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diec4 ();
	QCPP_DONEG ();
}
void ghost_diec5 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diec5 ();
	QCPP_DONEG ();
}
void ghost_diec6 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diec6 ();
	QCPP_DONEG ();
}
void ghost_diec7 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diec7 ();
	QCPP_DONEG ();
}
void ghost_diec8 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diec8 ();
	QCPP_DONEG ();
}
void ghost_diec9 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diec9 ();
	QCPP_DONEG ();
}
void ghost_diec10 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diec10 ();
	QCPP_DONEG ();
}
void ghost_diec11 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diec11 ();
	QCPP_DONEG ();
}
void ghost_diec12 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diec12 ();
	QCPP_DONEG ();
}
void ghost_diec13 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diec13 ();
	QCPP_DONEG ();
}
void ghost_diec14 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diec14 ();
	QCPP_DONEG ();
}
void ghost_diec15 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diec15 (game::self ());
	QCPP_DONEG ();
}
void ghost_died1 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_died1 (game::self ());
	QCPP_DONEG ();
}
void ghost_died2 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_died2 ();
	QCPP_DONEG ();
}
void ghost_died3 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_died3 ();
	QCPP_DONEG ();
}
void ghost_died4 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_died4 ();
	QCPP_DONEG ();
}
void ghost_died5 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_died5 ();
	QCPP_DONEG ();
}
void ghost_died6 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_died6 ();
	QCPP_DONEG ();
}
void ghost_died7 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_died7 ();
	QCPP_DONEG ();
}
void ghost_died8 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_died8 ();
	QCPP_DONEG ();
}
void ghost_died9 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_died9 (game::self ());
	QCPP_DONEG ();
}
void ghost_diee1 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diee1 (game::self ());
	QCPP_DONEG ();
}
void ghost_diee2 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diee2 ();
	QCPP_DONEG ();
}
void ghost_diee3 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diee3 ();
	QCPP_DONEG ();
}
void ghost_diee4 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diee4 ();
	QCPP_DONEG ();
}
void ghost_diee5 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diee5 ();
	QCPP_DONEG ();
}
void ghost_diee6 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diee6 ();
	QCPP_DONEG ();
}
void ghost_diee7 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diee7 ();
	QCPP_DONEG ();
}
void ghost_diee8 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diee8 ();
	QCPP_DONEG ();
}
void ghost_diee9 ()
{
	float* const qg = qcvm->globals;
	qc::ghost_diee9 (game::self ());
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
