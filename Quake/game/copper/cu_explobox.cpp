// cu_explobox.cpp -- the game code of QuakeC's copper/cu_explobox.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_explobox.h"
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
} // namespace fld
namespace qb
{
constexpr int setorigin = 3;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int traceline = 15;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_explobox_respawn = 22592;
constexpr int cu_explobox_flicker = 22593;
constexpr int cu_explobox_prespawn = 22594;
constexpr int cu_explobox_explode_go = 22595;
constexpr int cu_explobox_explode = 22596;
constexpr int cu_explobox_use = 22597;
constexpr int cu_barrel_explode = 22598;
constexpr int cu_explobox_appear = 22599;
constexpr int cu_explobox_start_invis = 22600;
constexpr int cu_explobox_setup = 22601;
constexpr int cu_explobox_drop = 22602;
constexpr int cu_misc_explobox = 22603;
constexpr int cu_misc_explobox2 = 22604;
constexpr int cu_func_explobox = 22605;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// copper/cu_explobox.qc:22
void cu_explobox_respawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_explobox_respawn, 2);
	const Ent self = game::self ();
	int cu_who;
	// entity cu_who = cu_find_touching(cu_FALSE);
	cu_who = qc::cu_find_touching(G->cVR_OffHand);
	// if (cu_who) // solid, can't respawn if blocked
	if (cu_who)
	{
		// self.think = cu_explobox_respawn;
		self.set (&qfields::think, G->cu_explobox_respawn);
		// self.nextthink = self.ltime + 0.2;
		self.set (&qfields::nextthink, self->ltime + 0.200000003f);
		// return;
		return;
	}
	// self.solid = cu_SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = cu_MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// self.use = cu_explobox_use;
	self.set (&qfields::use, G->cu_explobox_use);
	// self.health = self.max_health;
	self.set (&qfields::health, self->max_health);
	// if (self.health != -1)
	if (self->health != -1.0f)
	{
		// self.takedamage = cu_DAMAGE_AIM;
		self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	}
	// self.alpha = 1;
	self.set (&qfields::alpha, 1.0f);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// cu_bmodel_lightstyle(self, 1);
	qc::cu_bmodel_lightstyle(G->self.ofs (), 1.0f);
	// cu_ItemPiff();
	qc::cu_ItemPiff();
	// }
}

// copper/cu_explobox.qc:45
void cu_explobox_flicker ()
{
	const FnFrame frame (fnum::cu_explobox_flicker, 4);
	const Ent self = game::self ();
	float t0, t1;
	// if (self.ltime >= self.cu_attack_finished)
	if (self->ltime >= self->cu_attack_finished)
	{
		// cu_explobox_respawn();
		qc::cu_explobox_respawn();
		// return;
		return;
	}
	// self.alpha = (3.5 - (self.cu_attack_finished - self.ltime)) / 8 + (1 - cu_mod(self.cu_attack_finished - self.ltime, 0.5)) * 0.2;
	t0 = (3.5f - (self->cu_attack_finished - self->ltime)) / 8.0f;
	t1 = 1.0f - qc::cu_mod(self->cu_attack_finished - self->ltime, 0.5f);
	t0 = t0 + (t1 * 0.200000003f);
	self.set (&qfields::alpha, t0);
	// self.nextthink = self.ltime + 0.1;
	self.set (&qfields::nextthink, self->ltime + 0.100000001f);
	// }
}

// copper/cu_explobox.qc:58
void cu_explobox_prespawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_explobox_prespawn, 6);
	const Ent self = game::self ();
	// self.model = self.wad;  // restore original model
	self.set (&qfields::model, self->wad);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// self.enemy = world;
	self.set (&qfields::enemy, G->world);
	// self.think = cu_explobox_flicker;
	self.set (&qfields::think, G->cu_explobox_flicker);
	// cu_explobox_flicker();
	qc::cu_explobox_flicker();
	// }
}

