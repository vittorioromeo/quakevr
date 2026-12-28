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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ammo {53584}; // "ammo"
constexpr game::StrImm axe {54088}; // "Axe"
constexpr game::StrImm bf_nl {53897}; // "bf\n"
constexpr game::StrImm cells {54059}; // "cells"
constexpr game::StrImm double_barreled_shotgun {75734}; // "Double-barreled Shotgun"
constexpr game::StrImm grenade_launcher {54110}; // "Grenade Launcher"
constexpr game::StrImm nailgun {54102}; // "Nailgun"
constexpr game::StrImm nails {54057}; // "nails"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm perforator {75735}; // "Perforator"
constexpr game::StrImm progs_g_axe_mdl {66920}; // "progs/g_axe.mdl"
constexpr game::StrImm progs_g_light_mdl {53946}; // "progs/g_light.mdl"
constexpr game::StrImm progs_g_nail2_mdl {53943}; // "progs/g_nail2.mdl"
constexpr game::StrImm progs_g_nail_mdl {53942}; // "progs/g_nail.mdl"
constexpr game::StrImm progs_g_rock2_mdl {53945}; // "progs/g_rock2.mdl"
constexpr game::StrImm progs_g_rock_mdl {53944}; // "progs/g_rock.mdl"
constexpr game::StrImm progs_g_shot_mdl {53941}; // "progs/g_shot.mdl"
constexpr game::StrImm progs_g_shotgn_mdl {75733}; // "progs/g_shotgn.mdl"
constexpr game::StrImm progs_m_cells1_mdl {75743}; // "progs/m_cells1.mdl"
constexpr game::StrImm progs_m_cells2_mdl {75742}; // "progs/m_cells2.mdl"
constexpr game::StrImm progs_m_nails1_mdl {75739}; // "progs/m_nails1.mdl"
constexpr game::StrImm progs_m_nails2_mdl {75738}; // "progs/m_nails2.mdl"
constexpr game::StrImm progs_m_rock1_mdl {75741}; // "progs/m_rock1.mdl"
constexpr game::StrImm progs_m_rock2_mdl {75740}; // "progs/m_rock2.mdl"
constexpr game::StrImm progs_m_shell1_mdl {75737}; // "progs/m_shell1.mdl"
constexpr game::StrImm progs_m_shell2_mdl {75736}; // "progs/m_shell2.mdl"
constexpr game::StrImm rocket_launcher {54116}; // "Rocket Launcher"
constexpr game::StrImm rockets {54058}; // "rockets"
constexpr game::StrImm shells {54056}; // "shells"
constexpr game::StrImm shotgun {54095}; // "Shotgun"
constexpr game::StrImm thunderbolt {54121}; // "Thunderbolt"
constexpr game::StrImm weapon {54574}; // "weapon"
constexpr game::StrImm weapons_lock4_wav {53947}; // "weapons/lock4.wav"
constexpr game::StrImm weapons_pkup_wav {53931}; // "weapons/pkup.wav"
constexpr game::StrImm you_got_the {53930}; // "You got the "
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// copper/cu_item_weap_ammo.qc:17
void cu_bound_ammo (Ent cu_e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_bound_ammo);
	cu_e.set (&qfields::ammo_shells, qc::cu_min (E (cu_e)->ammo_shells, qk::cu_MAX_AMMO_SHELLS));
	cu_e.set (&qfields::ammo_nails, qc::cu_min (E (cu_e)->ammo_nails, qk::cu_MAX_AMMO_NAILS));
	cu_e.set (&qfields::ammo_rockets, qc::cu_min (E (cu_e)->ammo_rockets, qk::cu_MAX_AMMO_ROCKETS));
	cu_e.set (&qfields::ammo_cells, qc::cu_min (E (cu_e)->ammo_cells, qk::cu_MAX_AMMO_CELLS));
}

