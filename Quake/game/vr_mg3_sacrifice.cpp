// vr_mg3_sacrifice.cpp -- the game code of QuakeC's vr_mg3_sacrifice.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm dawn_of_the_machine {56928}; // "Dawn of the Machine"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm mg3_qc_sacricie_count_1_more {63086}; // "$mg3_qc_sacricie_count_1_more"
constexpr game::StrImm mg3_qc_sacricie_count_2_more {63087}; // "$mg3_qc_sacricie_count_2_more"
constexpr game::StrImm mg3_qc_sacricie_count_3_more {63088}; // "$mg3_qc_sacricie_count_3_more"
constexpr game::StrImm mg3_qc_sacricie_count_4_more {63089}; // "$mg3_qc_sacricie_count_4_more"
constexpr game::StrImm mg3_qc_sacricie_count_5_more {63090}; // "$mg3_qc_sacricie_count_5_more"
constexpr game::StrImm mg3_qc_sacricie_count_6_more {63091}; // "$mg3_qc_sacricie_count_6_more"
constexpr game::StrImm mg3_qc_sacricie_count_7_more {63092}; // "$mg3_qc_sacricie_count_7_more"
constexpr game::StrImm mg3_qc_sacricie_count_8_more {63093}; // "$mg3_qc_sacricie_count_8_more"
constexpr game::StrImm mg3_qc_sacricie_count_complete {63095}; // "$mg3_qc_sacricie_count_complete"
constexpr game::StrImm mg3_qc_sacricie_count_more {63094}; // "$mg3_qc_sacricie_count_more"
constexpr game::StrImm owned_mg3_progs_player_hanging_animated {56462}; // "owned/mg3/progs/player_hanging_animated.mdl"
constexpr game::StrImm owned_mg3_progs_player_hanging_mdl {63073}; // "owned/mg3/progs/player_hanging.mdl"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm player_gib_wav {56829}; // "player/gib.wav"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_mg3_sacrifice.qc:27
float MG3_Sacrifice_Available ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Sacrifice_Available);
	float t0;
	// return fileexists("owned/mg3/progs/player_hanging.mdl") && fileexists("owned/mg3/progs/player_hanging_animated.mdl");
	t0 = bi::fileexists (qstr::owned_mg3_progs_player_hanging_mdl);
	if (t0 != 0.0f)
	{
		bi::fileexists (qstr::owned_mg3_progs_player_hanging_animated);
	}
	return t0 && F (OFS_RETURN);
}

// vr_mg3_sacrifice.qc:34
void MG3_Sacrifice_Gib (float xTargets)
{
	QCPP_VM ();
	const FnFrame frame (fnum::MG3_Sacrifice_Gib);
	const Ent self = game::self ();
	int t0;
	// if(self.model == "")
	if (QCPP_SEQ (self->model, qstr::empty))
	{
		// return; // (gibbed already: used and killed in one frame)
		return;
	}
	// self.origin = self.origin + '0 0 -32';
	self.set (&qfields::origin, self->origin + glm::vec3 (0.0f, 0.0f, -32.0f));
	// ThrowGib("progs/gib1.mdl", -10);
	qc::ThrowGib (self, qstr::progs_gib1_mdl, -10.0f);
	// ThrowGib("progs/gib2.mdl", -10);
	qc::ThrowGib (self, qstr::progs_gib2_mdl, -10.0f);
	// ThrowGib("progs/gib3.mdl", -10);
	qc::ThrowGib (self, qstr::progs_gib3_mdl, -10.0f);
	// if(random() < 0.5)
	t0 = QI (qbi::random () < 0.5f);
	if (t0)
	{
		// sound(self, CHAN_VOICE, "player/gib.wav", 1, ATTN_NONE);
		qc::sound (G->self, qk::CHAN_VOICE, qstr::player_gib_wav, 1.0f, qk::ATTN_NONE);
		// else
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NONE);
	}
	else
	{
		qc::sound (G->self, qk::CHAN_VOICE, qstr::player_udeath_wav, 1.0f, qk::ATTN_NONE);
		// mg3_sacrifices = mg3_sacrifices + 1;
	}
	G->mg3_sacrifices = G->mg3_sacrifices + 1.0f;
	// if(xTargets)
	if (xTargets != 0.0f)
	{
		// SUB_UseTargets();
		qc::SUB_UseTargets ();
	}
	// remove(self);
	bi::remove (G->self);
	// };
}

