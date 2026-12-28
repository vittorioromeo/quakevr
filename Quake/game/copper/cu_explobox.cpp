// cu_explobox.cpp -- the game code of QuakeC's copper/cu_explobox.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_explobox.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int count = 527;
} // namespace fld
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
constexpr int cu_SUB_Null = 21828;
constexpr int cu_BecomeExplosion = 22721;
constexpr int cu_BecomeTarExplosion = 22722;
constexpr int cu_BecomeWeakExplosion = 22723;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm blob_death1_wav {62050}; // "blob/death1.wav"
constexpr game::StrImm detonated {76002}; // "detonated"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm explo_box {55113}; // "explo_box"
constexpr game::StrImm explobox {75710}; // "explobox"
constexpr game::StrImm func_explobox {76003}; // "func_explobox"
constexpr game::StrImm maps_b_exbox2_bsp {56728}; // "maps/b_exbox2.bsp"
constexpr game::StrImm maps_b_explob_bsp {56726}; // "maps/b_explob.bsp"
constexpr game::StrImm weapons_r_exp3_wav {55486}; // "weapons/r_exp3.wav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_explobox.qc:22
void cu_explobox_respawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_explobox_respawn);
	int cu_who = qc::cu_find_touching (self, 0.0f).ofs ();
	// solid, can't respawn if blocked
	if (cu_who)
	{
		self.set (&qfields::think, game::Fn (fnum::cu_explobox_respawn));
		self.set (&qfields::nextthink, self->ltime + 0.200000003f);
		return;
	}
	self.set (&qfields::solid, qk::SOLID_BSP);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	self.set (&qfields::use, game::Fn (fnum::cu_explobox_use));
	self.set (&qfields::health, self->max_health);
	if (self->health != -1.0f)
	{
		self.set (&qfields::takedamage, qk::DAMAGE_AIM);
	}
	self.set (&qfields::alpha, 1.0f);
	bi::setorigin (self, self->origin);
	qc::cu_bmodel_lightstyle (self, 1.0f);
	qc::cu_ItemPiff (self);
}

// copper/cu_explobox.qc:45
void cu_explobox_flicker (Ent self)
{
	const FnFrame frame (fnum::cu_explobox_flicker);
	if (self->ltime >= self->cu_attack_finished)
	{
		qc::cu_explobox_respawn (self);
		return;
	}
	float t0 = (3.5f - (self->cu_attack_finished - self->ltime)) / 8.0f;
	self.set (&qfields::alpha, t0 + ((1.0f - qc::cu_mod (self->cu_attack_finished - self->ltime, 0.5f)) * 0.200000003f));
	self.set (&qfields::nextthink, self->ltime + 0.100000001f);
}

// copper/cu_explobox.qc:58
void cu_explobox_prespawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_explobox_prespawn);
	// restore original model
	self.set (&qfields::model, self->wad);
	bi::setorigin (self, self->origin);
	self.set (&qfields::enemy, G->world);
	self.set (&qfields::think, game::Fn (fnum::cu_explobox_flicker));
	qc::cu_explobox_flicker (self);
}

