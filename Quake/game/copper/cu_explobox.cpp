// cu_explobox.cpp -- the game code of QuakeC's copper/cu_explobox.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_funcs.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int use = 43;
constexpr int health = 48;
constexpr int takedamage = 59;
constexpr int alpha = 662;
constexpr int model = 29;
constexpr int enemy = 75;
constexpr int classname = 28;
constexpr int deathtype = 495;
constexpr int cu_type = 4339;
constexpr int wad = 456;
constexpr int cu_attack_finished = 4290;
constexpr int count = 527;
constexpr int modelindex = 0;
constexpr int cu_th_die = 4287;
constexpr int max_health = 79;
constexpr int style = 461;
constexpr int cu_customflags = 4335;
constexpr int dmg = 518;
} // namespace fld
namespace qb
{
constexpr int setorigin = 3;
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int traceline = 15;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_explobox.qc:22
void cu_explobox_respawn ()
{
	QCPP_ENTERF(22592, 2);
	int cu_who;
	// entity cu_who = cu_find_touching(cu_FALSE);
	cu_who = qc::cu_find_touching(G->cVR_OffHand);
	// if (cu_who) // solid, can't respawn if blocked
	if (cu_who)
	{
		// self.think = cu_explobox_respawn;
		QSETI(G->self, fld::think, 808475, G->cu_explobox_respawn);
		// self.nextthink = self.ltime + 0.2;
		QSETF(G->self, fld::nextthink, 808479, E(G->self)->ltime + 0.200000003f);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.solid = cu_SOLID_BSP;
	QSETF(G->self, fld::solid, 808482, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.movetype = cu_MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 808484, G->AID_PLASMA_);
	// self.use = cu_explobox_use;
	QSETI(G->self, fld::use, 808486, G->cu_explobox_use);
	// self.health = self.max_health;
	QSETF(G->self, fld::health, 808489, E(G->self)->max_health);
	// if (self.health != -1)
	if (E(G->self)->health != -1.0f)
	{
		// self.takedamage = cu_DAMAGE_AIM;
		QSETF(G->self, fld::takedamage, 808494, G->VR_ATT_DAGGER_);
	}
	// self.alpha = 1;
	QSETF(G->self, fld::alpha, 808496, 1.0f);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// cu_bmodel_lightstyle(self, 1);
	qc::cu_bmodel_lightstyle(G->self, 1.0f);
	// cu_ItemPiff();
	qc::cu_ItemPiff();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_explobox.qc:45
void cu_explobox_flicker ()
{
	QCPP_ENTERF(22593, 4);
	float t0, t1;
	// if (self.ltime >= self.cu_attack_finished)
	if (E(G->self)->ltime >= E(G->self)->cu_attack_finished)
	{
		// cu_explobox_respawn();
		qc::cu_explobox_respawn();
		// return;
		QCPP_LEAVE(); return;
	}
	// self.alpha = (3.5 - (self.cu_attack_finished - self.ltime)) / 8 + (1 - cu_mod(self.cu_attack_finished - self.ltime, 0.5)) * 0.2;
	t0 = (3.5f - (E(G->self)->cu_attack_finished - E(G->self)->ltime)) / 8.0f;
	t1 = 1.0f - qc::cu_mod(E(G->self)->cu_attack_finished - E(G->self)->ltime, 0.5f);
	t0 = t0 + (t1 * 0.200000003f);
	QSETF(G->self, fld::alpha, 808525, t0);
	// self.nextthink = self.ltime + 0.1;
	QSETF(G->self, fld::nextthink, 808529, E(G->self)->ltime + 0.100000001f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_explobox.qc:58
void cu_explobox_prespawn ()
{
	QCPP_ENTERF(22594, 6);
	// self.model = self.wad;  // restore original model
	QSETI(G->self, fld::model, 808533, E(G->self)->wad);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// self.enemy = world;
	QSETI(G->self, fld::enemy, 808538, G->world);
	// self.think = cu_explobox_flicker;
	QSETI(G->self, fld::think, 808540, G->cu_explobox_flicker);
	// cu_explobox_flicker();
	qc::cu_explobox_flicker();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_explobox.qc:68
void cu_explobox_explode_go ()
{
	QCPP_ENTERF(22595, 9);
	int cu_boom, t0;
	// self.takedamage = cu_DAMAGE_NO;
	QSETF(G->self, fld::takedamage, 808544, 0.0f);
	// self.classname = "explo_box";
	QSETI(G->self, fld::classname, 808546, QSTR(55106, "explo_box"));
	// self.use = cu_SUB_Null;
	QSETI(G->self, fld::use, 808548, G->cu_SUB_Null);
	// self.health = 0; // ensure triggered exploboxes don't hurt themselves and loop again
	QSETF(G->self, fld::health, 808550, 0.0f);
	// entity cu_boom = spawn();
	cu_boom = QBUILTINI(qb::spawn);
	// setorigin(cu_boom, cu_BoundsCenter(self));
	QSETV(OFS_RETURN, qc::cu_BoundsCenter(G->self));
	QBUILTIN(qb::setorigin, cu_boom, QV(OFS_RETURN));
	// cu_boom.deathtype = self.deathtype;
	QSETI(cu_boom, fld::deathtype, 808560, E(G->self)->deathtype);
	// cu_boom.cu_type = "explobox"; // ensure barrelness propagates through the boom
	QSETI(cu_boom, fld::cu_type, 808562, QSTR(75703, "explobox"));
	// if (self.dmg > 0)
	if (E(G->self)->dmg > 0.0f)
	{
		// cu_T_RadiusDamage (cu_boom, self.enemy, self.dmg, cu_boom, cu_DMGTYPE_EXPLOSION);
		qc::cu_T_RadiusDamage(cu_boom, QI(QF(E(G->self)->enemy)), E(G->self)->dmg, cu_boom, G->TRUE_);
	}
	// cu_boom.nextthink = time;
	QSETF(cu_boom, fld::nextthink, 808573, G->time);
	// if (self.spawnflags & 1)
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// sound (self, cu_CHAN_VOICE, "blob/death1.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(62043, "blob/death1.wav"), 1.0f, G->TRUE_);
		// cu_boom.think = cu_BecomeTarExplosion;
		QSETI(cu_boom, fld::think, 808585, G->cu_BecomeTarExplosion);
		// else if (self.spawnflags & 2)
	}
	else if ((float)((int)E(G->self)->spawnflags & (int)2.0f) != 0.0f)
	{
		// cu_boom.think = cu_BecomeWeakExplosion;
		QSETI(cu_boom, fld::think, 808592, G->cu_BecomeWeakExplosion);
		// else
		// cu_boom.think = cu_BecomeExplosion;
	}
	else
	{
		QSETI(cu_boom, fld::think, 808595, G->cu_BecomeExplosion);
		// cu_bmodel_lightstyle(self, 0);
	}
	qc::cu_bmodel_lightstyle(G->self, 0.0f);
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
	QSETI(G->self, fld::wad, 808608, E(G->self)->model);
	// self.model = cu_string_null;
	QSETI(G->self, fld::model, 808610, G->cu_string_null);
	// self.solid = cu_SOLID_NOT;
	QSETF(G->self, fld::solid, 808612, 0.0f);
	// self.think = cu_explobox_prespawn;
	QSETI(G->self, fld::think, 808614, G->cu_explobox_prespawn);
	// self.cu_attack_finished = self.ltime + self.wait;
	t0 = QI(E(G->self)->ltime + E(G->self)->wait);
	QSETF(G->self, fld::cu_attack_finished, 808619, QF(t0));
	// self.nextthink = cu_max(self.ltime + 0.05, self.cu_attack_finished - 3.5);
	F(OFS_RETURN) = qc::cu_max(E(G->self)->ltime + 0.0500000007f, E(G->self)->cu_attack_finished - 3.5f);
	QSETF(G->self, fld::nextthink, 808628, F(OFS_RETURN));
	// cu_playercount_convert(count);
	qc::cu_playercount_convert(fld::count);
	// if (self.count > 0)  // only respawn 'count' more times
	if (E(G->self)->count > 0.0f)
	{
		// self.count = self.count - 1;
		QSETF(G->self, fld::count, 808637, E(G->self)->count - 1.0f);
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
	QCPP_LEAVE(); return;
}

// copper/cu_explobox.qc:128
void cu_explobox_explode ()
{
	QCPP_ENTERF(22596, 3);
	// if (self.think == cu_explobox_explode_go)
	if (E(G->self)->think == G->cu_explobox_explode_go)
	{
		// return; // already exploding
		QCPP_LEAVE(); return;
	}
	// self.enemy = cu_damage_attacker;
	QSETI(G->self, fld::enemy, 808652, G->cu_damage_attacker);
	// self.think = cu_explobox_explode_go;
	QSETI(G->self, fld::think, 808654, G->cu_explobox_explode_go);
	// self.nextthink = self.ltime + 0.05; // infini-barrel crash fixed
	QSETF(G->self, fld::nextthink, 808658, E(G->self)->ltime + 0.0500000007f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_explobox.qc:137
void cu_explobox_use ()
{
	QCPP_ENTERF(22597, 3);
	// self.enemy = cu_activator;
	QSETI(G->self, fld::enemy, 808661, G->cu_activator);
	// cu_explobox_explode_go();
	qc::cu_explobox_explode_go();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_explobox.qc:144
void cu_barrel_explode ()
{
	QCPP_ENTERF(22598, 6);
	// cu_kaboom(self.origin + '0 0 32', 160, world, cu_TRUE);
	qc::cu_kaboom(E(G->self)->origin + glm::vec3(0.0f, 0.0f, 32.0f), 160.0f, G->world, G->TRUE_);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_explobox.qc:151
void cu_explobox_appear ()
{
	QCPP_ENTERF(22599, 3);
	// if (self.solid != -1)
	if (E(G->self)->solid != -1.0f)
	{
		// self.solid = cu_SOLID_BSP;
		QSETF(G->self, fld::solid, 808675, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// self.movetype = cu_MOVETYPE_PUSH;
		QSETF(G->self, fld::movetype, 808677, G->AID_PLASMA_);
	}
	// setorigin (self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// setmodel (self, self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// cu_bmodel_lightstyle(self, 1);
	qc::cu_bmodel_lightstyle(G->self, 1.0f);
	// self.use = cu_explobox_use;
	QSETI(G->self, fld::use, 808688, G->cu_explobox_use);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_explobox.qc:165
void cu_explobox_start_invis ()
{
	QCPP_ENTERF(22600, 11);
	// self.use = cu_explobox_appear;
	QSETI(G->self, fld::use, 808691, G->cu_explobox_appear);
	// self.solid = cu_SOLID_NOT;
	QSETF(G->self, fld::solid, 808693, 0.0f);
	// self.movetype = cu_MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 808695, 0.0f);
	// self.modelindex = 0;
	QSETF(G->self, fld::modelindex, 808697, 0.0f);
	// cu_bmodel_lightstyle(self, 0);
	qc::cu_bmodel_lightstyle(G->self, 0.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_explobox.qc:175
void cu_explobox_setup ()
{
	QCPP_ENTERF(22601, 2);
	// cu_precache_sound_safe ("weapons/r_exp3.wav");
	qc::cu_precache_sound_safe(QSTR(55479, "weapons/r_exp3.wav"));
	// if (self.spawnflags & 1)
	if ((float)((int)E(G->self)->spawnflags & (int)1.0f) != 0.0f)
	{
		// cu_precache_sound_safe("blob/death1.wav");
		qc::cu_precache_sound_safe(QSTR(62043, "blob/death1.wav"));
	}
	// self.cu_th_die = cu_explobox_explode;
	QSETI(G->self, fld::cu_th_die, 808711, G->cu_explobox_explode);
	// self.use = cu_explobox_use;
	QSETI(G->self, fld::use, 808713, G->cu_explobox_use);
	// if (!self.health)
	if (!QI(E(G->self)->health))
	{
		// self.health = 18;
		QSETF(G->self, fld::health, 808717, 18.0f);
	}
	// if (self.health != -1)
	if (E(G->self)->health != -1.0f)
	{
		// self.takedamage = cu_DAMAGE_AIM;
		QSETF(G->self, fld::takedamage, 808722, G->VR_ATT_DAGGER_);
	}
	// self.cu_type = "explobox";
	QSETI(G->self, fld::cu_type, 808724, QSTR(75703, "explobox"));
	// if (self.deathtype == "")
	if (QCPP_SEQ(E(G->self)->deathtype, QSTR(53418, "")))
	{
		// self.deathtype = "detonated";
		QSETI(G->self, fld::deathtype, 808729, QSTR(75995, "detonated"));
	}
	// self.max_health = self.health;
	QSETF(G->self, fld::max_health, 808732, E(G->self)->health);
	// if (self.style < 0)
	if (E(G->self)->style < 0.0f)
	{
		// self.style *= -1;
		QSETF(G->self, fld::style, 808739, E(G->self)->style * -1.0f);
		// self.cu_customflags |= cu_CFL_INVLIGHT;
		QSETF(G->self, fld::cu_customflags, 808743, (float)((int)E(G->self)->cu_customflags | (int)G->TRUE_));
	}
	// if (self.spawnflags & 128)
	if ((float)((int)E(G->self)->spawnflags & (int)128.0f) != 0.0f)
	{
		// cu_explobox_start_invis();
		qc::cu_explobox_start_invis();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (self.classname=="func_explobox")
	if (QCPP_SEQ(E(G->self)->classname, QSTR(75996, "func_explobox")))
	{
		// self.movetype = cu_MOVETYPE_PUSH;
		QSETF(G->self, fld::movetype, 808754, G->AID_PLASMA_);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.think = cu_explobox_drop;
	QSETI(G->self, fld::think, 808757, G->cu_explobox_drop);
	// self.nextthink = time + 0.1;
	QSETF(G->self, fld::nextthink, 808760, G->time + 0.100000001f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_explobox.qc:214
void cu_explobox_drop ()
{
	QCPP_ENTERF(22602, 13);
	glm::vec3 cu_bottom;
	// vector cu_bottom = self.origin + (self.mins + self.maxs) / 2;
	cu_bottom = E(G->self)->origin + ((E(G->self)->mins + E(G->self)->maxs) * 0.5f);
	// cu_bottom_z = self.origin_z;
	cu_bottom.z = E(G->self)->origin.z;
	// traceline(cu_bottom, cu_bottom + '0 0 -512', cu_TRUE, self);
	QBUILTIN(qb::traceline, cu_bottom, cu_bottom + glm::vec3(0.0f, 0.0f, -512.0f), G->TRUE_, G->self);
	// if (trace_allsolid || trace_fraction == 1.0 || trace_fraction == 0.0)
	if ((G->trace_allsolid || (G->trace_fraction == 1.0f)) || (G->trace_fraction == 0.0f))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_bottom = self.origin;
	cu_bottom = E(G->self)->origin;
	// cu_bottom_z = trace_endpos_z;
	cu_bottom.z = G->trace_endpos.z;
	// setorigin(self, cu_bottom);
	QBUILTIN(qb::setorigin, G->self, cu_bottom);
	// self.movetype = cu_MOVETYPE_PUSH;
	QSETF(G->self, fld::movetype, 808788, G->AID_PLASMA_);
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22603, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.solid = cu_SOLID_BSP;
	QSETF(G->self, fld::solid, 808795, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// cu_precache_model_safe ("maps/b_explob.bsp");
	qc::cu_precache_model_safe(QSTR(56719, "maps/b_explob.bsp"));
	// setmodel (self, "maps/b_explob.bsp");
	QBUILTIN(qb::setmodel, G->self, QSTR(56719, "maps/b_explob.bsp"));
	// self.dmg = cu_zeroconvertdefault(self.dmg,150);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->dmg, 150.0f);
	QSETF(G->self, fld::dmg, 808805, F(OFS_RETURN));
	// cu_explobox_setup();
	qc::cu_explobox_setup();
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22604, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.solid = cu_SOLID_BSP;
	QSETF(G->self, fld::solid, 808813, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// cu_precache_model2_safe ("maps/b_exbox2.bsp");
	qc::cu_precache_model2_safe(QSTR(56721, "maps/b_exbox2.bsp"));
	// setmodel (self, "maps/b_exbox2.bsp");
	QBUILTIN(qb::setmodel, G->self, QSTR(56721, "maps/b_exbox2.bsp"));
	// self.dmg = cu_zeroconvertdefault(self.dmg,100);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->dmg, 100.0f);
	QSETF(G->self, fld::dmg, 808823, F(OFS_RETURN));
	// cu_explobox_setup();
	qc::cu_explobox_setup();
	// }
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(22605, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.solid = cu_SOLID_BSP;
	QSETF(G->self, fld::solid, 808831, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self,self.model);
	QBUILTIN(qb::setmodel, G->self, QF(E(G->self)->model));
	// self.dmg = cu_zeroconvertdefault(self.dmg,150);
	F(OFS_RETURN) = qc::cu_zeroconvertdefault(E(G->self)->dmg, 150.0f);
	QSETF(G->self, fld::dmg, 808839, F(OFS_RETURN));
	// cu_bmodel_lightstyle(self, 1);
	qc::cu_bmodel_lightstyle(G->self, 1.0f);
	// cu_explobox_setup();
	qc::cu_explobox_setup();
	// }
	QCPP_LEAVE(); return;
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