// copper/cu_explobox.qc:68
void cu_explobox_explode_go ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_explobox_explode_go, 9);
	int cu_boom, t0;
	// self.takedamage = cu_DAMAGE_NO;
	game::self ().set (&qfields::takedamage, 0.0f);
	// self.classname = "explo_box";
	game::self ().set (&qfields::classname, game::Str (QSTR(55113, "explo_box")));
	// self.use = cu_SUB_Null;
	game::self ().set (&qfields::use, G->cu_SUB_Null);
	// self.health = 0; // ensure triggered exploboxes don't hurt themselves and loop again
	game::self ().set (&qfields::health, 0.0f);
	// entity cu_boom = spawn();
	cu_boom = QBUILTINI(qb::spawn);
	// setorigin(cu_boom, cu_BoundsCenter(self));
	QSETV(OFS_RETURN, qc::cu_BoundsCenter(G->self.ofs ()));
	QBUILTIN(qb::setorigin, cu_boom, QV(OFS_RETURN));
	// cu_boom.deathtype = self.deathtype;
	Ent (cu_boom).set (&qfields::deathtype, E(G->self)->deathtype);
	// cu_boom.cu_type = "explobox"; // ensure barrelness propagates through the boom
	Ent (cu_boom).set (&qfields::cu_type, game::Str (QSTR(75710, "explobox")));
	// if (self.dmg > 0)
	if (E(G->self)->dmg > 0.0f)
	{
		// cu_T_RadiusDamage (cu_boom, self.enemy, self.dmg, cu_boom, cu_DMGTYPE_EXPLOSION);
		qc::cu_T_RadiusDamage(cu_boom, QI(E(G->self)->enemy.bits ()), E(G->self)->dmg, cu_boom, G->TRUE_);
	}
	// cu_boom.nextthink = time;
	Ent (cu_boom).set (&qfields::nextthink, G->time);
	// if (self.spawnflags & 1)
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// sound (self, cu_CHAN_VOICE, "blob/death1.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(62050, "blob/death1.wav"), 1.0f, G->TRUE_);
		// cu_boom.think = cu_BecomeTarExplosion;
		Ent (cu_boom).set (&qfields::think, G->cu_BecomeTarExplosion);
		// else if (self.spawnflags & 2)
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)2.0f) != 0.0f)
	{
		// cu_boom.think = cu_BecomeWeakExplosion;
		Ent (cu_boom).set (&qfields::think, G->cu_BecomeWeakExplosion);
		// else
		// cu_boom.think = cu_BecomeExplosion;
	}
	else
	{
		Ent (cu_boom).set (&qfields::think, G->cu_BecomeExplosion);
		// cu_bmodel_lightstyle(self, 0);
	}
	qc::cu_bmodel_lightstyle(G->self.ofs (), 0.0f);
	// if (!self.wait)
	if (!QI(E(G->self)->wait))
	{
		// if (self.enemy)
		if (E(G->self)->enemy)
		{
			// cu_activator = self.enemy;
			G->cu_activator = E(G->self)->enemy;
		}
		// cu_SUB_UseTargets();
		qc::cu_SUB_UseTargets();
		// cu_SUB_Remove();
		qc::cu_SUB_Remove();
	}
	// self.wad = self.model;
	game::self ().set (&qfields::wad, E(G->self)->model);
	// self.model = cu_string_null;
	game::self ().set (&qfields::model, G->cu_string_null);
	// self.solid = cu_SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// self.think = cu_explobox_prespawn;
	game::self ().set (&qfields::think, G->cu_explobox_prespawn);
	// self.cu_attack_finished = self.ltime + self.wait;
	t0 = QI(E(G->self)->ltime + E(G->self)->wait);
	game::self ().set (&qfields::cu_attack_finished, QF(t0));
	// self.nextthink = cu_max(self.ltime + 0.05, self.cu_attack_finished - 3.5);
	F(OFS_RETURN) = qc::cu_max(E(G->self)->ltime + 0.0500000007f, E(G->self)->cu_attack_finished - 3.5f);
	game::self ().set (&qfields::nextthink, F(OFS_RETURN));
	// cu_playercount_convert(count);
	qc::cu_playercount_convert(fld::count);
	// if (self.count > 0)  // only respawn 'count' more times
	if (E(G->self)->count > 0.0f)
	{
		// self.count = self.count - 1;
		game::self ().set (&qfields::count, E(G->self)->count - 1.0f);
		// if (self.count <= 0)
		if (E(G->self)->count <= 0.0f)
		{
			// if (self.enemy)
			if (E(G->self)->enemy)
			{
				// cu_activator = self.enemy;
				G->cu_activator = E(G->self)->enemy;
			}
			// cu_SUB_UseTargets();
			qc::cu_SUB_UseTargets();
			// cu_SUB_Remove();
			qc::cu_SUB_Remove();
		}
		// }
	}
}

