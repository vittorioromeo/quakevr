// vr_sysitems2_test.cpp -- vr_systems_test 83 (archive/ROUND26.md, "sysitems2"): the systems audit's grab rules and AD's hand
// pickups, synchronous (one server frame), its entities removed after. Any map with a player on open floor (e1m1's start).
//   rules   (A Props 10) one VR_Grab_CanTake for a VR hand, the flat grab and the force grab: a bare key and a bare
//           Quad (taken by touch, as a VR hand's brush takes them) are the flat grab's, not the force grab's; a barrel is
//           a VR hand's and the flat grab's until someone carries it; the world and a thing with no model never
//   flat    the flat grab takes the bare key and the Quad by their touch (gone, the player's items have them); a health
//           box at full health is not taken and stays where it was
//   ad      (A Items 2) AD's artifact, key and armour groups become hand pickups (VR_PickupObj_Mark: holster, holster,
//           armour), ad_item_touch their carry_use once placed (VR_PickupObj_Place: held by its carry, force-grabbable);
//           AD's ammo group stays a touch pickup
//   carry   (carryspike) a health box whose carry was set up before its placing (AD's STARTOFF item) keeps its own
//           touch as th_die, and a touch takes it (no itemTouch <-> VR_Carry_Handtouch loop)
// Written on game_ent.h. A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/honey.h" // (itemTouch)
#include "decls/items.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "gview/vr_sysitems2_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "game_test.h"
#include "console.h"


#ifdef QVR_TESTS

namespace
{
using game::Ent;
using game::Str;
namespace bi = game::bi;

constexpr int itKey1 = 131072; // IT_KEY1
constexpr int itQuad = 4194304; // IT_QUAD
constexpr int flItem = 256; // FL_ITEM
constexpr float solidTrigger = 1.0f;

using game::check;

// Exercise the actual per-hand mask sent to the holster zones without changing the player's grip.
float itemZones (Ent off, Ent main)
{
	const Ent holder = bi::spawn ();
	holder.set (&qfields::offhand_held, off);
	holder.set (&qfields::mainhand_held, main);
	qc::VR_Carry_ItemsFrame (holder);
	const float mask = holder->vr_carry_items;
	bi::remove (holder);
	return mask;
}

bool can (Ent p, Ent e, float how)
{
	return qc::VR_Grab_CanTake (p, e, how) != 0.0f;
}

// A Quake item at `at`, spawned as a map's (VR_ITT_Spawn's way): bare until VR_PickupObj_Place's think2 (0.3 s on).
Ent item (const char* cls, const glm::vec3& at, void (*spawnFn) (Ent), float spawnflags = 0)
{
	const Ent self0 = game::self ();
	const Ent it = bi::spawn ();
	bi::setorigin (it, at);
	it.set (&qfields::classname, Str::engine (cls));
	it.set (&qfields::spawnflags, spawnflags);
	game::glob<QG_VIEW> ().self = it;
	spawnFn (it);
	qc::VRPlaceItemNow ();
	game::glob<QG_VIEW> ().self = self0;
	return it;
}

// One of AD's items as ad_item_restore leaves it before VR_AD_BackpackRestore (a stand-in: FL_ITEM, its group, a
// touch of AD's own, the player model).
Ent adItem (const glm::vec3& at, float group)
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	const Ent it = bi::spawn ();
	it.set (&qfields::classname, Str::engine ("item_sysitems2_ad"));
	it.set (&qfields::flags, (float)flItem);
	it.set (&qfields::ad_classgroup, group);
	it.set (&qfields::ad_touch2, game::Fn (fnum::SUB_Null));
	it.set (&qfields::solid, solidTrigger);
	bi::setmodel (it, Str::engine ("progs/player.mdl"));
	bi::setsize (it, glm::vec3 (-8.0f), glm::vec3 (8.0f));
	bi::setorigin (it, at);
	const Ent self0 = game::self ();
	g.self = it;
	qc::VR_AD_BackpackRestore ();
	g.self = self0;
	return it;
}
} // namespace

