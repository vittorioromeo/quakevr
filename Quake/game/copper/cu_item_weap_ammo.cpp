// cu_item_weap_ammo.cpp -- the game code of QuakeC's copper/cu_item_weap_ammo.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_item_weap_ammo.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
constexpr int setsize = 5;
constexpr int setmodel = 4;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_bound_ammo = 21992;
constexpr int cu_weapon_touch_coop = 21993;
constexpr int cu_weapon_give = 21994;
constexpr int cu_weapon_touch = 21995;
constexpr int cu_StartWeapon = 21996;
constexpr int cu_weapon_shotgun = 21997;
constexpr int cu_weapon_supershotgun = 21998;
constexpr int cu_weapon_nailgun = 21999;
constexpr int cu_weapon_supernailgun = 22000;
constexpr int cu_weapon_grenadelauncher = 22001;
constexpr int cu_weapon_rocketlauncher = 22002;
constexpr int cu_weapon_lightning = 22003;
constexpr int cu_weapon_axe = 22004;
constexpr int cu_ammo_touch = 22005;
constexpr int cu_StartAmmo = 22006;
constexpr int cu_item_shells = 22007;
constexpr int cu_item_spikes = 22008;
constexpr int cu_item_rockets = 22009;
constexpr int cu_item_cells = 22010;
constexpr int cu_item_weapon = 22011;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// copper/cu_item_weap_ammo.qc:17
void cu_bound_ammo (int cu_e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_bound_ammo, 3);
	// cu_e.ammo_shells = cu_min(cu_e.ammo_shells, cu_MAX_AMMO_SHELLS);
	F(OFS_RETURN) = qc::cu_min(E(cu_e)->ammo_shells, G->VR_SHOVE_MINSPEED_);
	Ent (cu_e).set (&qfields::ammo_shells, F(OFS_RETURN));
	// cu_e.ammo_nails = cu_min(cu_e.ammo_nails, cu_MAX_AMMO_NAILS);
	F(OFS_RETURN) = qc::cu_min(E(cu_e)->ammo_nails, G->MAX_CHARMER_DISTANCE_);
	Ent (cu_e).set (&qfields::ammo_nails, F(OFS_RETURN));
	// cu_e.ammo_rockets = cu_min(cu_e.ammo_rockets, cu_MAX_AMMO_ROCKETS);
	F(OFS_RETURN) = qc::cu_min(E(cu_e)->ammo_rockets, G->VR_SHOVE_MINSPEED_);
	Ent (cu_e).set (&qfields::ammo_rockets, F(OFS_RETURN));
	// cu_e.ammo_cells = cu_min(cu_e.ammo_cells, cu_MAX_AMMO_CELLS);
	F(OFS_RETURN) = qc::cu_min(E(cu_e)->ammo_cells, G->VR_SHOVE_MINSPEED_);
	Ent (cu_e).set (&qfields::ammo_cells, F(OFS_RETURN));
	// }
}

// copper/cu_item_weap_ammo.qc:30
void cu_weapon_touch_coop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_weapon_touch_coop, 1);
	const Ent self = game::self ();
	// if (!coop) return;
	if (!QI(G->coop))
	{
		return;
	}
	// cu_activator = other;
	G->cu_activator = G->other;
	// cu_SUB_UseTargets();
	qc::cu_SUB_UseTargets();
	// self.killtarget = cu_string_null;
	self.set (&qfields::killtarget, G->cu_string_null);
	// self.target = cu_string_null;
	self.set (&qfields::target, G->cu_string_null);
	// self.cu_target2 = cu_string_null;
	self.set (&qfields::cu_target2, G->cu_string_null);
	// self.cu_target3 = cu_string_null;
	self.set (&qfields::cu_target3, G->cu_string_null);
	// self.cu_target4 = cu_string_null;
	self.set (&qfields::cu_target4, G->cu_string_null);
	// }
}

