// items.cpp -- the game code of QuakeC's items.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "game_texts.h"
#include "decls/items.h"
#include "decls/dwell.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/rogue.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_arena.h"
#include "decls/vr_carry.h"
#include "decls/vr_mg.h"
#include "decls/vr_mg3.h"
#include "decls/vr_run.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/items.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_coop_rules.h"
#include "vr/vr_propthink.hpp"
#include "vr/vr_pickup_pose.hpp"
#include "vr/vr_weapon_ids.h"

namespace
{
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

// How long after it is taken a map's item comes back in campaign co-op, by the host's rules (0: it doesn't).
float cooprules::respawnDelay (Ent item)
{
	QCPP_VM ();
	const auto after = [] (const auto& rule, const auto& delay)
	{ return rule.value != 0.0f ? qbi::max_ (1.0f, delay.value) : 0.0f; };
	const game::Fn taken = item->th_die; // (the item's own touch: PlaceItem)
	if (taken == game::Fn (fnum::ammo_touch))
		return after (qvr::vr_mp_respawn_ammo, qvr::vr_mp_ammo_delay);
	if (taken == game::Fn (fnum::health_touch))
		return item->healtype == 2.0f ? after (qvr::vr_mp_respawn_mega, qvr::vr_mp_powerup_delay)
		                              : after (qvr::vr_mp_respawn_health, qvr::vr_mp_health_delay);
	if (taken == game::Fn (fnum::armor_touch) || taken == game::Fn (fnum::MG3_armor_shard_touch))
		return after (qvr::vr_mp_respawn_armor, qvr::vr_mp_armor_delay);
	// (not the Horn of Conjuring: what it calls is the map's, once)
	if (taken == game::Fn (fnum::powerup_touch) || taken == game::Fn (fnum::HIP_powerup_touch) ||
	    taken == game::Fn (fnum::newitems_touch) || taken == game::Fn (fnum::dw_powerup_touch))
	{
		if (item->vr_itemId == qk::IID_QUAD)
			return after (qvr::vr_mp_respawn_quad, qvr::vr_mp_powerup_delay);
		if (item->vr_itemId == qk::IID_INVULNERABILITY)
			return after (qvr::vr_mp_respawn_pent, qvr::vr_mp_powerup_delay);
		return after (qvr::vr_mp_respawn_powerups, qvr::vr_mp_powerup_delay);
	}
	return 0.0f; // (keys, weapons, runes, a backpack)
}

namespace qc
{
// An item's spawnflag (quakevr.fgd, Item): it rests on what it was placed on (a table, a shelf), not Item Float Height
// (vr_item_float_height) over it.
static constexpr int VR_ITEM_RESTS = 8192;

// items.qc:5
void VRItemPickupHaptic (Ent entPlayer)
{
	QCPP_FN (VRItemPickupHaptic);
	if (!QI (E (entPlayer)->ishuman))
	{
		return;
	}
	const SelfScope scope (entPlayer); // (self is the item: it has no hands to buzz)
	if (qc::VRIsTouchingHandFake (entPlayer) != 0.0f)
	{
		qc::VR_Haptic_Both (game::Fn (fnum::VR_Haptic_Pickup));
		return;
	}
	qc::VR_Haptic_Pickup (qc::VRGetTouchingHand (entPlayer));
}

// Where an item belongs: where it is now, as it is placed. One that `rides` what it stands on (a box on a lift or a
// train, not a pickup floating over it) belongs on that, wherever that goes (itemHome).
static void setItemHome (Ent item, bool rides)
{
	QCPP_VM ();
	const Ent ground = item->groundentity;
	const bool onMover = rides && ground && ground->solid == qk::SOLID_BSP;
	item.set (&qfields::oldorigin, item->origin);
	item.set (&qfields::mangle, item->angles);
	item.set (&qfields::vr_home_mover, onMover ? ground : G->world);
	item.set (&qfields::vr_home_mover_model, onMover ? ground->modelindex : 0.0f);
	item.set (&qfields::vr_home_mover_at, onMover ? ground->origin : glm::vec3 (0.0f, 0.0f, 0.0f));
}

static glm::vec3 itemHome (Ent item)
{
	const Ent mover = item->vr_home_mover;
	// (its model too: a mover that is gone may have left its number to something else)
	if (!mover || mover->solid != qk::SOLID_BSP || mover->modelindex != item->vr_home_mover_model)
	{
		return item->oldorigin;
	}
	return item->oldorigin + mover->origin - item->vr_home_mover_at;
}

// Whether a lift, a door or another moving brush is where the item belongs. (The level itself doesn't count: a map may
// have sunk the item's middle in it.)
static bool itemHomeFilled (Ent item)
{
	QCPP_VM ();
	const glm::vec3 middle = itemHome (item) + (item->mins + item->maxs) * 0.5f;
	bi::traceline (middle, middle, 1.0f, item);
	return G->trace_startsolid != 0.0f && G->trace_ent != G->world;
}

// items.qc:21
// A taken item comes back: where it belongs and as it was placed, whatever a hand, a force grab or an explosion did to it
// before it was taken. Every timer that brings an item back runs this (co-op's rules, deathmatch, an authored wait, AD's).
void SUB_regen (Ent self)
{
	QCPP_FN (SUB_regen);
	if (itemHomeFilled (self))
	{
		self.set (&qfields::model, game::Str {});
		self.set (&qfields::think2, game::Fn (fnum::SUB_regen));
		self.set (&qfields::nextthink2, G->time + 1.0f);
		return;
	}
	// restore original model
	self.set (&qfields::model, self->mdl);
	if ((int)self->flags & (int)qk::FL_FORCEGRABBABLE)
	{
		qc::VR_PickupObj_Return (self);
		self.set (&qfields::think, game::Fn (fnum::forcegrabbable_item_think));
		self.set (&qfields::nextthink, G->time + 0.0199999996f);
	}
	else
	{
		// allow it to be touched again
		self.set (&qfields::solid, qk::SOLID_TRIGGER);
		self.set (&qfields::angles, self->mangle);
		self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		bi::setorigin (self, itemHome (self));
		// (taken in its first moments, before it was made an object for the hands: now)
		if (self->th_die == game::Fn (fnum::ammo_touch))
		{
			qc::AfterPlacementAmmoBox (self);
		}
		else if (self->th_die == game::Fn (fnum::health_touch))
		{
			qc::AfterPlacementHealthBox (self);
		}
		else if (self->vr_pickup_obj != 0.0f)
		{
			qc::VR_PickupObj_Place (self);
		}
	}
	// play respawn sound
	qc::sound (self, qk::CHAN_VOICE, QS ("items/itembk2.wav"), 1.0f, qk::ATTN_NORM);
}

/*QUAKED noclass (0 0 0) (-8 -8 -8) (8 8 8)
prints a warning message when spawned
*/
// items.qc:34
void noclass (Ent self)
{
	QCPP_FN (noclass);
	game::dprint (QS ("noclass spawned at"), self->origin, QS ("\n"));
	bi::remove (self);
}

// items.qc:42
float IsAmmoBox (Ent ent)
{
	QCPP_FN (IsAmmoBox);
	// return ent.classname == ITEM_NAME_SHELLS ||
	// ent.classname == ITEM_NAME_SPIKES ||
	// ent.classname == ITEM_NAME_ROCKETS ||
	// ent.classname == ITEM_NAME_CELLS ||
	// ent.classname == ITEM_NAME_LAVA_SPIKES || // (Rogue's: SpawnAmmoBoxWeaponsImpl has their rows)
	// ent.classname == ITEM_NAME_MULTI_ROCKETS ||
	// ent.classname == ITEM_NAME_PLASMA;
	return QCPP_SEQ (E (ent)->classname, QS (qk::ITEM_NAME_SHELLS)) ||
	       QCPP_SEQ (E (ent)->classname, QS (qk::ITEM_NAME_SPIKES)) ||
	       QCPP_SEQ (E (ent)->classname, QS (qk::ITEM_NAME_ROCKETS)) ||
	       QCPP_SEQ (E (ent)->classname, QS (qk::ITEM_NAME_CELLS)) ||
	       QCPP_SEQ (E (ent)->classname, QS (qk::ITEM_NAME_LAVA_SPIKES)) ||
	       QCPP_SEQ (E (ent)->classname, QS (qk::ITEM_NAME_MULTI_ROCKETS)) ||
	       QCPP_SEQ (E (ent)->classname, QS (qk::ITEM_NAME_PLASMA));
}

// items.qc:53
float ShouldDropImpl (float xFactor, float xMult)
{
	const FnFrame frame (fnum::ShouldDropImpl);
	float chance = (1.0f - xFactor) / xMult;
	if (chance < 0.0f)
	{
		chance = 0.0f;
	}
	if (chance > 1.0f)
	{
		chance = 1.0f;
	}
	return float (qbi::random () > chance);
}

// items.qc:71
float ShouldDropEnemyWpn (float xFactor)
{
	QCPP_FN (ShouldDropEnemyWpn);
	return qc::ShouldDropImpl (xFactor, qvr::vr_enemy_drops_chance_mult.value);
}

// items.qc:76
float ShouldDropAmmoBox (float xFactor)
{
	QCPP_FN (ShouldDropAmmoBox);
	return qc::ShouldDropImpl (xFactor, qvr::vr_ammobox_drops_chance_mult.value);
}

// items.qc:81
void SpawnAmmoBoxWeaponsImpl (Ent ent, Ent entPlayer)
{
	QCPP_FN (SpawnAmmoBoxWeaponsImpl);
	if (!QI (qc::ShouldDropAmmoBox (0.449999988f)))
	{
		return;
	}
	// if(ent.classname == ITEM_NAME_SHELLS)
	if (QCPP_SEQ (E (ent)->classname, QS (qk::ITEM_NAME_SHELLS)))
	{
		// if(!TryAmmoBoxDrop(ent, entPlayer, WID_AXE, 0.2))
		if (QI (qc::TryAmmoBoxDrop (ent, entPlayer, 2.0f, 0.200000003f)))
		{
			return;
		}
		// if(!TryAmmoBoxDropRule(ent, entPlayer, WID_REVOLVER, 0.10, AMMOBOX_RULE_SSG_OR_SELF)) // (later in the game: the super shotgun first)
		if (QI (qc::TryAmmoBoxDropRule (ent, entPlayer, 31.0f, 0.100000001f, 2.0f)))
		{
			return;
		}
		// if(!TryAmmoBoxDrop(ent, entPlayer, WID_SHOTGUN, 0.5))
		if (QI (qc::TryAmmoBoxDrop (ent, entPlayer, 4.0f, 0.5f)))
		{
			return;
		}
		// if(!TryAmmoBoxDrop(ent, entPlayer, WID_SUPER_SHOTGUN, 0.7))
		if (QI (qc::TryAmmoBoxDrop (ent, entPlayer, 5.0f, 0.699999988f)))
		{
			return;
		}
		return;
	}
	// else if(ent.classname == ITEM_NAME_SPIKES || ent.classname == ITEM_NAME_LAVA_SPIKES)
	if (QCPP_SEQ (E (ent)->classname, QS (qk::ITEM_NAME_SPIKES)) ||
	    QCPP_SEQ (E (ent)->classname, QS (qk::ITEM_NAME_LAVA_SPIKES)))
	{
		// if(!TryAmmoBoxDrop(ent, entPlayer, WID_NAILGUN, 0.4))
		if (QI (qc::TryAmmoBoxDrop (ent, entPlayer, 6.0f, 0.400000006f)))
		{
			return;
		}
		// if(!TryAmmoBoxDrop(ent, entPlayer, WID_SUPER_NAILGUN, 0.5))
		if (QI (qc::TryAmmoBoxDrop (ent, entPlayer, 7.0f, 0.5f)))
		{
			return;
		}
		// if(!TryAmmoBoxDrop(ent, entPlayer, WID_AXE, 0.2))
		if (QI (qc::TryAmmoBoxDrop (ent, entPlayer, 2.0f, 0.200000003f)))
		{
			return;
		}
		// if(!TryAmmoBoxDropRule(ent, entPlayer, WID_NAILPISTOL, 0.15, AMMOBOX_RULE_ANYONE)) // (weak: any map)
		if (QI (qc::TryAmmoBoxDropRule (ent, entPlayer, 29.0f, 0.150000006f, 1.0f)))
		{
			return;
		}
		return;
	}
	// else if(ent.classname == ITEM_NAME_ROCKETS || ent.classname == ITEM_NAME_MULTI_ROCKETS)
	if (QCPP_SEQ (E (ent)->classname, QS (qk::ITEM_NAME_ROCKETS)) ||
	    QCPP_SEQ (E (ent)->classname, QS (qk::ITEM_NAME_MULTI_ROCKETS)))
	{
		// if(!TryAmmoBoxDrop(ent, entPlayer, WID_GRENADE_LAUNCHER, 0.3))
		if (QI (qc::TryAmmoBoxDrop (ent, entPlayer, 8.0f, 0.300000012f)))
		{
			return;
		}
		// if(!TryAmmoBoxDrop(ent, entPlayer, WID_PROXIMITY_GUN, 0.4))
		if (QI (qc::TryAmmoBoxDrop (ent, entPlayer, 9.0f, 0.400000006f)))
		{
			return;
		}
		// if(!TryAmmoBoxDrop(ent, entPlayer, WID_ROCKET_LAUNCHER, 0.5))
		if (QI (qc::TryAmmoBoxDrop (ent, entPlayer, 10.0f, 0.5f)))
		{
			return;
		}
		// if(!TryAmmoBoxDrop(ent, entPlayer, WID_AXE, 0.2))
		if (QI (qc::TryAmmoBoxDrop (ent, entPlayer, 2.0f, 0.200000003f)))
		{
			return;
		}
		return;
	}
	// else if(ent.classname == ITEM_NAME_CELLS || ent.classname == ITEM_NAME_PLASMA)
	if (QCPP_SEQ (E (ent)->classname, QS (qk::ITEM_NAME_CELLS)) || QCPP_SEQ (E (ent)->classname, QS (qk::ITEM_NAME_PLASMA)))
	{
		// if(!TryAmmoBoxDrop(ent, entPlayer, WID_LIGHTNING, 0.3))
		if (!QI (qc::TryAmmoBoxDrop (ent, entPlayer, 11.0f, 0.300000012f)))
		{
			// if(!TryAmmoBoxDrop(ent, entPlayer, WID_LASER_CANNON, 0.4))
			if (!QI (qc::TryAmmoBoxDrop (ent, entPlayer, 12.0f, 0.400000006f)))
			{
				// if(!TryAmmoBoxDrop(ent, entPlayer, WID_MJOLNIR, 0.4))
				if (!QI (qc::TryAmmoBoxDrop (ent, entPlayer, 3.0f, 0.400000006f)))
				{
					// if(!TryAmmoBoxDrop(ent, entPlayer, WID_AXE, 0.2))
					if (!QI (qc::TryAmmoBoxDrop (ent, entPlayer, 2.0f, 0.200000003f)))
					{
					}
				}
			}
		}
	}
}

// items.qc:130
void VR_AmmoBox_Roll (Ent ent, Ent entPlayer)
{
	QCPP_FN (VR_AmmoBox_Roll);
	ent.set (&qfields::vr_ammobox_rolls, E (ent)->vr_ammobox_rolls + 1.0f);
	G->vr_ammobox_roller = entPlayer;
	qc::SpawnAmmoBoxWeaponsImpl (ent, entPlayer);
}

// items.qc:138
void SpawnAmmoBoxWeapons (Ent ent)
{
	QCPP_FN (SpawnAmmoBoxWeapons);
	if (!qc::IsAmmoBox (ent) || E (ent)->vr_ammobox_rolls || (!G->vr_ammobox_rolled_map))
	{
		// (not a box, rolled, or the map's roll at the first PutClientInServer takes it)
		return;
	}
	int entPlayer = bi::find (G->world, fld::classname, QS ("player")).ofs ();
	if (entPlayer == G->world.ofs ())
	{
		return;
	}
	qc::VR_AmmoBox_Roll (ent, Ent (entPlayer));
}

// items.qc:166
void VRScalePickup (Ent self)
{
	QCPP_FN (VRScalePickup);
	float s = qvr::vr_pickup_scale.value;
	// (a weapon drawn as its prop: at its size, as dropped)
	if ((s <= 0.0f) || (s == 1.0f) || self->vr_pickup_spin)
	{
		return;
	}
	if (self->think2 == game::Fn (fnum::AfterPlacementAmmoBox) ||
	    self->think2 == game::Fn (fnum::AfterPlacementHealthBox) || self->vr_pickup_obj)
	{
		return;
	}
	QSETV (OFS_RETURN, qc::VR_ScaleUtil_GetUniformScaleVector (s));
	qc::VR_ScaleUtil_SetScale (self, QV (OFS_RETURN));
	glm::vec3 lo = bi::modelbounds (self, 0.0f) * s;
	glm::vec3 hi = bi::modelbounds (self, 1.0f) * s;
	float r = qbi::max_ (qbi::max_ (qbi::fabs (lo.x), qbi::fabs (hi.x)), qbi::max_ (qbi::fabs (lo.y), qbi::fabs (hi.y)));
	lo.x = 0.0f - r;
	lo.y = 0.0f - r;
	hi.x = r;
	hi.y = r;
	bi::setsize (self, lo, hi);
	if (self->movetype != qk::MOVETYPE_NONE)
	{
		QSETF (self, fld::origin_z, 97867, self->origin.z + 2.0f);
		bi::droptofloor ();
	}
}

// items.qc:201
void VRFloatPickup (Ent self)
{
	QCPP_FN (VRFloatPickup);
	float h = qvr::vr_item_float_height.value;
	if ((int)self->spawnflags & VR_ITEM_RESTS)
	{
		h = 0.0f; // (spawnflag "Rests where placed": VR_PickupObj_Place)
	}
	if (((h <= 0.0f) || (self->movetype == qk::MOVETYPE_NONE) || (float)((int)self->flags & (int)qk::FL_FORCEGRABBABLE) ||
	     (self->think2 == game::Fn (fnum::AfterPlacementAmmoBox))) ||
	    self->think2 == game::Fn (fnum::AfterPlacementHealthBox) || self->vr_pickup_obj)
	{
		return;
	}
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	bi::setsize (self, self->mins - (glm::vec3 (0.0f, 0.0f, 1.0f) * h), self->maxs);
	bi::setorigin (self, self->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * h));
}

// items.qc:215
void PlaceItem ()
{
	QCPP_FN (PlaceItem);
	const Ent self = game::self ();
	[[maybe_unused]] float oldz;
	// so it can be restored on respawn
	int t1 = QCPP_ADDRESS (G->self, fld::mdl, 97912);
	QCPP_STOREP (t1, self->model);
	// make extra wide
	self.set (&qfields::flags, qk::FL_ITEM);
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	self.set (&qfields::movetype, qk::MOVETYPE_TOSS);
	self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	float enableHoneyExtensions = qc::VR_GameUtil_EnableHoneyExtensions ();
	int t0 = QI (enableHoneyExtensions != 0.0f);
	if (t0)
	{
		t0 = QI ((float)((int)self->spawnflags & (int)qk::HONEY_SPAWNFLAG_ITEM_FLOATING));
	}
	if ((enableHoneyExtensions && QF (t0)) || qc::VR_CU_ItemFloats (self))
	{
		self.set (&qfields::movetype, qk::MOVETYPE_NONE);
		bi::setorigin (G->self, self->origin);
	}
	else
	{
		QSETF (G->self, fld::origin_z, 97938, self->origin.z + 6.0f);
		oldz = self->origin.z;
		if (!QI (bi::droptofloor ()) && !qc::VR_CU_ItemDrops (self, oldz))
		{
			bi::dprint (QS ("Bonus item fell out of level!\n"));
			bi::dprint (self->classname);
			bi::dprint (QS (" at "));
			bi::dprint (bi::vtos (self->origin));
			bi::dprint (QS ("\n"));
			bi::remove (G->self);
			return;
		}
		t0 = QI (qc::MG3_Campaign ());
		t1 = QI (QF (t0) != 0.0f);
		if (t1)
		{
			t1 = QI ((float)((int)self->spawnflags & (int)65536.0f));
		}
		if (QF (t0) && QF (t1))
		{
			// Dawn of the Machine's DROPTOFLOOR_DISABLE: placed, then it stays put
			self.set (&qfields::movetype, qk::MOVETYPE_NONE);
		}
	}
	t0 = QI (enableHoneyExtensions != 0.0f);
	if (t0)
	{
		t0 = QI ((float)((int)self->spawnflags & (int)qk::HONEY_SPAWNFLAG_ITEM_SECRET));
	}
	if (enableHoneyExtensions && QF (t0))
	{
		G->total_secrets = G->total_secrets + 1.0f;
		if (QCPP_SNOT (self->message))
		{
			self.set (&qfields::message, QS ("You found a secret item!"));
		}
		if ((G->skill == 0.0f) || QCPP_SEQ (E (G->world)->model, QS ("maps/start.bsp")))
		{
			qc::ambient_secret_think (self);
		}
		// Overriding self.touch and saving it to support items flagged as secret
	}
	// carryspike: th_die is the item's own touch. A carry set up before the placing (AD's STARTOFF item: its health or ammo
	// box's think2 ran while it waited hidden) keeps that in carry_use; saving the carry's handtouch instead made itemTouch
	// and VR_Carry_Handtouch call each other once the carry setup ran again (a stack overflow at the flat player's touch).
	// Placed again (handtouch already itemTouch), th_die already holds it.
	if (self->handtouch == game::Fn (fnum::VR_Carry_Handtouch) || self->handtouch == game::Fn (fnum::VR_PickupObj_Handtouch))
	{
		self.set (&qfields::th_die, self->carry_use);
	}
	else if (self->handtouch != game::Fn (fnum::itemTouch))
	{
		self.set (&qfields::th_die, self->handtouch);
	}
	self.set (&qfields::handtouch, game::Fn (fnum::itemTouch));
	const bool waits = qc::VR_CU_ItemWaits (self); // (Copper's: hidden until triggered)
	// (not the toolgun's ghost's probe: box3d::spawnClass)
	if (G->vr_spawn_live != 2.0f && !waits)
	{
		qc::SpawnAmmoBoxWeapons (G->self);
	}
	qc::VRScalePickup (self);
	qc::VRFloatPickup (self);
	setItemHome (self, self->movetype != qk::MOVETYPE_NONE);
	QSETF (G->self, fld::nextthink, 98000, G->time + 0.200000003f);
	self.set (&qfields::think, game::Fn (fnum::PlacedItem));
	qc::VRBoxObjectNow (self);
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)qk::SPAWNFLAG_TRIGGER_SPAWN))
	{
		qc::item_unspawn (self);
		return;
	}
	if (waits)
	{
		qc::item_unspawn (self);
		self.set (&qfields::use, game::Fn (fnum::VR_CU_ItemAppear));
		return;
	}
	if (qc::MG3_Campaign () &&
	    ((QCPP_SNE (self->classname, QS ("item_sigil")) && (float)((int)self->spawnflags & (int)qk::MG3_ITEM_SPAWNED)) ||
	     (QCPP_SEQ (self->classname, QS ("item_sigil")) && (float)((int)self->spawnflags & (int)128.0f))))
	{
		// Dawn of the Machine: one a trigger brings (upstream SPAWNED; vr_mg3_items.qc)
		qc::MG3_ItemUnspawn (self);
	}
}

