// rogue_newmisc.cpp -- the game code of QuakeC's rogue_newmisc.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/rogue.h"
#include "decls/base.h"
#include "decls/combat.h"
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
constexpr int targetname = 91;
constexpr int owner = 95;
constexpr int classname = 28;
constexpr int movetype = 8;
constexpr int solid = 9;
constexpr int velocity = 16;
constexpr int touch = 42;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int skin = 31;
constexpr int wait = 511;
constexpr int delay = 512;
constexpr int use = 43;
constexpr int health = 48;
constexpr int max_health = 79;
constexpr int th_die = 468;
constexpr int takedamage = 59;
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
	QCPP_ENTERF(7932, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/lantern.mdl", "", "", ""), "Rogue")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(58132, "progs/lantern.mdl"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, "")), QSTR(62305, "Rogue"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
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
		QCPP_LEAVE(); return;
	}
	// makestatic (self);
	QBUILTIN(qb::makestatic, G->self);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED light_candle (0 .5 0) (-4 -4 -10) (4 4 10)
Candle
Default light value is 200
Default style is 0
*/
// rogue_newmisc.qc:29
void light_candle ()
{
	QCPP_ENTERF(7933, 5);
	float t0;
	// if(!VR_Pack_RequireSpawn(VR_Has4("progs/candle.mdl", "", "", ""), "Rogue")) { return; }
	t0 = qc::VR_Pack_RequireSpawn(qc::VR_Has4(QSTR(58131, "progs/candle.mdl"), QSTR(53425, ""), QSTR(53425, ""), QSTR(53425, "")), QSTR(62305, "Rogue"));
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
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
		QCPP_LEAVE(); return;
	}
	// VR_FireSpot(3); // QVR: its flame turns nails into lava nails (vr_burning.qc VR_Burn_NailCheck)
	qc::VR_FireSpot(3.0f);
	// makestatic (self);
	QBUILTIN(qb::makestatic, G->self);
	// };
	QCPP_LEAVE(); return;
}

// rogue_newmisc.qc:48
void rubble_touch ()
{
	QCPP_ENTERF(7934, 3);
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
			qc::T_Damage(G->other, G->self, G->self, 10.0f);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// rogue_newmisc.qc:59
void rubble_throw ()
{
	QCPP_ENTERF(7935, 4);
	float t3;
	int rubble;
	glm::vec3 throw_;
	// rubble = find(world, targetname, self.target);
	rubble = QBUILTINI(qb::find, G->world, fld::targetname, QF(E(G->self)->target));
	// throw = normalize(rubble.origin - self.origin);
	throw_ = qbi::normalize(E(rubble)->origin - E(G->self)->origin);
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
	QSETI(rubble, fld::owner, 387478, G->self);
	// rubble.classname = "rubble";
	QSETI(rubble, fld::classname, 387480, QSTR(62283, "rubble"));
	// rubble.movetype = MOVETYPE_BOUNCE;
	QSETF(rubble, fld::movetype, 387482, G->MOVETYPE_BOUNCE_);
	// rubble.solid = SOLID_BBOX;
	QSETF(rubble, fld::solid, 387484, G->VR_ATT_DAGGER_);
	// rubble.velocity = throw * 300;
	QSETV3(rubble, fld::velocity, 387487, throw_ * 300.0f);
	// setmodel(rubble, VR_ModelOr("progs/rubble.mdl", "progs/vr_rock4.mdl"));
	I(OFS_RETURN) = qc::VR_ModelOr(QSTR(62442, "progs/rubble.mdl"), QSTR(55056, "progs/vr_rock4.mdl"));
	QBUILTIN(qb::setmodel, rubble, F(OFS_RETURN));
	// setsize(rubble, '-16 -16 -16', '16 16 16');
	QBUILTIN(qb::setsize, rubble, glm::vec3(-16.0f, -16.0f, -16.0f), glm::vec3(16.0f, 16.0f, 16.0f));
	// setorigin(rubble, self.origin);
	QBUILTIN(qb::setorigin, rubble, E(G->self)->origin);
	// rubble.touch = rubble_touch;
	QSETI(rubble, fld::touch, 387502, G->rubble_touch);
	// rubble.think = SUB_Remove;
	QSETI(rubble, fld::think, 387504, G->SUB_Remove);
	// rubble.nextthink = time + 30;
	QSETF(rubble, fld::nextthink, 387507, G->time + 30.0f);
	// if(self.spawnflags & 1)
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// rubble.skin = 1;
		QSETF(rubble, fld::skin, 387513, 1.0f);
		// else
		// rubble.skin = 0;
	}
	else
	{
		QSETF(rubble, fld::skin, 387516, 0.0f);
		// self.think = rubble_throw;
	}
	QSETI(G->self, fld::think, 387518, G->rubble_throw);
	// self.nextthink = time + self.delay;
	QSETF(G->self, fld::nextthink, 387522, G->time + E(G->self)->delay);
	// };
	QCPP_LEAVE(); return;
}