// copper/cu_item_weap_ammo.qc:30
void cu_weapon_touch_coop ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_weapon_touch_coop);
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_weapon_give);
	cu_to.set (&qfields::items, (float)((int)E (cu_to)->items | (int)self->items));
	cu_to.set (&qfields::ammo_shells, E (cu_to)->ammo_shells + self->ammo_shells);
	cu_to.set (&qfields::ammo_nails, E (cu_to)->ammo_nails + self->ammo_nails);
	cu_to.set (&qfields::ammo_rockets, E (cu_to)->ammo_rockets + self->ammo_rockets);
	cu_to.set (&qfields::ammo_cells, E (cu_to)->ammo_cells + self->ammo_cells);
	qc::cu_bound_ammo (cu_to);
	qc::sprint (cu_to, qstr::you_got_the);
	qc::sprint (cu_to, self->netname);
	qc::sprint (cu_to, qstr::nl);
	qc::sound (cu_to, qk::CHAN_ITEM, qstr::weapons_pkup_wav, 1.0f, qk::ATTN_NORM);
	qc::stuffcmd (cu_to, qstr::bf_nl);
}

// copper/cu_item_weap_ammo.qc:65
void cu_weapon_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_weapon_touch);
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_StartWeapon);
	self.set (&qfields::cu_type, qstr::weapon);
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_weapon_shotgun);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_precache_model3 (self, qstr::progs_g_shotgn_mdl);
	bi::setmodel (self, qstr::progs_g_shotgn_mdl);
	self.set (&qfields::items, qk::IT_SHOTGUN);
	self.set (&qfields::ammo_shells, 5.0f);
	self.set (&qfields::netname, qstr::shotgun);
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_weapon_supershotgun);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_precache_model_safe (self, qstr::progs_g_shot_mdl);
	bi::setmodel (self, qstr::progs_g_shot_mdl);
	self.set (&qfields::items, qk::IT_SUPER_SHOTGUN);
	self.set (&qfields::ammo_shells, 10.0f);
	self.set (&qfields::netname, qstr::double_barreled_shotgun);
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_weapon_nailgun);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_precache_model_safe (self, qstr::progs_g_nail_mdl);
	bi::setmodel (self, qstr::progs_g_nail_mdl);
	self.set (&qfields::items, qk::IT_NAILGUN);
	self.set (&qfields::ammo_nails, 30.0f);
	self.set (&qfields::netname, qstr::nailgun);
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_weapon_supernailgun);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_precache_model_safe (self, qstr::progs_g_nail2_mdl);
	bi::setmodel (self, qstr::progs_g_nail2_mdl);
	self.set (&qfields::items, qk::IT_SUPER_NAILGUN);
	self.set (&qfields::ammo_nails, 30.0f);
	self.set (&qfields::netname, qstr::perforator);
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_weapon_grenadelauncher);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_precache_model_safe (self, qstr::progs_g_rock_mdl);
	bi::setmodel (self, qstr::progs_g_rock_mdl);
	self.set (&qfields::items, qk::IT_GRENADE_LAUNCHER);
	self.set (&qfields::ammo_rockets, 5.0f);
	self.set (&qfields::netname, qstr::grenade_launcher);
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_weapon_rocketlauncher);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_precache_model_safe (self, qstr::progs_g_rock2_mdl);
	bi::setmodel (self, qstr::progs_g_rock2_mdl);
	self.set (&qfields::items, qk::IT_ROCKET_LAUNCHER);
	self.set (&qfields::ammo_rockets, 5.0f);
	self.set (&qfields::netname, qstr::rocket_launcher);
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_weapon_lightning);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_precache_model_safe (self, qstr::progs_g_light_mdl);
	bi::setmodel (self, qstr::progs_g_light_mdl);
	self.set (&qfields::items, qk::IT_LIGHTNING);
	self.set (&qfields::ammo_cells, 12.0f);
	self.set (&qfields::netname, qstr::thunderbolt);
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_weapon_axe);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	qc::cu_precache_model_safe (self, qstr::progs_g_axe_mdl);
	bi::setmodel (self, qstr::progs_g_axe_mdl);
	self.set (&qfields::items, qk::IT_AXE);
	self.set (&qfields::netname, qstr::axe);
	qc::cu_StartWeapon (self);
}