// items.qc:307
void VRBoxObjectNow (Ent self)
{
	QCPP_FN (VRBoxObjectNow);
	if ((self->think2 != game::Fn (fnum::AfterPlacementAmmoBox)) &&
	    (self->think2 != game::Fn (fnum::AfterPlacementHealthBox)))
	{
		return;
	}
	if (self->think2 == game::Fn (fnum::AfterPlacementAmmoBox))
	{
		qc::AfterPlacementAmmoBox (self);
	}
	else
	{
		qc::AfterPlacementHealthBox (self);
	}
	self.set (&qfields::think2, game::Fn (fnum::SUB_Null));
	self.set (&qfields::nextthink2, 0.0f);
}

// items.qc:328
float VRPlaceItemNow ()
{
	QCPP_FN (VRPlaceItemNow);
	const Ent self = game::self ();
	if (self->think != game::Fn (fnum::PlaceItem))
	{
		return 1.0f;
	}
	qc::PlaceItem ();
	return self->nextthink >= 0.0f;
}

// items.qc:345
void StartItem (Ent self)
{
	QCPP_FN (StartItem);
	if (qc::VR_SF_SpawnInhibited (self) != 0.0f)
	{
		return;
	}
	// AD support: an AD map's STARTOFF item waits for its trigger (vr_ad_bridge.qc)
	if (qc::AD_ItemStartOff (self) != 0.0f)
	{
		return;
	}
	// the run's mutators' item hook (vr_run.qc)
	qc::VR_Run_ItemSpawned (self);
	// items start after other solids
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	self.set (&qfields::think, game::Fn (fnum::PlaceItem));
}

// items.qc:365
float T_Heal (Ent e, float healamount, float ignore)
{
	QCPP_FN (T_Heal);
	if (E (e)->health <= 0.0f)
	{
		return 0.0f;
	}
	if (!ignore && E (e)->health >= E (G->other)->max_health)
	{
		return 0.0f;
	}
	healamount = qbi::ceil (healamount);
	qc::MGH_ResetHunger (e);
	QSETF (e, fld::health, 98097, E (e)->health + healamount);
	if (!ignore && E (e)->health >= E (G->other)->max_health)
	{
		e.set (&qfields::health, E (G->other)->max_health);
	}
	float t0 = E (e)->health;
	if (t0 > qc::VR_MegaHealthCap (e))
	{
		e.set (&qfields::health, qc::VR_MegaHealthCap (e));
	}
	return 1.0f;
}

/*QUAKED item_health (.3 .3 1) (0 0 0) (32 32 32) rotten megahealth
Health box. Normally gives 25 points.
Rotten box heals 5-10 points,
megahealth will add 100 health, then
rot you down to your maximum health limit,
one point per second.
*/
// items.qc:399
void item_health (Ent self)
{
	QCPP_FN (item_health);
	self.set (&qfields::handtouch, game::Fn (fnum::health_touch));
	if ((float)((int)self->spawnflags & (int)qk::H_ROTTEN) != 0.0f)
	{
		bi::precache_model (QS ("maps/b_bh10.bsp"));
		bi::precache_sound (QS ("items/r_item1.wav"));
		bi::setmodel (self, QS ("maps/b_bh10.bsp"));
		self.set (&qfields::noise, QS ("items/r_item1.wav"));
		self.set (&qfields::healamount, 15.0f);
		self.set (&qfields::healtype, 0.0f);
		bi::setsize (self, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (32.0f, 32.0f, 16.0f));
		if (G->deathmatch != 0.0f)
		{
			self.set (&qfields::wait, 20.0f);
		}
	}
	else if ((float)((int)self->spawnflags & (int)qk::H_MEGA) != 0.0f)
	{
		bi::precache_model (QS ("maps/b_bh100.bsp"));
		bi::precache_sound (QS ("items/r_item2.wav"));
		bi::setmodel (self, QS ("maps/b_bh100.bsp"));
		self.set (&qfields::noise, QS ("items/r_item2.wav"));
		self.set (&qfields::healamount, 100.0f);
		self.set (&qfields::healtype, 2.0f);
		bi::setsize (self, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (32.0f, 32.0f, 32.0f));
		if (G->deathmatch != 0.0f)
		{
			self.set (&qfields::wait, 35.0f);
		}
	}
	else
	{
		bi::precache_model (QS ("maps/b_bh25.bsp"));
		bi::precache_sound (QS ("items/health1.wav"));
		bi::setmodel (self, QS ("maps/b_bh25.bsp"));
		self.set (&qfields::noise, QS ("items/health1.wav"));
		self.set (&qfields::healamount, 25.0f);
		self.set (&qfields::healtype, 1.0f);
		bi::setsize (self, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (32.0f, 32.0f, 16.0f));
		if (G->deathmatch != 0.0f)
		{
			self.set (&qfields::wait, 20.0f);
		}
	}
	qc::StartItem (self);
	self.set (&qfields::think2, game::Fn (fnum::AfterPlacementHealthBox));
	self.set (&qfields::nextthink2, G->time + 0.75f);
}

// A Megahealth's extra health rots away 5 s after it is taken, by an entity of its own (`owner`: who took it, `enemy`: the
// item): the item may be back, or another player's, long before that ends. Taken again by the same player: from the start.
static void startMegaRot (Ent item, Ent taker)
{
	QCPP_VM ();
	const Str name = QS ("vr_megahealth_rot");
	Ent rot = bi::find (G->world, fld::classname, name);
	while (rot && (rot->owner != taker || rot->enemy != item))
	{
		rot = bi::find (rot, fld::classname, name);
	}
	if (!rot)
	{
		rot = bi::spawn ();
		rot.set (&qfields::classname, name);
		rot.set (&qfields::owner, taker);
		rot.set (&qfields::enemy, item);
		rot.set (&qfields::think, game::Fn (fnum::item_megahealth_rot));
	}
	rot.set (&qfields::nextthink, G->time + 5.0f);
}