// copper/cu_item_weap_ammo.qc:42
void cu_weapon_give (int cu_to)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_weapon_give, 27);
	const Ent self = game::self ();
	float t0;
	// cu_to.items |= self.items;
	t0 = (float)((int)E(cu_to)->items | (int)self->items);
	Ent (cu_to).set (&qfields::items, t0);
	// cu_to.ammo_shells += self.ammo_shells;
	t0 = E(cu_to)->ammo_shells + self->ammo_shells;
	Ent (cu_to).set (&qfields::ammo_shells, t0);
	// cu_to.ammo_nails += self.ammo_nails;
	t0 = E(cu_to)->ammo_nails + self->ammo_nails;
	Ent (cu_to).set (&qfields::ammo_nails, t0);
	// cu_to.ammo_rockets += self.ammo_rockets;
	t0 = E(cu_to)->ammo_rockets + self->ammo_rockets;
	Ent (cu_to).set (&qfields::ammo_rockets, t0);
	// cu_to.ammo_cells += self.ammo_cells;
	t0 = E(cu_to)->ammo_cells + self->ammo_cells;
	Ent (cu_to).set (&qfields::ammo_cells, t0);
	// cu_bound_ammo(cu_to);
	qc::cu_bound_ammo(cu_to);
	// sprint (cu_to, "You got the ");
	qc::sprint(cu_to, QSTR(53930, "You got the "));
	// sprint (cu_to, self.netname);
	qc::sprint(cu_to, QI(self->netname.bits ()));
	// sprint (cu_to, "\n");
	qc::sprint(cu_to, QSTR(53510, "\n"));
	// sound (cu_to, cu_CHAN_ITEM, "weapons/pkup.wav", 1, cu_ATTN_NORM);
	qc::sound(cu_to, G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(53931, "weapons/pkup.wav"), 1.0f, G->TRUE_);
	// stuffcmd (cu_to, "bf\n");
	qc::stuffcmd(cu_to, QSTR(53897, "bf\n"));
	// }
}

// copper/cu_item_weap_ammo.qc:65
void cu_weapon_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_weapon_touch, 1);
	const Ent self = game::self ();
	float cu_nsw = F(77341); // (read before written on a path: the VM's slot)
	float cu_leave, t0;
	int cu_pl;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch();
	if (!QI(t0))
	{
		return;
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
		t0 = (float)((int)E(G->other)->items & (int)self->items);
		if (t0 == self->items)
		{
			// cu_weapon_touch_coop();
			qc::cu_weapon_touch_coop();
			// return;
			return;
		}
		// if (self.items & other.items) cu_nsw = cu_TRUE;
	}
	if ((float)((int)self->items & (int)E(G->other)->items) != 0.0f)
	{
		cu_nsw = G->TRUE_;
	}
	// cu_weapon_give(other);
	qc::cu_weapon_give(G->other.ofs ());
	// if (cu_nsw)
	if (cu_nsw != 0.0f)
	{
		// cu_SUB_CallAsSelf(cu_W_ResetWeaponState, other);
		qc::cu_SUB_CallAsSelf(G->cu_W_ResetWeaponState.num (), G->other.ofs ());
		// else
		// cu_W_BetterWeapon(other, self.items);
	}
	else
	{
		qc::cu_W_BetterWeapon(G->other.ofs (), self->items);
		// if (coop == 1)
	}
	if (G->coop == 1.0f)
	{
		// entity cu_pl = cu_get_next_client(other);
		cu_pl = qc::cu_get_next_client(G->other.ofs ());
		// while (cu_pl != other)
		for (;;)
		{
			frame.loop (2);
			if (!(cu_pl != G->other.ofs ())) break;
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
		return;
	}
	// cu_ItemTouched();
	qc::cu_ItemTouched();
	// }
}

