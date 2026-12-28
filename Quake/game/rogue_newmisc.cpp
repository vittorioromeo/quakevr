// rogue_newmisc.cpp -- the game code of QuakeC's rogue_newmisc.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/rogue.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_mg.h"
#include "gview/rogue_newmisc.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int targetname = 91;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int light_lantern = 7932;
constexpr int light_candle = 7933;
constexpr int rubble_touch = 7934;
constexpr int rubble_throw = 7935;
constexpr int rogue_rubble_use = 7936;
constexpr int rubble_generator = 7937;
constexpr int trigEx_die = 7938;
constexpr int trigger_explosion = 7939;
constexpr int SUB_Null = 879;
constexpr int SUB_Remove = 881;
constexpr int MG_trigger_explosion_use = 1818;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_candle_mdl {58131}; // "progs/candle.mdl"
constexpr game::StrImm progs_lantern_mdl {58132}; // "progs/lantern.mdl"
constexpr game::StrImm progs_rubble_mdl {62442}; // "progs/rubble.mdl"
constexpr game::StrImm progs_vr_rock4_mdl {55056}; // "progs/vr_rock4.mdl"
constexpr game::StrImm rogue {62305}; // "Rogue"
constexpr game::StrImm rubble {62283}; // "rubble"
constexpr game::StrImm rubble_generator_has_no_target {62443}; // "rubble_generator has no target!"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

/*QUAKED light_lantern (0 .5 0) (-10 -10 -20) (10 10 20)
Light-emitting lantern.
Default light value is 200
Default style is 0
*/
// rogue_newmisc.qc:10
void light_lantern (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::light_lantern);
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::progs_lantern_mdl, qstr::empty, qstr::empty, qstr::empty),
	                                   qstr::rogue)))
	{
		return;
	}
	bi::precache_model (qstr::progs_lantern_mdl);
	bi::setmodel (self, qstr::progs_lantern_mdl);
	if (G->vr_spawn_live != 0.0f)
	{
		// QVR: made by the toolgun: a prop, its flame behind glass (vr_walltorch.qc)
		qc::VR_FlameProp_Setup (self, 0.0f, 0.0f);
		return;
	}
	bi::makestatic (self);
}

/*QUAKED light_candle (0 .5 0) (-4 -4 -10) (4 4 10)
Candle
Default light value is 200
Default style is 0
*/
// rogue_newmisc.qc:29
void light_candle (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::light_candle);
	if (!QI (qc::VR_Pack_RequireSpawn (self,
	                                   qc::VR_Has4 (qstr::progs_candle_mdl, qstr::empty, qstr::empty, qstr::empty),
	                                   qstr::rogue)))
	{
		return;
	}
	bi::precache_model (qstr::progs_candle_mdl);
	bi::setmodel (self, qstr::progs_candle_mdl);
	if (G->vr_spawn_live != 0.0f)
	{
		// QVR: made by the toolgun: a prop (vr_walltorch.qc)
		qc::VR_FlameProp_Setup (self, 3.0f, 0.0f);
		return;
	}
	// QVR: its flame turns nails into lava nails (vr_burning.qc VR_Burn_NailCheck)
	qc::VR_FireSpot (self, 3.0f);
	bi::makestatic (self);
}

// rogue_newmisc.qc:48
void rubble_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rubble_touch);
	if (QCPP_SEQ (E (G->other)->classname, qstr::player) || (float)((int)E (G->other)->flags & (int)qk::FL_MONSTER))
	{
		if (qbi::vlen (E (G->self)->velocity) > 0.0f)
		{
			qc::T_Damage (G->other, G->self, G->self, 10.0f);
		}
	}
}