// items.qc:445
void health_touch ()
{
	QCPP_FN (health_touch);
	float t1 = F (78200); // (read before written on a path: the VM's slot)
	float t0;
	int s;
	// Megahealth?  Ignore max_health...
	if (E (G->self)->healtype == 2.0f)
	{
		t0 = E (G->other)->health;
		t0 = t0 >= qc::VR_MegaHealthCap (G->other);
		if (QI (t0))
		{
			return;
		}
		t0 = qc::T_Heal (G->other, E (G->self)->healamount, 1.0f);
		if (QI (t0))
			goto s98225;
		return;
	}
	t0 = qc::T_Heal (G->other, E (G->self)->healamount, 0.0f);
	if (!QI (t0))
	{
		return;
	}
	// (itemTouch: its targets fire)
s98225:
	G->item_taken = 1.0f;
	qc::VRItemPickupHaptic (G->other);
	qc::sprint (G->other, QS ("You receive "));
	s = bi::ftos (E (G->self)->healamount).id ();
	qc::sprint (G->other, Str (s));
	qc::sprint (G->other, QS (" health\n"));
	qc::sound (G->other, qk::CHAN_ITEM, Str (QI (E (G->self)->noise.bits ())), 1.0f, qk::ATTN_NORM);
	qc::stuffcmd (G->other, QS ("bf\n"));
	game::self ().set (&qfields::model, game::Str {});
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	t0 = E (G->self)->healtype == 2.0f;
	if (QI (t0))
	{
		t1 = !qc::RuneHasElder (G->other);
	}
	if ((t0 && t1) && qc::AD_MegaRot (G->other))
	{
		return;
	}
	t0 = E (G->self)->healtype == 2.0f;
	if (QI (t0))
	{
		t1 = !qc::RuneHasElder (G->other);
	}
	if ((t0 && t1) && qc::VR_RN_MegaRot (G->other))
	{
		return;
	}
	if (E (G->self)->healtype == 2.0f && !qc::RuneHasElder (G->other))
	{
		qc::VR_ItemUtil_EntAddItem (G->other, qk::IID_SUPERHEALTH);
		startMegaRot (game::self (), G->other);
	}
}

// items.qc:497
void item_megahealth_rot (Ent self)
{
	QCPP_FN (item_megahealth_rot);
	const Ent taker = self->owner;
	if (taker->health > taker->max_health)
	{
		taker.set (&qfields::health, taker->health - 1.0f);
		self.set (&qfields::nextthink, G->time + 1.0f);
		return;
	}
	qc::VR_ItemUtil_EntDelItem (taker, qk::IID_SUPERHEALTH);
	bi::remove (self);
}

// items.qc:525
float VR_Armor_Tier (Ent xArmor)
{
	QCPP_FN (VR_Armor_Tier);
	float ternary, ternary_77501;
	// return xArmor.classname == ITEM_NAME_ARMOR1 ? 0 : xArmor.classname == ITEM_NAME_ARMOR2 ? 1 : 2;
	if (QCPP_SEQ (E (xArmor)->classname, QS (qk::ITEM_NAME_ARMOR1)))
	{
		ternary = 0.0f;
		return ternary;
	}
	if (QCPP_SEQ (E (xArmor)->classname, QS (qk::ITEM_NAME_ARMOR2)))
	{
		ternary_77501 = 1.0f;
	}
	else
	{
		ternary_77501 = 2.0f;
	}
	ternary = ternary_77501;
	return ternary;
}

// items.qc:530
void armor_touch ()
{
	QCPP_FN (armor_touch);
	float ternary, ternary_77504;
	// self.classname == ITEM_NAME_ARMORINV);
	if (!(QCPP_SEQ (E (G->self)->classname, QS (qk::ITEM_NAME_ARMOR1)) ||
	      QCPP_SEQ (E (G->self)->classname, QS (qk::ITEM_NAME_ARMOR2)) ||
	      QCPP_SEQ (E (G->self)->classname, QS (qk::ITEM_NAME_ARMORINV))))
	{
		// (the ruleset's: vr_rules_numbers.qc)
		bi::bprint (QS (
		    "Assertion failure!\n'armor_touch' at 534\nExpression is false: 'self.classname == ITEM_NAME_ARMOR1 || self.classname == ITEM_NAME_ARMOR2 ||\n        self.classname == ITEM_NAME_ARMORINV'\n"));
	}
	float tier = qc::VR_Armor_Tier (G->self);
	// (the ruleset's: vr_rules_numbers.qc)
	float type = qc::VR_RN_ArmorType (tier);
	float value = 100.0f + (50.0f * tier);
	// itemId = tier == 2 ? IID_ARMOR3 : tier == 1 ? IID_ARMOR2 : IID_ARMOR1;
	if (tier == 2.0f)
	{
		ternary = qk::IID_ARMOR3;
	}
	else
	{
		if (tier == 1.0f)
		{
			ternary_77504 = 2.0f;
		}
		else
		{
			ternary_77504 = qk::IID_ARMOR1;
		}
		ternary = ternary_77504;
	}
	float itemId = ternary;
	// (only a better one, by the ruleset's rule)
	value = qc::VR_RN_ArmorTake (G->other, type, value);
	if (!QI (value))
	{
		return;
	}
	// (itemTouch: its targets fire)
	G->item_taken = 1.0f;
	G->other.set (&qfields::armortype, type);
	G->other.set (&qfields::armorvalue, value);
	// QVR: Survival Arena's Iron Skin (vr_arena_perks.qc)
	qc::VR_ARK_ArmorBonus (G->other, value);
	qc::VR_ItemUtil_EntDelItem (G->other, qk::IID_ARMOR1);
	qc::VR_ItemUtil_EntDelItem (G->other, qk::IID_ARMOR2);
	qc::VR_ItemUtil_EntDelItem (G->other, qk::IID_ARMOR3);
	qc::VR_ItemUtil_EntAddItem (G->other, itemId);
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	game::self ().set (&qfields::model, game::Str {});
	qc::VRItemPickupHaptic (G->other);
	qc::sprint (G->other, QS ("You got armor\n"));
	qc::sound (G->other, qk::CHAN_ITEM, QS ("items/armor1.wav"), 1.0f, qk::ATTN_NORM);
	qc::stuffcmd (G->other, QS ("bf\n"));
}

// items.qc:569
void impl_equipment_item (Ent self, Str xModelName, float xWait)
{
	QCPP_FN (impl_equipment_item);
	bi::precache_model (xModelName);
	bi::setmodel (self, xModelName);
	if (G->deathmatch != 0.0f)
	{
		self.set (&qfields::wait, xWait);
	}
}

// items.qc:607
float VR_PickupObj_Enabled (Ent xItem)
{
	QCPP_FN (VR_PickupObj_Enabled);
	if (!QI (qvr::vr_carry.value))
	{
		return 0.0f;
	}
	if (E (xItem)->vr_pickup_obj == qk::QVR_PICKUPOBJ_ARMOUR)
	{
		return float (qvr::vr_armor_wear.value != 0.0f);
	}
	// A map's weapon is one whatever Weapons and Keys says (VR_PickupObj_Mark).
	if (E (xItem)->vr_pickup_obj == 2.0f)
	{
		return 1.0f;
	}
	return float (qvr::vr_item_objects.value != 0.0f);
}

// items.qc:623
float VR_Armor_IsShard (Ent xArmor)
{
	QCPP_FN (VR_Armor_IsShard);
	return QCPP_SEQ (E (xArmor)->classname, QS ("item_armor_shard"));
}

// items.qc:629
float VR_Armor_IsBetter (Ent xPlayer, Ent xArmor)
{
	QCPP_FN (VR_Armor_IsBetter);
	if (qc::VR_Armor_IsShard (xArmor) != 0.0f)
	{
		return E (xPlayer)->armorvalue < 200.0f;
	}
	float tier = qc::VR_Armor_Tier (xArmor);
	float t90 = qc::VR_RN_ArmorType (tier);
	return float (qc::VR_RN_ArmorTake (xPlayer, t90, 100.0f + (50.0f * tier)) > 0.0f);
}

// items.qc:642
float VR_Armor_PointAtTorso (Ent xPlayer, glm::vec3 xPos)
{
	QCPP_FN (VR_Armor_PointAtTorso);
	float ternary;
	float m2u = qc::VRMetersToUnits ();
	glm::vec3 head = qc::VRGetHeadPos (xPlayer);
	if (qvne (E (xPlayer)->headpos, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		ternary = E (xPlayer)->v_viewangle.y;
	}
	else
	{
		ternary = E (xPlayer)->v_angle.y;
	}
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * ternary);
	glm::vec3 d = xPos - (head + (G->v_forward * (0.0599999987f * m2u)));
	float drop = 0.0f - d.z;
	d.z = 0.0f;
	return (drop >= (0.100000001f * m2u)) && (drop <= (0.699999988f * m2u)) &&
	       (qbi::vlen (d) <= (0.300000012f * m2u)) && (qdot (d, G->v_forward) >= (-0.150000006f * m2u));
}

