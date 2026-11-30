// cu_item_weap_ammo.cpp -- the game code of QuakeC's copper/cu_item_weap_ammo.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int ammo_shells = 54;
constexpr int ammo_nails = 55;
constexpr int ammo_rockets = 56;
constexpr int ammo_cells = 57;
constexpr int killtarget = 459;
constexpr int target = 90;
constexpr int cu_target2 = 4275;
constexpr int cu_target3 = 4276;
constexpr int cu_target4 = 4277;
constexpr int items = 58;
constexpr int cu_type = 4339;
constexpr int touch = 42;
constexpr int wait = 511;
constexpr int netname = 74;
constexpr int weapon = 50;
constexpr int spawnflags = 89;
} // namespace fld
namespace qb
{
constexpr int setsize = 5;
constexpr int setmodel = 4;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_item_weap_ammo.qc:17
void cu_bound_ammo (int cu_e)
{
	QCPP_ENTERF(21992, 3);
	// cu_e.ammo_shells = cu_min(cu_e.ammo_shells, cu_MAX_AMMO_SHELLS);
	F(OFS_RETURN) = qc::cu_min(E(cu_e)->ammo_shells, G->VR_SHOVE_MINSPEED_);
	QSETF(cu_e, fld::ammo_shells, 789762, F(OFS_RETURN));
	// cu_e.ammo_nails = cu_min(cu_e.ammo_nails, cu_MAX_AMMO_NAILS);
	F(OFS_RETURN) = qc::cu_min(E(cu_e)->ammo_nails, G->MAX_CHARMER_DISTANCE_);
	QSETF(cu_e, fld::ammo_nails, 789767, F(OFS_RETURN));
	// cu_e.ammo_rockets = cu_min(cu_e.ammo_rockets, cu_MAX_AMMO_ROCKETS);
	F(OFS_RETURN) = qc::cu_min(E(cu_e)->ammo_rockets, G->VR_SHOVE_MINSPEED_);
	QSETF(cu_e, fld::ammo_rockets, 789772, F(OFS_RETURN));
	// cu_e.ammo_cells = cu_min(cu_e.ammo_cells, cu_MAX_AMMO_CELLS);
	F(OFS_RETURN) = qc::cu_min(E(cu_e)->ammo_cells, G->VR_SHOVE_MINSPEED_);
	QSETF(cu_e, fld::ammo_cells, 789777, F(OFS_RETURN));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_item_weap_ammo.qc:30
void cu_weapon_touch_coop ()
{
	QCPP_ENTERF(21993, 1);
	// if (!coop) return;
	if (!QI(G->coop))
	{
		QCPP_LEAVE(); return;
	}
	// cu_activator = other;
	G->cu_activator = G->other;
	// cu_SUB_UseTargets();
	qc::cu_SUB_UseTargets();
	// self.killtarget = cu_string_null;
	QSETI(G->self, fld::killtarget, 789784, G->cu_string_null);
	// self.target = cu_string_null;
	QSETI(G->self, fld::target, 789786, G->cu_string_null);
	// self.cu_target2 = cu_string_null;
	QSETI(G->self, fld::cu_target2, 789788, G->cu_string_null);
	// self.cu_target3 = cu_string_null;
	QSETI(G->self, fld::cu_target3, 789790, G->cu_string_null);
	// self.cu_target4 = cu_string_null;
	QSETI(G->self, fld::cu_target4, 789792, G->cu_string_null);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_item_weap_ammo.qc:42
void cu_weapon_give (int cu_to)
{
	QCPP_ENTERF(21994, 27);
	float t0;
	// cu_to.items |= self.items;
	t0 = (float)((int)E(cu_to)->items | (int)E(G->self)->items);
	QSETF(cu_to, fld::items, 789798, t0);
	// cu_to.ammo_shells += self.ammo_shells;
	t0 = E(cu_to)->ammo_shells + E(G->self)->ammo_shells;
	QSETF(cu_to, fld::ammo_shells, 789803, t0);
	// cu_to.ammo_nails += self.ammo_nails;
	t0 = E(cu_to)->ammo_nails + E(G->self)->ammo_nails;
	QSETF(cu_to, fld::ammo_nails, 789808, t0);
	// cu_to.ammo_rockets += self.ammo_rockets;
	t0 = E(cu_to)->ammo_rockets + E(G->self)->ammo_rockets;
	QSETF(cu_to, fld::ammo_rockets, 789813, t0);
	// cu_to.ammo_cells += self.ammo_cells;
	t0 = E(cu_to)->ammo_cells + E(G->self)->ammo_cells;
	QSETF(cu_to, fld::ammo_cells, 789818, t0);
	// cu_bound_ammo(cu_to);
	qc::cu_bound_ammo(cu_to);
	// sprint (cu_to, "You got the ");
	qc::sprint(cu_to, QSTR(53930, "You got the "));
	// sprint (cu_to, self.netname);
	qc::sprint(cu_to, QI(QF(E(G->self)->netname)));
	// sprint (cu_to, "\n");
	qc::sprint(cu_to, QSTR(53510, "\n"));
	// sound (cu_to, cu_CHAN_ITEM, "weapons/pkup.wav", 1, cu_ATTN_NORM);
	qc::sound(cu_to, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(53931, "weapons/pkup.wav"), 1.0f, G->TRUE_);
	// stuffcmd (cu_to, "bf\n");
	qc::stuffcmd(cu_to, QSTR(53897, "bf\n"));
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_item_weap_ammo.qc:65
void cu_weapon_touch ()
{
	QCPP_ENTERF(21995, 1);
	float cu_nsw = F(77341); // (read before written on a path: the VM's slot)
	float cu_leave, t0;
	int cu_pl;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (deathmatch == 2 || deathmatch == 3 || coop > 1)
	t0 = (G->deathmatch == 2.0f) || (G->deathmatch == 3.0f);
	if (t0 || (G->coop > 1.0f))
	{
		// cu_leave = 1;
		cu_leave = 1.0f;
		// else
		// cu_leave = 0;
	}
	else
	{
		cu_leave = 0.0f;
		// if (cu_leave)
	}
	if (cu_leave != 0.0f)
	{
		// if ((other.items & self.items) == self.items) // already have it
		t0 = (float)((int)E(G->other)->items & (int)E(G->self)->items);
		if (t0 == E(G->self)->items)
		{
			// cu_weapon_touch_coop();
			qc::cu_weapon_touch_coop();
			// return;
			QCPP_LEAVE(); return;
		}
		// if (self.items & other.items) cu_nsw = cu_TRUE;
	}
	if ((float)((int)E(G->self)->items & (int)E(G->other)->items) != 0.0f)
	{
		cu_nsw = G->TRUE_;
	}
	// cu_weapon_give(other);
	qc::cu_weapon_give(G->other);
	// if (cu_nsw)
	if (cu_nsw != 0.0f)
	{
		// cu_SUB_CallAsSelf(cu_W_ResetWeaponState, other);
		qc::cu_SUB_CallAsSelf(G->cu_W_ResetWeaponState, G->other);
		// else
		// cu_W_BetterWeapon(other, self.items);
	}
	else
	{
		qc::cu_W_BetterWeapon(G->other, E(G->self)->items);
		// if (coop == 1)
	}
	if (G->coop == 1.0f)
	{
		// entity cu_pl = cu_get_next_client(other);
		cu_pl = qc::cu_get_next_client(G->other);
		// while (cu_pl != other)
		for (;;)
		{
			QCPP_LOOP(2);
			if (!(cu_pl != G->other)) break;
			// cu_weapon_give(cu_pl);
			qc::cu_weapon_give(cu_pl);
			// cu_pl = cu_get_next_client(cu_pl);
			cu_pl = qc::cu_get_next_client(cu_pl);
		}
		// }
	}
	// if (cu_leave)
	if (cu_leave != 0.0f)
	{
		// cu_weapon_touch_coop();
		qc::cu_weapon_touch_coop();
		// return;
		QCPP_LEAVE(); return;
	}
	// cu_ItemTouched();
	qc::cu_ItemTouched();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_item_weap_ammo.qc:119
void cu_StartWeapon ()
{
	QCPP_ENTERF(21996, 8);
	// self.cu_type = "weapon";
	QSETI(G->self, fld::cu_type, 789900, QSTR(54574, "weapon"));
	// self.touch = cu_weapon_touch;
	QSETI(G->self, fld::touch, 789902, G->cu_weapon_touch);
	// setsize (self, '-16 -16 0', '16 16 56');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 56.0f));
	// if (deathmatch == 1)
	if (G->deathmatch == 1.0f)
	{
		// self.wait = 30;
		QSETF(G->self, fld::wait, 789910, 30.0f);
	}
	// cu_StartItem ();
	qc::cu_StartItem();
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED weapon_shotgun (0 0 1) (-16 -16 0) (16 16 56) ? ? SUSPENDED
Shotgun.

Keys:
"target/2/3/4/k" - entity to trigger when picked up
"targetname" - will not spawn until triggered
"wait" - will respawn after 'wait' seconds. fires targets every time.
"count" - limit number of times to respawn
*/
// copper/cu_item_weap_ammo.qc:150
void cu_weapon_shotgun ()
{
	QCPP_ENTERF(21997, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_precache_model3 ("progs/g_shotgn.mdl");
	qc::cu_precache_model3(QSTR(75733, "progs/g_shotgn.mdl"));
	// setmodel (self, "progs/g_shotgn.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(75733, "progs/g_shotgn.mdl"));
	// self.items = cu_IT_SHOTGUN;
	QSETF(G->self, fld::items, 789923, G->TRUE_);
	// self.ammo_shells = 5;
	QSETF(G->self, fld::ammo_shells, 789925, 5.0f);
	// self.netname = "Shotgun";
	QSETI(G->self, fld::netname, 789927, QSTR(54095, "Shotgun"));
	// cu_StartWeapon();
	qc::cu_StartWeapon();
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED weapon_supershotgun (0 0 1) (-16 -16 0) (16 16 56) ? ? SUSPENDED
Double-barreled shotgun.

Keys:
"target/2/3/4/k" - entity to trigger when picked up
"targetname" - will not spawn until triggered
"wait" - will respawn after 'wait' seconds. fires targets every time.
"count" - limit number of times to respawn
*/
// copper/cu_item_weap_ammo.qc:175
void cu_weapon_supershotgun ()
{
	QCPP_ENTERF(21998, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_precache_model_safe ("progs/g_shot.mdl");
	qc::cu_precache_model_safe(QSTR(53941, "progs/g_shot.mdl"));
	// setmodel (self, "progs/g_shot.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(53941, "progs/g_shot.mdl"));
	// self.items = cu_IT_SUPER_SHOTGUN;
	QSETF(G->self, fld::items, 789940, G->VR_ATT_DAGGER_);
	// self.ammo_shells = 10;
	QSETF(G->self, fld::ammo_shells, 789942, 10.0f);
	// self.netname = "Double-barreled Shotgun";
	QSETI(G->self, fld::netname, 789944, QSTR(75734, "Double-barreled Shotgun"));
	// cu_StartWeapon();
	qc::cu_StartWeapon();
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED weapon_nailgun (0 0 1) (-16 -16 0) (16 16 56) ? ? SUSPENDED
Nailgun.

Keys:
"target/2/3/4/k" - entity to trigger when picked up
"targetname" - will not spawn until triggered
"wait" - will respawn after 'wait' seconds. fires targets every time.
"count" - limit number of times to respawn
*/
// copper/cu_item_weap_ammo.qc:199
void cu_weapon_nailgun ()
{
	QCPP_ENTERF(21999, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_precache_model_safe ("progs/g_nail.mdl");
	qc::cu_precache_model_safe(QSTR(53942, "progs/g_nail.mdl"));
	// setmodel (self, "progs/g_nail.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(53942, "progs/g_nail.mdl"));
	// self.items = cu_IT_NAILGUN;
	QSETF(G->self, fld::items, 789957, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ammo_nails = 30;
	QSETF(G->self, fld::ammo_nails, 789959, 30.0f);
	// self.netname = "Nailgun";
	QSETI(G->self, fld::netname, 789961, QSTR(54102, "Nailgun"));
	// cu_StartWeapon();
	qc::cu_StartWeapon();
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED weapon_supernailgun (0 0 1) (-16 -16 0) (16 16 56) ? ? SUSPENDED
Perforator (Super Nailgun).

Keys:
"target/2/3/4/k" - entity to trigger when picked up
"targetname" - will not spawn until triggered
"wait" - will respawn after 'wait' seconds. fires targets every time.
"count" - limit number of times to respawn
*/
// copper/cu_item_weap_ammo.qc:223
void cu_weapon_supernailgun ()
{
	QCPP_ENTERF(22000, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_precache_model_safe ("progs/g_nail2.mdl");
	qc::cu_precache_model_safe(QSTR(53943, "progs/g_nail2.mdl"));
	// setmodel (self, "progs/g_nail2.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(53943, "progs/g_nail2.mdl"));
	// self.items = cu_IT_SUPER_NAILGUN;
	QSETF(G->self, fld::items, 789974, G->FL_CLIENT_);
	// self.ammo_nails = 30;
	QSETF(G->self, fld::ammo_nails, 789976, 30.0f);
	// self.netname = "Perforator";
	QSETI(G->self, fld::netname, 789978, QSTR(75735, "Perforator"));
	// cu_StartWeapon();
	qc::cu_StartWeapon();
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED weapon_grenadelauncher (0 0 1) (-16 -16 0) (16 16 56) ? ? SUSPENDED
Grenade Launcher.

Keys:
"target/2/3/4/k" - entity to trigger when picked up
"targetname" - will not spawn until triggered
"wait" - will respawn after 'wait' seconds. fires targets every time.
"count" - limit number of times to respawn
*/
// copper/cu_item_weap_ammo.qc:247
void cu_weapon_grenadelauncher ()
{
	QCPP_ENTERF(22001, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_precache_model_safe ("progs/g_rock.mdl");
	qc::cu_precache_model_safe(QSTR(53944, "progs/g_rock.mdl"));
	// setmodel (self, "progs/g_rock.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(53944, "progs/g_rock.mdl"));
	// self.items = cu_IT_GRENADE_LAUNCHER;
	QSETF(G->self, fld::items, 789991, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	// self.ammo_rockets = 5;
	QSETF(G->self, fld::ammo_rockets, 789993, 5.0f);
	// self.netname = "Grenade Launcher";
	QSETI(G->self, fld::netname, 789995, QSTR(54110, "Grenade Launcher"));
	// cu_StartWeapon();
	qc::cu_StartWeapon();
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED weapon_rocketlauncher (0 0 1) (-16 -16 0) (16 16 56) ? ? SUSPENDED
Rocket Launcher.

Keys:
"target/2/3/4/k" - entity to trigger when picked up
"targetname" - will not spawn until triggered
"wait" - will respawn after 'wait' seconds. fires targets every time.
"count" - limit number of times to respawn
*/
// copper/cu_item_weap_ammo.qc:271
void cu_weapon_rocketlauncher ()
{
	QCPP_ENTERF(22002, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_precache_model_safe ("progs/g_rock2.mdl");
	qc::cu_precache_model_safe(QSTR(53945, "progs/g_rock2.mdl"));
	// setmodel (self, "progs/g_rock2.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(53945, "progs/g_rock2.mdl"));
	// self.items = cu_IT_ROCKET_LAUNCHER;
	QSETF(G->self, fld::items, 790008, G->FL_MONSTER_);
	// self.ammo_rockets = 5;
	QSETF(G->self, fld::ammo_rockets, 790010, 5.0f);
	// self.netname = "Rocket Launcher";
	QSETI(G->self, fld::netname, 790012, QSTR(54116, "Rocket Launcher"));
	// cu_StartWeapon();
	qc::cu_StartWeapon();
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED weapon_lightning (0 0 1) (-16 -16 0) (16 16 56) ? ? SUSPENDED
Thunderbolt Cannon.

Keys:
"target/2/3/4/k" - entity to trigger when picked up
"targetname" - will not spawn until triggered
"wait" - will respawn after 'wait' seconds. fires targets every time.
"count" - limit number of times to respawn
*/
// copper/cu_item_weap_ammo.qc:296
void cu_weapon_lightning ()
{
	QCPP_ENTERF(22003, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_precache_model_safe ("progs/g_light.mdl");
	qc::cu_precache_model_safe(QSTR(53946, "progs/g_light.mdl"));
	// setmodel (self, "progs/g_light.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(53946, "progs/g_light.mdl"));
	// self.items = cu_IT_LIGHTNING;
	QSETF(G->self, fld::items, 790025, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	// self.ammo_cells = 12;
	QSETF(G->self, fld::ammo_cells, 790027, 12.0f);
	// self.netname = "Thunderbolt";
	QSETI(G->self, fld::netname, 790029, QSTR(54121, "Thunderbolt"));
	// cu_StartWeapon();
	qc::cu_StartWeapon();
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED weapon_axe (0 0 1) (-16 -16 0) (16 16 56) ? ? SUSPENDED
The axe, should you happen to make the player start without one.

Keys:
"target/2/3/4/k" - entity to trigger when picked up
"targetname" - will not spawn until triggered
"wait" - will respawn after 'wait' seconds. fires targets every time.
"count" - limit number of times to respawn
*/
// copper/cu_item_weap_ammo.qc:319
void cu_weapon_axe ()
{
	QCPP_ENTERF(22004, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_precache_model_safe ("progs/g_axe.mdl");
	qc::cu_precache_model_safe(QSTR(66920, "progs/g_axe.mdl"));
	// setmodel (self, "progs/g_axe.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(66920, "progs/g_axe.mdl"));
	// self.items = cu_IT_AXE;
	QSETF(G->self, fld::items, 790042, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	// self.netname = "Axe";
	QSETI(G->self, fld::netname, 790044, QSTR(54088, "Axe"));
	// cu_StartWeapon();
	qc::cu_StartWeapon();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_item_weap_ammo.qc:337
void cu_ammo_touch ()
{
	QCPP_ENTERF(22005, 1);
	float t0;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ammo_shells)
	if (E(G->self)->ammo_shells != 0.0f)
	{
		// if (other.ammo_shells < cu_MAX_AMMO_SHELLS)
		if (E(G->other)->ammo_shells < G->VR_SHOVE_MINSPEED_)
		{
			// other.ammo_shells += self.ammo_shells;
			t0 = E(G->other)->ammo_shells + E(G->self)->ammo_shells;
			QSETF(G->other, fld::ammo_shells, 790061, t0);
			// else return;
			goto s790107;
		}
		QCPP_LEAVE(); return;
	}
	// else if (self.ammo_nails)
	if (E(G->self)->ammo_nails != 0.0f)
	{
		// if (other.ammo_nails < cu_MAX_AMMO_NAILS)
		if (E(G->other)->ammo_nails < G->MAX_CHARMER_DISTANCE_)
		{
			// other.ammo_nails += self.ammo_nails;
			t0 = E(G->other)->ammo_nails + E(G->self)->ammo_nails;
			QSETF(G->other, fld::ammo_nails, 790075, t0);
			// else return;
			goto s790107;
		}
		QCPP_LEAVE(); return;
	}
	// else if (self.ammo_rockets)
	if (E(G->self)->ammo_rockets != 0.0f)
	{
		// if (other.ammo_rockets < cu_MAX_AMMO_ROCKETS)
		if (E(G->other)->ammo_rockets < G->VR_SHOVE_MINSPEED_)
		{
			// other.ammo_rockets += self.ammo_rockets;
			t0 = E(G->other)->ammo_rockets + E(G->self)->ammo_rockets;
			QSETF(G->other, fld::ammo_rockets, 790089, t0);
			// else return;
			goto s790107;
		}
		QCPP_LEAVE(); return;
	}
	// else if (self.ammo_cells)
	if (E(G->self)->ammo_cells != 0.0f)
	{
		// if (other.ammo_cells < cu_MAX_AMMO_CELLS)
		if (E(G->other)->ammo_cells < G->VR_SHOVE_MINSPEED_)
		{
			// other.ammo_cells += self.ammo_cells;
			t0 = E(G->other)->ammo_cells + E(G->self)->ammo_cells;
			QSETF(G->other, fld::ammo_cells, 790103, t0);
			// else return;
		}
		else
		{
			QCPP_LEAVE(); return;
			// cu_bound_ammo(other);
		}
	}
s790107:
	qc::cu_bound_ammo(G->other);
	// sprint (other, "You got the ");
	qc::sprint(G->other, QSTR(53930, "You got the "));
	// sprint (other, self.netname);
	qc::sprint(G->other, QI(QF(E(G->self)->netname)));
	// sprint (other, "\n");
	qc::sprint(G->other, QSTR(53510, "\n"));
	// sound (other, cu_CHAN_ITEM, "weapons/lock4.wav", 1, cu_ATTN_NORM);
	qc::sound(G->other, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(53947, "weapons/lock4.wav"), 1.0f, G->TRUE_);
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other, QSTR(53897, "bf\n"));
	// if (!self.weapon)
	if (!QI(E(G->self)->weapon))
	{
		// cu_SUB_CallAsSelf(cu_W_SelectBestWeapon, other);
		qc::cu_SUB_CallAsSelf(G->cu_W_SelectBestWeapon, G->other);
		// else
		// cu_SUB_CallAsSelf(cu_W_SetCurrentAmmo, other);
	}
	else
	{
		qc::cu_SUB_CallAsSelf(G->cu_W_SetCurrentAmmo, G->other);
		// cu_ItemTouched();
	}
	qc::cu_ItemTouched();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_item_weap_ammo.qc:391
void cu_StartAmmo ()
{
	QCPP_ENTERF(22006, 6);
	// self.cu_type = "ammo";
	QSETI(G->self, fld::cu_type, 790138, QSTR(53584, "ammo"));
	// setsize (self, '0 0 0', '32 32 56');
	QBUILTIN(qb::setsize, G->self, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(32.0f, 32.0f, 56.0f));
	// self.touch = cu_ammo_touch;
	QSETI(G->self, fld::touch, 790144, G->cu_ammo_touch);
	// if (deathmatch == 1)
	if (G->deathmatch == 1.0f)
	{
		// self.wait = 30;
		QSETF(G->self, fld::wait, 790148, 30.0f);
	}
	// if (deathmatch == 3)
	if (G->deathmatch == 3.0f)
	{
		// self.wait = 15;
		QSETF(G->self, fld::wait, 790152, 15.0f);
	}
	// cu_StartItem ();
	qc::cu_StartItem();
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED item_shells (0 .5 .5) (0 0 0) (32 32 32) BIG ? SUSPENDED
20 shells for both Shotgun and SuperShotgun.

Flags:
"big" gives 40 instead of 20

Keys:
"target/2/3/4/k" - entity to trigger when picked up
"targetname" - will not spawn until triggered
"wait" - will respawn after 'wait' seconds. fires targets every time.
"count" - limit number of times to respawn
*/
// copper/cu_item_weap_ammo.qc:429
void cu_item_shells ()
{
	QCPP_ENTERF(22007, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & cu_ITEM_AMMO_BIG)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.ammo_shells = 40;
		QSETF(G->self, fld::ammo_shells, 790164, 40.0f);
		// cu_precache_model_safe ("progs/m_shell2.mdl");
		qc::cu_precache_model_safe(QSTR(75736, "progs/m_shell2.mdl"));
		// setmodel (self, "progs/m_shell2.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(75736, "progs/m_shell2.mdl"));
		// else
		// self.ammo_shells = 20;
	}
	else
	{
		QSETF(G->self, fld::ammo_shells, 790172, 20.0f);
		// cu_precache_model_safe ("progs/m_shell1.mdl");
		qc::cu_precache_model_safe(QSTR(75737, "progs/m_shell1.mdl"));
		// setmodel (self, "progs/m_shell1.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(75737, "progs/m_shell1.mdl"));
		// self.weapon = 1;
	}
	QSETF(G->self, fld::weapon, 790179, 1.0f);
	// self.netname = "shells";
	QSETI(G->self, fld::netname, 790181, QSTR(54056, "shells"));
	// cu_StartAmmo();
	qc::cu_StartAmmo();
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED item_spikes (0 .5 .5) (0 0 0) (32 32 32) BIG ? SUSPENDED
25 ammo points (spikes) for Perforator and Super Perforator.

Flags:
"big" gives 50 instead of 25

Keys:
"target/2/3/4/k" - entity to trigger when picked up
"targetname" - will not spawn until triggered
"wait" - will respawn after 'wait' seconds. fires targets every time.
"count" - limit number of times to respawn
*/
// copper/cu_item_weap_ammo.qc:470
void cu_item_spikes ()
{
	QCPP_ENTERF(22008, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & cu_ITEM_AMMO_BIG)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.ammo_nails = 50;
		QSETF(G->self, fld::ammo_nails, 790193, 50.0f);
		// cu_precache_model_safe ("progs/m_nails2.mdl");
		qc::cu_precache_model_safe(QSTR(75738, "progs/m_nails2.mdl"));
		// setmodel (self, "progs/m_nails2.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(75738, "progs/m_nails2.mdl"));
		// else
		// self.ammo_nails = 25;
	}
	else
	{
		QSETF(G->self, fld::ammo_nails, 790201, 25.0f);
		// cu_precache_model_safe ("progs/m_nails1.mdl");
		qc::cu_precache_model_safe(QSTR(75739, "progs/m_nails1.mdl"));
		// setmodel (self, "progs/m_nails1.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(75739, "progs/m_nails1.mdl"));
		// self.weapon = 2;
	}
	QSETF(G->self, fld::weapon, 790208, 2.0f);
	// self.netname = "nails";
	QSETI(G->self, fld::netname, 790210, QSTR(54057, "nails"));
	// cu_StartAmmo();
	qc::cu_StartAmmo();
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED item_rockets (0 .5 .5) (0 0 0) (32 32 32) BIG ? SUSPENDED
4 ammo points (rockets) for the Rocket/Grenade Launcher.

Flags:
"big" gives 8 instead of 4
    
Keys:
"target/2/3/4/k" - entity to trigger when picked up
"targetname" - will not spawn until triggered
"wait" - will respawn after 'wait' seconds. fires targets every time.
"count" - limit number of times to respawn
*/
// copper/cu_item_weap_ammo.qc:512
void cu_item_rockets ()
{
	QCPP_ENTERF(22009, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & cu_ITEM_AMMO_BIG)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.ammo_rockets = 8;
		QSETF(G->self, fld::ammo_rockets, 790222, 8.0f);
		// cu_precache_model_safe ("progs/m_rock2.mdl");
		qc::cu_precache_model_safe(QSTR(75740, "progs/m_rock2.mdl"));
		// setmodel (self, "progs/m_rock2.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(75740, "progs/m_rock2.mdl"));
		// else
		// self.ammo_rockets = 4;
	}
	else
	{
		QSETF(G->self, fld::ammo_rockets, 790230, 4.0f);
		// cu_precache_model_safe ("progs/m_rock1.mdl");
		qc::cu_precache_model_safe(QSTR(75741, "progs/m_rock1.mdl"));
		// setmodel (self, "progs/m_rock1.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(75741, "progs/m_rock1.mdl"));
		// self.weapon = 3;
	}
	QSETF(G->self, fld::weapon, 790237, 3.0f);
	// self.netname = "rockets";
	QSETI(G->self, fld::netname, 790239, QSTR(54058, "rockets"));
	// cu_StartAmmo();
	qc::cu_StartAmmo();
	// }
	QCPP_LEAVE(); return;
}

/*cu:QUAKED item_cells (0 .5 .5) (0 0 0) (32 32 32) BIG ? SUSPENDED
6 ammo points (cells) for the  Thunderbolt (Lightning).

Flags:
"big" gives 12 instead of 6
    
Keys:
"target/2/3/4/k" - entity to trigger when picked up
"targetname" - will not spawn until triggered
"wait" - will respawn after 'wait' seconds. fires targets every time.
"count" - limit number of times to respawn
*/
// copper/cu_item_weap_ammo.qc:554
void cu_item_cells ()
{
	QCPP_ENTERF(22010, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & cu_ITEM_AMMO_BIG)
	if ((float)((int)E(G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.ammo_cells = 12;
		QSETF(G->self, fld::ammo_cells, 790251, 12.0f);
		// cu_precache_model_safe ("progs/m_cells2.mdl");
		qc::cu_precache_model_safe(QSTR(75742, "progs/m_cells2.mdl"));
		// setmodel (self, "progs/m_cells2.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(75742, "progs/m_cells2.mdl"));
		// else
		// self.ammo_cells = 6;
	}
	else
	{
		QSETF(G->self, fld::ammo_cells, 790259, 6.0f);
		// cu_precache_model_safe ("progs/m_cells1.mdl");
		qc::cu_precache_model_safe(QSTR(75743, "progs/m_cells1.mdl"));
		// setmodel (self, "progs/m_cells1.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(75743, "progs/m_cells1.mdl"));
		// self.weapon = 4;
	}
	QSETF(G->self, fld::weapon, 790266, 4.0f);
	// self.netname = "cells";
	QSETI(G->self, fld::netname, 790268, QSTR(54059, "cells"));
	// cu_StartAmmo();
	qc::cu_StartAmmo();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_item_weap_ammo.qc:580
void cu_item_weapon ()
{
	QCPP_ENTERF(22011, 9);
	float cu_WEAPON_SHOTGUN, cu_WEAPON_ROCKET, cu_WEAPON_SPIKES, cu_WEAPON_BIG, cu_oldflags;
	// float cu_WEAPON_SHOTGUN = 1;
	cu_WEAPON_SHOTGUN = 1.0f;
	// float cu_WEAPON_ROCKET = 2;
	cu_WEAPON_ROCKET = 2.0f;
	// float cu_WEAPON_SPIKES = 4;
	cu_WEAPON_SPIKES = 4.0f;
	// float cu_WEAPON_BIG = 8;
	cu_WEAPON_BIG = 8.0f;
	// cu_oldflags = self.spawnflags & 15;
	cu_oldflags = (float)((int)E(G->self)->spawnflags & (int)15.0f);
	// self.spawnflags = cu_not(self.spawnflags, 15);
	F(OFS_RETURN) = qc::cu_not(E(G->self)->spawnflags, 15.0f);
	QSETF(G->self, fld::spawnflags, 790281, F(OFS_RETURN));
	// if (cu_oldflags & cu_WEAPON_BIG)
	if ((float)((int)cu_oldflags & (int)cu_WEAPON_BIG) != 0.0f)
	{
		// self.spawnflags = self.spawnflags | cu_ITEM_AMMO_BIG;
		QSETF(G->self, fld::spawnflags, 790288, (float)((int)E(G->self)->spawnflags | (int)G->TRUE_));
	}
	// if (cu_oldflags & cu_WEAPON_SHOTGUN)
	if ((float)((int)cu_oldflags & (int)cu_WEAPON_SHOTGUN) != 0.0f)
	{
		// cu_item_shells();
		qc::cu_item_shells();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (cu_oldflags & cu_WEAPON_SPIKES)
	if ((float)((int)cu_oldflags & (int)cu_WEAPON_SPIKES) != 0.0f)
	{
		// cu_item_spikes();
		qc::cu_item_spikes();
		// };
		QCPP_LEAVE(); return;
	}
	// else if (cu_oldflags & cu_WEAPON_ROCKET)
	if ((float)((int)cu_oldflags & (int)cu_WEAPON_ROCKET) != 0.0f)
	{
		// cu_item_rockets();
		qc::cu_item_rockets();
	}
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_bound_ammo ()
{
	float *const qg = qcvm->globals;
	qc::cu_bound_ammo (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_weapon_touch_coop ()
{
	float *const qg = qcvm->globals;
	qc::cu_weapon_touch_coop ();
	QCPP_DONEG();
}
void cu_weapon_give ()
{
	float *const qg = qcvm->globals;
	qc::cu_weapon_give (I(OFS_PARM0));
	QCPP_DONEG();
}
void cu_weapon_touch ()
{
	float *const qg = qcvm->globals;
	qc::cu_weapon_touch ();
	QCPP_DONEG();
}
void cu_StartWeapon ()
{
	float *const qg = qcvm->globals;
	qc::cu_StartWeapon ();
	QCPP_DONEG();
}
void cu_weapon_shotgun ()
{
	float *const qg = qcvm->globals;
	qc::cu_weapon_shotgun ();
	QCPP_DONEG();
}
void cu_weapon_supershotgun ()
{
	float *const qg = qcvm->globals;
	qc::cu_weapon_supershotgun ();
	QCPP_DONEG();
}
void cu_weapon_nailgun ()
{
	float *const qg = qcvm->globals;
	qc::cu_weapon_nailgun ();
	QCPP_DONEG();
}
void cu_weapon_supernailgun ()
{
	float *const qg = qcvm->globals;
	qc::cu_weapon_supernailgun ();
	QCPP_DONEG();
}
void cu_weapon_grenadelauncher ()
{
	float *const qg = qcvm->globals;
	qc::cu_weapon_grenadelauncher ();
	QCPP_DONEG();
}
void cu_weapon_rocketlauncher ()
{
	float *const qg = qcvm->globals;
	qc::cu_weapon_rocketlauncher ();
	QCPP_DONEG();
}
void cu_weapon_lightning ()
{
	float *const qg = qcvm->globals;
	qc::cu_weapon_lightning ();
	QCPP_DONEG();
}
void cu_weapon_axe ()
{
	float *const qg = qcvm->globals;
	qc::cu_weapon_axe ();
	QCPP_DONEG();
}
void cu_ammo_touch ()
{
	float *const qg = qcvm->globals;
	qc::cu_ammo_touch ();
	QCPP_DONEG();
}
void cu_StartAmmo ()
{
	float *const qg = qcvm->globals;
	qc::cu_StartAmmo ();
	QCPP_DONEG();
}
void cu_item_shells ()
{
	float *const qg = qcvm->globals;
	qc::cu_item_shells ();
	QCPP_DONEG();
}
void cu_item_spikes ()
{
	float *const qg = qcvm->globals;
	qc::cu_item_spikes ();
	QCPP_DONEG();
}
void cu_item_rockets ()
{
	float *const qg = qcvm->globals;
	qc::cu_item_rockets ();
	QCPP_DONEG();
}
void cu_item_cells ()
{
	float *const qg = qcvm->globals;
	qc::cu_item_cells ();
	QCPP_DONEG();
}
void cu_item_weapon ()
{
	float *const qg = qcvm->globals;
	qc::cu_item_weapon ();
	QCPP_DONEG();
}
} // namespace qct
