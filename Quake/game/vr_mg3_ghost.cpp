// vr_mg3_ghost.cpp -- the game code of QuakeC's vr_mg3_ghost.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg3.h"
#include "decls/base.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int alpha = 662;
constexpr int angles = 19;
constexpr int velocity = 16;
constexpr int count = 527;
constexpr int think = 44;
constexpr int dest2 = 508;
constexpr int touch = 42;
constexpr int handtouch = 120;
constexpr int takedamage = 59;
constexpr int health = 48;
constexpr int th_stand = 462;
constexpr int th_walk = 463;
constexpr int th_run = 464;
constexpr int wait = 511;
constexpr int th_die = 468;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int dest1 = 505;
} // namespace fld
namespace qb
{
constexpr int vectoangles = 44;
constexpr int makevectors = 2;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int setmodel = 4;
constexpr int setsize = 5;
} // namespace qb
} // namespace

namespace qc
{

// vr_mg3_ghost.qc:52
void mg3_ghost_alpha ()
{
	QCPP_ENTERF(8708, 2);
	float a, ternary;
	// float a = cvar_hget(cvarh_vr_mg3_ghost_alpha);
	a = qbi::cvar_hget(G->cvarh_vr_mg3_ghost_alpha);
	// self.alpha = a >= 1 ? 0 : max(0.05, a); // (0: Quake's default, opaque, with its shadow)
	if (a >= 1.0f)
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = qbi::max_(0.0500000007f, a);
	}
	QSETF(G->self, fld::alpha, 404686, ternary);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:61
void ghost_die ()
{
	QCPP_ENTERF(8709, 2);
	// spawn_tfog(self.origin);
	QSETV(OFS_PARM0, E(G->self)->origin);
	QCPP_CALL(404690, 1, qct::spawn_tfog);
	// mg3_ghosts_gone = mg3_ghosts_gone + 1;
	G->mg3_ghosts_gone = G->mg3_ghosts_gone + 1.0f;
	// remove(self);
	I(OFS_PARM0) = G->self;
	QCPP_BUILTIN(404693, 1, 14); // remove
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:68
void ghost_step ()
{
	QCPP_ENTERF(8710, 6);
	glm::vec3 vec;
	// vector vec = self.dest2 - self.origin;
	vec = E(G->self)->dest2 - E(G->self)->origin;
	// vec_z = 0;
	vec.z = 0.0f;
	// vec = normalize(vec);
	vec = qbi::normalize(vec);
	// self.angles = vectoangles(vec);
	QBUILTIN(qb::vectoangles, vec);
	QSETV3(G->self, fld::angles, 404704, QV(OFS_RETURN));
	// self.velocity = vec * 150;
	QSETV3(G->self, fld::velocity, 404707, vec * 150.0f);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:76
void ghost_stand1 ()
{
	QCPP_ENTERF(8711, 4);
	// void() ghost_stand1 = [$stand1, ghost_stand2] {self.velocity = '0 0 0'; mg3_ghost_alpha();};
	QCPP_STATE(12.0f, G->ghost_stand2);
	QSETV3(G->self, fld::velocity, 404711, glm::vec3(0.0f, 0.0f, 0.0f));
	qc::mg3_ghost_alpha();
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:77
void ghost_stand2 ()
{
	QCPP_ENTERF(8712, 2);
	// void() ghost_stand2 = [$stand2, ghost_stand3] {};
	QCPP_STATE(13.0f, G->ghost_stand3);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:78
void ghost_stand3 ()
{
	QCPP_ENTERF(8713, 2);
	// void() ghost_stand3 = [$stand3, ghost_stand4] {};
	QCPP_STATE(14.0f, G->ghost_stand4);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:79
void ghost_stand4 ()
{
	QCPP_ENTERF(8714, 2);
	// void() ghost_stand4 = [$stand4, ghost_stand5] {};
	QCPP_STATE(15.0f, G->ghost_stand5);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:80
void ghost_stand5 ()
{
	QCPP_ENTERF(8715, 7);
	float t0;
	glm::vec3 v0;
	// void() ghost_stand5 = [$stand5, ghost_stand1]
	QCPP_STATE(16.0f, G->ghost_stand1);
	// self.count = self.count - 1;
	QSETF(G->self, fld::count, 404724, E(G->self)->count - 1.0f);
	// if(!self.count)
	if (!QI(E(G->self)->count))
	{
		// self.think = ghost_run1;
		QSETI(G->self, fld::think, 404728, G->ghost_run1);
		// makevectors(random() * 360 * '0 1 0');
		t0 = qbi::random() * 360.0f;
		QBUILTIN(qb::makevectors, t0 * glm::vec3(0.0f, 1.0f, 0.0f));
		// self.dest2 = self.dest1 + v_forward * self.wait;
		v0 = E(G->self)->dest1 + (G->v_forward * E(G->self)->wait);
		QSETV3(G->self, fld::dest2, 404738, v0);
	}
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:91
void ghost_run1 ()
{
	QCPP_ENTERF(8716, 2);
	// void() ghost_run1 = [$rockrun1, ghost_run2] {ghost_step(); mg3_ghost_alpha();};
	QCPP_STATE(6.0f, G->ghost_run2);
	QCPP_CALL(404742, 0, qct::ghost_step);
	QCPP_CALL(404743, 0, qct::mg3_ghost_alpha);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:92
void ghost_run2 ()
{
	QCPP_ENTERF(8717, 2);
	// void() ghost_run2 = [$rockrun2, ghost_run3] {};
	QCPP_STATE(7.0f, G->ghost_run3);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:93
void ghost_run3 ()
{
	QCPP_ENTERF(8718, 2);
	// void() ghost_run3 = [$rockrun3, ghost_run4] {};
	QCPP_STATE(8.0f, G->ghost_run4);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:94
void ghost_run4 ()
{
	QCPP_ENTERF(8719, 2);
	// void() ghost_run4 = [$rockrun4, ghost_run5] {};
	QCPP_STATE(9.0f, G->ghost_run5);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:95
void ghost_run5 ()
{
	QCPP_ENTERF(8720, 2);
	// void() ghost_run5 = [$rockrun5, ghost_run6] {};
	QCPP_STATE(10.0f, G->ghost_run6);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:96
void ghost_run6 ()
{
	QCPP_ENTERF(8721, 2);
	float t0;
	// void() ghost_run6 = [$rockrun6, ghost_stand1] {self.count = floor(random() * 5 + 0.5) + 3;};
	QCPP_STATE(11.0f, G->ghost_stand1);
	t0 = qbi::random() * 5.0f;
	t0 = qbi::floor(t0 + 0.5f) + 3.0f;
	QSETF(G->self, fld::count, 404759, t0);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:98
void ghost_diea1 ()
{
	QCPP_ENTERF(8722, 2);
	// void() ghost_diea1 = [$deatha1, ghost_diea2] {DeathSound(); self.velocity = '0 0 0';};
	QCPP_STATE(50.0f, G->ghost_diea2);
	qc::DeathSound();
	QSETV3(G->self, fld::velocity, 404764, glm::vec3(0.0f, 0.0f, 0.0f));
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:99
void ghost_diea2 ()
{
	QCPP_ENTERF(8723, 2);
	// void() ghost_diea2 = [$deatha2, ghost_diea3] {};
	QCPP_STATE(51.0f, G->ghost_diea3);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:100
void ghost_diea3 ()
{
	QCPP_ENTERF(8724, 2);
	// void() ghost_diea3 = [$deatha3, ghost_diea4] {};
	QCPP_STATE(52.0f, G->ghost_diea4);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:101
void ghost_diea4 ()
{
	QCPP_ENTERF(8725, 2);
	// void() ghost_diea4 = [$deatha4, ghost_diea5] {};
	QCPP_STATE(53.0f, G->ghost_diea5);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:102
void ghost_diea5 ()
{
	QCPP_ENTERF(8726, 2);
	// void() ghost_diea5 = [$deatha5, ghost_diea6] {};
	QCPP_STATE(54.0f, G->ghost_diea6);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:103
void ghost_diea6 ()
{
	QCPP_ENTERF(8727, 2);
	// void() ghost_diea6 = [$deatha6, ghost_diea7] {};
	QCPP_STATE(55.0f, G->ghost_diea7);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:104
void ghost_diea7 ()
{
	QCPP_ENTERF(8728, 2);
	// void() ghost_diea7 = [$deatha7, ghost_diea8] {};
	QCPP_STATE(56.0f, G->ghost_diea8);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:105
void ghost_diea8 ()
{
	QCPP_ENTERF(8729, 2);
	// void() ghost_diea8 = [$deatha8, ghost_diea9] {};
	QCPP_STATE(57.0f, G->ghost_diea9);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:106
void ghost_diea9 ()
{
	QCPP_ENTERF(8730, 2);
	// void() ghost_diea9 = [$deatha9, ghost_diea10] {};
	QCPP_STATE(58.0f, G->ghost_diea10);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:107
void ghost_diea10 ()
{
	QCPP_ENTERF(8731, 2);
	// void() ghost_diea10 = [$deatha10, ghost_diea11] {};
	QCPP_STATE(59.0f, G->ghost_diea11);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:108
void ghost_diea11 ()
{
	QCPP_ENTERF(8732, 2);
	// void() ghost_diea11 = [$deatha11, ghost_diea11] {ghost_die();};
	QCPP_STATE(60.0f, G->ghost_diea11);
	QCPP_CALL(404786, 0, qct::ghost_die);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:110
void ghost_dieb1 ()
{
	QCPP_ENTERF(8733, 2);
	// void() ghost_dieb1 = [$deathb1, ghost_dieb2] {DeathSound(); self.velocity = '0 0 0';};
	QCPP_STATE(61.0f, G->ghost_dieb2);
	qc::DeathSound();
	QSETV3(G->self, fld::velocity, 404790, glm::vec3(0.0f, 0.0f, 0.0f));
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:111
void ghost_dieb2 ()
{
	QCPP_ENTERF(8734, 2);
	// void() ghost_dieb2 = [$deathb2, ghost_dieb3] {};
	QCPP_STATE(62.0f, G->ghost_dieb3);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:112
void ghost_dieb3 ()
{
	QCPP_ENTERF(8735, 2);
	// void() ghost_dieb3 = [$deathb3, ghost_dieb4] {};
	QCPP_STATE(63.0f, G->ghost_dieb4);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:113
void ghost_dieb4 ()
{
	QCPP_ENTERF(8736, 2);
	// void() ghost_dieb4 = [$deathb4, ghost_dieb5] {};
	QCPP_STATE(64.0f, G->ghost_dieb5);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:114
void ghost_dieb5 ()
{
	QCPP_ENTERF(8737, 2);
	// void() ghost_dieb5 = [$deathb5, ghost_dieb6] {};
	QCPP_STATE(65.0f, G->ghost_dieb6);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:115
void ghost_dieb6 ()
{
	QCPP_ENTERF(8738, 2);
	// void() ghost_dieb6 = [$deathb6, ghost_dieb7] {};
	QCPP_STATE(66.0f, G->ghost_dieb7);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:116
void ghost_dieb7 ()
{
	QCPP_ENTERF(8739, 2);
	// void() ghost_dieb7 = [$deathb7, ghost_dieb8] {};
	QCPP_STATE(67.0f, G->ghost_dieb8);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:117
void ghost_dieb8 ()
{
	QCPP_ENTERF(8740, 2);
	// void() ghost_dieb8 = [$deathb8, ghost_dieb9] {};
	QCPP_STATE(68.0f, G->ghost_dieb9);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:118
void ghost_dieb9 ()
{
	QCPP_ENTERF(8741, 2);
	// void() ghost_dieb9 = [$deathb9, ghost_dieb9] {ghost_die();};
	QCPP_STATE(69.0f, G->ghost_dieb9);
	QCPP_CALL(404808, 0, qct::ghost_die);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:120
void ghost_diec1 ()
{
	QCPP_ENTERF(8742, 2);
	// void() ghost_diec1 = [$deathc1, ghost_diec2] {DeathSound(); self.velocity = '0 0 0';};
	QCPP_STATE(70.0f, G->ghost_diec2);
	qc::DeathSound();
	QSETV3(G->self, fld::velocity, 404812, glm::vec3(0.0f, 0.0f, 0.0f));
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:121
void ghost_diec2 ()
{
	QCPP_ENTERF(8743, 2);
	// void() ghost_diec2 = [$deathc2, ghost_diec3] {};
	QCPP_STATE(71.0f, G->ghost_diec3);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:122
void ghost_diec3 ()
{
	QCPP_ENTERF(8744, 2);
	// void() ghost_diec3 = [$deathc3, ghost_diec4] {};
	QCPP_STATE(72.0f, G->ghost_diec4);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:123
void ghost_diec4 ()
{
	QCPP_ENTERF(8745, 2);
	// void() ghost_diec4 = [$deathc4, ghost_diec5] {};
	QCPP_STATE(73.0f, G->ghost_diec5);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:124
void ghost_diec5 ()
{
	QCPP_ENTERF(8746, 2);
	// void() ghost_diec5 = [$deathc5, ghost_diec6] {};
	QCPP_STATE(74.0f, G->ghost_diec6);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:125
void ghost_diec6 ()
{
	QCPP_ENTERF(8747, 2);
	// void() ghost_diec6 = [$deathc6, ghost_diec7] {};
	QCPP_STATE(75.0f, G->ghost_diec7);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:126
void ghost_diec7 ()
{
	QCPP_ENTERF(8748, 2);
	// void() ghost_diec7 = [$deathc7, ghost_diec8] {};
	QCPP_STATE(76.0f, G->ghost_diec8);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:127
void ghost_diec8 ()
{
	QCPP_ENTERF(8749, 2);
	// void() ghost_diec8 = [$deathc8, ghost_diec9] {};
	QCPP_STATE(77.0f, G->ghost_diec9);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:128
void ghost_diec9 ()
{
	QCPP_ENTERF(8750, 2);
	// void() ghost_diec9 = [$deathc9, ghost_diec10] {};
	QCPP_STATE(78.0f, G->ghost_diec10);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:129
void ghost_diec10 ()
{
	QCPP_ENTERF(8751, 2);
	// void() ghost_diec10 = [$deathc10, ghost_diec11] {};
	QCPP_STATE(79.0f, G->ghost_diec11);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:130
void ghost_diec11 ()
{
	QCPP_ENTERF(8752, 2);
	// void() ghost_diec11 = [$deathc11, ghost_diec12] {};
	QCPP_STATE(80.0f, G->ghost_diec12);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:131
void ghost_diec12 ()
{
	QCPP_ENTERF(8753, 2);
	// void() ghost_diec12 = [$deathc12, ghost_diec13] {};
	QCPP_STATE(81.0f, G->ghost_diec13);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:132
void ghost_diec13 ()
{
	QCPP_ENTERF(8754, 2);
	// void() ghost_diec13 = [$deathc13, ghost_diec14] {};
	QCPP_STATE(82.0f, G->ghost_diec14);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:133
void ghost_diec14 ()
{
	QCPP_ENTERF(8755, 2);
	// void() ghost_diec14 = [$deathc14, ghost_diec15] {};
	QCPP_STATE(83.0f, G->ghost_diec15);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:134
void ghost_diec15 ()
{
	QCPP_ENTERF(8756, 2);
	// void() ghost_diec15 = [$deathc15, ghost_diec15] {ghost_die();};
	QCPP_STATE(84.0f, G->ghost_diec15);
	QCPP_CALL(404842, 0, qct::ghost_die);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:136
void ghost_died1 ()
{
	QCPP_ENTERF(8757, 2);
	// void() ghost_died1 = [$deathd1, ghost_died2] {DeathSound(); self.velocity = '0 0 0';};
	QCPP_STATE(85.0f, G->ghost_died2);
	qc::DeathSound();
	QSETV3(G->self, fld::velocity, 404846, glm::vec3(0.0f, 0.0f, 0.0f));
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:137
void ghost_died2 ()
{
	QCPP_ENTERF(8758, 2);
	// void() ghost_died2 = [$deathd2, ghost_died3] {};
	QCPP_STATE(86.0f, G->ghost_died3);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:138
void ghost_died3 ()
{
	QCPP_ENTERF(8759, 2);
	// void() ghost_died3 = [$deathd3, ghost_died4] {};
	QCPP_STATE(87.0f, G->ghost_died4);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:139
void ghost_died4 ()
{
	QCPP_ENTERF(8760, 2);
	// void() ghost_died4 = [$deathd4, ghost_died5] {};
	QCPP_STATE(88.0f, G->ghost_died5);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:140
void ghost_died5 ()
{
	QCPP_ENTERF(8761, 2);
	// void() ghost_died5 = [$deathd5, ghost_died6] {};
	QCPP_STATE(89.0f, G->ghost_died6);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:141
void ghost_died6 ()
{
	QCPP_ENTERF(8762, 2);
	// void() ghost_died6 = [$deathd6, ghost_died7] {};
	QCPP_STATE(90.0f, G->ghost_died7);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:142
void ghost_died7 ()
{
	QCPP_ENTERF(8763, 2);
	// void() ghost_died7 = [$deathd7, ghost_died8] {};
	QCPP_STATE(91.0f, G->ghost_died8);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:143
void ghost_died8 ()
{
	QCPP_ENTERF(8764, 2);
	// void() ghost_died8 = [$deathd8, ghost_died9] {};
	QCPP_STATE(92.0f, G->ghost_died9);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:144
void ghost_died9 ()
{
	QCPP_ENTERF(8765, 2);
	// void() ghost_died9 = [$deathd9, ghost_died9] {ghost_die();};
	QCPP_STATE(93.0f, G->ghost_died9);
	QCPP_CALL(404864, 0, qct::ghost_die);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:147
void ghost_diee1 ()
{
	QCPP_ENTERF(8766, 2);
	// void() ghost_diee1 = [$deathe1, ghost_diee2] {DeathSound(); self.velocity = '0 0 0';};
	QCPP_STATE(94.0f, G->ghost_diee2);
	qc::DeathSound();
	QSETV3(G->self, fld::velocity, 404868, glm::vec3(0.0f, 0.0f, 0.0f));
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:148
void ghost_diee2 ()
{
	QCPP_ENTERF(8767, 2);
	// void() ghost_diee2 = [$deathe2, ghost_diee3] {};
	QCPP_STATE(95.0f, G->ghost_diee3);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:149
void ghost_diee3 ()
{
	QCPP_ENTERF(8768, 2);
	// void() ghost_diee3 = [$deathe3, ghost_diee4] {};
	QCPP_STATE(96.0f, G->ghost_diee4);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:150
void ghost_diee4 ()
{
	QCPP_ENTERF(8769, 2);
	// void() ghost_diee4 = [$deathe4, ghost_diee5] {};
	QCPP_STATE(97.0f, G->ghost_diee5);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:151
void ghost_diee5 ()
{
	QCPP_ENTERF(8770, 2);
	// void() ghost_diee5 = [$deathe5, ghost_diee6] {};
	QCPP_STATE(98.0f, G->ghost_diee6);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:152
void ghost_diee6 ()
{
	QCPP_ENTERF(8771, 2);
	// void() ghost_diee6 = [$deathe6, ghost_diee7] {};
	QCPP_STATE(99.0f, G->ghost_diee7);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:153
void ghost_diee7 ()
{
	QCPP_ENTERF(8772, 2);
	// void() ghost_diee7 = [$deathe7, ghost_diee8] {};
	QCPP_STATE(100.0f, G->ghost_diee8);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:154
void ghost_diee8 ()
{
	QCPP_ENTERF(8773, 2);
	// void() ghost_diee8 = [$deathe8, ghost_diee9] {};
	QCPP_STATE(101.0f, G->ghost_diee9);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:155
void ghost_diee9 ()
{
	QCPP_ENTERF(8774, 2);
	// void() ghost_diee9 = [$deathd9, ghost_diee9] {ghost_die();};
	QCPP_STATE(93.0f, G->ghost_diee9);
	QCPP_CALL(404886, 0, qct::ghost_die);
	QCPP_LEAVE(); return;
}

// vr_mg3_ghost.qc:159
void mg3_ghost_touch ()
{
	QCPP_ENTERF(8775, 2);
	float t1 = F(86367); // (read before written on a path: the VM's slot)
	float t0;
	// if(!other || !other.health || self.health <= 0)
	t0 = QCPP_ENOT(G->other);
	if (!QI(t0))
	{
		t1 = !E(G->other)->health;
	}
	if ((t0 || t1) || E(G->self)->health <= 0.0f)
	{
		// return; // (dying already: a blow, or a touch before)
		QCPP_LEAVE(); return;
	}
	// if(self.pain_finished > time)
	if (E(G->self)->pain_finished > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(other.classname == "player")
	if (QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player")))
	{
		// self.touch = SUB_Null;
		QSETI(G->self, fld::touch, 404906, G->SUB_Null);
		// self.handtouch = SUB_Null;
		QSETI(G->self, fld::handtouch, 404908, G->SUB_Null);
		// self.takedamage = DAMAGE_NO;
		QSETF(G->self, fld::takedamage, 404910, 0.0f);
		// self.health = 0;
		QSETF(G->self, fld::health, 404912, 0.0f);
		// self.th_die();
		QCALLD(E(G->self)->th_die);
	}
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED monster_ghost (1 0 0) (-16 -16 -24) (16 16 32)
Dawn of the Machine's ghost: a player's ghost drifting about where it stands ('wait': how far, 128 by default). It vanishes at a living player's touch or a blow (10 health); not a monster (not counted).
*/
// vr_mg3_ghost.qc:178
void monster_ghost ()
{
	QCPP_ENTERF(8776, 1);
	float r, t0;
	glm::vec3 v0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
	if (QI(t0))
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
	// precache_model("progs/player.mdl");
	QBUILTIN(qb::precache_model, QSTR(55482, "progs/player.mdl"));
	// float r = random() * 5;
	r = qbi::random() * 5.0f;
	// self.th_stand = ghost_stand1;
	QSETI(G->self, fld::th_stand, 404930, G->ghost_stand1);
	// self.th_walk = ghost_run1;
	QSETI(G->self, fld::th_walk, 404932, G->ghost_run1);
	// self.th_run = ghost_run1;
	QSETI(G->self, fld::th_run, 404934, G->ghost_run1);
	// if(!self.wait)
	if (!QI(E(G->self)->wait))
	{
		// self.wait = 128;
		QSETF(G->self, fld::wait, 404938, 128.0f);
	}
	// if(r < 1)
	if (r < 1.0f)
	{
		// self.th_die = ghost_diea1;
		QSETI(G->self, fld::th_die, 404942, G->ghost_diea1);
		// else if(r < 2)
	}
	else if (r < 2.0f)
	{
		// self.th_die = ghost_dieb1;
		QSETI(G->self, fld::th_die, 404947, G->ghost_dieb1);
		// else if(r < 3)
	}
	else if (r < 3.0f)
	{
		// self.th_die = ghost_diec1;
		QSETI(G->self, fld::th_die, 404952, G->ghost_diec1);
		// else if(r < 4)
	}
	else if (r < 4.0f)
	{
		// self.th_die = ghost_died1;
		QSETI(G->self, fld::th_die, 404957, G->ghost_died1);
		// else
		// self.th_die = ghost_diee1;
	}
	else
	{
		QSETI(G->self, fld::th_die, 404960, G->ghost_diee1);
		// self.health = 10;
	}
	QSETF(G->self, fld::health, 404962, 10.0f);
	// self.solid = SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 404964, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/player.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55482, "progs/player.mdl"));
	// mg3_ghost_alpha();
	qc::mg3_ghost_alpha();
	// setsize(self, VEC_HULL_MIN, VEC_HULL_MAX);
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// self.takedamage = DAMAGE_YES;
	QSETF(G->self, fld::takedamage, 404974, G->TRUE_);
	// self.touch = mg3_ghost_touch;
	QSETI(G->self, fld::touch, 404976, G->mg3_ghost_touch);
	// self.handtouch = mg3_ghost_touch;
	QSETI(G->self, fld::handtouch, 404978, G->mg3_ghost_touch);
	// self.movetype = MOVETYPE_FLY;
	QSETF(G->self, fld::movetype, 404980, G->AID_LAVA_NAILS_);
	// self.dest1 = self.origin; // home
	QSETV3(G->self, fld::dest1, 404983, E(G->self)->origin);
	// makevectors(random() * 360 * '0 1 0');
	t0 = qbi::random() * 360.0f;
	QBUILTIN(qb::makevectors, t0 * glm::vec3(0.0f, 1.0f, 0.0f));
	// self.dest2 = self.dest1 + v_forward * self.wait;
	v0 = E(G->self)->dest1 + (G->v_forward * E(G->self)->wait);
	QSETV3(G->self, fld::dest2, 404993, v0);
	// self.th_stand();
	QCALLD(E(G->self)->th_stand);
	// self.count = floor(random() * 5 + 0.5) + 3; // stand loops before the next move
	t0 = qbi::random() * 5.0f;
	t0 = qbi::floor(t0 + 0.5f) + 3.0f;
	QSETF(G->self, fld::count, 405002, t0);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void mg3_ghost_alpha ()
{
	float *const qg = qcvm->globals;
	qc::mg3_ghost_alpha ();
	QCPP_DONEG();
}
void ghost_die ()
{
	float *const qg = qcvm->globals;
	qc::ghost_die ();
	QCPP_DONEG();
}
void ghost_step ()
{
	float *const qg = qcvm->globals;
	qc::ghost_step ();
	QCPP_DONEG();
}
void ghost_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_stand1 ();
	QCPP_DONEG();
}
void ghost_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_stand2 ();
	QCPP_DONEG();
}
void ghost_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_stand3 ();
	QCPP_DONEG();
}
void ghost_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_stand4 ();
	QCPP_DONEG();
}
void ghost_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_stand5 ();
	QCPP_DONEG();
}
void ghost_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_run1 ();
	QCPP_DONEG();
}
void ghost_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_run2 ();
	QCPP_DONEG();
}
void ghost_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_run3 ();
	QCPP_DONEG();
}
void ghost_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_run4 ();
	QCPP_DONEG();
}
void ghost_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_run5 ();
	QCPP_DONEG();
}
void ghost_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_run6 ();
	QCPP_DONEG();
}
void ghost_diea1 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diea1 ();
	QCPP_DONEG();
}
void ghost_diea2 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diea2 ();
	QCPP_DONEG();
}
void ghost_diea3 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diea3 ();
	QCPP_DONEG();
}
void ghost_diea4 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diea4 ();
	QCPP_DONEG();
}
void ghost_diea5 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diea5 ();
	QCPP_DONEG();
}
void ghost_diea6 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diea6 ();
	QCPP_DONEG();
}
void ghost_diea7 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diea7 ();
	QCPP_DONEG();
}
void ghost_diea8 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diea8 ();
	QCPP_DONEG();
}
void ghost_diea9 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diea9 ();
	QCPP_DONEG();
}
void ghost_diea10 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diea10 ();
	QCPP_DONEG();
}
void ghost_diea11 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diea11 ();
	QCPP_DONEG();
}
void ghost_dieb1 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_dieb1 ();
	QCPP_DONEG();
}
void ghost_dieb2 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_dieb2 ();
	QCPP_DONEG();
}
void ghost_dieb3 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_dieb3 ();
	QCPP_DONEG();
}
void ghost_dieb4 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_dieb4 ();
	QCPP_DONEG();
}
void ghost_dieb5 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_dieb5 ();
	QCPP_DONEG();
}
void ghost_dieb6 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_dieb6 ();
	QCPP_DONEG();
}
void ghost_dieb7 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_dieb7 ();
	QCPP_DONEG();
}
void ghost_dieb8 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_dieb8 ();
	QCPP_DONEG();
}
void ghost_dieb9 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_dieb9 ();
	QCPP_DONEG();
}
void ghost_diec1 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diec1 ();
	QCPP_DONEG();
}
void ghost_diec2 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diec2 ();
	QCPP_DONEG();
}
void ghost_diec3 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diec3 ();
	QCPP_DONEG();
}
void ghost_diec4 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diec4 ();
	QCPP_DONEG();
}
void ghost_diec5 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diec5 ();
	QCPP_DONEG();
}
void ghost_diec6 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diec6 ();
	QCPP_DONEG();
}
void ghost_diec7 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diec7 ();
	QCPP_DONEG();
}
void ghost_diec8 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diec8 ();
	QCPP_DONEG();
}
void ghost_diec9 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diec9 ();
	QCPP_DONEG();
}
void ghost_diec10 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diec10 ();
	QCPP_DONEG();
}
void ghost_diec11 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diec11 ();
	QCPP_DONEG();
}
void ghost_diec12 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diec12 ();
	QCPP_DONEG();
}
void ghost_diec13 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diec13 ();
	QCPP_DONEG();
}
void ghost_diec14 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diec14 ();
	QCPP_DONEG();
}
void ghost_diec15 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diec15 ();
	QCPP_DONEG();
}
void ghost_died1 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_died1 ();
	QCPP_DONEG();
}
void ghost_died2 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_died2 ();
	QCPP_DONEG();
}
void ghost_died3 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_died3 ();
	QCPP_DONEG();
}
void ghost_died4 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_died4 ();
	QCPP_DONEG();
}
void ghost_died5 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_died5 ();
	QCPP_DONEG();
}
void ghost_died6 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_died6 ();
	QCPP_DONEG();
}
void ghost_died7 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_died7 ();
	QCPP_DONEG();
}
void ghost_died8 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_died8 ();
	QCPP_DONEG();
}
void ghost_died9 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_died9 ();
	QCPP_DONEG();
}
void ghost_diee1 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diee1 ();
	QCPP_DONEG();
}
void ghost_diee2 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diee2 ();
	QCPP_DONEG();
}
void ghost_diee3 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diee3 ();
	QCPP_DONEG();
}
void ghost_diee4 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diee4 ();
	QCPP_DONEG();
}
void ghost_diee5 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diee5 ();
	QCPP_DONEG();
}
void ghost_diee6 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diee6 ();
	QCPP_DONEG();
}
void ghost_diee7 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diee7 ();
	QCPP_DONEG();
}
void ghost_diee8 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diee8 ();
	QCPP_DONEG();
}
void ghost_diee9 ()
{
	float *const qg = qcvm->globals;
	qc::ghost_diee9 ();
	QCPP_DONEG();
}
void mg3_ghost_touch ()
{
	float *const qg = qcvm->globals;
	qc::mg3_ghost_touch ();
	QCPP_DONEG();
}
void monster_ghost ()
{
	float *const qg = qcvm->globals;
	qc::monster_ghost ();
	QCPP_DONEG();
}
} // namespace qct