// items.qc:655
float VR_Armor_AtTorso (Ent self, Ent xPlayer, float xHand, Ent xArmor)
{
	QCPP_FN (VR_Armor_AtTorso);
	if ((qc::VR_Armor_IsShard (xArmor) && (xPlayer == self)) && qc::VR_Carry_AtHolster (self, xHand))
	{
		return 1.0f;
	}
	float t1 = qc::VR_Armor_PointAtTorso (xPlayer,
	                                      (E (xPlayer)->handpos * float (xHand != qk::cVR_OffHand)) +
	                                          (E (xPlayer)->offhandpos * float (xHand == qk::cVR_OffHand)));
	if (!(t1 != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_Armor_PointAtTorso (xPlayer, (E (xArmor)->absmin + E (xArmor)->absmax) * 0.5f);
	}
	return t1 || F (OFS_RETURN);
}

// items.qc:667
void VR_PickupObj_Return (Ent xItem)
{
	QCPP_FN (VR_PickupObj_Return);
	xItem.set (&qfields::carry_player, G->world);
	xItem.set (&qfields::carry_2h, 0.0f);
	xItem.set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	xItem.set (&qfields::angles, E (xItem)->mangle);
	xItem.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	xItem.set (&qfields::avelocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	xItem.set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
	xItem.set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
	xItem.set (&qfields::owner, G->world);
	xItem.set (&qfields::movetype, E (xItem)->vr_wear_floats != 0.0f ? qk::MOVETYPE_NONE : qk::MOVETYPE_TOSS);
	xItem.set (&qfields::vr_rigid, !E (xItem)->vr_wear_floats);
	xItem.set (&qfields::flags, E (xItem)->flags - (float)((int)E (xItem)->flags & (int)qk::FL_ONGROUND));
	xItem.set (&qfields::rad_time, -999.0f);
	xItem.set (&qfields::fg_state, 0.0f);
	xItem.set (&qfields::fg_portal, 0.0f);
	bi::setorigin (xItem, itemHome (xItem));
	game::dprint (QS ("pickup: "), E (xItem)->classname, QS (" back at "), E (xItem)->origin, QS ("\n"));
}

// items.qc:719
float VR_Armor_LetGo (float xHand, Ent xArmor)
{
	QCPP_FN (VR_Armor_LetGo);
	const Ent self = game::self ();
	int ternary;
	if (!qvr::vr_armor_wear.value || !qc::VR_Armor_AtTorso (self, G->self, xHand, xArmor))
	{
		return 0.0f;
	}
	qc::VR_Carry_Take (xHand, xArmor);
	if (QCPP_SEQ (E (xArmor)->model, game::Str {}))
	{
		game::dprint (QS ("armour: worn ("),
		              E (xArmor)->classname,
		              QS ("), armour "),
		              self->armorvalue,
		              QS (" type "),
		              self->armortype,
		              QS ("\n"));
		qc::AD_ItemTaken (xArmor);
		return 1.0f;
	}
	bi::dprint (QS ("armour: not worn, yours is as good\n"));
	if (qc::VR_Armor_IsShard (xArmor) != 0.0f)
	{
		ternary = QS ("Your armour is full\n").id ();
	}
	else
	{
		ternary = QS ("Your armour is better\n").id ();
	}
	qc::sprint (G->self, Str (ternary));
	qc::sound (G->self, qk::CHAN_ITEM, QS ("player/land.wav"), 0.600000024f, qk::ATTN_NORM);
	if (self->ishuman != 0.0f)
	{
		qc::VR_Haptic_Refuse (xHand);
	}
	return 0.0f;
}

// items.qc:749
void VR_PickupObj_Holster (float xHand, Ent xItem)
{
	QCPP_FN (VR_PickupObj_Holster);
	const Ent self = game::self ();
	float had = 0.0f;
	if (E (xItem)->vr_itemId != 0.0f)
	{
		had = qc::VR_ItemUtil_EntHasItem (G->self, E (xItem)->vr_itemId);
	}
	qc::VR_Carry_Take (xHand, xItem);
	if (QCPP_SEQ (E (xItem)->model, game::Str {}))
	{
		game::dprint (QS ("pickup: "), E (xItem)->netname, QS (" taken at a holster\n"));
		qc::AD_ItemTaken (xItem);
		return;
	}
	qc::VR_Hand_Release (G->self, xHand, QS ("pickup"));
	if (((!had) && E (xItem)->vr_itemId) && qc::VR_ItemUtil_EntHasItem (G->self, E (xItem)->vr_itemId))
	{
		game::dprint (QS ("pickup: "), E (xItem)->netname, QS (" taken at a holster, left for the others\n"));
		qc::VR_PickupObj_Return (xItem);
		return;
	}
	game::dprint (QS ("pickup: "), E (xItem)->netname, QS (" not taken (you have it)\n"));
	qc::sound (G->self, qk::CHAN_ITEM, QS ("player/land.wav"), 0.600000024f, qk::ATTN_NORM);
	if (self->ishuman != 0.0f)
	{
		qc::VR_Haptic_Refuse (xHand);
	}
	qc::VR_Carry_Loose (xItem);
	xItem.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
}

// items.qc:784
void VR_Armor_HeldFrame (Ent self, float xHand, Ent xArmor)
{
	QCPP_FN (VR_Armor_HeldFrame);
	float t0 = qvr::vr_armor_wear.value;
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_Armor_AtTorso (self, self, xHand, xArmor);
	}
	float at = t0 && F (OFS_RETURN);
	if ((at && !E (xArmor)->vr_wear_hover) && self->ishuman)
	{
		bi::dprint (QS ("armour: over the torso\n"));
		if (qc::VR_Armor_IsBetter (self, xArmor) != 0.0f)
		{
			qc::VR_Haptic_HolsterHover (xHand);
		}
		else
		{
			qc::VR_Haptic_FaintTap (xHand);
		}
	}
	xArmor.set (&qfields::vr_wear_hover, at);
}

// items.qc:805
void VR_PickupObj_WeaponTouch ()
{
	QCPP_FN (VR_PickupObj_WeaponTouch);
	float hand = qc::VRGetTouchingHand (G->other);
	if (!(G->forcegrabCatching != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_Carry_GripPressed (G->other, hand);
	}
	if (((G->forcegrabCatching || F (OFS_RETURN)) || qc::VR_Carry_FloatGraceGrip (G->other, hand, G->self)) &&
	    qc::VR_Hand_Free (G->other, hand, G->forcegrabCatching != 0.0f ? qk::VR_HANDFREE_LOCKED : 0.0f))
	{
		game::self ().set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
		QCALLD (E (G->self)->carry_use);
		qc::AD_ItemTaken (G->self);
		if (QI (QCPP_SNE (E (G->self)->model, game::Str {})))
		{
			game::dprint (QS ("pickup: "), E (G->self)->netname, QS (" not taken away\n"));
			if (!(G->forcegrabCatching != 0.0f))
			{
				return;
			}
			qc::VR_PickupObj_Return (G->self);
			return;
		}
		game::dprint (QS ("pickup: "), E (G->self)->netname, QS (" taken as a weapon\n"));
		return;
	}
	qc::VR_Carry_Nudge (G->other, hand, G->self);
}

// items.qc:836
void VR_PickupObj_Handtouch ()
{
	QCPP_FN (VR_PickupObj_Handtouch);
	if (qc::MG1_Campaign () && E (G->self)->MG1_rune_locked)
	{
		return;
	}
	if (!QI (qc::VR_PickupObj_Enabled (G->self)))
	{
		// touching takes it
		QCALLD (E (G->self)->carry_use);
		qc::AD_ItemTaken (G->self);
		return;
	}
	if (!E (G->self)->vr_rigid && E (G->self)->carry_player == G->world)
	{
		bi::anglemod (100.0f * G->time);
		QSETF (G->self, fld::angles_y, 98854, F (OFS_RETURN));
	}
	if (qc::VR_Run_RefusesEnt (G->self) != 0.0f)
	{
		if (QCPP_SEQ (E (G->other)->classname, QS ("player")) && !qc::VRIsTouchingHandFake (G->other))
		{
			float t90 = qc::VRGetTouchingHand (G->other);
			qc::VR_Carry_Nudge (G->other, t90, G->self);
		}
		return;
	}
	if (QCPP_SEQ (E (G->other)->classname, QS ("player")) && qc::VRIsTouchingHandFake (G->other))
	{
		// A player's body takes a hanging weapon only under "Touch takes them" (weapon_touch: into a free hand), and
		// not one a force grab is pulling: the hand that pulls it catches it.
		if (E (G->other)->ishuman != 0.0f && E (G->self)->vr_pickup_obj == 2.0f &&
		    (qvr::vr_item_objects.value != 0.0f || E (G->self)->fg_state != 0.0f))
		{
			return;
		}
		if ((E (G->other)->ishuman && !(!(float)((int)E (G->other)->vrbits0 & (int)qk::QVR_VRBITS0_HANDSTRACKED)) &&
		     !qc::VR_FlatPlay (G->other)) &&
		    E (G->self)->vr_pickup_obj != qk::QVR_PICKUPOBJ_WEAPON)
		{
			return;
		}
		QCALLD (E (G->self)->carry_use);
		qc::AD_ItemTaken (G->self);
		return;
	}
	if (E (G->self)->vr_pickup_obj == qk::QVR_PICKUPOBJ_WEAPON && QCPP_SEQ (E (G->other)->classname, QS ("player")))
	{
		qc::VR_PickupObj_WeaponTouch ();
		return;
	}
	qc::VR_Carry_Handtouch ();
	qc::AD_ItemTaken (G->self);
	if (E (G->self)->carry_player != G->world)
	{
		// held, it no longer spins as a pickup
		game::self ().set (&qfields::vr_rigid, 1.0f);
		// no buzz for where it was taken
		game::self ().set (&qfields::vr_wear_hover, 1.0f);
	}
}

// items.qc:894
void VR_PickupObj_Mark (Ent self, float xKind)
{
	QCPP_FN (VR_PickupObj_Mark);
	int ternary;
	if (xKind == qk::QVR_PICKUPOBJ_ARMOUR)
	{
		ternary = QI (!qvr::vr_armor_wear.value);
	}
	// pickkey (his answer 2026-12-18: "I would like the player to have to force-grab weapons even in flatscreen"): a
	// map's weapon is an object under "Touch takes them" too, so a hand and a force grab take it under both. Under that
	// one walking over it does as well (his answer 2026-12-20; VR_PickupObj_Handtouch).
	else if (xKind == 2.0f)
	{
		ternary = 0;
	}
	else
	{
		ternary = QI (!qvr::vr_item_objects.value);
	}
	if (ternary)
	{
		return;
	}
	self.set (&qfields::vr_pickup_obj, xKind);
	self.set (&qfields::think2, game::Fn (fnum::VR_PickupObj_Place));
	// just after PlaceItem
	self.set (&qfields::nextthink2, G->time + 0.300000012f);
}

// items.qc:909
void VR_PickupObj_Place (Ent self)
{
	QCPP_FN (VR_PickupObj_Place);
	float ternary;
	if (QCPP_SEQ (self->model, game::Str {}))
	{
		// not spawned yet (a trigger spawns it)
		self.set (&qfields::nextthink2, G->time + 0.5f);
		return;
	}
	if (self->think == game::Fn (fnum::PlaceItem))
	{
		self.set (&qfields::nextthink2, G->time + 0.0500000007f);
		return;
	}
	if ((self->vr_pickup_obj == qk::QVR_PICKUPOBJ_ARMOUR) && !qc::VR_Armor_IsShard (self))
	{
		ternary = qvr::vr_armor_scale.value;
	}
	else
	{
		ternary = qvr::vr_pickup_scale.value;
	}
	float s = ternary;
	// (a weapon drawn as its prop: at its size, as the weapon dropped is)
	if ((s <= 0.0f) || self->vr_pickup_spin)
	{
		s = 1.0f;
	}
	// PlaceItem dropped its box onto the floor
	float floorZ = self->origin.z + self->mins.z;
	QSETV (OFS_RETURN, qc::VR_ScaleUtil_GetUniformScaleVector (s));
	qc::VR_ScaleUtil_SetScale (self, QV (OFS_RETURN));
	self.set (&qfields::model_scale_origin, glm::vec3 (0.0f, 0.0f, 0.0f));
	self.set (&qfields::model_offset, glm::vec3 (0.0f, 0.0f, 0.0f));
	glm::vec3 lo = bi::modelbounds (self, 0.0f) * s;
	glm::vec3 hi = bi::modelbounds (self, 1.0f) * s;
	if (self->vr_pickup_spin != 0.0f)
	{
		self.set (&qfields::model_offset, bi::modeloffsetto (self, glm::vec3 (0.0f, 0.0f, 0.0f)));
		lo = bi::drawnbounds (self, 0.0f);
		hi = bi::drawnbounds (self, 1.0f);
	}
	bi::setsize (self, lo, hi);
	float h = qvr::vr_item_float_height.value;
	// (spawnflag "Rests where placed": on a table or a shelf, not Item Float Height over it: vrtutorial's benches)
	if ((int)self->spawnflags & VR_ITEM_RESTS)
	{
		h = 0.0f;
	}
	self.set (&qfields::vr_wear_floats, 0.0f);
	if ((self->movetype == qk::MOVETYPE_NONE) || (h > 0.0f))
	{
		self.set (&qfields::vr_wear_floats, 1.0f);
	}
	if (self->movetype != qk::MOVETYPE_NONE)
	{
		glm::vec3 o = self->origin;
		o.z = floorZ + qvr::pickup::objectLift (lo.z, hi.z, h);
		bi::setorigin (self, o);
	}
	setItemHome (self, !self->vr_wear_floats);
	self.set (&qfields::rad_time, -999.0f);
	qc::MakeGrabbable (self);
	self.set (&qfields::flags, (float)((int)self->flags | (int)qk::FL_FORCEGRABBABLE));
	self.set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	self.set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
	qc::SetThrownWeaponDealDamage (self, 0.0f);
	qc::SetThrownWeaponDisappearOnHit (self, 0.0f);
	self.set (&qfields::think, game::Fn (fnum::forcegrabbable_item_think));
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
	self.set (&qfields::touch, game::Fn (fnum::forcegrabbable_touch));
	self.set (&qfields::owner, G->world);
	qc::VR_Carry_Setup (self);
	self.set (&qfields::handtouch, game::Fn (fnum::VR_PickupObj_Handtouch));
	self.set (&qfields::vr_wearable, self->vr_pickup_obj == qk::QVR_PICKUPOBJ_ARMOUR);
	if (self->vr_wear_floats != 0.0f)
	{
		// until a hand takes it or knocks it (VR_Carry_Loose)
		self.set (&qfields::movetype, qk::MOVETYPE_NONE);
		// spins as a pickup meanwhile
		self.set (&qfields::vr_rigid, 0.0f);
	}
	bi::dprint (QS ("pickup: "));
	bi::dprint (self->classname);
	bi::dprint (QS (" an object at "));
	bi::dprint (bi::vtos (self->origin));
	bi::dprint (QS (", box "));
	bi::dprint (bi::vtos (self->mins));
	bi::dprint (QS (" "));
	bi::dprint (bi::vtos (self->maxs));
	bi::dprint (QS ("\n"));
}

// items.qc:994
void impl_equipment_armor (Ent self, float xSkin)
{
	QCPP_FN (impl_equipment_armor);
	qc::impl_equipment_item (self, QS ("progs/armor.mdl"), 20.0f);
	self.set (&qfields::handtouch, game::Fn (fnum::armor_touch));
	self.set (&qfields::skin, xSkin);
	bi::setsize (self, glm::vec3 (-11.0f, -11.0f, 0.0f), glm::vec3 (11.0f, 11.0f, 31.0f));
	qc::StartItem (self);
	qc::VR_PickupObj_Mark (self, qk::QVR_PICKUPOBJ_ARMOUR);
}

/*QUAKED item_armor1 (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// items.qc:1007
void item_armor1 (Ent self)
{
	QCPP_FN (item_armor1);
	qc::impl_equipment_armor (self, 0.0f);
}

/*QUAKED item_armor2 (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// items.qc:1014
void item_armor2 (Ent self)
{
	QCPP_FN (item_armor2);
	qc::impl_equipment_armor (self, 1.0f);
}

/*QUAKED item_armorInv (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// items.qc:1021
void item_armorInv (Ent self)
{
	QCPP_FN (item_armorInv);
	qc::impl_equipment_armor (self, 2.0f);
}

// items.qc:1026
void item_armorinv ()
{
	QCPP_FN (item_armorinv);
	qc::item_armorInv (game::self ());
}

// items.qc:1039
void bound_other_ammo ()
{
	QCPP_FN (bound_other_ammo);
	float t90 = qc::VR_MaxAmmo (G->other, qk::AID_SHELLS);
	G->other.set (&qfields::ammo_shells, qbi::min_ (E (G->other)->ammo_shells, t90));
	float t92 = qc::VR_MaxAmmo (G->other, qk::AID_NAILS);
	G->other.set (&qfields::ammo_nails, qbi::min_ (E (G->other)->ammo_nails, t92));
	float t94 = qc::VR_MaxAmmo (G->other, qk::AID_ROCKETS);
	G->other.set (&qfields::ammo_rockets, qbi::min_ (E (G->other)->ammo_rockets, t94));
	float t96 = qc::VR_MaxAmmo (G->other, qk::AID_CELLS);
	G->other.set (&qfields::ammo_cells, qbi::min_ (E (G->other)->ammo_cells, t96));
	float t98 = qc::VR_MaxAmmo (G->other, qk::AID_LAVA_NAILS);
	G->other.set (&qfields::ammo_lava_nails, qbi::min_ (E (G->other)->ammo_lava_nails, t98));
	float t100 = qc::VR_MaxAmmo (G->other, qk::AID_MULTI_ROCKETS);
	G->other.set (&qfields::ammo_multi_rockets, qbi::min_ (E (G->other)->ammo_multi_rockets, t100));
	float t102 = qc::VR_MaxAmmo (G->other, qk::AID_PLASMA);
	G->other.set (&qfields::ammo_plasma, qbi::min_ (E (G->other)->ammo_plasma, t102));
}

// items.qc:1060
void weapon_touch ()
{
	QCPP_FN (weapon_touch);
	float hadammo, leave, touchinghandIsBody, weaponId, ternary, ammoId, clip, touchinghand, t0, t1, t2, t4;
	int stemp;
	touchinghandIsBody = qc::VRIsTouchingHandFake (G->other);
	// Walking over a hanging weapon: nothing, unless "Weapons and Keys" is "Touch takes them" and a hand is free.
	const bool walking = E (G->other)->ishuman != 0.0f && touchinghandIsBody != 0.0f;
	if (walking && qvr::vr_item_objects.value != 0.0f)
	{
		return;
	}
	t0 = E (G->other)->ishuman;
	if (t0 && (!touchinghandIsBody))
	{
		// if((!forcegrabCatching && !VR_HandGrabUtil_IsHandGrabbing(other, VRGetTouchingHand(other))) ||
		t0 = qc::VRGetTouchingHand (G->other);
		t1 = E (G->other)->vrbits0;
		t0 = G->forcegrabCatching != 0.0f
		         ? 0.0f
		         : !(((!(!(float)((int)t1 & 8))) * (t0 != 0.0f)) +
		             ((!(!(float)((int)E (G->other)->vrbits0 & (int)qk::QVR_VRBITS0_OFFHAND_GRABBING))) * (t0 == 0.0f)));
		if (!QI (t0))
		{
			F (OFS_RETURN) = qc::VRGetTouchingHand (G->other);
			t1 = !qc::VR_Hand_Free (G->other, F (OFS_RETURN), qk::VR_HANDFREE_LOCKED);
		}
		if (t0 || t1)
		{
			return;
		}
	}

	// A body overlap must respect client-side gear and locked force grabs as well as solid objects.
	// An explicit hand catch above may claim its own lock. A passive pickup cannot.
	const auto walkFree = [] (Ent player, float hand)
	{
		const int gear = 1 << (hand == 0.f ? 17 : 18); // vr_server.cpp, QVR_VRBITS0_{OFF,MAIN}HAND_BUSY
		// (a flat player's hand resting on his gun's grip is free, as it is for his grab and force grab)
		return !(static_cast<int> (player->vrbits0) & gear) &&
		       (qc::VR_FlatPlay (player) ? qc::VR_FlatGrab_CanHandGrab (player, hand)
		                                 : qc::VR_Hand_Free (player, hand, 0.f)) != 0.f;
	};
	const bool mainFree = walking && walkFree (G->other, 1.0f);
	if (walking && !mainFree && !walkFree (G->other, 0.0f))
	{
		return; // (both hands full: the weapon stays, with its ammo)
	}
	if ((G->deathmatch == 2.0f) || G->coop)
	{
		leave = 1.0f;
	}
	else
	{
		leave = 0.0f;
		// weaponId = (self.weapon > WID_FIST && self.weapon <= WID_LAST) ? self.weapon : WeaponClassNameToWeaponId(self.classname);
	}
	t0 = E (G->self)->weapon > WID_FIST;
	if (QI (t0))
	{
		t1 = E (G->self)->weapon <= 31.0f;
	}
	if (t0 && t1)
	{
		ternary = E (G->self)->weapon;
	}
	else
	{
		ternary = qc::WeaponClassNameToWeaponId (Str (QI (E (G->self)->classname.bits ())));
	}
	weaponId = ternary;
	if (weaponId == WID_FIST)
	{
		bi::objerror (QS ("weapon_touch: unknown classname"));
	}
	// the run's mutators: Melee Only leaves guns (vr_run.qc)
	t0 = qc::VR_Run_RefusesPickup (weaponId) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	if (leave != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_WeaponUtil_EntHasWeapon (G->other, weaponId);
	}
	t0 = leave && F (OFS_RETURN);
	if (QI (t0))
	{
		t1 = !qc::DW_PickupNewVariant (G->self, G->other);
	}
	if (t0 && t1)
	{
		// (a variant he doesn't own yet, as Dwell's Crystal Lance with a lightning gun: taken)
		return;
	}
	// ammoId = WeaponIdToAmmoId(weaponId, 0 /* weaponflags ./);
	ammoId = qc::WeaponIdToAmmoId (weaponId, 0.0f);
	// AD support: the Shadow Axe's pickup (weapon_upgrade_axe) is an axe: no ammo
	if (ammoId != qk::AID_NONE)
	{
		hadammo = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->other, ammoId);
		t0 = hadammo + qc::WeaponIdToInitialAmmoCount (weaponId);
		qc::VR_AmmoUtil_SetAmmoCountByAmmoId (G->other, ammoId, t0);
	}
	// (itemTouch: its targets fire; in coop and deathmatch 2 it stays, taken by this player)
	G->item_taken = 1.0f;
	qc::VRItemPickupHaptic (G->other);
	qc::sprint (G->other, QS ("You got the "));
	qc::sprint (G->other, Str (QI (E (G->self)->netname.bits ())));
	qc::sprint (G->other, QS ("\n"));
	qc::VR_SoundVaried (G->other, qk::CHAN_ITEM, QS ("weapons/pkup.wav"), 1.0f, qk::ATTN_NORM);
	qc::stuffcmd (G->other, QS ("bf\n"));
	qc::bound_other_ammo ();
	clip = 0.0f;
	t0 = E (G->other)->ishuman;
	if (t0 != 0.0f)
	{
		F (OFS_RETURN) = qc::VRIsWeaponReloadingEnabledForWeapon (G->other, weaponId);
	}
	const bool reloadOn = t0 && F (OFS_RETURN);
	if (reloadOn)
	{
		t0 = qc::WeaponIdToBaseClipSize (weaponId);
		clip = qbi::max_ (0.0f, qbi::min_ (t0, qc::VR_AmmoUtil_GetAmmoCountByAmmoId (G->other, ammoId)));
		qc::VR_AmmoUtil_DelAmmoCountByAmmoId (G->other, ammoId, clip);
	}
	qc::VR_WeaponUtil_EntAddWeapon (G->other, weaponId);
	// a mod weapon's variant his from now on, with or without a hand for it (a bot's too)
	qc::DW_PickupOwned (G->self, G->other);
	stemp = G->self.ofs ();
	G->self = G->other;
	if (touchinghandIsBody != 0.0f)
	{
		if (E (G->other)->ishuman != 0.0f)
		{
			// into the free hand, the main one first
			const float hand = mainFree ? 1.0f : 0.0f;
			qc::VRGiveEntWeapon (G->other, hand, weaponId, 0.0f, clip);
			qc::AD_UpgradeGiven (game::self (), Ent (stemp), G->other, hand);
			qc::DW_VariantGiven (Ent (stemp), G->other, hand);
			qc::W_SetCurrentAmmoFor (game::self (), hand);
			if (!qc::VR_FlatPlay (G->other))
			{
				qc::VR_Scene_HoldGiven (G->other, hand); // (an open hand: it stays there until he first lets go of his grip)
			}
		}
		else
		{
			t0 = E (G->other)->weapon;
			t4 = t0 + (E (G->other)->weapon2 * 0.0f);
			t2 = E (G->other)->weaponflags;
			qc::DropWeaponInHand (game::self (), G->other, qk::cVR_MainHand, t4, t2 + (E (G->other)->weaponflags2 * 0.0f));
		}
	}
	else
	{
		touchinghand = qc::VRGetTouchingHand (G->other);
		t4 = qc::VRIsHandEmpty (G->other, touchinghand);
		if (!QI (t4))
		{
			bi::bprint (QS ("BUG: Attempting to pick weapon with full hand."));
		}
		qc::VRGiveEntWeapon (G->other, touchinghand, weaponId, 0.0f, clip);
		// AD support: an upgrade's on the weapon it gives
		qc::AD_UpgradeGiven (game::self (), Ent (stemp), G->other, touchinghand);
		// Dwell's weapons: their variant
		qc::DW_VariantGiven (Ent (stemp), G->other, touchinghand);
		qc::W_SetCurrentAmmoFor (game::self (), touchinghand);
	}
	G->self = Ent (stemp);
	if (leave != 0.0f)
	{
		return;
	}
	game::self ().set (&qfields::model, game::Str {});
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
}

// items.qc:1215
void VR_WeaponPickup_Centre (Ent self)
{
	QCPP_FN (VR_WeaponPickup_Centre);
	self.set (&qfields::model_offset, bi::modeloffsetto (self, glm::vec3 (0.0f, 0.0f, 1.0f) * self->vr_pickup_mid));
	glm::vec3 lo = bi::drawnbounds (self, 0.0f);
	if (lo.z < -3.0f)
	{
		self.set (&qfields::model_offset,
		          bi::modeloffsetto (self, glm::vec3 (0.0f, 0.0f, 1.0f) * ((self->vr_pickup_mid - 3.0f) - lo.z)));
	}
}

// items.qc:1225
void weapon_item_think (Ent self)
{
	QCPP_FN (weapon_item_think);
	if (self->vr_pickup_spin == 1.0f && !self->vr_pickup_obj)
	{
		qc::VR_WeaponPickup_Centre (self);
		// (centred with the weapon models' scale)
		self.set (&qfields::vr_pickup_spin, 2.0f);
	}
}

// items.qc:1246
void VR_WeaponPickup_SetModel (Ent self, Str xClassic, float xWeaponId)
{
	QCPP_FN (VR_WeaponPickup_SetModel);
	int prop = qc::WeaponIdToModel (xWeaponId, 0.0f).id ();
	float hasProp = bi::fileexists (Str (prop));
	float hasClassic = bi::fileexists (xClassic);
	self.set (&qfields::vr_pickup_mid, 8.0f);
	if (hasClassic != 0.0f)
	{
		bi::precache_model (xClassic);
		bi::setmodel (self, xClassic);
		glm::vec3 clo = bi::modelbounds (self, 0.0f);
		glm::vec3 chi = bi::modelbounds (self, 1.0f);
		// (the classic model drawn at it: VRScalePickup)
		float cs = qvr::vr_pickup_scale.value;
		QSETF (self, fld::vr_pickup_mid, 99561, ((clo.z + chi.z) * 0.5f) * (cs > 0.0f ? cs : 1.0f));
	}
	if (hasProp != 0.0f)
	{
		bi::precache_model (Str (prop));
	}
	self.set (&qfields::vr_pickup_spin, 0.0f);
	self.set (&qfields::model_offset, glm::vec3 (0.0f, 0.0f, 0.0f));
	if (!hasProp || (hasClassic && !qvr::vr_pickup_prop_models.value))
	{
		bi::setmodel (self, Str (hasClassic != 0.0f ? xClassic.id () : prop));
		return;
	}
	bi::setmodel (self, Str (prop));
	self.set (&qfields::vr_pickup_spin, 1.0f);
	qc::VR_WeaponPickup_Centre (self);
}

// items.qc:1279
void impl_weapon_item (Ent self, Str xModelName, float xWeaponId)
{
	QCPP_FN (impl_weapon_item);
	if (!QI (qc::VR_Pack_WeaponAvailable (xWeaponId)))
	{
		bi::remove (self);
		return;
	}
	qc::VR_WeaponPickup_SetModel (self, xModelName, xWeaponId);
	self.set (&qfields::weapon, xWeaponId);
	self.set (&qfields::vr_itemId, qc::WeaponIdToItemId (self->weapon));
	self.set (&qfields::netname, qc::WeaponIdToWeaponName (self->weapon));
	self.set (&qfields::handtouch, game::Fn (fnum::weapon_touch));
	self.set (&qfields::think2, game::Fn (fnum::weapon_item_think));
	self.set (&qfields::nextthink2, G->time + 0.0500000007f);
	bi::setsize (self, glm::vec3 (-8.0f, -8.0f, -4.0f), glm::vec3 (8.0f, 8.0f, 38.0f));
	if (G->deathmatch != 0.0f)
	{
		self.set (&qfields::wait, 30.0f);
	}
	qc::StartItem (self);
	qc::VR_PickupObj_Mark (self, qk::QVR_PICKUPOBJ_WEAPON);
}

/*QUAKED weapon_shotgun (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// items.qc:1298
void weapon_shotgun (Ent self)
{
	QCPP_FN (weapon_shotgun);
	qc::impl_weapon_item (self, QS ("progs/g_shot0.mdl"), WID_SHOTGUN);
}

/*QUAKED weapon_supershotgun (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// items.qc:1306
void weapon_supershotgun (Ent self)
{
	QCPP_FN (weapon_supershotgun);
	qc::impl_weapon_item (self, QS ("progs/g_shot.mdl"), WID_SUPER_SHOTGUN);
}

/*QUAKED weapon_nailgun (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// items.qc:1313
void weapon_nailgun (Ent self)
{
	QCPP_FN (weapon_nailgun);
	qc::impl_weapon_item (self, QS ("progs/g_nail.mdl"), WID_NAILGUN);
}

/*QUAKED weapon_supernailgun (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// items.qc:1320
void weapon_supernailgun (Ent self)
{
	QCPP_FN (weapon_supernailgun);
	qc::impl_weapon_item (self, QS ("progs/g_nail2.mdl"), WID_SUPER_NAILGUN);
}

/*QUAKED weapon_grenadelauncher (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// items.qc:1327
void weapon_grenadelauncher (Ent self)
{
	QCPP_FN (weapon_grenadelauncher);
	qc::impl_weapon_item (self, QS ("progs/g_rock.mdl"), WID_GRENADE_LAUNCHER);
}

/*QUAKED weapon_rocketlauncher (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// items.qc:1334
void weapon_rocketlauncher (Ent self)
{
	QCPP_FN (weapon_rocketlauncher);
	qc::impl_weapon_item (self, QS ("progs/g_rock2.mdl"), WID_ROCKET_LAUNCHER);
}

/*QUAKED weapon_lightning (0 .5 .8) (-16 -16 0) (16 16 32)
*/
// items.qc:1341
void weapon_lightning (Ent self)
{
	QCPP_FN (weapon_lightning);
	qc::impl_weapon_item (self, QS ("progs/g_light.mdl"), WID_LIGHTNING);
}

// items.qc:1355
void ammo_touch ()
{
	QCPP_FN (ammo_touch);
	int t0;
	if (QCPP_SEQ (E (G->self)->model, game::Str {}) || (E (G->self)->solid == qk::SOLID_NOT))
	{
		return;
	}
	// Melee Only: no rounds for a gun you can't hold (vr_run_meleeonly.qc)
	if (qc::VR_Run_RefusesEnt (G->self) != 0.0f)
	{
		return;
	}
	if (E (G->self)->weapon == qk::AID_SHELLS)
	{
		t0 = QI (E (G->other)->ammo_shells);
		if (QF (t0) >= qc::VR_MaxAmmo (G->other, qk::AID_SHELLS))
		{
			return;
		}
		G->other.set (&qfields::ammo_shells, E (G->other)->ammo_shells + E (G->self)->aflag);
	}
	else if (E (G->self)->weapon == qk::AID_NAILS)
	{
		t0 = QI (E (G->other)->ammo_nails);
		if (QF (t0) >= qc::VR_MaxAmmo (G->other, qk::AID_NAILS))
		{
			return;
		}
		G->other.set (&qfields::ammo_nails, E (G->other)->ammo_nails + E (G->self)->aflag);
	}
	else if (E (G->self)->weapon == qk::AID_ROCKETS)
	{
		t0 = QI (E (G->other)->ammo_rockets);
		if (QF (t0) >= qc::VR_MaxAmmo (G->other, qk::AID_ROCKETS))
		{
			return;
		}
		G->other.set (&qfields::ammo_rockets, E (G->other)->ammo_rockets + E (G->self)->aflag);
	}
	else if (E (G->self)->weapon == qk::AID_CELLS)
	{
		t0 = QI (E (G->other)->ammo_cells);
		if (QF (t0) >= qc::VR_MaxAmmo (G->other, qk::AID_CELLS))
		{
			return;
		}
		G->other.set (&qfields::ammo_cells, E (G->other)->ammo_cells + E (G->self)->aflag);
	}
	else if (E (G->self)->weapon == qk::AID_LAVA_NAILS)
	{
		t0 = QI (E (G->other)->ammo_lava_nails);
		if (QF (t0) >= qc::VR_MaxAmmo (G->other, qk::AID_LAVA_NAILS))
		{
			return;
		}
		G->other.set (&qfields::ammo_lava_nails, E (G->other)->ammo_lava_nails + E (G->self)->aflag);
	}
	else if (E (G->self)->weapon == qk::AID_MULTI_ROCKETS)
	{
		t0 = QI (E (G->other)->ammo_multi_rockets);
		if (QF (t0) >= qc::VR_MaxAmmo (G->other, qk::AID_MULTI_ROCKETS))
		{
			return;
		}
		G->other.set (&qfields::ammo_multi_rockets, E (G->other)->ammo_multi_rockets + E (G->self)->aflag);
	}
	else if (E (G->self)->weapon == qk::AID_PLASMA)
	{
		t0 = QI (E (G->other)->ammo_plasma);
		if (QF (t0) >= qc::VR_MaxAmmo (G->other, qk::AID_PLASMA))
		{
			return;
		}
		G->other.set (&qfields::ammo_plasma, E (G->other)->ammo_plasma + E (G->self)->aflag);
	}
	qc::bound_other_ammo ();
	// (itemTouch: its targets fire)
	G->item_taken = 1.0f;
	qc::VRItemPickupHaptic (G->other);
	qc::sprint (G->other, QS ("You got the "));
	qc::sprint (G->other, Str (QI (E (G->self)->netname.bits ())));
	qc::sprint (G->other, QS ("\n"));
	qc::sound (G->other, qk::CHAN_ITEM, QS ("weapons/lock4.wav"), 1.0f, qk::ATTN_NORM);
	qc::stuffcmd (G->other, QS ("bf\n"));
	{
		const SelfScope selfScope (G->other);
		qc::W_SetCurrentAmmo (game::self ());
	}
	game::self ().set (&qfields::model, game::Str {});
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
}

// items.qc:1431
void PlacedItem ()
{
	const FnFrame frame (fnum::PlacedItem);
}

// items.qc:1435
void forcegrabbable_item_reposition (Ent self, float xTime)
{
	QCPP_FN (forcegrabbable_item_reposition);
	glm::vec3 o0 = self->origin;
	o0.z = 0.0f;
	const glm::vec3 home = itemHome (self);
	glm::vec3 o1 = home;
	o1.z = 0.0f;
	float origDiff = qbi::vlen (o1 - o0);
	if (origDiff > 1.0f || G->time < self->nextthink2)
	{
		if (self->rad_time == -999.0f)
		{
			self.set (&qfields::rad_time, G->time + xTime);
			return;
		}
		if (G->time >= self->rad_time || self->solid == qk::SOLID_NOT)
		{
			bi::setorigin (self, home);
			self.set (&qfields::rad_time, -999.0f);
			if (self->solid != qk::SOLID_NOT)
			{
				qc::sound (self, qk::CHAN_AUTO, QS ("misc/r_tele4.wav"), 0.25f, qk::ATTN_NORM);
			}
		}
	}
}

// (aditemthink) True when forcegrabbable_item_think would change nothing but its .nextthink: each of its branches'
// conditions false (the propthink's in qvr::propthink::idle; ROUND27 "aditemthink" has the table). Exact, not a
// guess from the hands' distance: a box at rest out of water with nothing due is idle, anything else thinks.
static bool forcegrabbable_item_idle (Ent self)
{
	QCPP_VM ();
	// forcegrabbable_item_reposition: off (single player), or where it was placed (within 1 unit across) and past
	// .nextthink2 (no return timer started, none due)
	if (G->vr_forcegrabbable_return > 0.0f)
	{
		glm::vec3 o0 = self->origin;
		o0.z = 0.0f;
		glm::vec3 o1 = itemHome (self);
		o1.z = 0.0f;
		if (qbi::vlen (o1 - o0) > 1.0f || G->time < self->nextthink2)
			return false;
	}
	// A floating pickup turns every think. Rigid ones only need the simulation below.
	if (self->vr_pickup_obj != 0.0f && self->vr_rigid == 0.0f)
		return false;
	return qvr::propthink::idle (self.ed ());
}

// items.qc:1464
void forcegrabbable_item_think (Ent self)
{
	QCPP_FN (forcegrabbable_item_think);
	if (self->carry_player != G->world)
	{
		self.set (&qfields::nextthink, G->time + 0.0199999996f);
		return;
	}
	// (aditemthink) idle (AD's ~220 boxes at rest in ad_sepulcher): only the next think set, as the full one ends
	// (sv_perf_off 262144: always in full; vr_itemthink_verify 1: in full and checked to have changed nothing)
	const bool idle = qvr::propthink::itemGateOn () && forcegrabbable_item_idle (self);
	if (idle && !qvr::propthink::itemVerifying ())
	{
		qvr::propthink::itemSkipped ();
		self.set (&qfields::nextthink, G->time + 0.0199999996f);
		return;
	}
	qvr::propthink::itemThought ();
	const qvr::propthink::ItemMark before = idle ? qvr::propthink::itemMark (self.ed (), G->time + 0.0199999996f)
	                                             : qvr::propthink::ItemMark {};
	glm::vec3 wasAt = self->origin;
	// (vr_cvars.qc, once a frame)
	if (G->vr_forcegrabbable_return > 0.0f)
	{
		qc::forcegrabbable_item_reposition (self, G->vr_forcegrabbable_return);
	}
	if (self->vr_pickup_obj != 0.0f)
	{
		if (self->vr_wear_floats && qvne (self->origin, wasAt) && qveq (self->origin, self->oldorigin))
		{
			self.set (&qfields::movetype, qk::MOVETYPE_NONE);
			self.set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			self.set (&qfields::vr_spin, glm::vec3 (0.0f, 0.0f, 0.0f));
			self.set (&qfields::angles, self->mangle);
			self.set (&qfields::vr_rigid, 0.0f);
		}
		else
		{
			if (!self->vr_rigid && (self->movetype != qk::MOVETYPE_NONE))
			{
				self.set (&qfields::vr_rigid, 1.0f);
			}
		}
		if (!self->vr_rigid && (self->movetype == qk::MOVETYPE_NONE))
		{
			bi::anglemod (100.0f * G->time);
			QSETF (self, fld::angles_y, 99919, F (OFS_RETURN));
			// (vr_carry.qc: a hand gone from it reaches it anew)
			qc::VR_Carry_FloatGraceFrame (self);
		}
	}
	qc::forcegrabbable_think_impl (self);
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
	if (idle)
	{
		qvr::propthink::itemVerified (self.ed (), before);
	}
}

// items.qc:1518
void MakeItemGrabbable (Ent self)
{
	QCPP_FN (MakeItemGrabbable);
	if (self->model == Str {})
	{
		return; // (one of AD's waiting unseen for its trigger, AD_ItemStartOff: PlaceItem runs this again once it is shown)
	}
	float scaleFactor = qvr::vr_forcegrabbable_box_scale.value;
	if (scaleFactor <= 0.0f)
	{
		scaleFactor = 1.0f;
	}
	if (self->vr_pickup_scale > 0.0f)
	{
		scaleFactor = scaleFactor * self->vr_pickup_scale;
	}
	glm::vec3 lo = bi::modelbounds (self, 0.0f);
	glm::vec3 hi = bi::modelbounds (self, 1.0f);
	const auto box = qvr::pickup::box (lo, hi, scaleFactor);
	QSETV (OFS_RETURN, qc::VR_ScaleUtil_GetUniformScaleVector (scaleFactor));
	qc::VR_ScaleUtil_SetScale (self, QV (OFS_RETURN));
	self.set (&qfields::model_scale_origin, glm::vec3 (0.0f, 0.0f, 0.0f));
	// model units, before the scale
	self.set (&qfields::model_offset, -box.centre);
	glm::vec3 o = self->origin + box.centre;
	o.z = self->origin.z + box.lift;
	bi::setsize (self, -box.half, box.half);
	bi::setorigin (self, o);
	setItemHome (self, true);
	self.set (&qfields::rad_time, -999.0f);
	qc::MakeGrabbable (self);
	if (qc::VR_CU_ItemFloats (self))
	{
		// (Copper's: it hangs there until a hand takes it, and again when it is back)
		self.set (&qfields::movetype, qk::MOVETYPE_NONE);
		self.set (&qfields::vr_wear_floats, 1.0f);
	}
	self.set (&qfields::flags, (float)((int)self->flags | (int)qk::FL_FORCEGRABBABLE));
	self.set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	qc::SetThrownWeaponDealDamage (self, 0.0f);
	qc::SetThrownWeaponDisappearOnHit (self, 0.0f);
	self.set (&qfields::think, game::Fn (fnum::forcegrabbable_item_think));
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
	self.set (&qfields::touch, game::Fn (fnum::forcegrabbable_touch));
	self.set (&qfields::owner, G->world);
	qc::VR_Carry_Setup (self);
}

// items.qc:1563
void AfterPlacementAmmoBox (Ent self)
{
	QCPP_FN (AfterPlacementAmmoBox);
	if (qvr::vr_forcegrabbable_ammo_boxes.value != 0.0f)
	{
		qc::MakeItemGrabbable (self);
	}
}

// items.qc:1571
void AfterPlacementHealthBox (Ent self)
{
	QCPP_FN (AfterPlacementHealthBox);
	if (qvr::vr_forcegrabbable_health_boxes.value != 0.0f)
	{
		qc::MakeItemGrabbable (self);
	}
}

// items.qc:1582
void impl_item_ammo_pickup (Ent self,
                            Str xModelNameSmall,
                            Str xModelNameBig,
                            float xAmmoCountSmall,
                            float xAmmoCountBig,
                            float xAmmoId,
                            glm::vec3 xSize)
{
	QCPP_FN (impl_item_ammo_pickup);
	// AD support: appearance only, VR pickup remains owner
	xModelNameSmall = qc::AD_AmmoModel (xAmmoId, 0.0f, xModelNameSmall);
	// AD support
	xModelNameBig = qc::AD_AmmoModel (xAmmoId, 1.0f, xModelNameBig);
	if ((!qc::VR_Pack_AmmoAvailable (xAmmoId) || !bi::fileexists (xModelNameSmall)) || !bi::fileexists (xModelNameBig))
	{
		bi::remove (self);
		return;
	}
	self.set (&qfields::handtouch, game::Fn (fnum::ammo_touch));
	if ((float)((int)self->spawnflags & (int)qk::WEAPON_BIG2) != 0.0f)
	{
		bi::precache_model (xModelNameBig);
		bi::setmodel (self, xModelNameBig);
		self.set (&qfields::aflag, xAmmoCountBig);
	}
	else
	{
		bi::precache_model (xModelNameSmall);
		bi::setmodel (self, xModelNameSmall);
		self.set (&qfields::aflag, xAmmoCountSmall);
	}
	self.set (&qfields::weapon, xAmmoId);
	self.set (&qfields::netname, qc::VR_AmmoUtil_AmmoIdToNetname (xAmmoId));
	self.set (&qfields::classname, qc::VR_AmmoUtil_AmmoIdToItemName (xAmmoId));
	bi::setsize (self, glm::vec3 (0.0f, 0.0f, 0.0f), xSize);
	// AD support: an AD ammo model's bounds and frame (vr_ad_bridge.qc)
	qc::AD_AmmoBoxFit (self, xSize);
	if (G->deathmatch != 0.0f)
	{
		self.set (&qfields::wait, 30.0f);
	}
	qc::StartItem (self);
	self.set (&qfields::think2, game::Fn (fnum::AfterPlacementAmmoBox));
	self.set (&qfields::nextthink2, G->time + 0.75f);
}

/*QUAKED item_shells (0 .5 .8) (0 0 0) (32 32 32) big
Small box is 20, Big box is 40.
*/
// items.qc:1624
void item_shells (Ent self)
{
	QCPP_FN (item_shells);
	qc::impl_item_ammo_pickup (self,
	                           QS ("maps/b_shell0.bsp"),
	                           QS ("maps/b_shell1.bsp"),
	                           20.0f,
	                           40.0f,
	                           qk::AID_SHELLS,
	                           glm::vec3 (24.0f, 24.0f, 24.0f));
}

/*QUAKED item_spikes (0 .5 .8) (0 0 0) (32 32 32) big
Small box is 25, Big box is 50.
*/
// items.qc:1637
void item_spikes (Ent self)
{
	QCPP_FN (item_spikes);
	qc::impl_item_ammo_pickup (self,
	                           QS ("maps/b_nail0.bsp"),
	                           QS ("maps/b_nail1.bsp"),
	                           25.0f,
	                           50.0f,
	                           qk::AID_NAILS,
	                           glm::vec3 (24.0f, 24.0f, 24.0f));
}

/*QUAKED item_lava_spikes (0 .5 .8) (0 0 0) (32 32 32) big
Small box is 25, Big box is 50.
*/
// items.qc:1649
void item_lava_spikes (Ent self)
{
	QCPP_FN (item_lava_spikes);
	qc::impl_item_ammo_pickup (self,
	                           QS ("maps/b_lnail0.bsp"),
	                           QS ("maps/b_lnail1.bsp"),
	                           25.0f,
	                           50.0f,
	                           qk::AID_LAVA_NAILS,
	                           glm::vec3 (24.0f, 24.0f, 24.0f));
}

/*QUAKED item_rockets (0 .5 .8) (0 0 0) (32 32 32) big
Small box is 5, Big box is 10.
*/
// items.qc:1662
void item_rockets (Ent self)
{
	QCPP_FN (item_rockets);
	qc::impl_item_ammo_pickup (self,
	                           QS ("maps/b_rock0.bsp"),
	                           QS ("maps/b_rock1.bsp"),
	                           5.0f,
	                           10.0f,
	                           qk::AID_ROCKETS,
	                           glm::vec3 (16.0f, 16.0f, 32.0f));
}

/*QUAKED item_multi_rockets (0 .5 .8) (0 0 0) (32 32 32) big
Small box is 5, Big box is 10.
*/
// items.qc:1674
void item_multi_rockets (Ent self)
{
	QCPP_FN (item_multi_rockets);
	qc::impl_item_ammo_pickup (self,
	                           QS ("maps/b_mrock1.bsp"),
	                           QS ("maps/b_mrock0.bsp"),
	                           5.0f,
	                           10.0f,
	                           qk::AID_MULTI_ROCKETS,
	                           glm::vec3 (24.0f, 24.0f, 24.0f));
}

/*QUAKED item_cells (0 .5 .8) (0 0 0) (32 32 32) big
Small box is 6, Big box is 12.
*/
// items.qc:1686
void item_cells (Ent self)
{
	QCPP_FN (item_cells);
	qc::impl_item_ammo_pickup (self,
	                           QS ("maps/b_batt1.bsp"),
	                           QS ("maps/b_batt0.bsp"),
	                           6.0f,
	                           12.0f,
	                           qk::AID_CELLS,
	                           glm::vec3 (24.0f, 24.0f, 24.0f));
}

/*QUAKED item_plasma (0 .5 .8) (0 0 0) (32 32 32) big
Small box is 6, Big box is 12.
*/
// items.qc:1697
void item_plasma (Ent self)
{
	QCPP_FN (item_plasma);
	qc::impl_item_ammo_pickup (self,
	                           QS ("maps/b_plas1.bsp"),
	                           QS ("maps/b_plas0.bsp"),
	                           6.0f,
	                           12.0f,
	                           qk::AID_PLASMA,
	                           glm::vec3 (24.0f, 24.0f, 24.0f));
}

// items.qc:1713
void key_touch ()
{
	QCPP_FN (key_touch);
	float had = qc::VR_ItemUtil_EntHasItem (G->other, E (G->self)->vr_itemId);
	// (one of a colour, or the ruleset's stack: vr_rules_numbers.qc)
	if (!QI (qc::VR_RN_KeyTake (G->other, E (G->self)->vr_itemId, had)))
	{
		return;
	}
	// (itemTouch: its targets fire; in coop the key stays for the others)
	G->item_taken = 1.0f;
	qc::VRItemPickupHaptic (G->other);
	if (had != 0.0f)
	{
		F (OFS_RETURN) = qc::VR_RN_KeyCount (G->other, E (G->self)->vr_itemId, 1.0f);
		bi::sprintf (QS ("You have %g of the %s\n"), F (OFS_RETURN), E (G->self)->netname.bits ());
		qc::sprint (G->other, Str (QI (F (OFS_RETURN))));
	}
	else
	{
		qc::sprint (G->other, QS ("You got the "));
		qc::sprint (G->other, Str (QI (E (G->self)->netname.bits ())));
		qc::sprint (G->other, QS ("\n"));
	}
	qc::sound (G->other, qk::CHAN_ITEM, Str (QI (E (G->self)->noise.bits ())), 1.0f, qk::ATTN_NORM);
	qc::stuffcmd (G->other, QS ("bf\n"));
	const bool shared = cooprules::sharedKey (E (G->self)->vr_itemId);
	if (shared)
		cooprules::takeKey (E (G->self)->vr_itemId);
	else
		qc::VR_ItemUtil_EntAddItem (G->other, E (G->self)->vr_itemId);
	if (shared || !QI (G->coop))
	{
		game::self ().set (&qfields::solid, qk::SOLID_NOT);
		game::self ().set (&qfields::model, game::Str {});
	}
}

// items.qc:1748
float VR_KeyStyle (Ent self)
{
	QCPP_FN (VR_KeyStyle);
	if (self->worldtype == 3.0f)
	{
		return 0.0f;
	}
	if (self->worldtype == 1.0f || self->worldtype == 2.0f)
	{
		return self->worldtype;
	}
	return E (G->world)->worldtype;
}

// items.qc:1761
void key_setsounds (Ent self)
{
	QCPP_FN (key_setsounds);
	if (qc::VR_KeyStyle (self) == 0.0f)
	{
		bi::precache_sound (QS ("misc/medkey.wav"));
		self.set (&qfields::noise, QS ("misc/medkey.wav"));
		return;
	}
	if (qc::VR_KeyStyle (self) == 1.0f)
	{
		bi::precache_sound (QS ("misc/runekey.wav"));
		self.set (&qfields::noise, QS ("misc/runekey.wav"));
		return;
	}
	if (qc::VR_KeyStyle (self) == 2.0f)
	{
		bi::precache_sound2 (QS ("misc/basekey.wav"));
		self.set (&qfields::noise, QS ("misc/basekey.wav"));
	}
}

// Dwell's keys, of a map with its `worldtype` (3: a scarab, 4: its second episode's, 5: a crystal): one model, a skin for
// silver and one for gold. False: another key (id's medieval one, in such a map of Copper's without Dwell's files).
static bool dwellKey (Ent self, bool gold)
{
	QCPP_VM ();
	if (!qc::CU_Rules ())
	{
		return false;
	}
	Str model {};
	switch ((int)qc::VR_KeyStyle (self))
	{
		case 3:
			model = QS ("progs/e1/key_scarab.mdl");
			self.set (&qfields::netname, gold ? QS ("gold scarab key") : QS ("silver scarab key"));
			self.set (&qfields::noise, QS ("misc/scarabkey.wav"));
			break;
		case 4:
			model = QS ("progs/e2/key_hexen.mdl");
			self.set (&qfields::netname, gold ? QS ("gold key") : QS ("silver key"));
			self.set (&qfields::noise, QS ("misc/hexkey.wav"));
			break;
		case 5:
			model = QS ("progs/e2/key_crystal.mdl");
			self.set (&qfields::netname, gold ? QS ("gold crystal key") : QS ("silver crystal key"));
			self.set (&qfields::noise, QS ("misc/crykey.wav"));
			break;
		default:
			return false;
	}
	if (!bi::fileexists (model))
	{
		self.set (&qfields::worldtype, 3.0f); // (a key's own: medieval)
		return false;
	}
	bi::precache_model (model);
	bi::setmodel (self, model);
	bi::precache_sound (self->noise);
	self.set (&qfields::skin, gold ? 1.0f : 0.0f);
	return true;
}

/*QUAKED item_key1 (0 .5 .8) (-16 -16 -24) (16 16 32)
SILVER key
In order for keys to work
you MUST set your maps
worldtype to one of the
following:
0: medieval
1: metal
2: base
*/
// items.qc:1791
void item_key1 (Ent self)
{
	QCPP_FN (item_key1);
	if (dwellKey (self, false))
	{
	}
	else if (qc::VR_KeyStyle (self) == 0.0f)
	{
		bi::precache_model (QS ("progs/w_s_key.mdl"));
		bi::setmodel (self, QS ("progs/w_s_key.mdl"));
		self.set (&qfields::netname, QS ("silver key"));
	}
	else
	{
		if (qc::VR_KeyStyle (self) == 1.0f)
		{
			bi::precache_model (QS ("progs/m_s_key.mdl"));
			bi::setmodel (self, QS ("progs/m_s_key.mdl"));
			self.set (&qfields::netname, QS ("silver runekey"));
		}
		else
		{
			if (qc::VR_KeyStyle (self) == 2.0f)
			{
				bi::precache_model2 (QS ("progs/b_s_key.mdl"));
				bi::setmodel (self, QS ("progs/b_s_key.mdl"));
				self.set (&qfields::netname, QS ("silver keycard"));
			}
		}
	}
	qc::key_setsounds (self);
	self.set (&qfields::handtouch, game::Fn (fnum::key_touch));
	self.set (&qfields::vr_itemId, qk::IID_KEY1);
	bi::setsize (self, glm::vec3 (-8.0f, -8.0f, -24.0f), glm::vec3 (8.0f, 8.0f, 32.0f));
	qc::StartItem (self);
	qc::VR_PickupObj_Mark (self, qk::QVR_PICKUPOBJ_HOLSTER);
}

/*QUAKED item_key2 (0 .5 .8) (-16 -16 -24) (16 16 32)
GOLD key
In order for keys to work
you MUST set your maps
worldtype to one of the
following:
0: medieval
1: metal
2: base
*/
// items.qc:1833
void item_key2 (Ent self)
{
	QCPP_FN (item_key2);
	if (dwellKey (self, true))
	{
	}
	else if (qc::VR_KeyStyle (self) == 0.0f)
	{
		bi::precache_model (QS ("progs/w_g_key.mdl"));
		bi::setmodel (self, QS ("progs/w_g_key.mdl"));
		self.set (&qfields::netname, QS ("gold key"));
	}
	else
	{
		if (qc::VR_KeyStyle (self) == 1.0f)
		{
			bi::precache_model (QS ("progs/m_g_key.mdl"));
			bi::setmodel (self, QS ("progs/m_g_key.mdl"));
			self.set (&qfields::netname, QS ("gold runekey"));
		}
		else
		{
			if (qc::VR_KeyStyle (self) == 2.0f)
			{
				bi::precache_model2 (QS ("progs/b_g_key.mdl"));
				bi::setmodel (self, QS ("progs/b_g_key.mdl"));
				self.set (&qfields::netname, QS ("gold keycard"));
			}
		}
	}
	qc::key_setsounds (self);
	self.set (&qfields::handtouch, game::Fn (fnum::key_touch));
	self.set (&qfields::vr_itemId, qk::IID_KEY2);
	bi::setsize (self, glm::vec3 (-8.0f, -8.0f, -24.0f), glm::vec3 (8.0f, 8.0f, 32.0f));
	qc::StartItem (self);
	qc::VR_PickupObj_Mark (self, qk::QVR_PICKUPOBJ_HOLSTER);
}

// items.qc:1874
void sigil_touch (Ent self)
{
	QCPP_FN (sigil_touch);
	// (itemTouch: its targets fire)
	G->item_taken = 1.0f;
	qc::centerprint (G->other, QS ("You got the rune!"));
	qc::sound (G->other, qk::CHAN_ITEM, self->noise, 1.0f, qk::ATTN_NORM);
	qc::stuffcmd (G->other, QS ("bf\n"));
	self.set (&qfields::solid, qk::SOLID_NOT);
	self.set (&qfields::model, game::Str {});
	G->serverflags = (float)((int)G->serverflags | (int)(float)((int)self->spawnflags & (int)15.0f));
	// so rune doors won't find it
	self.set (&qfields::classname, QS (""));
}

/*QUAKED item_sigil (0 .5 .8) (-16 -16 -24) (16 16 32) E1 E2 E3 E4 E5 E6
End of level sigil, pick up to end episode and return to jrstart.
*/
// items.qc:1892
void item_sigil (Ent self)
{
	QCPP_FN (item_sigil);
	if (qc::MG1_Campaign () != 0.0f)
	{
		qc::MG1_item_sigil (self);
		return;
	}
	// vr_mg3_items.qc
	if (qc::MG3_Campaign () != 0.0f)
	{
		qc::MG3_item_sigil (self);
		return;
	}
	if (!QI (self->spawnflags))
	{
		bi::objerror (QS ("no spawnflags"));
	}
	bi::precache_sound (QS ("misc/runekey.wav"));
	self.set (&qfields::noise, QS ("misc/runekey.wav"));
	if ((float)((int)self->spawnflags & (int)1.0f) != 0.0f)
	{
		bi::precache_model (QS ("progs/end1.mdl"));
		bi::setmodel (self, QS ("progs/end1.mdl"));
	}
	if ((float)((int)self->spawnflags & (int)2.0f) != 0.0f)
	{
		bi::precache_model2 (QS ("progs/end2.mdl"));
		bi::setmodel (self, QS ("progs/end2.mdl"));
	}
	if ((float)((int)self->spawnflags & (int)4.0f) != 0.0f)
	{
		bi::precache_model2 (QS ("progs/end3.mdl"));
		bi::setmodel (self, QS ("progs/end3.mdl"));
	}
	if ((float)((int)self->spawnflags & (int)8.0f) != 0.0f)
	{
		bi::precache_model2 (QS ("progs/end4.mdl"));
		bi::setmodel (self, QS ("progs/end4.mdl"));
	}
	self.set (&qfields::handtouch, game::Fn (fnum::sigil_touch));
	self.set (&qfields::netname, QS ("rune"));
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 32.0f));
	qc::StartItem (self);
	qc::VR_PickupObj_Mark (self, qk::QVR_PICKUPOBJ_HOLSTER);
}