// rogue_newmisc.qc:93
void rogue_rubble_use ()
{
	QCPP_ENTERF(7936, 3);
	// if(self.wait == 0)
	if (E(G->self)->wait == 0.0f)
	{
		// self.think = rubble_throw;
		QSETI(G->self, fld::think, 387528, G->rubble_throw);
		// self.nextthink = time + self.delay;
		QSETF(G->self, fld::nextthink, 387532, G->time + E(G->self)->delay);
		// self.wait = 1;
		QSETF(G->self, fld::wait, 387534, 1.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// self.nextthink = time - 1;
	QSETF(G->self, fld::nextthink, 387538, G->time - 1.0f);
	// self.wait = 0;
	QSETF(G->self, fld::wait, 387540, 0.0f);
	// };
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(7937, 3);
	// precache_model(VR_ModelOr("progs/rubble.mdl", "progs/vr_rock4.mdl"));
	QBUILTIN(qb::precache_model, QF(qc::VR_ModelOr(QSTR(62442, "progs/rubble.mdl"), QSTR(55056, "progs/vr_rock4.mdl"))));
	// if(!self.target)
	if (QCPP_SNOT(E(G->self)->target))
	{
		// objerror ("rubble_generator has no target!");
		QBUILTIN(qb::objerror, QSTR(62443, "rubble_generator has no target!"));
	}
	// if(!self.delay)
	if (!QI(E(G->self)->delay))
	{
		// self.delay = 5;
		QSETF(G->self, fld::delay, 387555, 5.0f);
	}
	// self.solid = SOLID_NOT;
	QSETF(G->self, fld::solid, 387557, 0.0f);
	// self.use = rogue_rubble_use;
	QSETI(G->self, fld::use, 387559, G->rogue_rubble_use);
	// if(self.spawnflags & 2)
	if ((float)((int)E(G->self)->spawnflags & (int)2.0f) != 0.0f)
	{
		// rogue_rubble_use();
		qc::rogue_rubble_use();
	}
	// };
	QCPP_LEAVE(); return;
}

// rogue_newmisc.qc:135
void trigEx_die ()
{
	QCPP_ENTERF(7938, 1);
	// SUB_UseTargets();
	qc::SUB_UseTargets();
	// self.touch = SUB_Null;
	QSETI(G->self, fld::touch, 387568, G->SUB_Null);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 387571, G->time + 0.100000001f);
	// self.think = SUB_Remove;
	QSETI(G->self, fld::think, 387573, G->SUB_Remove);
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED trigger_explosion (.5 .5 .5) ?
Variable sized repeatable trigger.  Must be targeted at one or more entities. Only set off when killed, and is only damaged by T_RadiusDamage.

health: amount of damage needed to set off trigger.
*/
// rogue_newmisc.qc:149
void trigger_explosion ()
{
	QCPP_ENTERF(7939, 1);
	float t0;
	// if(MG_WorldCampaign()) {
	t0 = qc::MG_WorldCampaign() != 0.0f;
	if (QI(t0))
	{
		// if(VR_SF_SpawnInhibited()) return;
		t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
		if (QI(t0))
		{
			QCPP_LEAVE(); return;
		}
		// self.use = MG_trigger_explosion_use;
		QSETI(G->self, fld::use, 387583, G->MG_trigger_explosion_use);
		// return;
		QCPP_LEAVE(); return;
	}
	// InitTrigger ();
	qc::InitTrigger();
	// if(!self.health)
	if (!QI(E(G->self)->health))
	{
		// self.health = 20;
		QSETF(G->self, fld::health, 387589, 20.0f);
	}
	// self.max_health = self.health;
	QSETF(G->self, fld::max_health, 387592, E(G->self)->health);
	// self.th_die = trigEx_die;
	QSETI(G->self, fld::th_die, 387594, G->trigEx_die);
	// self.takedamage = DAMAGE_YES;
	QSETF(G->self, fld::takedamage, 387596, G->TRUE_);
	// self.solid = SOLID_BBOX;
	QSETF(G->self, fld::solid, 387598, G->VR_ATT_DAGGER_);
	// setorigin(self, self.origin);    // make sure it links into the world
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// };
	QCPP_LEAVE(); return;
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
