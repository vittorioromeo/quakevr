// vr_sysitems_test.cpp -- vr_systems_test 77 (sysitems, the systems audit's 1.2 items and pickups items: notes in
// docs/vr-port/archive/ROUND26.md, "sysitems"). Synchronous, any map with a player (e1m1 start):
// - loot is party-aware (A Items 1): the killer decides (a missile's owner too); with no player killer any connected
//   player does (a second "player" stands in for a coop partner);
// - one powerup table (A Items 3): every powerup's effect and deathmatch wait, the lavasuit apart from the envirosuit;
// - a weapon walked over with both hands busy (A Items 4): into the free holster, else its ammo and the weapon owned.
#include "game_rt.h"
#include "decls/items.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_sysitems_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"

#ifdef QVR_TESTS

namespace
{
using game::Ent;
using game::Str;
namespace bi = game::bi;
namespace fld
{
constexpr int classname = 28; // (its field offset, as the generated files name it)
} // namespace fld

constexpr float widNailgun = 6.0f; // WID_NAILGUN
constexpr float widAxe = 2.0f;     // WID_AXE
constexpr float widShotgun = 4.0f; // WID_SHOTGUN

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

void lootCase (Ent p)
{
	QCPP_VM ();
	const Ent partner = bi::spawn (); // (a coop partner: VR_NextPlayer finds him by classname)
	partner.set (&qfields::classname, Str::engine ("player"));
	const Ent missile = bi::spawn ();
	missile.set (&qfields::owner, p);
	const Ent monster = bi::spawn ();
	monster.set (&qfields::classname, Str::engine ("monster_army"));
	const Ent savedAttacker = G->damage_attacker;
	const bool pHad = qc::VR_WeaponUtil_EntHasWeapon (p, widNailgun) != 0.0f;
	qc::VR_WeaponUtil_EntDelWeapon (p, widNailgun);
	qc::VR_WeaponUtil_EntAddWeapon (partner, widNailgun);

	G->damage_attacker = p;
	const bool byHim = qc::VR_Loot_Killer () == p;
	G->damage_attacker = missile;
	const bool byMissile = qc::VR_Loot_Killer () == p;
	const bool killerDecides = !qc::VR_Loot_Eligible (p, widNailgun, true);
	G->damage_attacker = monster;
	const bool noKiller = qc::VR_Loot_Killer () == G->world;
	const bool partyDecides = qc::VR_Loot_Eligible (G->world, widNailgun, true) &&
	                          qc::VR_Loot_Eligible (G->world, widNailgun, false);
	qc::VR_WeaponUtil_EntDelWeapon (partner, widNailgun);
	const bool nobody = !qc::VR_Loot_Eligible (G->world, widNailgun, true);
	check (byHim && byMissile && noKiller,
	       "loot: the killer is the player, or the player owning the missile; a monster's kill has none");
	check (killerDecides && partyDecides && nobody,
	       "loot: the killer's arsenal decides; with no player killer any connected player's (a partner's nailgun counts)");

	G->damage_attacker = savedAttacker;
	if (pHad)
	{
		qc::VR_WeaponUtil_EntAddWeapon (p, widNailgun);
	}
	bi::remove (partner);
	bi::remove (missile);
	bi::remove (monster);
}

void powerupCase ()
{
	QCPP_VM ();
	struct Want
	{
		float id;
		const char* classname;
		float qfields::* time;
		float qfields::* finished;
		float respawn;
	};
	const Want wants[] = {
	    {G->FL_CLIENT_, "item_artifact_invulnerability", &qfields::invincible_time, &qfields::invincible_finished, 300.0f},
	    {G->AID_PLASMA_, "item_artifact_invisibility", &qfields::invisible_time, &qfields::invisible_finished, 300.0f},
	    {G->MOVETYPE_BOUNCE_, "item_artifact_super_damage", &qfields::super_time, &qfields::super_damage_finished, 60.0f},
	    {G->QVR_HS_RIGHT_UPPER_HOLSTER_, "item_artifact_envirosuit", &qfields::rad_time, &qfields::radsuit_finished, 60.0f},
	    {G->QVR_HS_RIGHT_UPPER_HOLSTER_, "item_artifact_lavasuit", &qfields::lavasuit_time, &qfields::lavasuit_finished, 60.0f},
	    {G->IID_WETSUIT_, "item_artifact_wetsuit", &qfields::wetsuit_time, &qfields::wetsuit_finished, 60.0f},
	    {G->IID_EMPATHY_SHIELDS_, "item_artifact_empathy_shields", &qfields::empathy_time, &qfields::empathy_finished, 60.0f},
	};
	const Ent item = bi::spawn ();
	int wrong = 0;
	for (const Want& w : wants)
	{
		const Ent taker = bi::spawn ();
		item.set (&qfields::vr_itemId, w.id);
		item.set (&qfields::classname, Str::engine (w.classname));
		qc::VR_Powerup_Give (item, taker);
		bool ok = E (taker)->*w.time == 1.0f && E (taker)->*w.finished == G->time + 30.0f &&
		          qc::VR_Powerup_Respawn (item) == w.respawn;
		for (const Want& o : wants) // (no other powerup's field: the lavasuit is not an envirosuit)
		{
			if (o.time != w.time && (E (taker)->*o.time != 0.0f || E (taker)->*o.finished != 0.0f))
			{
				ok = false;
			}
		}
		if (!ok)
		{
			wrong++;
			Con_Printf ("sysitems_test: powerup %s wrong\n", w.classname);
		}
		bi::remove (taker);
	}
	item.set (&qfields::vr_itemId, 999.0f);
	qc::VR_PowerupRow r;
	const bool none = !qc::VR_Powerup_Row (item, r) && qc::VR_Powerup_Respawn (item) == 60.0f;
	bi::remove (item);
	check (wrong == 0 && none, "powerups: one table gives each powerup's effect (30 s) and deathmatch wait (5 min or 60 s)");
}

// A nailgun lying where his body walks, both hands holding guns (touched by the body: weapon_touch).
Ent walkOnto (Ent p)
{
	QCPP_VM ();
	const Ent gun = bi::spawn ();
	gun.set (&qfields::classname, Str::engine ("weapon_nailgun"));
	gun.set (&qfields::netname, Str::engine ("Nailgun"));
	gun.set (&qfields::weapon, widNailgun);
	gun.set (&qfields::solid, 1.0f); // SOLID_TRIGGER
	const Ent oself = G->self;
	const Ent oother = G->other;
	G->self = gun;
	G->other = p;
	qc::weapon_touch ();
	G->self = oself;
	G->other = oother;
	return gun;
}

void walkOverCase (Ent p)
{
	QCPP_VM ();
	const float savedTouch = E (p)->touchinghand;
	const float w1 = E (p)->weapon, f1 = E (p)->weaponflags, w2 = E (p)->weapon2, f2 = E (p)->weaponflags2;
	const Ent i1 = qc::VRGetEntWeaponInst (p, G->TRUE_);
	const Ent i2 = qc::VRGetEntWeaponInst (p, G->cVR_OffHand);
	const bool pHad = qc::VR_WeaponUtil_EntHasWeapon (p, widNailgun) != 0.0f;
	const float ammoId = qc::WeaponIdToAmmoId (widNailgun, 0.0f);
	const float savedAmmo = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (p, ammoId);

	qc::VRGiveEntWeapon (p, G->TRUE_, widShotgun, 0.0f, 0.0f);
	qc::VRGiveEntWeapon (p, G->cVR_OffHand, widShotgun, 0.0f, 0.0f);
	p.set (&qfields::touchinghand, G->VR_ATT_DAGGER_); // cVR_FakeHand: the body
	qc::VR_WeaponUtil_EntDelWeapon (p, widNailgun);

	// 1. a free holster takes it
	const float slot = qc::VR_FlatHolster_FreeFor (p, G->TRUE_, -1.0f, -1.0f);
	float filled[6];
	int nFilled = 0;
	if (slot >= 0.0f)
	{
		const Ent gun = walkOnto (p);
		const float hs = qc::VR_FlatHolster_Hotspot (slot);
		const bool stowed = qc::getHolsterWeapon (p, hs) == widNailgun && E (p)->weapon == widShotgun &&
		                    E (p)->weapon2 == widShotgun && E (gun)->solid == 0.0f;
		check (stowed, "walk-over, hands busy: the nailgun goes into the free holster, the hands keep their guns");
		qc::setHolsterWeapon (p, hs, 0.0f);
		qc::setHolsterWeaponModel (p, hs, G->string_null);
		qc::setHolsterWeaponFlags (p, hs, 0.0f);
		qc::VRSetEntHolsterWeaponInst (p, hs, G->world);
		bi::remove (gun);
	}
	else
	{
		check (false, "walk-over: no free holster to start with (the map's loadout fills them)");
	}

	// 2. every holster full: its ammo, the weapon owned
	qc::VR_WeaponUtil_EntDelWeapon (p, widNailgun);
	for (float s = qc::VR_FlatHolster_FreeFor (p, G->TRUE_, -1.0f, -1.0f); s >= 0.0f && nFilled < 6;
	     s = qc::VR_FlatHolster_FreeFor (p, G->TRUE_, -1.0f, -1.0f))
	{
		filled[nFilled++] = qc::VR_FlatHolster_Hotspot (s);
		qc::setHolsterWeapon (p, qc::VR_FlatHolster_Hotspot (s), widAxe);
	}
	const float before = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (p, ammoId);
	const Ent gun = walkOnto (p);
	const float after = qc::VR_AmmoUtil_GetAmmoCountByAmmoId (p, ammoId);
	const bool ammo = after > before && qc::VR_WeaponUtil_EntHasWeapon (p, widNailgun) != 0.0f &&
	                  E (p)->weapon == widShotgun && E (p)->weapon2 == widShotgun && E (gun)->solid == 0.0f;
	Con_Printf ("sysitems_test: walk-over ammo %g -> %g\n", before, after);
	check (ammo, "walk-over, hands and holsters full: its ammo is taken and the nailgun owned, the gun gone");
	bi::remove (gun);
	// The client busy bit can precede this frame's derived hand reservation.
	const float savedBits = p->vrbits0;
	p.set (&qfields::weapon2, 0.f);
	p.set (&qfields::vrbits0, float (static_cast<int> (savedBits) | (1 << 17)));
	qc::VR_WeaponUtil_EntDelWeapon (p, widNailgun);
	const Ent reserved = walkOnto (p);
	check (p->weapon == widShotgun && p->weapon2 == 0.f, "walk-over preserves a client-reserved off hand");
	bi::remove (reserved);
	p.set (&qfields::vrbits0, savedBits);
	p.set (&qfields::weapon2, widShotgun);
	for (int k = 0; k < nFilled; k++)
	{
		qc::setHolsterWeapon (p, filled[k], 0.0f);
	}

	// put him back
	qc::VR_AmmoUtil_SetAmmoCountByAmmoId (p, ammoId, savedAmmo);
	if (!pHad)
	{
		qc::VR_WeaponUtil_EntDelWeapon (p, widNailgun);
	}
	p.set (&qfields::weapon, w1);
	p.set (&qfields::weaponflags, f1);
	p.set (&qfields::weapon2, w2);
	p.set (&qfields::weaponflags2, f2);
	qc::VRSetEntWeaponInst (p, G->TRUE_, i1);
	qc::VRSetEntWeaponInst (p, G->cVR_OffHand, i2);
	p.set (&qfields::touchinghand, savedTouch);
}

// Flat's holster key with a carried thing in that hand (A Holsters 2): stowed as the headset's let-go at a holster
// stows it (VR_Hand_StowAt: into the pack, or let go loose there when full), no "drop it first".
void flatStowCase (Ent p)
{
	QCPP_VM ();
	Ent box = G->world;
	const char* kinds[] = {"item_shells", "item_spikes", "item_health", "item_armor1"};
	for (const char* k : kinds)
	{
		box = bi::find (G->world, fld::classname, Str::engine (k));
		if (box != G->world && !QCPP_SEQ (E (box)->model, G->string_null))
		{
			break;
		}
		box = G->world;
	}
	if (box == G->world)
	{
		check (false, "flat stow: an item in the map to carry (e1m1 start)");
		return;
	}
	const float w2 = E (p)->weapon2, f2 = E (p)->weaponflags2;
	const Ent i2 = qc::VRGetEntWeaponInst (p, G->cVR_OffHand);
	p.set (&qfields::weapon2, 0.0f);
	qc::VRSetEntWeaponInst (p, G->cVR_OffHand, G->world);
	qc::VR_Carry_Start (p, G->cVR_OffHand, box);
	const bool carried = qc::VR_Carry_Held (p, G->cVR_OffHand) == box;
	const Ent oself = G->self;
	G->self = p;
	qc::VR_FlatHolster_Swap (qc::VR_FlatHolster_Hotspot (0.0f), G->cVR_OffHand);
	G->self = oself;
	const bool stowed = qc::VR_Carry_Held (p, G->cVR_OffHand) == G->world;
	Con_Printf ("sysitems_test: flat stow: carried %d, stowed %d (%s)\n", carried, stowed, E (box)->classname.c_str ());
	check (carried && stowed, "flat stow: the holster key stows the carried item (into the pack or let go there)");
	p.set (&qfields::weapon2, w2);
	p.set (&qfields::weaponflags2, f2);
	qc::VRSetEntWeaponInst (p, G->cVR_OffHand, i2);
}
} // namespace

namespace qc
{
void VR_SysItemsTest_Start ()
{
	QCPP_VM ();
	qc::VR_Test_BeginFlags (Str::engine ("sysitems_test"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	const Ent p = qc::VR_Player ();
	if (p == G->world)
	{
		check (false, "a player in the map");
		qc::VR_Test_Verdict ();
		return;
	}
	lootCase (p);
	powerupCase ();
	walkOverCase (p);
	flatStowCase (p);
	qc::VR_Test_Verdict ();
}
} // namespace qc

#endif
