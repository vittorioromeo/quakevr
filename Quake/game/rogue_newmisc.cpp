// rogue_newmisc.cpp -- the game code of QuakeC's rogue_newmisc.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
namespace g
{
} // namespace g
namespace fld
{
constexpr int targetname = 91;
} // namespace fld
namespace qb
{
constexpr int precache_model = 19;
constexpr int setmodel = 4;
constexpr int makestatic = 47;
constexpr int find = 17;
constexpr int spawn = 13;
constexpr int setsize = 5;
constexpr int setorigin = 3;
constexpr int objerror = 10;
} // namespace qb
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
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

/*QUAKED light_lantern (0 .5 0) (-10 -10 -20) (10 10 20)
Light-emitting lantern.
Default light value is 200
Default style is 0
*/
// rogue_newmisc.qc:10
void light_lantern ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::light_lantern, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/lantern.mdl", "", "", ""), "Rogue")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(58132, "progs/lantern.mdl"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, "")), QSTR(62305, "Rogue"));
	if (!QI(t0))
	{
		return;
	}
	// precache_model("progs/lantern.mdl");
	QBUILTIN(qb::precache_model, QSTR(58132, "progs/lantern.mdl"));
	// setmodel(self, "progs/lantern.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(58132, "progs/lantern.mdl"));
	// if(vr_spawn_live)
	if (G->vr_spawn_live != 0.0f)
	{
		// VR_FlameProp_Setup(0, FALSE); // QVR: made by the toolgun: a prop, its flame behind glass (vr_walltorch.qc)
		qc::VR_FlameProp_Setup(0.0f, G->cVR_OffHand);
		// return;
		return;
	}
	// makestatic (self);
	QBUILTIN(qb::makestatic, G->self);
	// };
}

/*QUAKED light_candle (0 .5 0) (-4 -4 -10) (4 4 10)
Candle
Default light value is 200
Default style is 0
*/
// rogue_newmisc.qc:29
void light_candle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::light_candle, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/candle.mdl", "", "", ""), "Rogue")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(58131, "progs/candle.mdl"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, "")), QSTR(62305, "Rogue"));
	if (!QI(t0))
	{
		return;
	}
	// precache_model("progs/candle.mdl");
	QBUILTIN(qb::precache_model, QSTR(58131, "progs/candle.mdl"));
	// setmodel(self, "progs/candle.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(58131, "progs/candle.mdl"));
	// if(vr_spawn_live)
	if (G->vr_spawn_live != 0.0f)
	{
		// VR_FlameProp_Setup(3, FALSE); // QVR: made by the toolgun: a prop (vr_walltorch.qc)
		qc::VR_FlameProp_Setup(3.0f, G->cVR_OffHand);
		// return;
		return;
	}
	// VR_FireSpot(3); // QVR: its flame turns nails into lava nails (vr_burning.qc VR_Burn_NailCheck)
	qc::VR_FireSpot(3.0f);
	// makestatic (self);
	QBUILTIN(qb::makestatic, G->self);
	// };
}

// rogue_newmisc.qc:48
void rubble_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rubble_touch, 3);
	float t1 = F(86367); // (read before written on a path: the VM's slot)
	int t0;
	// if(other.classname == "player" || other.flags & FL_MONSTER)
	t0 = QI(QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player")));
	if (!t0)
	{
		t1 = (float)((int)E(G->other)->flags & (int)G->FL_MONSTER_);
	}
	if (QF(t0) || t1)
	{
		// if(vlen(self.velocity) > 0)
		t0 = QI(qbi::vlen(E(G->self)->velocity) > 0.0f);
		if (t0)
		{
			// T_Damage(other, self, self, 10);
			qc::T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), 10.0f);
		}
		// };
	}
}

