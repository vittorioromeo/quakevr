// vr_mg3_sacrifice.cpp -- the game code of QuakeC's vr_mg3_sacrifice.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg3.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_mg.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int origin = 10;
constexpr int count = 527;
constexpr int frame = 30;
constexpr int nextthink = 46;
constexpr int angles = 19;
constexpr int use = 43;
constexpr int th_die = 468;
constexpr int health = 48;
constexpr int solid = 9;
constexpr int takedamage = 59;
constexpr int movetype = 8;
constexpr int think = 44;
constexpr int avelocity = 22;
constexpr int dest = 502;
constexpr int enemy = 75;
constexpr int wait = 511;
constexpr int targetname = 91;
constexpr int touch = 42;
} // namespace fld
namespace qb
{
constexpr int fileexists = 301;
constexpr int remove = 14;
constexpr int setorigin = 3;
constexpr int precache_sound = 18;
constexpr int precache_model = 19;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int find = 17;
} // namespace qb
} // namespace

namespace qc
{

// vr_mg3_sacrifice.qc:27
float MG3_Sacrifice_Available ()
{
	QCPP_ENTERF(8777, 2);
	float t0;
	// return fileexists("owned/mg3/progs/player_hanging.mdl") && fileexists("owned/mg3/progs/player_hanging_animated.mdl");
	t0 = QBUILTINF(qb::fileexists, QSTR(63073, "owned/mg3/progs/player_hanging.mdl"));
	if (t0 != 0.0f)
	{
		QBUILTIN(qb::fileexists, QSTR(56462, "owned/mg3/progs/player_hanging_animated.mdl"));
	}
	return QRET(t0 && F(OFS_RETURN));
}

// vr_mg3_sacrifice.qc:34
void MG3_Sacrifice_Gib (float xTargets)
{
	QCPP_ENTERF(8778, 3);
	int t0;
	// if(self.model == "")
	if (QCPP_SEQ(E(G->self)->model, QSTR(53425, "")))
	{
		// return; // (gibbed already: used and killed in one frame)
		QCPP_LEAVE(); return;
	}
	// self.origin = self.origin + '0 0 -32';
	QSETV3(G->self, fld::origin, 405020, E(G->self)->origin + glm::vec3(0.0f, 0.0f, -32.0f));
	// ThrowGib("progs/gib1.mdl", -10);
	qc::ThrowGib(QSTR(53702, "progs/gib1.mdl"), -10.0f);
	// ThrowGib("progs/gib2.mdl", -10);
	qc::ThrowGib(QSTR(53703, "progs/gib2.mdl"), -10.0f);
	// ThrowGib("progs/gib3.mdl", -10);
	qc::ThrowGib(QSTR(53704, "progs/gib3.mdl"), -10.0f);
	// if(random() < 0.5)
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		// sound(self, CHAN_VOICE, "player/gib.wav", 1, ATTN_NONE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(56829, "player/gib.wav"), 1.0f, G->cVR_OffHand);
		// else
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NONE);
	}
	else
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53745, "player/udeath.wav"), 1.0f, G->cVR_OffHand);
		// mg3_sacrifices = mg3_sacrifices + 1;
	}
	G->mg3_sacrifices = G->mg3_sacrifices + 1.0f;
	// if(xTargets)
	if (xTargets != 0.0f)
	{
		// SUB_UseTargets();
		qc::SUB_UseTargets();
	}
	// remove(self);
	QBUILTIN(qb::remove, G->self);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_sacrifice.qc:50
void sacrifice_gib ()
{
	QCPP_ENTERF(8779, 2);
	// void() sacrifice_gib = { MG3_Sacrifice_Gib(TRUE); };
	F(OFS_PARM0) = G->TRUE_;
	QCPP_CALL(405055, 1, qct::MG3_Sacrifice_Gib);
	QCPP_LEAVE(); return;
}