// One powerup table (sysaudit A Items 3), keyed by vr_itemId: what a powerup gives its taker (a "_time" field set to 1,
// a "_finished" field 30 s on) and how long deathmatch waits to put it back. Read by powerup_touch and Hipnotic's
// HIP_powerup_touch (its wetsuit and empathy shields), so a powerup's answers are the same whichever touch takes it.
// The lavasuit (Dawn of the Machine) shares the envirosuit's IID_SUIT: its row also names its classname.
bool VR_Powerup_Row (Ent item, VR_PowerupRow& out)
{
	QCPP_VM ();
	const VR_PowerupRow rows[] = {
	    // clang-format off
		{8.0f,                  0, &qfields::invincible_time, &qfields::invincible_finished, 30.0f, 300.0f}, // IID_INVULNERABILITY
		{qk::AID_PLASMA,                 0, &qfields::invisible_time,  &qfields::invisible_finished,    30.0f, 300.0f}, // IID_INVISIBILITY
		{10.0f,            0, &qfields::super_time,      &qfields::super_damage_finished, 30.0f, 60.0f},  // IID_QUAD
		{9.0f, QS ("item_artifact_lavasuit").id (), &qfields::lavasuit_time, &qfields::lavasuit_finished, 30.0f, 60.0f}, // IID_SUIT, the lavasuit
		{9.0f, 0, &qfields::rad_time,        &qfields::radsuit_finished,      30.0f, 60.0f},  // IID_SUIT
		{11.0f,                0, &qfields::wetsuit_time,    &qfields::wetsuit_finished,      30.0f, 60.0f},  // Hipnotic
		{12.0f,        0, &qfields::empathy_time,    &qfields::empathy_finished,      30.0f, 60.0f},  // Hipnotic
	    // clang-format on
	};
	for (const VR_PowerupRow& r : rows)
	{
		if (E (item)->vr_itemId == r.id && (r.classname == 0 || QCPP_SEQ (E (item)->classname, Str (r.classname))))
		{
			out = r;
			return true;
		}
	}
	return false;
}