// copper/cu_explobox.qc:128
void cu_explobox_explode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_explobox_explode, 3);
	const Ent self = game::self ();
	// if (self.think == cu_explobox_explode_go)
	if (self->think == G->cu_explobox_explode_go)
	{
		// return; // already exploding
		return;
	}
	// self.enemy = cu_damage_attacker;
	self.set (&qfields::enemy, G->cu_damage_attacker);
	// self.think = cu_explobox_explode_go;
	self.set (&qfields::think, G->cu_explobox_explode_go);
	// self.nextthink = self.ltime + 0.05; // infini-barrel crash fixed
	self.set (&qfields::nextthink, self->ltime + 0.0500000007f);
	// }
}

// copper/cu_explobox.qc:137
void cu_explobox_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_explobox_use, 3);
	// self.enemy = cu_activator;
	game::self ().set (&qfields::enemy, G->cu_activator);
	// cu_explobox_explode_go();
	qc::cu_explobox_explode_go();
	// }
}

// copper/cu_explobox.qc:144
void cu_barrel_explode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_barrel_explode, 6);
	// cu_kaboom(self.origin + '0 0 32', 160, world, cu_TRUE);
	qc::cu_kaboom(E(G->self)->origin + glm::vec3(0.0f, 0.0f, 32.0f), 160.0f, G->world.ofs (), G->TRUE_);
	// }
}

// copper/cu_explobox.qc:151
void cu_explobox_appear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_explobox_appear, 3);
	const Ent self = game::self ();
	// if (self.solid != -1)
	if (self->solid != -1.0f)
	{
		// self.solid = cu_SOLID_BSP;
		self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.movetype = cu_MOVETYPE_PUSH;
		self.set (&qfields::movetype, G->AID_PLASMA_);
	}
	// setorigin (self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// setmodel (self, self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// cu_bmodel_lightstyle(self, 1);
	qc::cu_bmodel_lightstyle(G->self.ofs (), 1.0f);
	// self.use = cu_explobox_use;
	self.set (&qfields::use, G->cu_explobox_use);
	// }
}

// copper/cu_explobox.qc:165
void cu_explobox_start_invis ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_explobox_start_invis, 11);
	const Ent self = game::self ();
	// self.use = cu_explobox_appear;
	self.set (&qfields::use, G->cu_explobox_appear);
	// self.solid = cu_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = cu_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// self.modelindex = 0;
	self.set (&qfields::modelindex, 0.0f);
	// cu_bmodel_lightstyle(self, 0);
	qc::cu_bmodel_lightstyle(G->self.ofs (), 0.0f);
	// }
}