// vr_mg3_sacrifice.qc:50
void sacrifice_gib ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sacrifice_gib);
	// void() sacrifice_gib = { MG3_Sacrifice_Gib(TRUE); };
	qc::MG3_Sacrifice_Gib (1.0f);
}

// vr_mg3_sacrifice.qc:51
void sacrifice_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sacrifice_die);
	// void() sacrifice_die = { MG3_Sacrifice_Gib(FALSE); };
	qc::MG3_Sacrifice_Gib (0.0f);
}

// vr_mg3_sacrifice.qc:55
void sacrifice_animate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sacrifice_animate);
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
void sacrifice_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sacrifice_think);
	glm::vec3 v0, v1;
	// self.count = self.count + 0.1;
	self.set (&qfields::count, self->count + 0.100000001f);
	// setorigin(self, self.dest + cos(self.count * 90 * 0.0174533) * '0 0 16');
	v0 = self->dest;
	v1 = qbi::cos ((self->count * 90.0f) * 0.0174532998f) * glm::vec3 (0.0f, 0.0f, 16.0f);
	bi::setorigin (self, v0 + v1);
	// self.angles = self.angles + '0 36 0' * 0.1;
	self.set (&qfields::angles, self->angles + glm::vec3 (0.0f, 3.60000014f, 0.0f));
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// };
}

/*QUAKED misc_sacrifice (1 0 0) (-16 -16 -56) (16 16 0) CANNOT_BE_KILLED STILL_BOBBING
Dawn of the Machine's hanging sacrifice (needs the owned Dawn of the Machine data, else nothing spawns): gibbed when used or killed (100 health), firing its targets. CANNOT_BE_KILLED (1): only using it gibs it. STILL_BOBBING (2): a still body that bobs and turns, else one swaying.
*/
// vr_mg3_sacrifice.qc:76
void misc_sacrifice (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::misc_sacrifice);
	float t0;
	// if(MG3_RuneRemoved()) return;
	t0 = qc::MG3_RuneRemoved (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(!VR_Pack_RequireSpawn(MG3_Sacrifice_Available(), "Dawn of the Machine")) return;
	t0 = qc::VR_Pack_RequireSpawn (self, qc::MG3_Sacrifice_Available (), qstr::dawn_of_the_machine);
	if (!QI (t0))
	{
		return;
	}
	// precache_sound("player/gib.wav");
	bi::precache_sound (qstr::player_gib_wav);
	// precache_sound("player/udeath.wav");
	bi::precache_sound (qstr::player_udeath_wav);
	// precache_model("owned/mg3/progs/player_hanging.mdl");
	bi::precache_model (qstr::owned_mg3_progs_player_hanging_mdl);
	// precache_model("owned/mg3/progs/player_hanging_animated.mdl");
	bi::precache_model (qstr::owned_mg3_progs_player_hanging_animated);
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
		self.set (&qfields::takedamage, qk::DAMAGE_AIM);
		// self.movetype = MOVETYPE_STEP;
	}
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	// if(self.spawnflags & 2) // bouncing
	if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		// setmodel(self, "owned/mg3/progs/player_hanging.mdl");
		bi::setmodel (self, qstr::owned_mg3_progs_player_hanging_mdl);
		// self.count = 0;
		self.set (&qfields::count, 0.0f);
		// self.think = sacrifice_think;
		self.set (&qfields::think, G->sacrifice_think);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// self.avelocity = '0 36 0';
		self.set (&qfields::avelocity, glm::vec3 (0.0f, 36.0f, 0.0f));
		// self.dest = self.origin;
		self.set (&qfields::dest, self->origin);
		// else
		// setmodel(self, "owned/mg3/progs/player_hanging_animated.mdl");
	}
	else
	{
		bi::setmodel (self, qstr::owned_mg3_progs_player_hanging_animated);
		// self.count = 5 + floor(random() * 65 + 0.5);
		t0 = qbi::random () * 65.0f;
		t0 = 5.0f + qbi::floor (t0 + 0.5f);
		self.set (&qfields::count, t0);
		// self.frame = self.count;
		self.set (&qfields::frame, self->count);
		// self.think = sacrifice_animate;
		self.set (&qfields::think, G->sacrifice_animate);
		// self.nextthink = time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// setsize(self, VEC_HULL_MIN - '0 0 32', VEC_HULL_MAX - '0 0 32');
	}
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -56.0f), glm::vec3 (16.0f, 16.0f, 0.0f));
	// };
}