// vr_mg3_sacrifice.qc:51
void sacrifice_die ()
{
	QCPP_ENTERF(8780, 2);
	// void() sacrifice_die = { MG3_Sacrifice_Gib(FALSE); };
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(405058, 1, qct::MG3_Sacrifice_Gib);
	QCPP_LEAVE(); return;
}

// vr_mg3_sacrifice.qc:55
void sacrifice_animate ()
{
	QCPP_ENTERF(8781, 7);
	// self.count = self.count + 1;
	QSETF(G->self, fld::count, 405062, E(G->self)->count + 1.0f);
	// if(self.count > 75)
	if (E(G->self)->count > 75.0f)
	{
		// self.count = 5;
		QSETF(G->self, fld::count, 405067, 5.0f);
	}
	// self.frame = self.count;
	QSETF(G->self, fld::frame, 405070, E(G->self)->count);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 405073, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_sacrifice.qc:65
void sacrifice_think ()
{
	QCPP_ENTERF(8782, 9);
	glm::vec3 v0, v1;
	// self.count = self.count + 0.1;
	QSETF(G->self, fld::count, 405078, E(G->self)->count + 0.100000001f);
	// setorigin(self, self.dest + cos(self.count * 90 * 0.0174533) * '0 0 16');
	v0 = E(G->self)->dest;
	v1 = qbi::cos((E(G->self)->count * 90.0f) * 0.0174532998f) * glm::vec3(0.0f, 0.0f, 16.0f);
	QBUILTIN(qb::setorigin, G->self, v0 + v1);
	// self.angles = self.angles + '0 36 0' * 0.1;
	QSETV3(G->self, fld::angles, 405092, E(G->self)->angles + glm::vec3(0.0f, 3.60000014f, 0.0f));
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 405095, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED misc_sacrifice (1 0 0) (-16 -16 -56) (16 16 0) CANNOT_BE_KILLED STILL_BOBBING
Dawn of the Machine's hanging sacrifice (needs the owned Dawn of the Machine data, else nothing spawns): gibbed when used or killed (100 health), firing its targets. CANNOT_BE_KILLED (1): only using it gibs it. STILL_BOBBING (2): a still body that bobs and turns, else one swaying.
*/
// vr_mg3_sacrifice.qc:76
void misc_sacrifice ()
{
	QCPP_ENTERF(8783, 1);
	float t0;
	// if(MG3_RuneRemoved()) return;
	t0 = qc::MG3_RuneRemoved() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(!VR_Pack_RequireSpawn(MG3_Sacrifice_Available(), "Dawn of the Machine")) return;
	t0 = qc::VR_Pack_RequireSpawn(qc::MG3_Sacrifice_Available(), QSTR(56928, "Dawn of the Machine"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// precache_sound("player/gib.wav");
	QBUILTIN(qb::precache_sound, QSTR(56829, "player/gib.wav"));
	// precache_sound("player/udeath.wav");
	QBUILTIN(qb::precache_sound, QSTR(53745, "player/udeath.wav"));
	// precache_model("owned/mg3/progs/player_hanging.mdl");
	QBUILTIN(qb::precache_model, QSTR(63073, "owned/mg3/progs/player_hanging.mdl"));
	// precache_model("owned/mg3/progs/player_hanging_animated.mdl");
	QBUILTIN(qb::precache_model, QSTR(56462, "owned/mg3/progs/player_hanging_animated.mdl"));
	// self.use = sacrifice_gib;
	QSETI(G->self, fld::use, 405117, G->sacrifice_gib);
	// self.th_die = sacrifice_die;
	QSETI(G->self, fld::th_die, 405119, G->sacrifice_die);
	// self.health = 100;
	QSETF(G->self, fld::health, 405121, 100.0f);
	// self.solid = SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 405123, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if(self.spawnflags & 1) // cannot be killed
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.takedamage = DAMAGE_NO;
		QSETF(G->self, fld::takedamage, 405129, 0.0f);
		// else
		// self.takedamage = DAMAGE_AIM;
	}
	else
	{
		QSETF(G->self, fld::takedamage, 405132, G->VR_ATT_DAGGER_);
		// self.movetype = MOVETYPE_STEP;
	}
	QSETF(G->self, fld::movetype, 405134, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// if(self.spawnflags & 2) // bouncing
	if ((float)((int)E(G->self)->spawnflags & (int)2.0f) != 0.0f)
	{
		// setmodel(self, "owned/mg3/progs/player_hanging.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(63073, "owned/mg3/progs/player_hanging.mdl"));
		// self.count = 0;
		QSETF(G->self, fld::count, 405143, 0.0f);
		// self.think = sacrifice_think;
		QSETI(G->self, fld::think, 405145, G->sacrifice_think);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 405148, G->time + 0.100000001f);
		// self.avelocity = '0 36 0';
		QSETV3(G->self, fld::avelocity, 405150, glm::vec3(0.0f, 36.0f, 0.0f));
		// self.dest = self.origin;
		QSETV3(G->self, fld::dest, 405153, E(G->self)->origin);
		// else
		// setmodel(self, "owned/mg3/progs/player_hanging_animated.mdl");
	}
	else
	{
		QBUILTIN(qb::setmodel, G->self, QSTR(56462, "owned/mg3/progs/player_hanging_animated.mdl"));
		// self.count = 5 + floor(random() * 65 + 0.5);
		t0 = qbi::random() * 65.0f;
		t0 = 5.0f + qbi::floor(t0 + 0.5f);
		QSETF(G->self, fld::count, 405164, t0);
		// self.frame = self.count;
		QSETF(G->self, fld::frame, 405167, E(G->self)->count);
		// self.think = sacrifice_animate;
		QSETI(G->self, fld::think, 405169, G->sacrifice_animate);
		// self.nextthink = time + 0.1;
		QSETF(G->self, fld::nextthink, 405172, G->time + 0.100000001f);
		// setsize(self, VEC_HULL_MIN - '0 0 32', VEC_HULL_MAX - '0 0 32');
	}
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -56.0f), glm::vec3(16.0f, 16.0f, 0.0f));
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_sacrifice.qc:114
void get_sacrifice_count (int counter)
{
	QCPP_ENTERF(8784, 3);
	// if(counter.count <= 0)
	if (E(counter)->count <= 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(counter.count == 1) MG_PrintAll("$mg3_qc_sacricie_count_1_more");
	if (E(counter)->count == 1.0f)
	{
		qc::MG_PrintAll(QSTR(63086, "$mg3_qc_sacricie_count_1_more"));
		// };
		QCPP_LEAVE(); return;
	}
	// else if(counter.count == 2) MG_PrintAll("$mg3_qc_sacricie_count_2_more");
	if (E(counter)->count == 2.0f)
	{
		qc::MG_PrintAll(QSTR(63087, "$mg3_qc_sacricie_count_2_more"));
		// };
		QCPP_LEAVE(); return;
	}
	// else if(counter.count == 3) MG_PrintAll("$mg3_qc_sacricie_count_3_more");
	if (E(counter)->count == 3.0f)
	{
		qc::MG_PrintAll(QSTR(63088, "$mg3_qc_sacricie_count_3_more"));
		// };
		QCPP_LEAVE(); return;
	}
	// else if(counter.count == 4) MG_PrintAll("$mg3_qc_sacricie_count_4_more");
	if (E(counter)->count == 4.0f)
	{
		qc::MG_PrintAll(QSTR(63089, "$mg3_qc_sacricie_count_4_more"));
		// };
		QCPP_LEAVE(); return;
	}
	// else if(counter.count == 5) MG_PrintAll("$mg3_qc_sacricie_count_5_more");
	if (E(counter)->count == 5.0f)
	{
		qc::MG_PrintAll(QSTR(63090, "$mg3_qc_sacricie_count_5_more"));
		// };
		QCPP_LEAVE(); return;
	}
	// else if(counter.count == 6) MG_PrintAll("$mg3_qc_sacricie_count_6_more");
	if (E(counter)->count == 6.0f)
	{
		qc::MG_PrintAll(QSTR(63091, "$mg3_qc_sacricie_count_6_more"));
		// };
		QCPP_LEAVE(); return;
	}
	// else if(counter.count == 7) MG_PrintAll("$mg3_qc_sacricie_count_7_more");
	if (E(counter)->count == 7.0f)
	{
		qc::MG_PrintAll(QSTR(63092, "$mg3_qc_sacricie_count_7_more"));
		// };
		QCPP_LEAVE(); return;
	}
	// else if(counter.count == 8) MG_PrintAll("$mg3_qc_sacricie_count_8_more");
	if (E(counter)->count == 8.0f)
	{
		qc::MG_PrintAll(QSTR(63093, "$mg3_qc_sacricie_count_8_more"));
		// };
		QCPP_LEAVE(); return;
	}
	// else MG_PrintAll("$mg3_qc_sacricie_count_more");
	qc::MG_PrintAll(QSTR(63094, "$mg3_qc_sacricie_count_more"));
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_sacrifice.qc:129
void sacrifice_counter_use ()
{
	QCPP_ENTERF(8785, 7);
	float t0;
	int t1;
	// self.count = self.count - 1;
	t1 = QCPP_ADDRESS(G->self, fld::count, 405236);
	QCPP_STOREP(t1, QI(E(G->self)->count - 1.0f));
	// if(self.count < 0)
	if (E(G->self)->count < 0.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.count != 0)
	if (E(G->self)->count != 0.0f)
	{
		// if(activator.classname == "player" && (self.spawnflags & SPAWNFLAG_NOMESSAGE) == 0)
		t0 = QCPP_SEQ(E(G->activator)->classname, QSTR(53483, "player"));
		if (QI(t0))
		{
			t1 = QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) == 0.0f);
		}
		if (t0 && QF(t1))
		{
			// get_sacrifice_count(self);
			qc::get_sacrifice_count(G->self);
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// if(activator.classname == "player" && (self.spawnflags & SPAWNFLAG_NOMESSAGE) == 0)
	t0 = QCPP_SEQ(E(G->activator)->classname, QSTR(53483, "player"));
	if (QI(t0))
	{
		t1 = QI((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) == 0.0f);
	}
	if (t0 && QF(t1))
	{
		// MG_PrintAll("$mg3_qc_sacricie_count_complete");
		qc::MG_PrintAll(QSTR(63095, "$mg3_qc_sacricie_count_complete"));
	}
	// self.enemy = activator;
	QSETI(G->self, fld::enemy, 405266, G->activator);
	// multi_trigger();
	qc::multi_trigger();
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_sacrifice_counter (.5 .5 .5) (-8 -8 -8) (8 8 8) NOMESSAGE
Dawn of the Machine's sacrifice counter: after it is used 'count' times (default 2) it fires its targets once. Unless NOMESSAGE (1), every player is told how many sacrifices are left, and when they are done.
*/
// vr_mg3_sacrifice.qc:151
void trigger_sacrifice_counter ()
{
	QCPP_ENTERF(8786, 2);
	// if(!self.count)
	if (!QI(E(G->self)->count))
	{
		// self.count = 2;
		QSETF(G->self, fld::count, 405272, 2.0f);
	}
	// if(!self.wait)
	if (!QI(E(G->self)->wait))
	{
		// self.wait = self.count;
		QSETF(G->self, fld::wait, 405277, E(G->self)->count);
	}
	// self.use = sacrifice_counter_use;
	QSETI(G->self, fld::use, 405279, G->sacrifice_counter_use);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_sacrifice.qc:160
void check_sacrifices_think ()
{
	QCPP_ENTERF(8787, 3);
	// self.wait = 0; // (touchable again)
	QSETF(G->self, fld::wait, 405282, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// vr_mg3_sacrifice.qc:165
void check_sacrifices_touch ()
{
	QCPP_ENTERF(8788, 3);
	float t1 = F(86367); // (read before written on a path: the VM's slot)
	int f, t0;
	// if(other.classname != "player" || other.health <= 0)
	t0 = QI(QCPP_SNE(E(G->other)->classname, QSTR(53483, "player")));
	if (!t0)
	{
		t1 = E(G->other)->health <= 0.0f;
	}
	if (QF(t0) || t1)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(self.wait == 0)
	if (E(G->self)->wait == 0.0f)
	{
		// self.wait = 1; // (not again until 0.2 s after the last touch)
		QSETF(G->self, fld::wait, 405296, 1.0f);
		// entity f = find(world, targetname, self.target);
		f = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
		// if(f)
		if (f)
		{
			// get_sacrifice_count(f);
			qc::get_sacrifice_count(f);
		}
		// self.think = check_sacrifices_think;
	}
	QSETI(G->self, fld::think, 405306, G->check_sacrifices_think);
	// self.nextthink = time + 0.2;
	QSETF(G->self, fld::nextthink, 405309, G->time + 0.200000003f);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_check_sacrifices (.5 .5 .5) ?
Dawn of the Machine: touched by a player, tells everyone how many sacrifices its 'target' (a trigger_sacrifice_counter) still needs.
*/
// vr_mg3_sacrifice.qc:183
void trigger_check_sacrifices ()
{
	QCPP_ENTERF(8789, 1);
	// InitTrigger();
	qc::InitTrigger();
	// self.touch = check_sacrifices_touch;
	QSETI(G->self, fld::touch, 405313, G->check_sacrifices_touch);
	// self.wait = 0;
	QSETF(G->self, fld::wait, 405315, 0.0f);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void MG3_Sacrifice_Available ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::MG3_Sacrifice_Available ();
}
void MG3_Sacrifice_Gib ()
{
	float *const qg = qcvm->globals;
	qc::MG3_Sacrifice_Gib (F(OFS_PARM0));
	QCPP_DONEG();
}
void sacrifice_gib ()
{
	float *const qg = qcvm->globals;
	qc::sacrifice_gib ();
	QCPP_DONEG();
}
void sacrifice_die ()
{
	float *const qg = qcvm->globals;
	qc::sacrifice_die ();
	QCPP_DONEG();
}
void sacrifice_animate ()
{
	float *const qg = qcvm->globals;
	qc::sacrifice_animate ();
	QCPP_DONEG();
}
void sacrifice_think ()
{
	float *const qg = qcvm->globals;
	qc::sacrifice_think ();
	QCPP_DONEG();
}
void misc_sacrifice ()
{
	float *const qg = qcvm->globals;
	qc::misc_sacrifice ();
	QCPP_DONEG();
}
void get_sacrifice_count ()
{
	float *const qg = qcvm->globals;
	qc::get_sacrifice_count (I(OFS_PARM0));
	QCPP_DONEG();
}
void sacrifice_counter_use ()
{
	float *const qg = qcvm->globals;
	qc::sacrifice_counter_use ();
	QCPP_DONEG();
}
void trigger_sacrifice_counter ()
{
	float *const qg = qcvm->globals;
	qc::trigger_sacrifice_counter ();
	QCPP_DONEG();
}
void check_sacrifices_think ()
{
	float *const qg = qcvm->globals;
	qc::check_sacrifices_think ();
	QCPP_DONEG();
}
void check_sacrifices_touch ()
{
	float *const qg = qcvm->globals;
	qc::check_sacrifices_touch ();
	QCPP_DONEG();
}
void trigger_check_sacrifices ()
{
	float *const qg = qcvm->globals;
	qc::trigger_check_sacrifices ();
	QCPP_DONEG();
}
} // namespace qct