namespace qc
{
void VR_SysItems2Test_Start ()
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	qc::VR_Test_BeginFlags (Str::engine ("sysitems2_test"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	const Ent p = qc::VR_Player ();
	if (!p)
	{
		check (false, "a player in the game");
		qc::VR_Test_Verdict ();
		return;
	}
	const glm::vec3 base = p->origin;
	const float items0 = p->items;

	// rules + flat: a bare key, a bare Quad, a health box, a barrel
	{
		// 64 units to the east is inside the wall at E1M1's start.
		const Ent key = item ("item_key1", base + glm::vec3 (32.0f, 0.0f, 0.0f), qc::item_key1);
		const Ent quad = item ("item_artifact_super_damage",
		                       base + glm::vec3 (0.0f, 64.0f, 0.0f),
		                       qc::item_artifact_super_damage);
		const Ent hp = item ("item_health", base + glm::vec3 (-64.0f, 0.0f, 0.0f), qc::item_health);
		const Ent bar = bi::spawn ();
		bi::setorigin (bar, base + glm::vec3 (0.0f, -64.0f, 16.0f));
		qc::vr_barrel (bar);
		check (itemZones (bar, hp) == 2, "zones: health gets extra reach, a barrel does not");
		check (itemZones (hp, hp) == 0, "zones: no extra reach during a two-hand carry");
		Con_Printf (
		    "sysitems2_test: rules: key hand %d flat %d force %d touch %d; quad flat %d force %d; health flat %d; "
		    "barrel hand %d flat %d touch %d\n",
		    can (p, key, VR_GRAB_HAND),
		    can (p, key, VR_GRAB_FLAT),
		    can (p, key, VR_GRAB_FORCE),
		    qc::VR_Grab_TouchPickup (key) != 0.0f,
		    can (p, quad, VR_GRAB_FLAT),
		    can (p, quad, VR_GRAB_FORCE),
		    can (p, hp, VR_GRAB_FLAT),
		    can (p, bar, VR_GRAB_HAND),
		    can (p, bar, VR_GRAB_FLAT),
		    qc::VR_Grab_TouchPickup (bar) != 0.0f);
		check (can (p, key, VR_GRAB_FLAT) && can (p, quad, VR_GRAB_FLAT) && can (p, key, VR_GRAB_HAND),
		       "rules: a bare key and a bare Quad are the flat grab's (a VR hand takes them by touch)");
		check (!can (p, key, VR_GRAB_FORCE) && !can (p, quad, VR_GRAB_FORCE), "rules: not the force grab's (no flight)");
		check (can (p, bar, VR_GRAB_HAND) && can (p, bar, VR_GRAB_FLAT) && qc::VR_Grab_TouchPickup (bar) == 0.0f,
		       "rules: a barrel is a VR hand's and the flat grab's, by its carry");
		bar.set (&qfields::carry_player, p);
		check (!can (p, bar, VR_GRAB_HAND) && !can (p, bar, VR_GRAB_FLAT), "rules: a carried barrel is no one else's");
		bar.set (&qfields::carry_player, g.world);
		check (!can (p, g.world, VR_GRAB_FLAT) && !can (p, g.world, VR_GRAB_HAND) && !can (p, g.world, VR_GRAB_FORCE),
		       "rules: never the world");

		p.set (&qfields::health, 100.0f);
		const glm::vec3 hpAt = hp->origin;
		const bool hpTaken = qc::VR_FlatGrab_TakePickup (p, hp, 1.0f) != 0.0f;
		const bool keyTaken = qc::VR_FlatGrab_TakePickup (p, key, 1.0f) != 0.0f;
		const bool quadTaken = qc::VR_FlatGrab_TakePickup (p, quad, 0.0f) != 0.0f;
		Con_Printf ("sysitems2_test: flat: key taken %d (key1 %d), quad taken %d (quad %d), health at full taken %d, moved %g\n",
		            keyTaken,
		            ((int)p->items & itKey1) != 0,
		            quadTaken,
		            ((int)p->items & itQuad) != 0,
		            hpTaken,
		            qbi::vlen (hp->origin - hpAt));
		check (keyTaken && ((int)p->items & itKey1) != 0, "flat: the flat grab takes a bare key by its touch");
		check (quadTaken && ((int)p->items & itQuad) != 0, "flat: and a bare Quad");
		check (!hpTaken && hp->origin == hpAt, "flat: a health box at full health is not taken, and not moved");
		p.set (&qfields::items, items0);
		if (key->model.bits ())
		{
			bi::remove (key);
		}
		if (quad->model.bits ())
		{
			bi::remove (quad);
		}
		bi::remove (hp);
		bi::remove (bar);
	}

	// Physical inventory pickups share the supply zones. A map weapon and a grenade use their own handling.
	{
		const Ent gold = item ("item_key2", base + glm::vec3 (0, 64, 0), qc::item_key2);
		const Ent rune = item ("item_sigil", base + glm::vec3 (0, -48, 16), qc::item_sigil, 1);
		const Ent gun = bi::spawn ();
		const Ent grenade = bi::spawn ();
		bi::setmodel (gun, Str::engine ("progs/player.mdl"));
		bi::setmodel (grenade, Str::engine ("progs/player.mdl"));
		gun.set (&qfields::vr_pickup_obj, qk::QVR_PICKUPOBJ_WEAPON);
		grenade.set (&qfields::vr_grenade, 1.0f);
		const bool physical = qvr::vr_item_objects.value != 0.0f;
		check (itemZones (gold, rune) == (physical ? 3 : 0), "zones: gold key and rune follow physical pickup mode");
		check (itemZones (gun, grenade) == 0, "zones: no extra reach for weapons or grenades");
		bi::remove (gold);
		bi::remove (rune);
		bi::remove (gun);
		bi::remove (grenade);
	}

	// ad: AD's groups as hand pickups
	{
		const bool objects = qvr::vr_item_objects.value != 0.0f;
		const bool wear = qvr::vr_armor_wear.value != 0.0f;
		const Ent art = adItem (base + glm::vec3 (48.0f, 48.0f, 0.0f), 300.0f); // ad_CG_ARTIFACT
		const Ent key = adItem (base + glm::vec3 (-48.0f, 48.0f, 0.0f), 350.0f); // ad_CG_KEY
		const Ent arm = adItem (base + glm::vec3 (48.0f, -48.0f, 0.0f), 275.0f); // ad_CG_ARMOR
		const Ent ammo = adItem (base + glm::vec3 (-48.0f, -48.0f, 0.0f), 100.0f); // ad_CG_AMMOITEM
		Con_Printf (
		    "sysitems2_test: ad: marked artifact %g key %g armour %g ammo %g (objects %d, wear %d); ammo touch "
		    "pickup %d\n",
		    art->vr_pickup_obj,
		    key->vr_pickup_obj,
		    arm->vr_pickup_obj,
		    ammo->vr_pickup_obj,
		    objects,
		    wear,
		    qc::VR_Grab_TouchPickup (ammo) != 0.0f);
		check (art->vr_pickup_obj == (objects ? 3.0f : 0.0f) && key->vr_pickup_obj == (objects ? 3.0f : 0.0f),
		       "ad: an artifact and a custom key are holster pickups");
		check (arm->vr_pickup_obj == (wear ? 1.0f : 0.0f), "ad: AD armour is armour worn by hand");
		check (ammo->vr_pickup_obj == 0.0f && ammo->handtouch == game::Fn (fnum::ad_item_touch) &&
		           qc::VR_Grab_TouchPickup (ammo) != 0.0f,
		       "ad: AD ammo stays a touch pickup (the flat grab's too)");
		const Ent self0 = game::self ();
		qc::VR_PickupObj_Place (art);
		qc::VR_PickupObj_Place (arm);
		g.self = self0;
		const bool artHeld = art->handtouch == game::Fn (fnum::VR_PickupObj_Handtouch) &&
		                     art->carry_use == game::Fn (fnum::ad_item_touch) &&
		                     ((int)art->flags & (int)g.FL_FORCEGRABBABLE_) != 0;
		Con_Printf ("sysitems2_test: ad: placed artifact handtouch pickup %d carry_use ad %d forcegrab %d; armour wearable %g\n",
		            art->handtouch == game::Fn (fnum::VR_PickupObj_Handtouch),
		            art->carry_use == game::Fn (fnum::ad_item_touch),
		            ((int)art->flags & (int)g.FL_FORCEGRABBABLE_) != 0,
		            arm->vr_wearable);
		check (!objects || artHeld, "ad: placed, an artifact is held by its carry, AD's touch its carry_use");
		check (!wear || arm->vr_wearable != 0.0f, "ad: placed, AD armour is wearable");
		check (itemZones (key, arm) == (objects ? 1 : 0), "zones: only the physical key gets extra reach, never armour");
		check (itemZones (art, key) == (objects ? 3 : 0), "zones: an artifact and a key enlarge both hands independently");
		check (!qc::VR_Carry_IsCollectable (key, 1) && !qc::VR_Carry_IsCollectable (art, 1),
		       "zones: extra reach does not auto-collect holster pickups");
		check (!objects || (can (p, art, VR_GRAB_HAND) && can (p, art, VR_GRAB_FLAT)),
		       "ad: a VR hand's and the flat grab's");
		bi::remove (art);
		bi::remove (key);
		bi::remove (arm);
		bi::remove (ammo);
	}

	// carry first: a health box whose think2 (the force-grab box, a carry) ran before its placing, as AD's STARTOFF item's
	// does while it waits hidden for its trigger (ad_sepulcher): placed, its own touch is its th_die, never the carry's
	// handtouch (itemTouch and VR_Carry_Handtouch called each other: a stack overflow at the flat player's touch)
	{
		const bool boxes = qvr::vr_forcegrabbable_health_boxes.value != 0.0f;
		const Ent hp = bi::spawn ();
		bi::setorigin (hp, base + glm::vec3 (-64.0f, 64.0f, 0.0f));
		hp.set (&qfields::classname, Str::engine ("item_health"));
		const Ent self0 = game::self ();
		g.self = hp;
		qc::item_health (hp);
		qc::AfterPlacementHealthBox (hp); // (the think2, early: its think now the force grab's)
		qc::PlaceItem (); // (AD_ItemAppear's think; its VRBoxObjectNow runs the think2 again)
		const bool ownTouch = hp->th_die && hp->th_die != game::Fn (fnum::VR_Carry_Handtouch) &&
		                      hp->th_die != game::Fn (fnum::itemTouch) &&
		                      hp->th_die != game::Fn (fnum::VR_PickupObj_Handtouch);
		p.set (&qfields::health, 50.0f);
		g.other = p;
		g.self = hp;
		if (ownTouch) // (else the loop: a stack overflow, the test's own end)
		{
			qc::itemTouch ();
		}
		g.self = self0;
		const float healed = p->health;
		Con_Printf (
		    "sysitems2_test: carry first: boxes %d, handtouch carry %d, carry_use itemTouch %d, th_die its own %d; "
		    "touched: health 50 -> %g\n",
		    boxes,
		    hp->handtouch == game::Fn (fnum::VR_Carry_Handtouch),
		    hp->carry_use == game::Fn (fnum::itemTouch),
		    ownTouch,
		    healed);
		check (ownTouch, "carry first: placed, the box's th_die is its own touch (not the carry's handtouch)");
		check (healed > 50.0f, "carry first: touched, it heals (taken, no loop)");
		p.set (&qfields::health, 100.0f);
		if (hp->model.bits ())
		{
			bi::remove (hp);
		}
	}
	qc::VR_Test_Verdict ();
}
} // namespace qc

#endif