// copper/cu_explobox.qc:175
void cu_explobox_setup ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_explobox_setup, 2);
	const Ent self = game::self ();
	// cu_precache_sound_safe ("weapons/r_exp3.wav");
	qc::cu_precache_sound_safe(QSTR(55486, "weapons/r_exp3.wav"));
	// if (self.spawnflags & 1)
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		// cu_precache_sound_safe("blob/death1.wav");
		qc::cu_precache_sound_safe(QSTR(62050, "blob/death1.wav"));
	}
	// self.cu_th_die = cu_explobox_explode;
	self.set (&qfields::cu_th_die, G->cu_explobox_explode);
	// self.use = cu_explobox_use;
	self.set (&qfields::use, G->cu_explobox_use);
	// if (!self.health)
	if (!QI(self->health))
	{
		// self.health = 18;
		self.set (&qfields::health, 18.0f);
	}
	// if (self.health != -1)
	if (self->health != -1.0f)
	{
		// self.takedamage = cu_DAMAGE_AIM;
		self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	}
	// self.cu_type = "explobox";
	self.set (&qfields::cu_type, game::Str (QSTR(75710, "explobox")));
	// if (self.deathtype == "")
	if (QCPP_SEQ(self->deathtype, QSTR(53425, "")))
	{
		// self.deathtype = "detonated";
		self.set (&qfields::deathtype, game::Str (QSTR(76002, "detonated")));
	}
	// self.max_health = self.health;
	self.set (&qfields::max_health, self->health);
	// if (self.style < 0)
	if (self->style < 0.0f)
	{
		// self.style *= -1;
		self.set (&qfields::style, self->style * -1.0f);
		// self.cu_customflags |= cu_CFL_INVLIGHT;
		self.set (&qfields::cu_customflags, (float)((int)self->cu_customflags | (int)G->TRUE_));
	}
	// if (self.spawnflags & 128)
	if ((float)((int)self->spawnflags & (int)128.0f) != 0.0f)
	{
		// cu_explobox_start_invis();
		qc::cu_explobox_start_invis();
		// return;
		return;
	}
	// if (self.classname=="func_explobox")
	if (QCPP_SEQ(self->classname, QSTR(76003, "func_explobox")))
	{
		// self.movetype = cu_MOVETYPE_PUSH;
		self.set (&qfields::movetype, G->AID_PLASMA_);
		// return;
		return;
	}
	// self.think = cu_explobox_drop;
	self.set (&qfields::think, G->cu_explobox_drop);
	// self.nextthink = time + 0.1;
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// }
}

// copper/cu_explobox.qc:214
void cu_explobox_drop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_explobox_drop, 13);
	const Ent self = game::self ();
	glm::vec3 cu_bottom;
	// vector cu_bottom = self.origin + (self.mins + self.maxs) / 2;
	cu_bottom = self->origin + ((self->mins + self->maxs) * 0.5f);
	// cu_bottom_z = self.origin_z;
	cu_bottom.z = self->origin.z;
	// traceline(cu_bottom, cu_bottom + '0 0 -512', cu_TRUE, self);
	QBUILTIN(qb::traceline, cu_bottom, cu_bottom + glm::vec3(0.0f, 0.0f, -512.0f), G->TRUE_, G->self);
	// if (trace_allsolid || trace_fraction == 1.0 || trace_fraction == 0.0)
	if ((G->trace_allsolid || (G->trace_fraction == 1.0f)) || (G->trace_fraction == 0.0f))
	{
		// return;
		return;
	}
	// cu_bottom = self.origin;
	cu_bottom = self->origin;
	// cu_bottom_z = trace_endpos_z;
	cu_bottom.z = G->trace_endpos.z;
	// setorigin(self, cu_bottom);
	QBUILTIN(qb::setorigin, G->self, cu_bottom);
	// self.movetype = cu_MOVETYPE_PUSH;
	self.set (&qfields::movetype, G->AID_PLASMA_);
	// }
}

/*cu:QUAKED misc_explobox (.8 .2 0) (0 0 0) (32 32 64) - - - - - - - START_INVIS
Large exploding box. 150 damage. 
will do enough damage to set off other barrels at up to ~172u distance (center to center)

"health"	defaults to 18. -1 will make it immune to damage (trigger only)
"target"	fires targets when it explodes
"targetname"	will explode when triggered
"wait"		will respawn after 'wait' seconds
"count"		will only respawn 'count' times
*/
// copper/cu_explobox.qc:258
void cu_misc_explobox ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_misc_explobox, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// self.solid = cu_SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// cu_precache_model_safe ("maps/b_explob.bsp");
	qc::cu_precache_model_safe(QSTR(56726, "maps/b_explob.bsp"));
	// setmodel (self, "maps/b_explob.bsp");
	QBUILTIN(qb::setmodel, G->self, QSTR(56726, "maps/b_explob.bsp"));
	// self.dmg = cu_zeroconvertdefault(self.dmg,150);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(self->dmg, 150.0f);
	self.set (&qfields::dmg, F(OFS_RETURN));
	// cu_explobox_setup();
	qc::cu_explobox_setup();
	// }
}