// copper/cu_item_weap_ammo.qc:337
void cu_ammo_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ammo_touch);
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
	qc::sprint (G->other, qstr::you_got_the);
	qc::sprint (G->other, self->netname);
	qc::sprint (G->other, qstr::nl);
	qc::sound (G->other, qk::CHAN_ITEM, qstr::weapons_lock4_wav, 1.0f, qk::ATTN_NORM);
	qc::stuffcmd (G->other, qstr::bf_nl);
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_StartAmmo);
	self.set (&qfields::cu_type, qstr::ammo);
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_item_shells);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::cu_ITEM_AMMO_BIG) != 0.0f)
	{
		self.set (&qfields::ammo_shells, 40.0f);
		qc::cu_precache_model_safe (self, qstr::progs_m_shell2_mdl);
		bi::setmodel (self, qstr::progs_m_shell2_mdl);
	}
	else
	{
		self.set (&qfields::ammo_shells, 20.0f);
		qc::cu_precache_model_safe (self, qstr::progs_m_shell1_mdl);
		bi::setmodel (self, qstr::progs_m_shell1_mdl);
	}
	self.set (&qfields::weapon, 1.0f);
	self.set (&qfields::netname, qstr::shells);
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_item_spikes);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::cu_ITEM_AMMO_BIG) != 0.0f)
	{
		self.set (&qfields::ammo_nails, 50.0f);
		qc::cu_precache_model_safe (self, qstr::progs_m_nails2_mdl);
		bi::setmodel (self, qstr::progs_m_nails2_mdl);
	}
	else
	{
		self.set (&qfields::ammo_nails, 25.0f);
		qc::cu_precache_model_safe (self, qstr::progs_m_nails1_mdl);
		bi::setmodel (self, qstr::progs_m_nails1_mdl);
	}
	self.set (&qfields::weapon, 2.0f);
	self.set (&qfields::netname, qstr::nails);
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_item_rockets);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::cu_ITEM_AMMO_BIG) != 0.0f)
	{
		self.set (&qfields::ammo_rockets, 8.0f);
		qc::cu_precache_model_safe (self, qstr::progs_m_rock2_mdl);
		bi::setmodel (self, qstr::progs_m_rock2_mdl);
	}
	else
	{
		self.set (&qfields::ammo_rockets, 4.0f);
		qc::cu_precache_model_safe (self, qstr::progs_m_rock1_mdl);
		bi::setmodel (self, qstr::progs_m_rock1_mdl);
	}
	self.set (&qfields::weapon, 3.0f);
	self.set (&qfields::netname, qstr::rockets);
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
	QCPP_VM ();
	const FnFrame frame (fnum::cu_item_cells);
	if (!QI (qc::cu_SUB_ShouldSpawn (self)))
	{
		return;
	}
	if ((float)((int)self->spawnflags & (int)qk::cu_ITEM_AMMO_BIG) != 0.0f)
	{
		self.set (&qfields::ammo_cells, 12.0f);
		qc::cu_precache_model_safe (self, qstr::progs_m_cells2_mdl);
		bi::setmodel (self, qstr::progs_m_cells2_mdl);
	}
	else
	{
		self.set (&qfields::ammo_cells, 6.0f);
		qc::cu_precache_model_safe (self, qstr::progs_m_cells1_mdl);
		bi::setmodel (self, qstr::progs_m_cells1_mdl);
	}
	self.set (&qfields::weapon, 4.0f);
	self.set (&qfields::netname, qstr::cells);
	qc::cu_StartAmmo (self);
}

// copper/cu_item_weap_ammo.qc:580
void cu_item_weapon (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_item_weapon);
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