// The taker's effect from the table (nothing for an item without a row).
void VR_Powerup_Give (Ent item, Ent taker)
{
	QCPP_VM ();
	VR_PowerupRow r;
	if (VR_Powerup_Row (item, r))
	{
		taker.set (r.time, 1.0f);
		taker.set (r.finished, G->time + r.duration);
	}
}

// Deathmatch's wait before the powerup comes back (60 s for an item without a row, as before).
float VR_Powerup_Respawn (Ent item)
{
	QCPP_VM ();
	VR_PowerupRow r;
	return VR_Powerup_Row (item, r) ? r.dmRespawn : 60.0f;
}

// items.qc:1942
void powerup_touch ()
{
	QCPP_FN (powerup_touch);
	// (itemTouch: its targets fire)
	G->item_taken = 1.0f;
	qc::VRItemPickupHaptic (G->other);
	qc::sprint (G->other,
	            Str (E (G->self)->MGH_powerup_expire != 0.0f ? QS ("You got ").id () : QS ("You got the ").id ()));
	qc::sprint (G->other, Str (QI (E (G->self)->netname.bits ())));
	qc::sprint (G->other, QS ("\n"));
	if (G->deathmatch != 0.0f)
	{
		int t1 = QCPP_ADDRESS (G->self, fld::mdl, 100463);
		QCPP_STOREP (t1, E (G->self)->model);
		if (QCPP_SEQ (E (G->self)->classname, QS ("item_random_powerup")))
		{
			game::self ().set (&qfields::nextthink, G->time + 30.0f);
			game::self ().set (&qfields::think, game::Fn (fnum::random_regen));
		}
		else
		{
			// the powerup table's wait (VR_Powerup_Respawn: 5 min for the pentagram and the ring, else 60 s)
			game::self ().set (&qfields::nextthink, G->time + qc::VR_Powerup_Respawn (G->self));
			game::self ().set (&qfields::think, game::Fn (fnum::SUB_regen));
		}
	}
	qc::sound (G->other, qk::CHAN_VOICE, Str (QI (E (G->self)->noise.bits ())), 1.0f, qk::ATTN_NORM);
	qc::stuffcmd (G->other, QS ("bf\n"));
	game::self ().set (&qfields::solid, qk::SOLID_NOT);
	qc::VR_ItemUtil_EntAddItem (G->other, E (G->self)->vr_itemId);
	game::self ().set (&qfields::model, game::Str {});
	// the effect from the powerup table (VR_Powerup_Give: suits, pentagram, ring, quad, lavasuit)
	qc::VR_Powerup_Give (G->self, G->other);
}

