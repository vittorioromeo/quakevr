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
namespace fld
{
constexpr int count = 527;
constexpr int targetname = 91;
} // namespace fld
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
	float t0 = bi::fileexists (qstr::owned_mg3_progs_player_hanging_mdl);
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
	if (QCPP_SEQ (self->model, qstr::empty))
	{
		// (gibbed already: used and killed in one frame)
		return;
	}
	self.set (&qfields::origin, self->origin + glm::vec3 (0.0f, 0.0f, -32.0f));
	qc::ThrowGib (self, qstr::progs_gib1_mdl, -10.0f);
	qc::ThrowGib (self, qstr::progs_gib2_mdl, -10.0f);
	qc::ThrowGib (self, qstr::progs_gib3_mdl, -10.0f);
	if (qbi::random () < 0.5f)
	{
		qc::sound (G->self, qk::CHAN_VOICE, qstr::player_gib_wav, 1.0f, qk::ATTN_NONE);
	}
	else
	{
		qc::sound (G->self, qk::CHAN_VOICE, qstr::player_udeath_wav, 1.0f, qk::ATTN_NONE);
	}
	G->mg3_sacrifices = G->mg3_sacrifices + 1.0f;
	if (xTargets != 0.0f)
	{
		qc::SUB_UseTargets ();
	}
	bi::remove (G->self);
}

// vr_mg3_sacrifice.qc:50
void sacrifice_gib ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sacrifice_gib);
	qc::MG3_Sacrifice_Gib (1.0f);
}

// vr_mg3_sacrifice.qc:51
void sacrifice_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sacrifice_die);
	qc::MG3_Sacrifice_Gib (0.0f);
}

// vr_mg3_sacrifice.qc:55
void sacrifice_animate (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sacrifice_animate);
	self.set (&qfields::count, self->count + 1.0f);
	if (self->count > 75.0f)
	{
		self.set (&qfields::count, 5.0f);
	}
	self.set (&qfields::frame, self->count);
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// vr_mg3_sacrifice.qc:65
void sacrifice_think (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::sacrifice_think);
	self.set (&qfields::count, self->count + 0.100000001f);
	glm::vec3 v0 = self->dest;
	glm::vec3 v1 = qbi::cos ((self->count * 90.0f) * 0.0174532998f) * glm::vec3 (0.0f, 0.0f, 16.0f);
	bi::setorigin (self, v0 + v1);
	self.set (&qfields::angles, self->angles + glm::vec3 (0.0f, 3.60000014f, 0.0f));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

/*QUAKED misc_sacrifice (1 0 0) (-16 -16 -56) (16 16 0) CANNOT_BE_KILLED STILL_BOBBING
Dawn of the Machine's hanging sacrifice (needs the owned Dawn of the Machine data, else nothing spawns): gibbed when used or killed (100 health), firing its targets. CANNOT_BE_KILLED (1): only using it gibs it. STILL_BOBBING (2): a still body that bobs and turns, else one swaying.
*/
// vr_mg3_sacrifice.qc:76
void misc_sacrifice (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::misc_sacrifice);
	if (qc::MG3_RuneRemoved (self) != 0.0f)
	{
		return;
	}
	if (!QI (qc::VR_Pack_RequireSpawn (self, qc::MG3_Sacrifice_Available (), qstr::dawn_of_the_machine)))
	{
		return;
	}
	bi::precache_sound (qstr::player_gib_wav);
	bi::precache_sound (qstr::player_udeath_wav);
	bi::precache_model (qstr::owned_mg3_progs_player_hanging_mdl);
	bi::precache_model (qstr::owned_mg3_progs_player_hanging_animated);
	self.set (&qfields::use, game::Fn (fnum::sacrifice_gib));
	self.set (&qfields::th_die, game::Fn (fnum::sacrifice_die));
	self.set (&qfields::health, 100.0f);
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	// cannot be killed
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		self.set (&qfields::takedamage, qk::DAMAGE_NO);
	}
	else
	{
		self.set (&qfields::takedamage, qk::DAMAGE_AIM);
	}
	self.set (&qfields::movetype, qk::MOVETYPE_STEP);
	// bouncing
	if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		bi::setmodel (self, qstr::owned_mg3_progs_player_hanging_mdl);
		self.set (&qfields::count, 0.0f);
		self.set (&qfields::think, game::Fn (fnum::sacrifice_think));
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		self.set (&qfields::avelocity, glm::vec3 (0.0f, 36.0f, 0.0f));
		self.set (&qfields::dest, self->origin);
	}
	else
	{
		bi::setmodel (self, qstr::owned_mg3_progs_player_hanging_animated);
		self.set (&qfields::count, 5.0f + qbi::floor ((qbi::random () * 65.0f) + 0.5f));
		self.set (&qfields::frame, self->count);
		self.set (&qfields::think, game::Fn (fnum::sacrifice_animate));
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// setsize(self, VEC_HULL_MIN - '0 0 32', VEC_HULL_MAX - '0 0 32');
	}
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -56.0f), glm::vec3 (16.0f, 16.0f, 0.0f));
}

