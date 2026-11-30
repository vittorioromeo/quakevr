// vr_mg3_sacrifice.cpp -- the game code of QuakeC's vr_mg3_sacrifice.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_mg3.h"
#include "decls/base.h"
#include "decls/frikbot.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_mg.h"
#include "gview/vr_mg3_sacrifice.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int count = 527;
constexpr int targetname = 91;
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
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int MG3_Sacrifice_Available = 8777;
constexpr int MG3_Sacrifice_Gib = 8778;
constexpr int sacrifice_gib = 8779;
constexpr int sacrifice_die = 8780;
constexpr int sacrifice_animate = 8781;
constexpr int sacrifice_think = 8782;
constexpr int misc_sacrifice = 8783;
constexpr int get_sacrifice_count = 8784;
constexpr int sacrifice_counter_use = 8785;
constexpr int trigger_sacrifice_counter = 8786;
constexpr int check_sacrifices_think = 8787;
constexpr int check_sacrifices_touch = 8788;
constexpr int trigger_check_sacrifices = 8789;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// vr_mg3_sacrifice.qc:27
float MG3_Sacrifice_Available ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Sacrifice_Available, 2);
	float t0;
	// return fileexists("owned/mg3/progs/player_hanging.mdl") && fileexists("owned/mg3/progs/player_hanging_animated.mdl");
	t0 = QBUILTINF(qb::fileexists, QSTR(63073, "owned/mg3/progs/player_hanging.mdl"));
	if (t0 != 0.0f)
	{
		QBUILTIN(qb::fileexists, QSTR(56462, "owned/mg3/progs/player_hanging_animated.mdl"));
	}
	return t0 && F(OFS_RETURN);
}

// vr_mg3_sacrifice.qc:34
void MG3_Sacrifice_Gib (float xTargets)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Sacrifice_Gib, 3);
	const Ent self = game::self ();
	int t0;
	// if(self.model == "")
	if (QCPP_SEQ(self->model, QSTR(53425, "")))
	{
		// return; // (gibbed already: used and killed in one frame)
		return;
	}
	// self.origin = self.origin + '0 0 -32';
	self.set (&qfields::origin, self->origin + glm::vec3(0.0f, 0.0f, -32.0f));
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
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(56829, "player/gib.wav"), 1.0f, G->cVR_OffHand);
		// else
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NONE);
	}
	else
	{
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(53745, "player/udeath.wav"), 1.0f, G->cVR_OffHand);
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
}

// vr_mg3_sacrifice.qc:50
void sacrifice_gib ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sacrifice_gib, 2);
	// void() sacrifice_gib = { MG3_Sacrifice_Gib(TRUE); };
	F(OFS_PARM0) = G->TRUE_;
	QCPP_CALL(405055, 1, qct::MG3_Sacrifice_Gib);
}

// vr_mg3_sacrifice.qc:51
void sacrifice_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sacrifice_die, 2);
	// void() sacrifice_die = { MG3_Sacrifice_Gib(FALSE); };
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(405058, 1, qct::MG3_Sacrifice_Gib);
}

// vr_mg3_sacrifice.qc:55
void sacrifice_animate ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sacrifice_animate, 7);
	const Ent self = game::self ();
	// self.count = self.count + 1;
	self.set (&qfields::count, self->count + 1.0f);
	// if(self.count > 75)
	if (self->count > 75.0f)
	{
		// self.count = 5;
		self.set (&qfields::count, 5.0f);
	}
	// self.frame = self.count;
	self.set (&qfields::frame, self->count);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

// vr_mg3_sacrifice.qc:65
void sacrifice_think ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sacrifice_think, 9);
	const Ent self = game::self ();
	glm::vec3 v0, v1;
	// self.count = self.count + 0.1;
	self.set (&qfields::count, self->count + 0.100000001f);
	// setorigin(self, self.dest + cos(self.count * 90 * 0.0174533) * '0 0 16');
	v0 = self->dest;
	v1 = qbi::cos((self->count * 90.0f) * 0.0174532998f) * glm::vec3(0.0f, 0.0f, 16.0f);
	QBUILTIN(qb::setorigin, G->self, v0 + v1);
	// self.angles = self.angles + '0 36 0' * 0.1;
	self.set (&qfields::angles, self->angles + glm::vec3(0.0f, 3.60000014f, 0.0f));
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