// copper/cu_explobox.qc:68
void cu_explobox_explode_go ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_explobox_explode_go);
	game::self ().set (&qfields::takedamage, qk::DAMAGE_NO);
	game::self ().set (&qfields::classname, qstr::explo_box);
	game::self ().set (&qfields::use, game::Fn (fnum::cu_SUB_Null));
	// ensure triggered exploboxes don't hurt themselves and loop again
	game::self ().set (&qfields::health, 0.0f);
	int cu_boom = bi::spawn ().ofs ();
	bi::setorigin (Ent (cu_boom), qc::cu_BoundsCenter (G->self));
	Ent (cu_boom).set (&qfields::deathtype, E (G->self)->deathtype);
	// ensure barrelness propagates through the boom
	Ent (cu_boom).set (&qfields::cu_type, qstr::explobox);
	if (E (G->self)->dmg > 0.0f)
	{
		qc::cu_T_RadiusDamage (Ent (cu_boom),
		                       Ent (QI (E (G->self)->enemy.bits ())),
		                       E (G->self)->dmg,
		                       Ent (cu_boom),
		                       qk::cu_DMGTYPE_EXPLOSION);
	}
	Ent (cu_boom).set (&qfields::nextthink, G->time);
	if ((float)((int)E (G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		qc::sound (G->self, qk::CHAN_VOICE, qstr::blob_death1_wav, 1.0f, qk::ATTN_NORM);
		Ent (cu_boom).set (&qfields::think, game::Fn (fnum::cu_BecomeTarExplosion));
	}
	else if ((float)((int)E (G->self)->spawnflags & (int)2.0f) != 0.0f)
	{
		Ent (cu_boom).set (&qfields::think, game::Fn (fnum::cu_BecomeWeakExplosion));
	}
	else
	{
		Ent (cu_boom).set (&qfields::think, game::Fn (fnum::cu_BecomeExplosion));
	}
	qc::cu_bmodel_lightstyle (G->self, 0.0f);
	if (!QI (E (G->self)->wait))
	{
		if (E (G->self)->enemy)
		{
			G->cu_activator = E (G->self)->enemy;
		}
		qc::cu_SUB_UseTargets ();
		qc::cu_SUB_Remove (game::self ());
	}
	game::self ().set (&qfields::wad, E (G->self)->model);
	game::self ().set (&qfields::model, G->cu_string_null);
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	game::self ().set (&qfields::think, game::Fn (fnum::cu_explobox_prespawn));
	game::self ().set (&qfields::cu_attack_finished, E (G->self)->ltime + E (G->self)->wait);
	float t90 = qc::cu_max (E (G->self)->ltime + 0.0500000007f, E (G->self)->cu_attack_finished - 3.5f);
	game::self ().set (&qfields::nextthink, t90);
	qc::cu_playercount_convert (game::self (), fld::count);
	// only respawn 'count' more times
	if (E (G->self)->count > 0.0f)
	{
		game::self ().set (&qfields::count, E (G->self)->count - 1.0f);
		if (E (G->self)->count <= 0.0f)
		{
			if (E (G->self)->enemy)
			{
				G->cu_activator = E (G->self)->enemy;
			}
			qc::cu_SUB_UseTargets ();
			qc::cu_SUB_Remove (game::self ());
		}
	}
}

// copper/cu_explobox.qc:128
void cu_explobox_explode (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_explobox_explode);
	if (self->think == game::Fn (fnum::cu_explobox_explode_go))
	{
		// already exploding
		return;
	}
	self.set (&qfields::enemy, G->cu_damage_attacker);
	self.set (&qfields::think, game::Fn (fnum::cu_explobox_explode_go));
	// infini-barrel crash fixed
	self.set (&qfields::nextthink, self->ltime + 0.0500000007f);
}

// copper/cu_explobox.qc:137
void cu_explobox_use ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_explobox_use);
	game::self ().set (&qfields::enemy, G->cu_activator);
	qc::cu_explobox_explode_go ();
}

// copper/cu_explobox.qc:144
void cu_barrel_explode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_barrel_explode);
	qc::cu_kaboom (E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 32.0f), 160.0f, G->world, 1.0f);
}

// copper/cu_explobox.qc:151
void cu_explobox_appear (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_explobox_appear);
	if (self->solid != -1.0f)
	{
		self.set (&qfields::solid, qk::SOLID_BSP);
		self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
	}
	bi::setorigin (self, self->origin);
	bi::setmodel (self, self->model);
	qc::cu_bmodel_lightstyle (self, 1.0f);
	self.set (&qfields::use, game::Fn (fnum::cu_explobox_use));
}