/*QUAKED item_artifact_invulnerability (0 .5 .8) (-16 -16 -24) (16 16 32)
Player is invulnerable for 30 seconds
*/
// items.qc:2015
void item_artifact_invulnerability (Ent self)
{
	QCPP_FN (item_artifact_invulnerability);
	self.set (&qfields::handtouch, game::Fn (fnum::powerup_touch));
	bi::precache_model (QS ("progs/invulner.mdl"));
	bi::precache_sound (QS ("items/protect.wav"));
	bi::precache_sound (QS ("items/protect2.wav"));
	bi::precache_sound (QS ("items/protect3.wav"));
	self.set (&qfields::noise, QS ("items/protect.wav"));
	bi::setmodel (self, QS ("progs/invulner.mdl"));
	self.set (&qfields::classname, QS ("item_artifact_invulnerability"));
	self.set (&qfields::netname, QS ("Pentagram of Protection"));
	self.set (&qfields::vr_itemId, qk::IID_INVULNERABILITY);
	bi::setsize (self, glm::vec3 (-8.0f, -8.0f, -24.0f), glm::vec3 (8.0f, 8.0f, 32.0f));
	if (G->deathmatch != 0.0f)
	{
		self.set (&qfields::wait, 300.0f);
	}
	qc::StartItem (self);
}