/*QUAKED misc_sacrifice (1 0 0) (-16 -16 -56) (16 16 0) CANNOT_BE_KILLED STILL_BOBBING
Dawn of the Machine's hanging sacrifice (needs the owned Dawn of the Machine data, else nothing spawns): gibbed when used or killed (100 health), firing its targets. CANNOT_BE_KILLED (1): only using it gibs it. STILL_BOBBING (2): a still body that bobs and turns, else one swaying.
*/
// vr_mg3_sacrifice.qc:76
void misc_sacrifice ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::misc_sacrifice, 1);
	const Ent self = game::self ();
	float t0;
	// if(MG3_RuneRemoved()) return;
	t0 = qc::MG3_RuneRemoved() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if(!VR_Pack_RequireSpawn(MG3_Sacrifice_Available(), "Dawn of the Machine")) return;
	t0 = qc::VR_Pack_RequireSpawn(qc::MG3_Sacrifice_Available(), QSTR(56928, "Dawn of the Machine"));
	if (!QI(t0))
	{
		return;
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
	self.set (&qfields::use, G->sacrifice_gib);
	// self.th_die = sacrifice_die;
	self.set (&qfields::th_die, G->sacrifice_die);
	// self.health = 100;
	self.set (&qfields::health, 100.0f);
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// if(self.spawnflags & 1) // cannot be killed
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// self.takedamage = DAMAGE_NO;
		self.set (&qfields::takedamage, 0.0f);
		// else
		// self.takedamage = DAMAGE_AIM;
	}
	else
	{
		self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
		// self.movetype = MOVETYPE_STEP;
	}
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// if(self.spawnflags & 2) // bouncing
	if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		// setmodel(self, "owned/mg3/progs/player_hanging.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(63073, "owned/mg3/progs/player_hanging.mdl"));
		// self.count = 0;
		self.set (&qfields::count, 0.0f);
		// self.think = sacrifice_think;
		self.set (&qfields::think, G->sacrifice_think);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// self.avelocity = '0 36 0';
		self.set (&qfields::avelocity, glm::vec3(0.0f, 36.0f, 0.0f));
		// self.dest = self.origin;
		self.set (&qfields::dest, self->origin);
		// else
		// setmodel(self, "owned/mg3/progs/player_hanging_animated.mdl");
	}
	else
	{
		QBUILTIN(qb::setmodel, G->self, QSTR(56462, "owned/mg3/progs/player_hanging_animated.mdl"));
		// self.count = 5 + floor(random() * 65 + 0.5);
		t0 = qbi::random() * 65.0f;
		t0 = 5.0f + qbi::floor(t0 + 0.5f);
		self.set (&qfields::count, t0);
		// self.frame = self.count;
		self.set (&qfields::frame, self->count);
		// self.think = sacrifice_animate;
		self.set (&qfields::think, G->sacrifice_animate);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// setsize(self, VEC_HULL_MIN - '0 0 32', VEC_HULL_MAX - '0 0 32');
	}
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -56.0f), glm::vec3(16.0f, 16.0f, 0.0f));
	// };
}

// vr_mg3_sacrifice.qc:114
void get_sacrifice_count (int counter)
{
	QCPP_VM ();
	const FnFrame frame (fnum::get_sacrifice_count, 3);
	// if(counter.count <= 0)
	if (E(counter)->count <= 0.0f)
	{
		// return;
		return;
	}
	// if(counter.count == 1) MG_PrintAll("$mg3_qc_sacricie_count_1_more");
	if (E(counter)->count == 1.0f)
	{
		qc::MG_PrintAll(QSTR(63086, "$mg3_qc_sacricie_count_1_more"));
		// };
		return;
	}
	// else if(counter.count == 2) MG_PrintAll("$mg3_qc_sacricie_count_2_more");
	if (E(counter)->count == 2.0f)
	{
		qc::MG_PrintAll(QSTR(63087, "$mg3_qc_sacricie_count_2_more"));
		// };
		return;
	}
	// else if(counter.count == 3) MG_PrintAll("$mg3_qc_sacricie_count_3_more");
	if (E(counter)->count == 3.0f)
	{
		qc::MG_PrintAll(QSTR(63088, "$mg3_qc_sacricie_count_3_more"));
		// };
		return;
	}
	// else if(counter.count == 4) MG_PrintAll("$mg3_qc_sacricie_count_4_more");
	if (E(counter)->count == 4.0f)
	{
		qc::MG_PrintAll(QSTR(63089, "$mg3_qc_sacricie_count_4_more"));
		// };
		return;
	}
	// else if(counter.count == 5) MG_PrintAll("$mg3_qc_sacricie_count_5_more");
	if (E(counter)->count == 5.0f)
	{
		qc::MG_PrintAll(QSTR(63090, "$mg3_qc_sacricie_count_5_more"));
		// };
		return;
	}
	// else if(counter.count == 6) MG_PrintAll("$mg3_qc_sacricie_count_6_more");
	if (E(counter)->count == 6.0f)
	{
		qc::MG_PrintAll(QSTR(63091, "$mg3_qc_sacricie_count_6_more"));
		// };
		return;
	}
	// else if(counter.count == 7) MG_PrintAll("$mg3_qc_sacricie_count_7_more");
	if (E(counter)->count == 7.0f)
	{
		qc::MG_PrintAll(QSTR(63092, "$mg3_qc_sacricie_count_7_more"));
		// };
		return;
	}
	// else if(counter.count == 8) MG_PrintAll("$mg3_qc_sacricie_count_8_more");
	if (E(counter)->count == 8.0f)
	{
		qc::MG_PrintAll(QSTR(63093, "$mg3_qc_sacricie_count_8_more"));
		// };
		return;
	}
	// else MG_PrintAll("$mg3_qc_sacricie_count_more");
	qc::MG_PrintAll(QSTR(63094, "$mg3_qc_sacricie_count_more"));
	// };
}