// rogue_newmisc.qc:59
void rubble_throw ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rubble_throw, 4);
	const Ent self = game::self ();
	float t3;
	int rubble;
	glm::vec3 throw_;
	// rubble = find(world, targetname, self.target);
	rubble = QBUILTINI(qb::find, G->world, fld::targetname, self->target.bits ());
	// throw = normalize(rubble.origin - self.origin);
	throw_ = qbi::normalize(E(rubble)->origin - self->origin);
	// throw_x = throw_x + (random() * 0.2) - 0.1;
	t3 = qbi::random() * 0.200000003f;
	throw_.x = (throw_.x + t3) - 0.100000001f;
	// throw_y = throw_y + (random() * 0.2) - 0.1;
	t3 = qbi::random() * 0.200000003f;
	throw_.y = (throw_.y + t3) - 0.100000001f;
	// throw_z = throw_z + (random() * 0.2) - 0.1;
	t3 = qbi::random() * 0.200000003f;
	throw_.z = (throw_.z + t3) - 0.100000001f;
	// rubble = spawn();
	rubble = QBUILTINI(qb::spawn);
	// rubble.owner = self;
	Ent (rubble).set (&qfields::owner, G->self);
	// rubble.classname = "rubble";
	Ent (rubble).set (&qfields::classname, game::Str (QSTR(62283, "rubble")));
	// rubble.movetype = MOVETYPE_BOUNCE;
	Ent (rubble).set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// rubble.solid = SOLID_BBOX;
	Ent (rubble).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// rubble.velocity = throw * 300;
	Ent (rubble).set (&qfields::velocity, throw_ * 300.0f);
	// setmodel(rubble, VR_ModelOr("progs/rubble.mdl", "progs/vr_rock4.mdl"));
	I(OFS_RETURN) = qc::VR_ModelOr(QSTR(62442, "progs/rubble.mdl"), QSTR(55056, "progs/vr_rock4.mdl"));
	QBUILTIN(qb::setmodel, rubble, F(OFS_RETURN));
	// setsize(rubble, '-16 -16 -16', '16 16 16');
	QBUILTIN(qb::setsize, rubble, glm::vec3(-16.0f, -16.0f, -16.0f), glm::vec3(16.0f, 16.0f, 16.0f));
	// setorigin(rubble, self.origin);
	QBUILTIN(qb::setorigin, rubble, self->origin);
	// rubble.touch = rubble_touch;
	Ent (rubble).set (&qfields::touch, G->rubble_touch);
	// rubble.think = SUB_Remove;
	Ent (rubble).set (&qfields::think, G->SUB_Remove);
	// rubble.nextthink = time + 30;
	Ent (rubble).set (&qfields::nextthink, G->time + 30.0f);
	// if(self.spawnflags & 1)
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// rubble.skin = 1;
		Ent (rubble).set (&qfields::skin, 1.0f);
		// else
		// rubble.skin = 0;
	}
	else
	{
		Ent (rubble).set (&qfields::skin, 0.0f);
		// self.think = rubble_throw;
	}
	self.set (&qfields::think, G->rubble_throw);
	// self.nextthink = time + self.delay;
	self.set (&qfields::nextthink, G->time + self->delay);
	// };
}

// rogue_newmisc.qc:93
void rogue_rubble_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rogue_rubble_use, 3);
	const Ent self = game::self ();
	// if(self.wait == 0)
	if (self->wait == 0.0f)
	{
		// self.think = rubble_throw;
		self.set (&qfields::think, G->rubble_throw);
		// self.nextthink = time + self.delay;
		self.set (&qfields::nextthink, G->time + self->delay);
		// self.wait = 1;
		self.set (&qfields::wait, 1.0f);
		// };
		return;
	}
	// self.nextthink = time - 1;
	self.set (&qfields::nextthink, G->time - 1.0f);
	// self.wait = 0;
	self.set (&qfields::wait, 0.0f);
	// };
}