/*QUAKED item_artifact_envirosuit (0 .5 .8) (-16 -16 -24) (16 16 32)
Player takes no damage from water or slime for 30 seconds
*/
// items.qc:2037
void item_artifact_envirosuit (Ent self)
{
	QCPP_FN (item_artifact_envirosuit);
	self.set (&qfields::handtouch, game::Fn (fnum::powerup_touch));
	bi::precache_model (QS ("progs/suit.mdl"));
	bi::precache_sound (QS ("items/suit.wav"));
	bi::precache_sound (QS ("items/suit2.wav"));
	self.set (&qfields::noise, QS ("items/suit.wav"));
	bi::setmodel (self, QS ("progs/suit.mdl"));
	self.set (&qfields::classname, QS ("item_artifact_envirosuit"));
	self.set (&qfields::netname, QS ("Biosuit"));
	self.set (&qfields::vr_itemId, qk::IID_SUIT);
	bi::setsize (self, glm::vec3 (-8.0f, -8.0f, -24.0f), glm::vec3 (8.0f, 8.0f, 32.0f));
	if (G->deathmatch != 0.0f)
	{
		self.set (&qfields::wait, 60.0f);
	}
	qc::StartItem (self);
	qc::VR_PickupObj_Mark (self, qk::QVR_PICKUPOBJ_HOLSTER);
}

/*QUAKED item_artifact_invisibility (0 .5 .8) (-16 -16 -24) (16 16 32)
Player is invisible for 30 seconds
*/
// items.qc:2059
void item_artifact_invisibility (Ent self)
{
	QCPP_FN (item_artifact_invisibility);
	self.set (&qfields::handtouch, game::Fn (fnum::powerup_touch));
	bi::precache_model (QS ("progs/invisibl.mdl"));
	bi::precache_sound (QS ("items/inv1.wav"));
	bi::precache_sound (QS ("items/inv2.wav"));
	bi::precache_sound (QS ("items/inv3.wav"));
	self.set (&qfields::noise, QS ("items/inv1.wav"));
	bi::setmodel (self, QS ("progs/invisibl.mdl"));
	self.set (&qfields::classname, QS ("item_artifact_invisibility"));
	self.set (&qfields::netname, QS ("Ring of Shadows"));
	self.set (&qfields::vr_itemId, qk::IID_INVISIBILITY);
	bi::setsize (self, glm::vec3 (-8.0f, -8.0f, -24.0f), glm::vec3 (8.0f, 8.0f, 32.0f));
	if (G->deathmatch != 0.0f)
	{
		self.set (&qfields::wait, 300.0f);
	}
	qc::StartItem (self);
}

/*QUAKED item_artifact_super_damage (0 .5 .8) (-16 -16 -24) (16 16 32)
The next attack from the player will do 4x damage
*/
// items.qc:2081
void item_artifact_super_damage (Ent self)
{
	QCPP_FN (item_artifact_super_damage);
	self.set (&qfields::handtouch, game::Fn (fnum::powerup_touch));
	bi::precache_model (QS ("progs/quaddama.mdl"));
	bi::precache_sound (QS ("items/damage.wav"));
	bi::precache_sound (QS ("items/damage2.wav"));
	bi::precache_sound (QS ("items/damage3.wav"));
	self.set (&qfields::noise, QS ("items/damage.wav"));
	bi::setmodel (self, QS ("progs/quaddama.mdl"));
	self.set (&qfields::classname, QS ("item_artifact_super_damage"));
	self.set (&qfields::netname, QS ("Quad Damage"));
	self.set (&qfields::vr_itemId, qk::IID_QUAD);
	bi::setsize (self, glm::vec3 (-8.0f, -8.0f, -24.0f), glm::vec3 (8.0f, 8.0f, 32.0f));
	if (G->deathmatch != 0.0f)
	{
		self.set (&qfields::wait, 60.0f);
	}
	qc::StartItem (self);
}

// items.qc:2110
float Backpack_HasAmmo (Ent e)
{
	QCPP_FN (Backpack_HasAmmo);
	return (E (e)->ammo_shells > 0.0f) || (E (e)->ammo_nails > 0.0f) || (E (e)->ammo_rockets > 0.0f) ||
	       (E (e)->ammo_cells > 0.0f) || (E (e)->ammo_lava_nails > 0.0f) || (E (e)->ammo_multi_rockets > 0.0f) ||
	       (E (e)->ammo_plasma > 0.0f);
}

// items.qc:2119
void BackpackTouch ()
{
	QCPP_FN (BackpackTouch);
	int s;
	if (QI (QCPP_SNE (E (G->other)->classname, QS ("player"))))
	{
		return;
	}
	if (E (G->other)->health <= 0.0f)
	{
		return;
	}
	G->vr_backpack_last_empty = 0.0f;
	// Melee Only: its rounds left in it (vr_run_meleeonly.qc)
	if (qc::VR_Run_RefusesEnt (G->self) != 0.0f)
	{
		return;
	}
	if (!QI (qc::Backpack_HasAmmo (G->self)))
	{
		bi::dprint (
		    bi::sprintf (QS ("backpack: an empty one taken silently (%s, worn pack state %g, a monster's drop %g, at %v)\n"),
		                 E (G->self)->classname.bits (),
		                 E (G->self)->vr_wp_state,
		                 float (E (G->self)->vr_monster_drop > 0.0f),
		                 E (G->self)->origin));
		G->vr_backpack_empties = G->vr_backpack_empties + 1.0f;
		G->vr_backpack_last_empty = 1.0f;
		bi::remove (G->self);
		G->self = G->other;
		return;
	}
	game::self ().set (&qfields::ammo_shells, qbi::max_ (0.0f, E (G->self)->ammo_shells));
	game::self ().set (&qfields::ammo_nails, qbi::max_ (0.0f, E (G->self)->ammo_nails));
	game::self ().set (&qfields::ammo_rockets, qbi::max_ (0.0f, E (G->self)->ammo_rockets));
	game::self ().set (&qfields::ammo_cells, qbi::max_ (0.0f, E (G->self)->ammo_cells));
	game::self ().set (&qfields::ammo_lava_nails, qbi::max_ (0.0f, E (G->self)->ammo_lava_nails));
	game::self ().set (&qfields::ammo_multi_rockets, qbi::max_ (0.0f, E (G->self)->ammo_multi_rockets));
	game::self ().set (&qfields::ammo_plasma, qbi::max_ (0.0f, E (G->self)->ammo_plasma));
	qc::VRItemPickupHaptic (G->other);
	float acount = 0.0f;
	qc::sprint (G->other, QS ("You get "));
	G->other.set (&qfields::ammo_shells, E (G->other)->ammo_shells + E (G->self)->ammo_shells);
	G->other.set (&qfields::ammo_nails, E (G->other)->ammo_nails + E (G->self)->ammo_nails);
	G->other.set (&qfields::ammo_rockets, E (G->other)->ammo_rockets + E (G->self)->ammo_rockets);
	G->other.set (&qfields::ammo_cells, E (G->other)->ammo_cells + E (G->self)->ammo_cells);
	G->other.set (&qfields::ammo_lava_nails, E (G->other)->ammo_lava_nails + E (G->self)->ammo_lava_nails);
	G->other.set (&qfields::ammo_multi_rockets, E (G->other)->ammo_multi_rockets + E (G->self)->ammo_multi_rockets);
	G->other.set (&qfields::ammo_plasma, E (G->other)->ammo_plasma + E (G->self)->ammo_plasma);
	qc::bound_other_ammo ();
	if (E (G->self)->ammo_shells != 0.0f)
	{
		if (acount != 0.0f)
		{
			qc::sprint (G->other, QS (", "));
		}
		acount = 1.0f;
		s = bi::ftos (E (G->self)->ammo_shells).id ();
		qc::sprint (G->other, Str (s));
		qc::sprint (G->other, QS (" shells"));
	}
	if (E (G->self)->ammo_nails != 0.0f)
	{
		if (acount != 0.0f)
		{
			qc::sprint (G->other, QS (", "));
		}
		acount = 1.0f;
		s = bi::ftos (E (G->self)->ammo_nails).id ();
		qc::sprint (G->other, Str (s));
		qc::sprint (G->other, QS (" nails"));
	}
	if (E (G->self)->ammo_rockets != 0.0f)
	{
		if (acount != 0.0f)
		{
			qc::sprint (G->other, QS (", "));
		}
		acount = 1.0f;
		s = bi::ftos (E (G->self)->ammo_rockets).id ();
		qc::sprint (G->other, Str (s));
		qc::sprint (G->other, QS (" rockets"));
	}
	if (E (G->self)->ammo_cells != 0.0f)
	{
		if (acount != 0.0f)
		{
			qc::sprint (G->other, QS (", "));
		}
		acount = 1.0f;
		s = bi::ftos (E (G->self)->ammo_cells).id ();
		qc::sprint (G->other, Str (s));
		qc::sprint (G->other, QS (" cells"));
	}
	if (E (G->self)->ammo_lava_nails != 0.0f)
	{
		if (acount != 0.0f)
		{
			qc::sprint (G->other, QS (", "));
		}
		acount = 1.0f;
		s = bi::ftos (E (G->self)->ammo_lava_nails).id ();
		qc::sprint (G->other, Str (s));
		qc::sprint (G->other, QS (" lava nails"));
	}
	if (E (G->self)->ammo_multi_rockets != 0.0f)
	{
		if (acount != 0.0f)
		{
			qc::sprint (G->other, QS (", "));
		}
		acount = 1.0f;
		s = bi::ftos (E (G->self)->ammo_multi_rockets).id ();
		qc::sprint (G->other, Str (s));
		qc::sprint (G->other, QS (" multi rockets"));
	}
	if (E (G->self)->ammo_plasma != 0.0f)
	{
		if (acount != 0.0f)
		{
			qc::sprint (G->other, QS (", "));
		}
		acount = 1.0f;
		s = bi::ftos (E (G->self)->ammo_plasma).id ();
		qc::sprint (G->other, Str (s));
		qc::sprint (G->other, QS (" plasma balls"));
	}
	qc::sprint (G->other, QS ("\n"));
	qc::sound (G->other, qk::CHAN_ITEM, QS ("weapons/lock4.wav"), 1.0f, qk::ATTN_NORM);
	qc::stuffcmd (G->other, QS ("bf\n"));
	bi::remove (G->self);
	G->self = G->other;
	qc::W_SetCurrentAmmo (game::self ());
}

// items.qc:2258
void backpack_think (Ent self)
{
	QCPP_FN (backpack_think);
	self.set (&qfields::nextthink, G->time + 0.0199999996f);
	if (self->carry_player != G->world)
	{
		return;
	}
	qc::forcegrabbable_think_impl (self);
}

// items.qc:2275
void DropBackpack (Ent self)
{
	QCPP_FN (DropBackpack);
	if (qc::MG3_NoBackpack (self) != 0.0f)
	{
		// QVR: Dawn of the Machine's monsters drop none (vr_mg3_bn.qc)
		return;
	}
	if (self->vr_dummy_dead != 0.0f)
	{
		// VR: the firing range's training dummy killed as its enemy (vr_dummy.qc): no loot
		return;
	}
	if (!QI (qc::Backpack_HasAmmo (self)))
	{
		// nothing in it (QVR: more than none of something: a sum of a negative and a positive was "something")
		return;
	}
	int item = bi::spawn ().ofs ();
	Ent (item).set (&qfields::origin, self->origin - glm::vec3 (0.0f, 0.0f, 24.0f));
	// (a gibbed one's head: SoldierDrop after ThrowHead)
	if ((float)((int)self->flags & (int)qk::FL_MONSTER) || self->vr_was_monster)
	{
		// it can't hurt players just yet (vr_prop_drop_grace: vr_carry.qc VR_Prop_Flung)
		Ent (item).set (&qfields::vr_monster_drop, G->time);
	}
	Ent (item).set (&qfields::ammo_shells, self->ammo_shells);
	Ent (item).set (&qfields::ammo_nails, self->ammo_nails);
	Ent (item).set (&qfields::ammo_rockets, self->ammo_rockets);
	Ent (item).set (&qfields::ammo_cells, self->ammo_cells);
	// QVR: Rogue's too (BackpackTouch takes them; the check above counts them)
	Ent (item).set (&qfields::ammo_lava_nails, self->ammo_lava_nails);
	Ent (item).set (&qfields::ammo_multi_rockets, self->ammo_multi_rockets);
	Ent (item).set (&qfields::ammo_plasma, self->ammo_plasma);
	QSETF (item, fld::velocity_z, 101010, 300.0f);
	QSETF (item, fld::velocity, 101015, -100.0f + (qbi::random () * 200.0f));
	QSETF (item, fld::velocity_y, 101020, -100.0f + (qbi::random () * 200.0f));
	QSETF (item, fld::angles_z, 101022, 90.0f);
	QSETF (item, fld::angles_y, 101026, qbi::random () * 360.0f);
	qc::Backpack_Setup (Ent (item), 0.75f);
	if (self->vr_hum_look > 0.0f)
	{
		Ent (item).set (&qfields::vr_hum_look, (float)((int)self->vr_hum_look & (int)4095.0f) + 4096.0f);
	}
}

// items.qc:2321
void Backpack_Setup (Ent item, float scaleFactor)
{
	QCPP_FN (Backpack_Setup);
	item.set (&qfields::flags, qk::FL_ITEM);
	item.set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	item.set (&qfields::movetype, qk::MOVETYPE_TOSS);
	bi::setmodel (item, QS ("progs/backpack.mdl"));
	glm::vec3 factorVector = qc::VR_ScaleUtil_GetUniformScaleVector (scaleFactor);
	qc::VR_ScaleUtil_SetScale (item, factorVector);
	bi::setsize (item, glm::vec3 (-10.0f, -10.0f, 0.0f) * scaleFactor, glm::vec3 (10.0f, 10.0f, 18.0f) * scaleFactor);
	item.set (&qfields::model_offset, glm::vec3 (0.0f, 120.0f, 0.0f));
	item.set (&qfields::handtouch, game::Fn (fnum::BackpackTouch));
	qc::MakeGrabbable (item);
	item.set (&qfields::solid, qk::SOLID_NOT_BUT_TOUCHABLE);
	item.set (&qfields::flags, (float)((int)E (item)->flags | (int)qk::FL_FORCEGRABBABLE));
	qc::SetThrownWeaponDealDamage (item, 0.0f);
	qc::SetThrownWeaponDisappearOnHit (item, 0.0f);
	// no deathmatch return: it has no place of its own
	item.set (&qfields::think, game::Fn (fnum::backpack_think));
	item.set (&qfields::nextthink, G->time + 0.0199999996f);
	item.set (&qfields::touch, game::Fn (fnum::forcegrabbable_touch));
	item.set (&qfields::owner, G->world);
	item.set (&qfields::throwhit, qk::QVR_THROWHIT_HIT);
	item.set (&qfields::vr_rigid, 1.0f);
	QSETF (item, fld::vr_spin, 101094, qc::crandom () * 2.0f);
	QSETF (item, fld::vr_spin_y, 101098, qc::crandom () * 2.0f);
	QSETF (item, fld::vr_spin_z, 101102, qc::crandom () * 4.0f);
	// remove after 2 minutes
	item.set (&qfields::nextthink2, G->time + 120.0f);
	item.set (&qfields::think2, game::Fn (fnum::SUB_Remove));
	qc::VR_Carry_Setup (item);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