// vr_mg3_sacrifice.qc:114
void get_sacrifice_count (Ent counter)
{
	QCPP_VM ();
	const FnFrame frame (fnum::get_sacrifice_count);
	if (E (counter)->count <= 0.0f)
	{
		return;
	}
	if (E (counter)->count == 1.0f)
	{
		qc::MG_PrintAll (qstr::mg3_qc_sacricie_count_1_more);
		return;
	}
	if (E (counter)->count == 2.0f)
	{
		qc::MG_PrintAll (qstr::mg3_qc_sacricie_count_2_more);
		return;
	}
	if (E (counter)->count == 3.0f)
	{
		qc::MG_PrintAll (qstr::mg3_qc_sacricie_count_3_more);
		return;
	}
	if (E (counter)->count == 4.0f)
	{
		qc::MG_PrintAll (qstr::mg3_qc_sacricie_count_4_more);
		return;
	}
	if (E (counter)->count == 5.0f)
	{
		qc::MG_PrintAll (qstr::mg3_qc_sacricie_count_5_more);
		return;
	}
	if (E (counter)->count == 6.0f)
	{
		qc::MG_PrintAll (qstr::mg3_qc_sacricie_count_6_more);
		return;
	}
	if (E (counter)->count == 7.0f)
	{
		qc::MG_PrintAll (qstr::mg3_qc_sacricie_count_7_more);
		return;
	}
	if (E (counter)->count == 8.0f)
	{
		qc::MG_PrintAll (qstr::mg3_qc_sacricie_count_8_more);
		return;
	}
	qc::MG_PrintAll (qstr::mg3_qc_sacricie_count_more);
}

// vr_mg3_sacrifice.qc:129
void sacrifice_counter_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::sacrifice_counter_use);
	const Ent self = game::self ();
	QSETF (G->self, fld::count, 405236, self->count - 1.0f);
	if (self->count < 0.0f)
	{
		return;
	}
	if (self->count != 0.0f)
	{
		if (QCPP_SEQ (E (G->activator)->classname, qstr::player) &&
		    ((float)((int)self->spawnflags & (int)qk::SPAWNFLAG_NOMESSAGE) == 0.0f))
		{
			qc::get_sacrifice_count (G->self);
		}
		return;
	}
	if (QCPP_SEQ (E (G->activator)->classname, qstr::player) &&
	    ((float)((int)self->spawnflags & (int)qk::SPAWNFLAG_NOMESSAGE) == 0.0f))
	{
		qc::MG_PrintAll (qstr::mg3_qc_sacricie_count_complete);
	}
	self.set (&qfields::enemy, G->activator);
	qc::multi_trigger ();
}

/*QUAKED trigger_sacrifice_counter (.5 .5 .5) (-8 -8 -8) (8 8 8) NOMESSAGE
Dawn of the Machine's sacrifice counter: after it is used 'count' times (default 2) it fires its targets once. Unless NOMESSAGE (1), every player is told how many sacrifices are left, and when they are done.
*/
// vr_mg3_sacrifice.qc:151
void trigger_sacrifice_counter (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_sacrifice_counter);
	if (!QI (self->count))
	{
		self.set (&qfields::count, 2.0f);
	}
	if (!QI (self->wait))
	{
		self.set (&qfields::wait, self->count);
	}
	self.set (&qfields::use, game::Fn (fnum::sacrifice_counter_use));
}

// vr_mg3_sacrifice.qc:160
void check_sacrifices_think (Ent self)
{
	const FnFrame frame (fnum::check_sacrifices_think);
	// (touchable again)
	self.set (&qfields::wait, 0.0f);
}

// vr_mg3_sacrifice.qc:165
void check_sacrifices_touch (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::check_sacrifices_touch);
	if (QCPP_SNE (E (G->other)->classname, qstr::player) || (E (G->other)->health <= 0.0f))
	{
		return;
	}
	if (self->wait == 0.0f)
	{
		// (not again until 0.2 s after the last touch)
		self.set (&qfields::wait, 1.0f);
		int f = bi::find (G->world, fld::targetname, self->target).ofs ();
		if (f)
		{
			qc::get_sacrifice_count (Ent (f));
		}
	}
	self.set (&qfields::think, game::Fn (fnum::check_sacrifices_think));
	self.set (&qfields::nextthink, G->time + 0.200000003f);
}

/*QUAKED trigger_check_sacrifices (.5 .5 .5) ?
Dawn of the Machine: touched by a player, tells everyone how many sacrifices its 'target' (a trigger_sacrifice_counter) still needs.
*/
// vr_mg3_sacrifice.qc:183
void trigger_check_sacrifices (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_check_sacrifices);
	qc::InitTrigger (self);
	self.set (&qfields::touch, game::Fn (fnum::check_sacrifices_touch));
	self.set (&qfields::wait, 0.0f);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