// rogue_newmisc.qc:59
void rubble_throw (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rubble_throw);
	int rubble = bi::find (G->world, fld::targetname, self->target).ofs ();
	glm::vec3 throw_ = qbi::normalize (E (rubble)->origin - self->origin);
	throw_.x = (throw_.x + (qbi::random () * 0.200000003f)) - 0.100000001f;
	throw_.y = (throw_.y + (qbi::random () * 0.200000003f)) - 0.100000001f;
	throw_.z = (throw_.z + (qbi::random () * 0.200000003f)) - 0.100000001f;
	rubble = bi::spawn ().ofs ();
	Ent (rubble).set (&qfields::owner, self);
	Ent (rubble).set (&qfields::classname, qstr::rubble);
	Ent (rubble).set (&qfields::movetype, qk::MOVETYPE_BOUNCE);
	Ent (rubble).set (&qfields::solid, qk::SOLID_BBOX);
	Ent (rubble).set (&qfields::velocity, throw_ * 300.0f);
	bi::setmodel (Ent (rubble), Str (QI (qc::VR_ModelOr (qstr::progs_rubble_mdl, qstr::progs_vr_rock4_mdl).bits ())));
	bi::setsize (Ent (rubble), glm::vec3 (-16.0f, -16.0f, -16.0f), glm::vec3 (16.0f, 16.0f, 16.0f));
	bi::setorigin (Ent (rubble), self->origin);
	Ent (rubble).set (&qfields::touch, game::Fn (fnum::rubble_touch));
	Ent (rubble).set (&qfields::think, game::Fn (fnum::SUB_Remove));
	Ent (rubble).set (&qfields::nextthink, G->time + 30.0f);
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		Ent (rubble).set (&qfields::skin, 1.0f);
	}
	else
	{
		Ent (rubble).set (&qfields::skin, 0.0f);
	}
	self.set (&qfields::think, game::Fn (fnum::rubble_throw));
	self.set (&qfields::nextthink, G->time + self->delay);
}

// rogue_newmisc.qc:93
void rogue_rubble_use (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rogue_rubble_use);
	if (self->wait == 0.0f)
	{
		self.set (&qfields::think, game::Fn (fnum::rubble_throw));
		self.set (&qfields::nextthink, G->time + self->delay);
		self.set (&qfields::wait, 1.0f);
		return;
	}
	self.set (&qfields::nextthink, G->time - 1.0f);
	self.set (&qfields::wait, 0.0f);
}

/*QUAKED rubble_generator (1 1 0) (-8 -8 -8) (8 8 8) LavaRock Active
Rubble Generator - cave colored rock chunks flung at the target. Triggering the generator will turn it off and on.

LavaRock - a lava rock texture, based on rich's pumice
Active - start the generator immediately.

delay - time between rubble pieces (Default 5 sec)
*/
// rogue_newmisc.qc:116
void rubble_generator (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::rubble_generator);
	bi::precache_model (Str (QI (qc::VR_ModelOr (qstr::progs_rubble_mdl, qstr::progs_vr_rock4_mdl).bits ())));
	if (QCPP_SNOT (self->target))
	{
		bi::objerror (qstr::rubble_generator_has_no_target);
	}
	if (!QI (self->delay))
	{
		self.set (&qfields::delay, 5.0f);
	}
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::use, game::Fn (fnum::rogue_rubble_use));
	if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		qc::rogue_rubble_use (self);
	}
}

// rogue_newmisc.qc:135
void trigEx_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigEx_die);
	const Ent self = game::self ();
	qc::SUB_UseTargets ();
	self.set (&qfields::touch, game::Fn (fnum::SUB_Null));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	self.set (&qfields::think, game::Fn (fnum::SUB_Remove));
}

/*QUAKED trigger_explosion (.5 .5 .5) ?
Variable sized repeatable trigger.  Must be targeted at one or more entities. Only set off when killed, and is only damaged by T_RadiusDamage.

health: amount of damage needed to set off trigger.
*/
// rogue_newmisc.qc:149
void trigger_explosion (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_explosion);
	if (qc::MG_WorldCampaign () != 0.0f)
	{
		if (qc::VR_SF_SpawnInhibited (self) != 0.0f)
		{
			return;
		}
		self.set (&qfields::use, game::Fn (fnum::MG_trigger_explosion_use));
		return;
	}
	qc::InitTrigger (self);
	if (!QI (self->health))
	{
		self.set (&qfields::health, 20.0f);
	}
	self.set (&qfields::max_health, self->health);
	self.set (&qfields::th_die, game::Fn (fnum::trigEx_die));
	self.set (&qfields::takedamage, qk::DAMAGE_YES);
	self.set (&qfields::solid, qk::SOLID_BBOX);
	// make sure it links into the world
	bi::setorigin (self, self->origin);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