/*QUAKED rubble_generator (1 1 0) (-8 -8 -8) (8 8 8) LavaRock Active
Rubble Generator - cave colored rock chunks flung at the target. Triggering the generator will turn it off and on.

LavaRock - a lava rock texture, based on rich's pumice
Active - start the generator immediately.

delay - time between rubble pieces (Default 5 sec)
*/
// rogue_newmisc.qc:116
void rubble_generator ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::rubble_generator, 3);
	const Ent self = game::self ();
	// precache_model(VR_ModelOr("progs/rubble.mdl", "progs/vr_rock4.mdl"));
	QBUILTIN(qb::precache_model, QF(qc::VR_ModelOr(QSTR(62442, "progs/rubble.mdl"), QSTR(55056, "progs/vr_rock4.mdl"))));
	// if(!self.target)
	if (QCPP_SNOT(self->target))
	{
		// objerror ("rubble_generator has no target!");
		QBUILTIN(qb::objerror, QSTR(62443, "rubble_generator has no target!"));
	}
	// if(!self.delay)
	if (!QI(self->delay))
	{
		// self.delay = 5;
		self.set (&qfields::delay, 5.0f);
	}
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.use = rogue_rubble_use;
	self.set (&qfields::use, G->rogue_rubble_use);
	// if(self.spawnflags & 2)
	if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		// rogue_rubble_use();
		qc::rogue_rubble_use();
	}
	// };
}

// rogue_newmisc.qc:135
void trigEx_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigEx_die, 1);
	const Ent self = game::self ();
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// self.touch = SUB_Null;
	self.set (&qfields::touch, G->SUB_Null);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// self.think = SUB_Remove;
	self.set (&qfields::think, G->SUB_Remove);
	// };
}

/*QUAKED trigger_explosion (.5 .5 .5) ?
Variable sized repeatable trigger.  Must be targeted at one or more entities. Only set off when killed, and is only damaged by T_RadiusDamage.

health: amount of damage needed to set off trigger.
*/
// rogue_newmisc.qc:149
void trigger_explosion ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_explosion, 1);
	const Ent self = game::self ();
	float t0;
	// if(MG_WorldCampaign()) {
	t0 = qc::MG_WorldCampaign() != 0.0f;
	if (QI(t0))
	{
		// if(VR_SF_SpawnInhibited()) return;
		t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
		if (QI(t0))
		{
			return;
		}
		// self.use = MG_trigger_explosion_use;
		self.set (&qfields::use, G->MG_trigger_explosion_use);
		// return;
		return;
	}
	// InitTrigger ();
	qc::InitTrigger();
	// if(!self.health)
	if (!QI(self->health))
	{
		// self.health = 20;
		self.set (&qfields::health, 20.0f);
	}
	// self.max_health = self.health;
	self.set (&qfields::max_health, self->health);
	// self.th_die = trigEx_die;
	self.set (&qfields::th_die, G->trigEx_die);
	// self.takedamage = DAMAGE_YES;
	self.set (&qfields::takedamage, G->TRUE_);
	// self.solid = SOLID_BBOX;
	self.set (&qfields::solid, G->VR_ATT_DAGGER_);
	// setorigin(self, self.origin);    // make sure it links into the world
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void light_lantern ()
{
	float *const qg = qcvm->globals;
	qc::light_lantern ();
	QCPP_DONEG();
}
void light_candle ()
{
	float *const qg = qcvm->globals;
	qc::light_candle ();
	QCPP_DONEG();
}
void rubble_touch ()
{
	float *const qg = qcvm->globals;
	qc::rubble_touch ();
	QCPP_DONEG();
}
void rubble_throw ()
{
	float *const qg = qcvm->globals;
	qc::rubble_throw ();
	QCPP_DONEG();
}
void rogue_rubble_use ()
{
	float *const qg = qcvm->globals;
	qc::rogue_rubble_use ();
	QCPP_DONEG();
}
void rubble_generator ()
{
	float *const qg = qcvm->globals;
	qc::rubble_generator ();
	QCPP_DONEG();
}
void trigEx_die ()
{
	float *const qg = qcvm->globals;
	qc::trigEx_die ();
	QCPP_DONEG();
}
void trigger_explosion ()
{
	float *const qg = qcvm->globals;
	qc::trigger_explosion ();
	QCPP_DONEG();
}
} // namespace qct