// copper/cu_item_weap_ammo.qc:119
void cu_StartWeapon ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_StartWeapon, 8);
	const Ent self = game::self ();
	// self.cu_type = "weapon";
	self.set (&qfields::cu_type, game::Str (QSTR(54574, "weapon")));
	// self.touch = cu_weapon_touch;
	self.set (&qfields::touch, G->cu_weapon_touch);
	// setsize (self, '-16 -16 0', '16 16 56');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, 0.0f), glm::vec3(16.0f, 16.0f, 56.0f));
	// if (deathmatch == 1)
	if (G->deathmatch == 1.0f)
	{
		// self.wait = 30;
		self.set (&qfields::wait, 30.0f);
	}
	// cu_StartItem ();
	qc::cu_StartItem();
	// }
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_weapon_shotgun, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// cu_precache_model3 ("progs/g_shotgn.mdl");
	qc::cu_precache_model3(QSTR(75733, "progs/g_shotgn.mdl"));
	// setmodel (self, "progs/g_shotgn.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(75733, "progs/g_shotgn.mdl"));
	// self.items = cu_IT_SHOTGUN;
	self.set (&qfields::items, G->TRUE_);
	// self.ammo_shells = 5;
	self.set (&qfields::ammo_shells, 5.0f);
	// self.netname = "Shotgun";
	self.set (&qfields::netname, game::Str (QSTR(54095, "Shotgun")));
	// cu_StartWeapon();
	qc::cu_StartWeapon();
	// }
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_weapon_supershotgun, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// cu_precache_model_safe ("progs/g_shot.mdl");
	qc::cu_precache_model_safe(QSTR(53941, "progs/g_shot.mdl"));
	// setmodel (self, "progs/g_shot.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(53941, "progs/g_shot.mdl"));
	// self.items = cu_IT_SUPER_SHOTGUN;
	self.set (&qfields::items, G->VR_ATT_DAGGER_);
	// self.ammo_shells = 10;
	self.set (&qfields::ammo_shells, 10.0f);
	// self.netname = "Double-barreled Shotgun";
	self.set (&qfields::netname, game::Str (QSTR(75734, "Double-barreled Shotgun")));
	// cu_StartWeapon();
	qc::cu_StartWeapon();
	// }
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_weapon_nailgun, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// cu_precache_model_safe ("progs/g_nail.mdl");
	qc::cu_precache_model_safe(QSTR(53942, "progs/g_nail.mdl"));
	// setmodel (self, "progs/g_nail.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(53942, "progs/g_nail.mdl"));
	// self.items = cu_IT_NAILGUN;
	self.set (&qfields::items, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ammo_nails = 30;
	self.set (&qfields::ammo_nails, 30.0f);
	// self.netname = "Nailgun";
	self.set (&qfields::netname, game::Str (QSTR(54102, "Nailgun")));
	// cu_StartWeapon();
	qc::cu_StartWeapon();
	// }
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_weapon_supernailgun, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// cu_precache_model_safe ("progs/g_nail2.mdl");
	qc::cu_precache_model_safe(QSTR(53943, "progs/g_nail2.mdl"));
	// setmodel (self, "progs/g_nail2.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(53943, "progs/g_nail2.mdl"));
	// self.items = cu_IT_SUPER_NAILGUN;
	self.set (&qfields::items, G->FL_CLIENT_);
	// self.ammo_nails = 30;
	self.set (&qfields::ammo_nails, 30.0f);
	// self.netname = "Perforator";
	self.set (&qfields::netname, game::Str (QSTR(75735, "Perforator")));
	// cu_StartWeapon();
	qc::cu_StartWeapon();
	// }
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_weapon_grenadelauncher, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// cu_precache_model_safe ("progs/g_rock.mdl");
	qc::cu_precache_model_safe(QSTR(53944, "progs/g_rock.mdl"));
	// setmodel (self, "progs/g_rock.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(53944, "progs/g_rock.mdl"));
	// self.items = cu_IT_GRENADE_LAUNCHER;
	self.set (&qfields::items, G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
	// self.ammo_rockets = 5;
	self.set (&qfields::ammo_rockets, 5.0f);
	// self.netname = "Grenade Launcher";
	self.set (&qfields::netname, game::Str (QSTR(54110, "Grenade Launcher")));
	// cu_StartWeapon();
	qc::cu_StartWeapon();
	// }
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_weapon_rocketlauncher, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// cu_precache_model_safe ("progs/g_rock2.mdl");
	qc::cu_precache_model_safe(QSTR(53945, "progs/g_rock2.mdl"));
	// setmodel (self, "progs/g_rock2.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(53945, "progs/g_rock2.mdl"));
	// self.items = cu_IT_ROCKET_LAUNCHER;
	self.set (&qfields::items, G->FL_MONSTER_);
	// self.ammo_rockets = 5;
	self.set (&qfields::ammo_rockets, 5.0f);
	// self.netname = "Rocket Launcher";
	self.set (&qfields::netname, game::Str (QSTR(54116, "Rocket Launcher")));
	// cu_StartWeapon();
	qc::cu_StartWeapon();
	// }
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_weapon_lightning, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// cu_precache_model_safe ("progs/g_light.mdl");
	qc::cu_precache_model_safe(QSTR(53946, "progs/g_light.mdl"));
	// setmodel (self, "progs/g_light.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(53946, "progs/g_light.mdl"));
	// self.items = cu_IT_LIGHTNING;
	self.set (&qfields::items, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	// self.ammo_cells = 12;
	self.set (&qfields::ammo_cells, 12.0f);
	// self.netname = "Thunderbolt";
	self.set (&qfields::netname, game::Str (QSTR(54121, "Thunderbolt")));
	// cu_StartWeapon();
	qc::cu_StartWeapon();
	// }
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_weapon_axe, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// cu_precache_model_safe ("progs/g_axe.mdl");
	qc::cu_precache_model_safe(QSTR(66920, "progs/g_axe.mdl"));
	// setmodel (self, "progs/g_axe.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(66920, "progs/g_axe.mdl"));
	// self.items = cu_IT_AXE;
	self.set (&qfields::items, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	// self.netname = "Axe";
	self.set (&qfields::netname, game::Str (QSTR(54088, "Axe")));
	// cu_StartWeapon();
	qc::cu_StartWeapon();
	// }
}

// copper/cu_item_weap_ammo.qc:337
void cu_ammo_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ammo_touch, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_CheckValidTouch()) return;
	t0 = qc::cu_CheckValidTouch();
	if (!QI(t0))
	{
		return;
	}
	// if (self.ammo_shells)
	if (self->ammo_shells != 0.0f)
	{
		// if (other.ammo_shells < cu_MAX_AMMO_SHELLS)
		if (E(G->other)->ammo_shells < G->VR_SHOVE_MINSPEED_)
		{
			// other.ammo_shells += self.ammo_shells;
			t0 = E(G->other)->ammo_shells + self->ammo_shells;
			Ent (G->other).set (&qfields::ammo_shells, t0);
			// else return;
			goto s790107;
		}
		return;
	}
	// else if (self.ammo_nails)
	if (self->ammo_nails != 0.0f)
	{
		// if (other.ammo_nails < cu_MAX_AMMO_NAILS)
		if (E(G->other)->ammo_nails < G->MAX_CHARMER_DISTANCE_)
		{
			// other.ammo_nails += self.ammo_nails;
			t0 = E(G->other)->ammo_nails + self->ammo_nails;
			Ent (G->other).set (&qfields::ammo_nails, t0);
			// else return;
			goto s790107;
		}
		return;
	}
	// else if (self.ammo_rockets)
	if (self->ammo_rockets != 0.0f)
	{
		// if (other.ammo_rockets < cu_MAX_AMMO_ROCKETS)
		if (E(G->other)->ammo_rockets < G->VR_SHOVE_MINSPEED_)
		{
			// other.ammo_rockets += self.ammo_rockets;
			t0 = E(G->other)->ammo_rockets + self->ammo_rockets;
			Ent (G->other).set (&qfields::ammo_rockets, t0);
			// else return;
			goto s790107;
		}
		return;
	}
	// else if (self.ammo_cells)
	if (self->ammo_cells != 0.0f)
	{
		// if (other.ammo_cells < cu_MAX_AMMO_CELLS)
		if (E(G->other)->ammo_cells < G->VR_SHOVE_MINSPEED_)
		{
			// other.ammo_cells += self.ammo_cells;
			t0 = E(G->other)->ammo_cells + self->ammo_cells;
			Ent (G->other).set (&qfields::ammo_cells, t0);
			// else return;
		}
		else
		{
			return;
			// cu_bound_ammo(other);
		}
	}
s790107:
	qc::cu_bound_ammo(G->other.ofs ());
	// sprint (other, "You got the ");
	qc::sprint(G->other.ofs (), QSTR(53930, "You got the "));
	// sprint (other, self.netname);
	qc::sprint(G->other.ofs (), QI(self->netname.bits ()));
	// sprint (other, "\n");
	qc::sprint(G->other.ofs (), QSTR(53510, "\n"));
	// sound (other, cu_CHAN_ITEM, "weapons/lock4.wav", 1, cu_ATTN_NORM);
	qc::sound(G->other.ofs (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_, QSTR(53947, "weapons/lock4.wav"), 1.0f, G->TRUE_);
	// stuffcmd (other, "bf\n");
	qc::stuffcmd(G->other.ofs (), QSTR(53897, "bf\n"));
	// if (!self.weapon)
	if (!QI(self->weapon))
	{
		// cu_SUB_CallAsSelf(cu_W_SelectBestWeapon, other);
		qc::cu_SUB_CallAsSelf(G->cu_W_SelectBestWeapon.num (), G->other.ofs ());
		// else
		// cu_SUB_CallAsSelf(cu_W_SetCurrentAmmo, other);
	}
	else
	{
		qc::cu_SUB_CallAsSelf(G->cu_W_SetCurrentAmmo.num (), G->other.ofs ());
		// cu_ItemTouched();
	}
	qc::cu_ItemTouched();
	// }
}

// copper/cu_item_weap_ammo.qc:391
void cu_StartAmmo ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_StartAmmo, 6);
	const Ent self = game::self ();
	// self.cu_type = "ammo";
	self.set (&qfields::cu_type, game::Str (QSTR(53584, "ammo")));
	// setsize (self, '0 0 0', '32 32 56');
	QBUILTIN(qb::setsize, G->self, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(32.0f, 32.0f, 56.0f));
	// self.touch = cu_ammo_touch;
	self.set (&qfields::touch, G->cu_ammo_touch);
	// if (deathmatch == 1)
	if (G->deathmatch == 1.0f)
	{
		// self.wait = 30;
		self.set (&qfields::wait, 30.0f);
	}
	// if (deathmatch == 3)
	if (G->deathmatch == 3.0f)
	{
		// self.wait = 15;
		self.set (&qfields::wait, 15.0f);
	}
	// cu_StartItem ();
	qc::cu_StartItem();
	// }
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_item_shells, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// if (self.spawnflags & cu_ITEM_AMMO_BIG)
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.ammo_shells = 40;
		self.set (&qfields::ammo_shells, 40.0f);
		// cu_precache_model_safe ("progs/m_shell2.mdl");
		qc::cu_precache_model_safe(QSTR(75736, "progs/m_shell2.mdl"));
		// setmodel (self, "progs/m_shell2.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(75736, "progs/m_shell2.mdl"));
		// else
		// self.ammo_shells = 20;
	}
	else
	{
		self.set (&qfields::ammo_shells, 20.0f);
		// cu_precache_model_safe ("progs/m_shell1.mdl");
		qc::cu_precache_model_safe(QSTR(75737, "progs/m_shell1.mdl"));
		// setmodel (self, "progs/m_shell1.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(75737, "progs/m_shell1.mdl"));
		// self.weapon = 1;
	}
	self.set (&qfields::weapon, 1.0f);
	// self.netname = "shells";
	self.set (&qfields::netname, game::Str (QSTR(54056, "shells")));
	// cu_StartAmmo();
	qc::cu_StartAmmo();
	// }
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_item_spikes, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// if (self.spawnflags & cu_ITEM_AMMO_BIG)
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.ammo_nails = 50;
		self.set (&qfields::ammo_nails, 50.0f);
		// cu_precache_model_safe ("progs/m_nails2.mdl");
		qc::cu_precache_model_safe(QSTR(75738, "progs/m_nails2.mdl"));
		// setmodel (self, "progs/m_nails2.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(75738, "progs/m_nails2.mdl"));
		// else
		// self.ammo_nails = 25;
	}
	else
	{
		self.set (&qfields::ammo_nails, 25.0f);
		// cu_precache_model_safe ("progs/m_nails1.mdl");
		qc::cu_precache_model_safe(QSTR(75739, "progs/m_nails1.mdl"));
		// setmodel (self, "progs/m_nails1.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(75739, "progs/m_nails1.mdl"));
		// self.weapon = 2;
	}
	self.set (&qfields::weapon, 2.0f);
	// self.netname = "nails";
	self.set (&qfields::netname, game::Str (QSTR(54057, "nails")));
	// cu_StartAmmo();
	qc::cu_StartAmmo();
	// }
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_item_rockets, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// if (self.spawnflags & cu_ITEM_AMMO_BIG)
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.ammo_rockets = 8;
		self.set (&qfields::ammo_rockets, 8.0f);
		// cu_precache_model_safe ("progs/m_rock2.mdl");
		qc::cu_precache_model_safe(QSTR(75740, "progs/m_rock2.mdl"));
		// setmodel (self, "progs/m_rock2.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(75740, "progs/m_rock2.mdl"));
		// else
		// self.ammo_rockets = 4;
	}
	else
	{
		self.set (&qfields::ammo_rockets, 4.0f);
		// cu_precache_model_safe ("progs/m_rock1.mdl");
		qc::cu_precache_model_safe(QSTR(75741, "progs/m_rock1.mdl"));
		// setmodel (self, "progs/m_rock1.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(75741, "progs/m_rock1.mdl"));
		// self.weapon = 3;
	}
	self.set (&qfields::weapon, 3.0f);
	// self.netname = "rockets";
	self.set (&qfields::netname, game::Str (QSTR(54058, "rockets")));
	// cu_StartAmmo();
	qc::cu_StartAmmo();
	// }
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_item_cells, 1);
	const Ent self = game::self ();
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// if (self.spawnflags & cu_ITEM_AMMO_BIG)
	if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// self.ammo_cells = 12;
		self.set (&qfields::ammo_cells, 12.0f);
		// cu_precache_model_safe ("progs/m_cells2.mdl");
		qc::cu_precache_model_safe(QSTR(75742, "progs/m_cells2.mdl"));
		// setmodel (self, "progs/m_cells2.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(75742, "progs/m_cells2.mdl"));
		// else
		// self.ammo_cells = 6;
	}
	else
	{
		self.set (&qfields::ammo_cells, 6.0f);
		// cu_precache_model_safe ("progs/m_cells1.mdl");
		qc::cu_precache_model_safe(QSTR(75743, "progs/m_cells1.mdl"));
		// setmodel (self, "progs/m_cells1.mdl");
		QBUILTIN(qb::setmodel, G->self, QSTR(75743, "progs/m_cells1.mdl"));
		// self.weapon = 4;
	}
	self.set (&qfields::weapon, 4.0f);
	// self.netname = "cells";
	self.set (&qfields::netname, game::Str (QSTR(54059, "cells")));
	// cu_StartAmmo();
	qc::cu_StartAmmo();
	// }
}