// vr_mg3_sacrifice.qc:129
void sacrifice_counter_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sacrifice_counter_use, 7);
	const Ent self = game::self ();
	float t0;
	int t1;
	// self.count = self.count - 1;
	t1 = QCPP_ADDRESS(G->self, fld::count, 405236);
	QCPP_STOREP(t1, QI(self->count - 1.0f));
	// if(self.count < 0)
	if (self->count < 0.0f)
	{
		// return;
		return;
	}
	// if(self.count != 0)
	if (self->count != 0.0f)
	{
		// if(activator.classname == "player" && (self.spawnflags & SPAWNFLAG_NOMESSAGE) == 0)
		t0 = QCPP_SEQ(E(G->activator)->classname, QSTR(53483, "player"));
		if (QI(t0))
		{
			t1 = QI((float)((int)self->spawnflags & (int)G->TRUE_) == 0.0f);
		}
		if (t0 && QF(t1))
		{
			// get_sacrifice_count(self);
			qc::get_sacrifice_count(G->self.ofs ());
		}
		// return;
		return;
	}
	// if(activator.classname == "player" && (self.spawnflags & SPAWNFLAG_NOMESSAGE) == 0)
	t0 = QCPP_SEQ(E(G->activator)->classname, QSTR(53483, "player"));
	if (QI(t0))
	{
		t1 = QI((float)((int)self->spawnflags & (int)G->TRUE_) == 0.0f);
	}
	if (t0 && QF(t1))
	{
		// MG_PrintAll("$mg3_qc_sacricie_count_complete");
		qc::MG_PrintAll(QSTR(63095, "$mg3_qc_sacricie_count_complete"));
	}
	// self.enemy = activator;
	self.set (&qfields::enemy, G->activator);
	// multi_trigger();
	qc::multi_trigger();
	// };
}

/*QUAKED trigger_sacrifice_counter (.5 .5 .5) (-8 -8 -8) (8 8 8) NOMESSAGE
Dawn of the Machine's sacrifice counter: after it is used 'count' times (default 2) it fires its targets once. Unless NOMESSAGE (1), every player is told how many sacrifices are left, and when they are done.
*/
// vr_mg3_sacrifice.qc:151
void trigger_sacrifice_counter ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_sacrifice_counter, 2);
	const Ent self = game::self ();
	// if(!self.count)
	if (!QI(self->count))
	{
		// self.count = 2;
		self.set (&qfields::count, 2.0f);
	}
	// if(!self.wait)
	if (!QI(self->wait))
	{
		// self.wait = self.count;
		self.set (&qfields::wait, self->count);
	}
	// self.use = sacrifice_counter_use;
	self.set (&qfields::use, G->sacrifice_counter_use);
	// };
}

// vr_mg3_sacrifice.qc:160
void check_sacrifices_think ()
{
	const FnFrame frame (fnum::check_sacrifices_think, 3);
	const Ent self = game::self ();
	// self.wait = 0; // (touchable again)
	self.set (&qfields::wait, 0.0f);
	// };
}

// vr_mg3_sacrifice.qc:165
void check_sacrifices_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::check_sacrifices_touch, 3);
	const Ent self = game::self ();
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
		return;
	}
	// if(self.wait == 0)
	if (self->wait == 0.0f)
	{
		// self.wait = 1; // (not again until 0.2 s after the last touch)
		self.set (&qfields::wait, 1.0f);
		// entity f = find(world, targetname, self.target);
		f = QBUILTINI(qb::find, G->world, fld::targetname, self->target.bits ());
		// if(f)
		if (f)
		{
			// get_sacrifice_count(f);
			qc::get_sacrifice_count(f);
		}
		// self.think = check_sacrifices_think;
	}
	self.set (&qfields::think, G->check_sacrifices_think);
	// self.nextthink = time + 0.2;
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	// };
}

/*QUAKED trigger_check_sacrifices (.5 .5 .5) ?
Dawn of the Machine: touched by a player, tells everyone how many sacrifices its 'target' (a trigger_sacrifice_counter) still needs.
*/
// vr_mg3_sacrifice.qc:183
void trigger_check_sacrifices ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_check_sacrifices, 1);
	const Ent self = game::self ();
	// InitTrigger();
	qc::InitTrigger();
	// self.touch = check_sacrifices_touch;
	self.set (&qfields::touch, G->check_sacrifices_touch);
	// self.wait = 0;
	self.set (&qfields::wait, 0.0f);
	// };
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