// vr_mg3_sacrifice.qc:114
void get_sacrifice_count (Ent counter)
{
	QCPP_VM ();
	const FnFrame frame (fnum::get_sacrifice_count);
	// if(counter.count <= 0)
	if (E (counter)->count <= 0.0f)
	{
		// return;
		return;
	}
	// if(counter.count == 1) MG_PrintAll("$mg3_qc_sacricie_count_1_more");
	if (E (counter)->count == 1.0f)
	{
		qc::MG_PrintAll (qstr::mg3_qc_sacricie_count_1_more);
		// };
		return;
	}
	// else if(counter.count == 2) MG_PrintAll("$mg3_qc_sacricie_count_2_more");
	if (E (counter)->count == 2.0f)
	{
		qc::MG_PrintAll (qstr::mg3_qc_sacricie_count_2_more);
		// };
		return;
	}
	// else if(counter.count == 3) MG_PrintAll("$mg3_qc_sacricie_count_3_more");
	if (E (counter)->count == 3.0f)
	{
		qc::MG_PrintAll (qstr::mg3_qc_sacricie_count_3_more);
		// };
		return;
	}
	// else if(counter.count == 4) MG_PrintAll("$mg3_qc_sacricie_count_4_more");
	if (E (counter)->count == 4.0f)
	{
		qc::MG_PrintAll (qstr::mg3_qc_sacricie_count_4_more);
		// };
		return;
	}
	// else if(counter.count == 5) MG_PrintAll("$mg3_qc_sacricie_count_5_more");
	if (E (counter)->count == 5.0f)
	{
		qc::MG_PrintAll (qstr::mg3_qc_sacricie_count_5_more);
		// };
		return;
	}
	// else if(counter.count == 6) MG_PrintAll("$mg3_qc_sacricie_count_6_more");
	if (E (counter)->count == 6.0f)
	{
		qc::MG_PrintAll (qstr::mg3_qc_sacricie_count_6_more);
		// };
		return;
	}
	// else if(counter.count == 7) MG_PrintAll("$mg3_qc_sacricie_count_7_more");
	if (E (counter)->count == 7.0f)
	{
		qc::MG_PrintAll (qstr::mg3_qc_sacricie_count_7_more);
		// };
		return;
	}
	// else if(counter.count == 8) MG_PrintAll("$mg3_qc_sacricie_count_8_more");
	if (E (counter)->count == 8.0f)
	{
		qc::MG_PrintAll (qstr::mg3_qc_sacricie_count_8_more);
		// };
		return;
	}
	// else MG_PrintAll("$mg3_qc_sacricie_count_more");
	qc::MG_PrintAll (qstr::mg3_qc_sacricie_count_more);
	// };
}

// vr_mg3_sacrifice.qc:129
void sacrifice_counter_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sacrifice_counter_use);
	const Ent self = game::self ();
	float t0;
	int t1;
	// self.count = self.count - 1;
	t1 = QCPP_ADDRESS (G->self, fld::count, 405236);
	QCPP_STOREP (t1, QI (self->count - 1.0f));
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
		t0 = QCPP_SEQ (E (G->activator)->classname, qstr::player);
		if (QI (t0))
		{
			t1 = QI ((float)((int)self->spawnflags & (int)qk::SPAWNFLAG_NOMESSAGE) == 0.0f);
		}
		if (t0 && QF (t1))
		{
			// get_sacrifice_count(self);
			qc::get_sacrifice_count (G->self);
		}
		// return;
		return;
	}
	// if(activator.classname == "player" && (self.spawnflags & SPAWNFLAG_NOMESSAGE) == 0)
	t0 = QCPP_SEQ (E (G->activator)->classname, qstr::player);
	if (QI (t0))
	{
		t1 = QI ((float)((int)self->spawnflags & (int)qk::SPAWNFLAG_NOMESSAGE) == 0.0f);
	}
	if (t0 && QF (t1))
	{
		// MG_PrintAll("$mg3_qc_sacricie_count_complete");
		qc::MG_PrintAll (qstr::mg3_qc_sacricie_count_complete);
	}
	// self.enemy = activator;
	self.set (&qfields::enemy, G->activator);
	// multi_trigger();
	qc::multi_trigger ();
	// };
}