// copper/cu_explobox.qc:165
void cu_explobox_start_invis (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_explobox_start_invis);
	self.set (&qfields::use, game::Fn (fnum::cu_explobox_appear));
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	self.set (&qfields::modelindex, 0.0f);
	qc::cu_bmodel_lightstyle (self, 0.0f);
}

// copper/cu_explobox.qc:175
void cu_explobox_setup (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_explobox_setup);
	qc::cu_precache_sound_safe (qstr::weapons_r_exp3_wav);
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		qc::cu_precache_sound_safe (qstr::blob_death1_wav);
	}
	self.set (&qfields::cu_th_die, game::Fn (fnum::cu_explobox_explode));
	self.set (&qfields::use, game::Fn (fnum::cu_explobox_use));
	if (!QI (self->health))
	{
		self.set (&qfields::health, 18.0f);
	}
	if (self->health != -1.0f)
	{
		self.set (&qfields::takedamage, qk::DAMAGE_AIM);
	}
	self.set (&qfields::cu_type, qstr::explobox);
	if (QCPP_SEQ (self->deathtype, qstr::empty))
	{
		self.set (&qfields::deathtype, qstr::detonated);
	}
	self.set (&qfields::max_health, self->health);
	if (self->style < 0.0f)
	{
		self.set (&qfields::style, self->style * -1.0f);
		self.set (&qfields::cu_customflags, (float)((int)self->cu_customflags | (int)qk::cu_CFL_INVLIGHT));
	}
	if ((float)((int)self->spawnflags & (int)128.0f) != 0.0f)
	{
		qc::cu_explobox_start_invis (self);
		return;
	}
	if (QCPP_SEQ (self->classname, qstr::func_explobox))
	{
		self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
		return;
	}
	self.set (&qfields::think, game::Fn (fnum::cu_explobox_drop));
	self.set (&qfields::nextthink, G->time + 0.100000001f);
}

// copper/cu_explobox.qc:214
void cu_explobox_drop (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_explobox_drop);
	glm::vec3 cu_bottom = self->origin + ((self->mins + self->maxs) * 0.5f);
	cu_bottom.z = self->origin.z;
	bi::traceline (cu_bottom, cu_bottom + glm::vec3 (0.0f, 0.0f, -512.0f), 1.0f, self);
	if ((G->trace_allsolid || (G->trace_fraction == 1.0f)) || (G->trace_fraction == 0.0f))
	{
		return;
	}
	cu_bottom = self->origin;
	cu_bottom.z = G->trace_endpos.z;
	bi::setorigin (self, cu_bottom);
	self.set (&qfields::movetype, qk::MOVETYPE_PUSH);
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
void cu_misc_explobox (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_misc_explobox);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	self.set (&qfields::solid, qk::SOLID_BSP);
	qc::cu_precache_model_safe (self, qstr::maps_b_explob_bsp);
	bi::setmodel (self, qstr::maps_b_explob_bsp);
	self.set (&qfields::dmg, qc::cu_zeroconvertdefault (self->dmg, 150.0f));
	qc::cu_explobox_setup (self);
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
void cu_misc_explobox2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_misc_explobox2);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	self.set (&qfields::solid, qk::SOLID_BSP);
	qc::cu_precache_model2_safe (self, qstr::maps_b_exbox2_bsp);
	bi::setmodel (self, qstr::maps_b_exbox2_bsp);
	self.set (&qfields::dmg, qc::cu_zeroconvertdefault (self->dmg, 100.0f));
	qc::cu_explobox_setup (self);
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
void cu_func_explobox (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_func_explobox);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	self.set (&qfields::solid, qk::SOLID_BSP);
	bi::setmodel (self, self->model);
	self.set (&qfields::dmg, qc::cu_zeroconvertdefault (self->dmg, 150.0f));
	qc::cu_bmodel_lightstyle (self, 1.0f);
	qc::cu_explobox_setup (self);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
