// cu_item_weap_ammo.cpp -- the game code of QuakeC's copper/cu_item_weap_ammo.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_item_weap_ammo.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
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
constexpr int cu_W_SelectBestWeapon = 22070;
constexpr int cu_W_SetCurrentAmmo = 22079;
constexpr int cu_W_ResetWeaponState = 22080;
} // namespace fnum
using game::Ent;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_item_weap_ammo.qc:17
void cu_bound_ammo (Ent cu_e)
{
	QCPP_FN (cu_bound_ammo);
	cu_e.set (&qfields::ammo_shells, qc::cu_min (E (cu_e)->ammo_shells, qk::cu_MAX_AMMO_SHELLS));
	cu_e.set (&qfields::ammo_nails, qc::cu_min (E (cu_e)->ammo_nails, qk::cu_MAX_AMMO_NAILS));
	cu_e.set (&qfields::ammo_rockets, qc::cu_min (E (cu_e)->ammo_rockets, qk::cu_MAX_AMMO_ROCKETS));
	cu_e.set (&qfields::ammo_cells, qc::cu_min (E (cu_e)->ammo_cells, qk::cu_MAX_AMMO_CELLS));
}

// copper/cu_item_weap_ammo.qc:30
void cu_weapon_touch_coop ()
{
	QCPP_FN (cu_weapon_touch_coop);
	const Ent self = game::self ();
	if (!QI (G->coop))
	{
		return;
	}
	G->cu_activator = G->other;
	qc::cu_SUB_UseTargets ();
	self.set (&qfields::killtarget, G->cu_string_null);
	self.set (&qfields::target, G->cu_string_null);
	self.set (&qfields::cu_target2, G->cu_string_null);
	self.set (&qfields::cu_target3, G->cu_string_null);
	self.set (&qfields::cu_target4, G->cu_string_null);
}

// copper/cu_item_weap_ammo.qc:42
void cu_weapon_give (Ent self, Ent cu_to)
{
	QCPP_FN (cu_weapon_give);
	cu_to.set (&qfields::items, (float)((int)E (cu_to)->items | (int)self->items));
	cu_to.set (&qfields::ammo_shells, E (cu_to)->ammo_shells + self->ammo_shells);
	cu_to.set (&qfields::ammo_nails, E (cu_to)->ammo_nails + self->ammo_nails);
	cu_to.set (&qfields::ammo_rockets, E (cu_to)->ammo_rockets + self->ammo_rockets);
	cu_to.set (&qfields::ammo_cells, E (cu_to)->ammo_cells + self->ammo_cells);
	qc::cu_bound_ammo (cu_to);
	qc::sprint (cu_to, QS ("You got the "));
	qc::sprint (cu_to, self->netname);
	qc::sprint (cu_to, QS ("\n"));
	qc::sound (cu_to, qk::CHAN_ITEM, QS ("weapons/pkup.wav"), 1.0f, qk::ATTN_NORM);
	qc::stuffcmd (cu_to, QS ("bf\n"));
}

// copper/cu_item_weap_ammo.qc:65
void cu_weapon_touch ()
{
	QCPP_FN (cu_weapon_touch);
	const Ent self = game::self ();
	float cu_nsw = F (77341); // (read before written on a path: the VM's slot)
	float cu_leave;
	if (!QI (qc::cu_CheckValidTouch ()))
	{
		return;
	}
	if ((G->deathmatch == 2.0f) || (G->deathmatch == 3.0f) || (G->coop > 1.0f))
	{
		cu_leave = 1.0f;
	}
	else
	{
		cu_leave = 0.0f;
	}
	if (cu_leave != 0.0f)
	{
		// already have it
		if (((float)((int)E (G->other)->items & (int)self->items)) == self->items)
		{
			qc::cu_weapon_touch_coop ();
			return;
		}
	}
	if ((float)((int)self->items & (int)E (G->other)->items) != 0.0f)
	{
		cu_nsw = 1.0f;
	}
	qc::cu_weapon_give (self, G->other);
	if (cu_nsw != 0.0f)
	{
		qc::cu_SUB_CallAsSelf (game::Fn (fnum::cu_W_ResetWeaponState), G->other);
	}
	else
	{
		qc::cu_W_BetterWeapon (G->other, self->items);
	}
	if (G->coop == 1.0f)
	{
		int cu_pl = qc::cu_get_next_client (G->other).ofs ();
		while (frame.turn () && (cu_pl != G->other.ofs ()))
		{
			qc::cu_weapon_give (self, Ent (cu_pl));
			cu_pl = qc::cu_get_next_client (Ent (cu_pl)).ofs ();
		}
	}
	if (cu_leave != 0.0f)
	{
		qc::cu_weapon_touch_coop ();
		return;
	}
	qc::cu_ItemTouched ();
}