/*QUAKED trigger_sacrifice_counter (.5 .5 .5) (-8 -8 -8) (8 8 8) NOMESSAGE
Dawn of the Machine's sacrifice counter: after it is used 'count' times (default 2) it fires its targets once. Unless NOMESSAGE (1), every player is told how many sacrifices are left, and when they are done.
*/
// vr_mg3_sacrifice.qc:151
void trigger_sacrifice_counter (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_sacrifice_counter);
	// if(!self.count)
	if (!QI (self->count))
	{
		// self.count = 2;
		self.set (&qfields::count, 2.0f);
	}
	// if(!self.wait)
	if (!QI (self->wait))
	{
		// self.wait = self.count;
		self.set (&qfields::wait, self->count);
	}
	// self.use = sacrifice_counter_use;
	self.set (&qfields::use, G->sacrifice_counter_use);
	// };
}

// vr_mg3_sacrifice.qc:160
void check_sacrifices_think (Ent self)
{
	const FnFrame frame (fnum::check_sacrifices_think);
	// self.wait = 0; // (touchable again)
	self.set (&qfields::wait, 0.0f);
	// };
}

// vr_mg3_sacrifice.qc:165
void check_sacrifices_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::check_sacrifices_touch);
	float t1 = F (86367); // (read before written on a path: the VM's slot)
	int f, t0;
	// if(other.classname != "player" || other.health <= 0)
	t0 = QI (QCPP_SNE (E (G->other)->classname, qstr::player));
	if (!t0)
	{
		t1 = E (G->other)->health <= 0.0f;
	}
	if (QF (t0) || t1)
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
		f = bi::find (G->world, fld::targetname, self->target).ofs ();
		// if(f)
		if (f)
		{
			// get_sacrifice_count(f);
			qc::get_sacrifice_count (Ent (f));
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
void trigger_check_sacrifices (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_check_sacrifices);
	// InitTrigger();
	qc::InitTrigger (self);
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
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::MG3_Sacrifice_Available ();
}
void MG3_Sacrifice_Gib ()
{
	float* const qg = qcvm->globals;
	qc::MG3_Sacrifice_Gib (F (OFS_PARM0));
	QCPP_DONEG ();
}
void sacrifice_gib ()
{
	float* const qg = qcvm->globals;
	qc::sacrifice_gib ();
	QCPP_DONEG ();
}
void sacrifice_die ()
{
	float* const qg = qcvm->globals;
	qc::sacrifice_die ();
	QCPP_DONEG ();
}
void sacrifice_animate ()
{
	float* const qg = qcvm->globals;
	qc::sacrifice_animate (game::self ());
	QCPP_DONEG ();
}
void sacrifice_think ()
{
	float* const qg = qcvm->globals;
	qc::sacrifice_think (game::self ());
	QCPP_DONEG ();
}
void misc_sacrifice ()
{
	float* const qg = qcvm->globals;
	qc::misc_sacrifice (game::self ());
	QCPP_DONEG ();
}
void get_sacrifice_count ()
{
	float* const qg = qcvm->globals;
	qc::get_sacrifice_count (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void sacrifice_counter_use ()
{
	float* const qg = qcvm->globals;
	qc::sacrifice_counter_use ();
	QCPP_DONEG ();
}
void trigger_sacrifice_counter ()
{
	float* const qg = qcvm->globals;
	qc::trigger_sacrifice_counter (game::self ());
	QCPP_DONEG ();
}
void check_sacrifices_think ()
{
	float* const qg = qcvm->globals;
	qc::check_sacrifices_think (game::self ());
	QCPP_DONEG ();
}
void check_sacrifices_touch ()
{
	float* const qg = qcvm->globals;
	qc::check_sacrifices_touch (game::self ());
	QCPP_DONEG ();
}
void trigger_check_sacrifices ()
{
	float* const qg = qcvm->globals;
	qc::trigger_check_sacrifices (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