// copper/cu_item_weap_ammo.qc:580
void cu_item_weapon ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_item_weapon, 9);
	const Ent self = game::self ();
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
	cu_oldflags = (float)((int)self->spawnflags & (int)15.0f);
	// self.spawnflags = cu_not(self.spawnflags, 15);
	F(OFS_RETURN) = qc::cu_not(self->spawnflags, 15.0f);
	self.set (&qfields::spawnflags, F(OFS_RETURN));
	// if (cu_oldflags & cu_WEAPON_BIG)
	if ((float)((int)cu_oldflags & (int)cu_WEAPON_BIG) != 0.0f)
	{
		// self.spawnflags = self.spawnflags | cu_ITEM_AMMO_BIG;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->TRUE_));
	}
	// if (cu_oldflags & cu_WEAPON_SHOTGUN)
	if ((float)((int)cu_oldflags & (int)cu_WEAPON_SHOTGUN) != 0.0f)
	{
		// cu_item_shells();
		qc::cu_item_shells();
		// };
		return;
	}
	// else if (cu_oldflags & cu_WEAPON_SPIKES)
	if ((float)((int)cu_oldflags & (int)cu_WEAPON_SPIKES) != 0.0f)
	{
		// cu_item_spikes();
		qc::cu_item_spikes();
		// };
		return;
	}
	// else if (cu_oldflags & cu_WEAPON_ROCKET)
	if ((float)((int)cu_oldflags & (int)cu_WEAPON_ROCKET) != 0.0f)
	{
		// cu_item_rockets();
		qc::cu_item_rockets();
	}
	// };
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