// copper/cu_item_weap_ammo.qc:119
void cu_StartWeapon (Ent self)
{
	QCPP_FN (cu_StartWeapon);
	self.set (&qfields::cu_type, QS ("weapon"));
	self.set (&qfields::touch, game::Fn (fnum::cu_weapon_touch));
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, 0.0f), glm::vec3 (16.0f, 16.0f, 56.0f));
	if (G->deathmatch == 1.0f)
	{
		self.set (&qfields::wait, 30.0f);
	}
	qc::cu_StartItem (self);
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
void cu_weapon_shotgun (Ent self)
{
	QCPP_FN (cu_weapon_shotgun);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_precache_model3 (self, QS ("progs/g_shotgn.mdl"));
	bi::setmodel (self, QS ("progs/g_shotgn.mdl"));
	self.set (&qfields::items, qk::IT_SHOTGUN);
	self.set (&qfields::ammo_shells, 5.0f);
	self.set (&qfields::netname, QS ("Shotgun"));
	qc::cu_StartWeapon (self);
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
void cu_weapon_supershotgun (Ent self)
{
	QCPP_FN (cu_weapon_supershotgun);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_precache_model_safe (self, QS ("progs/g_shot.mdl"));
	bi::setmodel (self, QS ("progs/g_shot.mdl"));
	self.set (&qfields::items, qk::IT_SUPER_SHOTGUN);
	self.set (&qfields::ammo_shells, 10.0f);
	self.set (&qfields::netname, QS ("Double-barreled Shotgun"));
	qc::cu_StartWeapon (self);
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
void cu_weapon_nailgun (Ent self)
{
	QCPP_FN (cu_weapon_nailgun);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_precache_model_safe (self, QS ("progs/g_nail.mdl"));
	bi::setmodel (self, QS ("progs/g_nail.mdl"));
	self.set (&qfields::items, qk::IT_NAILGUN);
	self.set (&qfields::ammo_nails, 30.0f);
	self.set (&qfields::netname, QS ("Nailgun"));
	qc::cu_StartWeapon (self);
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
void cu_weapon_supernailgun (Ent self)
{
	QCPP_FN (cu_weapon_supernailgun);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_precache_model_safe (self, QS ("progs/g_nail2.mdl"));
	bi::setmodel (self, QS ("progs/g_nail2.mdl"));
	self.set (&qfields::items, qk::IT_SUPER_NAILGUN);
	self.set (&qfields::ammo_nails, 30.0f);
	self.set (&qfields::netname, QS ("Perforator"));
	qc::cu_StartWeapon (self);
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
void cu_weapon_grenadelauncher (Ent self)
{
	QCPP_FN (cu_weapon_grenadelauncher);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_precache_model_safe (self, QS ("progs/g_rock.mdl"));
	bi::setmodel (self, QS ("progs/g_rock.mdl"));
	self.set (&qfields::items, qk::IT_GRENADE_LAUNCHER);
	self.set (&qfields::ammo_rockets, 5.0f);
	self.set (&qfields::netname, QS ("Grenade Launcher"));
	qc::cu_StartWeapon (self);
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
void cu_weapon_rocketlauncher (Ent self)
{
	QCPP_FN (cu_weapon_rocketlauncher);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_precache_model_safe (self, QS ("progs/g_rock2.mdl"));
	bi::setmodel (self, QS ("progs/g_rock2.mdl"));
	self.set (&qfields::items, qk::IT_ROCKET_LAUNCHER);
	self.set (&qfields::ammo_rockets, 5.0f);
	self.set (&qfields::netname, QS ("Rocket Launcher"));
	qc::cu_StartWeapon (self);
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
void cu_weapon_lightning (Ent self)
{
	QCPP_FN (cu_weapon_lightning);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_precache_model_safe (self, QS ("progs/g_light.mdl"));
	bi::setmodel (self, QS ("progs/g_light.mdl"));
	self.set (&qfields::items, qk::IT_LIGHTNING);
	self.set (&qfields::ammo_cells, 12.0f);
	self.set (&qfields::netname, QS ("Thunderbolt"));
	qc::cu_StartWeapon (self);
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
void cu_weapon_axe (Ent self)
{
	QCPP_FN (cu_weapon_axe);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_precache_model_safe (self, QS ("progs/g_axe.mdl"));
	bi::setmodel (self, QS ("progs/g_axe.mdl"));
	self.set (&qfields::items, qk::IT_AXE);
	self.set (&qfields::netname, QS ("Axe"));
	qc::cu_StartWeapon (self);
}

// copper/cu_item_weap_ammo.qc:337
void cu_ammo_touch ()
{
	QCPP_FN (cu_ammo_touch);
	const Ent self = game::self ();
	float t0;
	t0 = qc::cu_CheckValidTouch ();
	if (!QI (t0))
	{
		return;
	}
	if (self->ammo_shells != 0.0f)
	{
		if (E (G->other)->ammo_shells < qk::cu_MAX_AMMO_SHELLS)
		{
			t0 = E (G->other)->ammo_shells + self->ammo_shells;
			G->other.set (&qfields::ammo_shells, t0);
			goto s790107;
		}
		return;
	}
	if (self->ammo_nails != 0.0f)
	{
		if (E (G->other)->ammo_nails < qk::cu_MAX_AMMO_NAILS)
		{
			t0 = E (G->other)->ammo_nails + self->ammo_nails;
			G->other.set (&qfields::ammo_nails, t0);
			goto s790107;
		}
		return;
	}
	if (self->ammo_rockets != 0.0f)
	{
		if (E (G->other)->ammo_rockets < qk::cu_MAX_AMMO_ROCKETS)
		{
			t0 = E (G->other)->ammo_rockets + self->ammo_rockets;
			G->other.set (&qfields::ammo_rockets, t0);
			goto s790107;
		}
		return;
	}
	if (self->ammo_cells != 0.0f)
	{
		if (E (G->other)->ammo_cells < qk::cu_MAX_AMMO_CELLS)
		{
			t0 = E (G->other)->ammo_cells + self->ammo_cells;
			G->other.set (&qfields::ammo_cells, t0);
		}
		else
		{
			return;
		}
	}
s790107:
	qc::cu_bound_ammo (G->other);
	qc::sprint (G->other, QS ("You got the "));
	qc::sprint (G->other, self->netname);
	qc::sprint (G->other, QS ("\n"));
	qc::sound (G->other, qk::CHAN_ITEM, QS ("weapons/lock4.wav"), 1.0f, qk::ATTN_NORM);
	qc::stuffcmd (G->other, QS ("bf\n"));
	if (!QI (self->weapon))
	{
		qc::cu_SUB_CallAsSelf (game::Fn (fnum::cu_W_SelectBestWeapon), G->other);
	}
	else
	{
		qc::cu_SUB_CallAsSelf (game::Fn (fnum::cu_W_SetCurrentAmmo), G->other);
	}
	qc::cu_ItemTouched ();
}

// copper/cu_item_weap_ammo.qc:391
void cu_StartAmmo (Ent self)
{
	QCPP_FN (cu_StartAmmo);
	self.set (&qfields::cu_type, QS ("ammo"));
	bi::setsize (self, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (32.0f, 32.0f, 56.0f));
	self.set (&qfields::touch, game::Fn (fnum::cu_ammo_touch));
	if (G->deathmatch == 1.0f)
	{
		self.set (&qfields::wait, 30.0f);
	}
	if (G->deathmatch == 3.0f)
	{
		self.set (&qfields::wait, 15.0f);
	}
	qc::cu_StartItem (self);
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
void cu_item_shells (Ent self)
{
	QCPP_FN (cu_item_shells);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::cu_ITEM_AMMO_BIG) != 0.0f)
	{
		self.set (&qfields::ammo_shells, 40.0f);
		qc::cu_precache_model_safe (self, QS ("progs/m_shell2.mdl"));
		bi::setmodel (self, QS ("progs/m_shell2.mdl"));
	}
	else
	{
		self.set (&qfields::ammo_shells, 20.0f);
		qc::cu_precache_model_safe (self, QS ("progs/m_shell1.mdl"));
		bi::setmodel (self, QS ("progs/m_shell1.mdl"));
	}
	self.set (&qfields::weapon, 1.0f);
	self.set (&qfields::netname, QS ("shells"));
	qc::cu_StartAmmo (self);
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
void cu_item_spikes (Ent self)
{
	QCPP_FN (cu_item_spikes);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::cu_ITEM_AMMO_BIG) != 0.0f)
	{
		self.set (&qfields::ammo_nails, 50.0f);
		qc::cu_precache_model_safe (self, QS ("progs/m_nails2.mdl"));
		bi::setmodel (self, QS ("progs/m_nails2.mdl"));
	}
	else
	{
		self.set (&qfields::ammo_nails, 25.0f);
		qc::cu_precache_model_safe (self, QS ("progs/m_nails1.mdl"));
		bi::setmodel (self, QS ("progs/m_nails1.mdl"));
	}
	self.set (&qfields::weapon, 2.0f);
	self.set (&qfields::netname, QS ("nails"));
	qc::cu_StartAmmo (self);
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
void cu_item_rockets (Ent self)
{
	QCPP_FN (cu_item_rockets);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::cu_ITEM_AMMO_BIG) != 0.0f)
	{
		self.set (&qfields::ammo_rockets, 8.0f);
		qc::cu_precache_model_safe (self, QS ("progs/m_rock2.mdl"));
		bi::setmodel (self, QS ("progs/m_rock2.mdl"));
	}
	else
	{
		self.set (&qfields::ammo_rockets, 4.0f);
		qc::cu_precache_model_safe (self, QS ("progs/m_rock1.mdl"));
		bi::setmodel (self, QS ("progs/m_rock1.mdl"));
	}
	self.set (&qfields::weapon, 3.0f);
	self.set (&qfields::netname, QS ("rockets"));
	qc::cu_StartAmmo (self);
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
void cu_item_cells (Ent self)
{
	QCPP_FN (cu_item_cells);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::cu_ITEM_AMMO_BIG) != 0.0f)
	{
		self.set (&qfields::ammo_cells, 12.0f);
		qc::cu_precache_model_safe (self, QS ("progs/m_cells2.mdl"));
		bi::setmodel (self, QS ("progs/m_cells2.mdl"));
	}
	else
	{
		self.set (&qfields::ammo_cells, 6.0f);
		qc::cu_precache_model_safe (self, QS ("progs/m_cells1.mdl"));
		bi::setmodel (self, QS ("progs/m_cells1.mdl"));
	}
	self.set (&qfields::weapon, 4.0f);
	self.set (&qfields::netname, QS ("cells"));
	qc::cu_StartAmmo (self);
}

// copper/cu_item_weap_ammo.qc:580
void cu_item_weapon (Ent self)
{
	QCPP_FN (cu_item_weapon);
	float cu_WEAPON_SHOTGUN = 1.0f;
	float cu_WEAPON_ROCKET = 2.0f;
	float cu_WEAPON_SPIKES = 4.0f;
	float cu_WEAPON_BIG = 8.0f;
	float cu_oldflags = (float)((int)self->spawnflags & (int)15.0f);
	self.set (&qfields::spawnflags, qc::cu_not (self->spawnflags, 15.0f));
	if ((float)((int)cu_oldflags & (int)cu_WEAPON_BIG) != 0.0f)
	{
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)qk::cu_ITEM_AMMO_BIG));
	}
	if ((float)((int)cu_oldflags & (int)cu_WEAPON_SHOTGUN) != 0.0f)
	{
		qc::cu_item_shells (self);
		return;
	}
	if ((float)((int)cu_oldflags & (int)cu_WEAPON_SPIKES) != 0.0f)
	{
		qc::cu_item_spikes (self);
		return;
	}
	if ((float)((int)cu_oldflags & (int)cu_WEAPON_ROCKET) != 0.0f)
	{
		qc::cu_item_rockets (self);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