/*cu:QUAKED misc_explobox2 (0 .5 .8) (0 0 0) (32 32 32) - - - - - - - START_INVIS
Smaller exploding box. 100 damage. REGISTERED ONLY
will do enough damage to set off other barrels at up to ~128u distance (center to center)

"health"	defaults to 18. -1 will make it immune to damage (trigger only)
"target"	fires targets when it explodes
"targetname"	will explode when triggered
"wait"		will respawn after 'wait' seconds
"count"		will only respawn 'count' times
*/
// copper/cu_explobox.qc:286
void cu_misc_explobox2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_misc_explobox2, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// self.solid = cu_SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// cu_precache_model2_safe ("maps/b_exbox2.bsp");
	qc::cu_precache_model2_safe(QSTR(56728, "maps/b_exbox2.bsp"));
	// setmodel (self, "maps/b_exbox2.bsp");
	QBUILTIN(qb::setmodel, G->self, QSTR(56728, "maps/b_exbox2.bsp"));
	// self.dmg = cu_zeroconvertdefault(self.dmg,100);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(self->dmg, 100.0f);
	self.set (&qfields::dmg, F(OFS_RETURN));
	// cu_explobox_setup();
	qc::cu_explobox_setup();
	// }
}

/*cu:QUAKED func_explobox (.8 .2 0) ? TARBABY PUFF - - - - - START_INVIS
Build your own exploding box!

Keyvalues:
"health"	defaults to 18. -1 will make it immune to damage (trigger only)
"dmg"		damage to explode with, defaults to 150 if unset. -1 will force 0.
"target"	fires targets when it explodes
"targetname"	will explode when triggered
"wait"		will respawn after 'wait' seconds
"count"		will only respawn 'count' times
*/
// copper/cu_explobox.qc:316
void cu_func_explobox ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_explobox, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// self.solid = cu_SOLID_BSP;
	self.set (&qfields::solid, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self,self.model);
	QBUILTIN(qb::setmodel, G->self, self->model.bits ());
	// self.dmg = cu_zeroconvertdefault(self.dmg,150);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(self->dmg, 150.0f);
	self.set (&qfields::dmg, F(OFS_RETURN));
	// cu_bmodel_lightstyle(self, 1);
	qc::cu_bmodel_lightstyle(G->self.ofs (), 1.0f);
	// cu_explobox_setup();
	qc::cu_explobox_setup();
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_explobox_respawn ()
{
	float *const qg = qcvm->globals;
	qc::cu_explobox_respawn ();
	QCPP_DONEG();
}
void cu_explobox_flicker ()
{
	float *const qg = qcvm->globals;
	qc::cu_explobox_flicker ();
	QCPP_DONEG();
}
void cu_explobox_prespawn ()
{
	float *const qg = qcvm->globals;
	qc::cu_explobox_prespawn ();
	QCPP_DONEG();
}
void cu_explobox_explode_go ()
{
	float *const qg = qcvm->globals;
	qc::cu_explobox_explode_go ();
	QCPP_DONEG();
}
void cu_explobox_explode ()
{
	float *const qg = qcvm->globals;
	qc::cu_explobox_explode ();
	QCPP_DONEG();
}
void cu_explobox_use ()
{
	float *const qg = qcvm->globals;
	qc::cu_explobox_use ();
	QCPP_DONEG();
}
void cu_barrel_explode ()
{
	float *const qg = qcvm->globals;
	qc::cu_barrel_explode ();
	QCPP_DONEG();
}
void cu_explobox_appear ()
{
	float *const qg = qcvm->globals;
	qc::cu_explobox_appear ();
	QCPP_DONEG();
}
void cu_explobox_start_invis ()
{
	float *const qg = qcvm->globals;
	qc::cu_explobox_start_invis ();
	QCPP_DONEG();
}
void cu_explobox_setup ()
{
	float *const qg = qcvm->globals;
	qc::cu_explobox_setup ();
	QCPP_DONEG();
}
void cu_explobox_drop ()
{
	float *const qg = qcvm->globals;
	qc::cu_explobox_drop ();
	QCPP_DONEG();
}
void cu_misc_explobox ()
{
	float *const qg = qcvm->globals;
	qc::cu_misc_explobox ();
	QCPP_DONEG();
}
void cu_misc_explobox2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_misc_explobox2 ();
	QCPP_DONEG();
}
void cu_func_explobox ()
{
	float *const qg = qcvm->globals;
	qc::cu_func_explobox ();
	QCPP_DONEG();
}
} // namespace qct
