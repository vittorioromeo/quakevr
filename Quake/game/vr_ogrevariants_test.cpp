// vr_ogrevariants_test.cpp -- the add-ons' ogres as armed ogres (vr_agrunt_test 297; vr_ogrevariants.h), hand-written C++.
// A test file: built only with the tests (QVR_TESTS). Each variant this game has (AD's under AD's rules, Rogue's boss under
// id's, MG3's with its data) spawned by its own spawn function, once with vr_agogre 0 and once with 1:
//   0: the add-on's own monster, its health and its line written down
//   1: an armed ogre, its special weapon in the right hand though a rule would always give that hand a drill, its left
//      hand its own (the cleaver ogre's by the rules), the same health and line; killed: its target fired, counted once,
//      a rocket backpack from one that wears none
// Ends on `agtest: test 297 over`.
#include "game_rt.h"
#include "game_bi.h"
#include "game_consts.h"
#include "vr_armedkinds.h"
#include "vr_ogrevariants.h"
#include "decls/ad_mon_hogre.h"
#include "decls/ad_mon_hogreham.h"
#include "decls/ad_mon_hogremac.h"
#include "decls/ad_mon_ogre.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/honey.h"
#include "decls/orig_mon_ogre.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_mg3.h"
#include "gview/vr_ogrevariants_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr/cvars/vr_cvars_agrunt.hpp"
#include "../vr/cvars/vr_cvars_misc_a.hpp"
#include "../vr/vr_loadouts.hpp"

// the functions' numbers (their game_table.cpp lines)
namespace fnum
{
constexpr int VR_HUMT_Used = 24738;
} // namespace fnum

#ifdef QVR_TESTS

	#include <stdio.h>
	#include <string.h>

namespace
{
namespace bi = game::bi;
namespace lo = qvr::loadouts;
using game::Ent;
using game::Str;

constexpr int kMsgs = 12;
constexpr int kOgre = 6;

struct Row
{
	float variant;
	void (*spawn) (Ent self);
	int flags; // its spawnflags
	float health; // the map's "health" (0: none)
	int code, code2; // what it is to hold (the drill rule and the super nailgun rule always hitting)
	bool pack; // it wears none: a rocket backpack falls all the same
};
// clang-format off
const Row kRows[] = {
    {armed::ogreCleaver,  +[] (Ent) { qc::ad_monster_hogre (); },         0, 0.0f,   WID_AXE,           WID_SUPER_NAILGUN,    false},
    {armed::ogreCleaver,  +[] (Ent) { qc::ad_monster_hogre (); },         4, 0.0f,   WID_AXE,           WID_SUPER_NAILGUN,    false},
    {armed::ogreHammer,   +[] (Ent) { qc::ad_monster_hogreham (); },      0, 0.0f,   115,               0,                    true},
    {armed::ogreHammer,   +[] (Ent) { qc::ad_monster_hogreham (); },      4, 0.0f,   115,               0,                    true},
    {armed::ogreMace,     +[] (Ent) { qc::ad_monster_hogremac (); },      0, 333.0f, 116,               0,                    true},
    {armed::ogreFlak,     +[] (Ent) { qc::ad_monster_ogre_flak (); },     0, 0.0f,   WID_SUPER_NAILGUN, 0,                    false},
    {armed::ogreAd,       +[] (Ent) { qc::ad_monster_ogre (); },          4, 0.0f,   WID_CHAINSAW,      WID_GRENADE_LAUNCHER, false},
    {armed::ogreMarksman, +[] (Ent e) { qc::monster_ogre_marksman (e); }, 0, 0.0f,   WID_CHAINSAW,      WID_GRENADE_LAUNCHER, false},
    {armed::ogreRocket,   +[] (Ent e) { qc::monster_ogre_rocket (e); },   0, 0.0f,   WID_CHAINSAW,      WID_ROCKET_LAUNCHER,  false},
    {armed::ogreBoss,     +[] (Ent e) { qc::monster_ogre (e); },          2, 0.0f,   WID_CHAINSAW,      WID_GRENADE_LAUNCHER, false},
};
// clang-format on
constexpr int kRowCount = sizeof kRows / sizeof kRows[0];

struct VariantsTest
{
	int row; // the row running
	int tested; // the rows this game has
	float t0; // its spawn, then its death
	float health; // the add-on's own
	int line; // ... line when it kills a player (a string's number)
	float killed, used; // the counts before its death
	float ogres, rearm, dualPickup; // vr_agogre, vr_agrunt_rearm and vr_agrunt_dual_pickup as they were
	lo::Rules* rules; // the rules as they were (kept while the test runs)
	Ent relay {};
	char msgs[kMsgs][300];
	int msg;
};
VariantsTest vt;

char* Message ()
{
	return vt.msgs[vt.msg++ % kMsgs]; // (PR_SetEngineString keeps the pointer: a ring of buffers)
}

void SetCvar (const char* name, float v)
{
	char* const val = Message ();
	snprintf (val, sizeof vt.msgs[0], "%g", v);
	bi::cvar_set (Str (PR_SetEngineString (name)), Str (PR_SetEngineString (val)));
}

void Check (bool ok, const char* what)
{
	qc::VR_AGT_Check (Str (PR_SetEngineString (what)), ok ? 1.0f : 0.0f);
}

[[nodiscard]] bool Here (const Row& r)
{
	if (r.variant <= armed::ogreAd)
	{
		return qc::AD_Rules () != 0.0f;
	}
	return r.variant == armed::ogreRocket ? qc::MG3_RocketOgre_Available () != 0.0f
	       : r.variant == armed::ogreBoss ? qc::VR_OtherFlags () == 0.0f
	                                      : true;
}

// `r` as a map's, 300 units ahead of the player.
[[nodiscard]] Ent Spawn (QG_VIEW* G, const Row& r)
{
	const Ent p = G->vr_agt_player, oldself = G->self;
	bi::makevectors (glm::vec3 (0.0f, E (p)->angles.y, 0.0f));
	const Ent e = bi::spawn ();
	G->self = e;
	e.set (&qfields::classname, Str (PR_SetEngineString (armed::ogreVariant (r.variant)->classname)));
	bi::setorigin (e, E (p)->origin + G->v_forward * 300.0f + glm::vec3 (0.0f, 0.0f, 8.0f));
	e.set (&qfields::angles, glm::vec3 (0.0f, E (p)->angles.y + 180.0f, 0.0f));
	e.set (&qfields::spawnflags, (float)r.flags);
	e.set (&qfields::health, r.health);
	e.set (&qfields::target, Str (PR_SetEngineString ("vr_ogrev_relay")));
	r.spawn (e);
	G->self = oldself;
	return e;
}

// The backpack a monster dropped since `since`, its rockets (-1: none).
[[nodiscard]] float RocketsDropped (float since)
{
	for (Ent e = bi::nextent (Ent {}); e; e = bi::nextent (e))
	{
		if (E (e)->vr_monster_drop >= since && E (e)->ammo_rockets > 0.0f && E (e)->vr_ag == 0.0f)
		{
			return E (e)->ammo_rockets;
		}
	}
	return -1.0f;
}

// Every one stands on the same spot, where the one before dropped its weapons: thrown clear of the new one, a weapon could
// knock its own away. The next spawns 0.2 s after this.
void ClearFloor (QG_VIEW* G)
{
	qc::VR_AGT_ClearWeapons ();
	qc::VR_AGT_ClearShots ();
	qc::VR_AGT_ClearGibs ();
	vt.t0 = G->time;
}

void Finish (QG_VIEW* G)
{
	lo::set (*vt.rules);
	delete vt.rules;
	vt.rules = nullptr;
	bi::remove (vt.relay);
	SetCvar ("vr_agogre", vt.ogres);
	SetCvar ("vr_agrunt_rearm", vt.rearm);
	SetCvar ("vr_agrunt_dual_pickup", vt.dualPickup);
	SetCvar ("vr_agrunt_test", 0.0f);
	const Ent p = G->vr_agt_player;
	E (p)->flags = (float)((int)E (p)->flags & ~128);
	vt.row = vt.tested = 0;
}
} // namespace

namespace qc
{

void VR_AGOV_Frame ()
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const Ent p = G->vr_agt_player;
	E (p)->flags = (float)((int)E (p)->flags | 128); // (FL_GODMODE)
	if (!vt.rules)
	{
		vt.rules = new lo::Rules (lo::current ());
		vt.ogres = qvr::vr_agogre.value;
		vt.rearm = qvr::vr_agrunt_rearm.value;
		vt.dualPickup = qvr::vr_agrunt_dual_pickup.value;
		SetCvar ("vr_agrunt_rearm", 0.0f); // (the weapons of the ones killed before stay on the floor)
		SetCvar ("vr_agrunt_dual_pickup", 0.0f);
		lo::Rules always;
		for (const char* const weapon : {"drill", "supernailgun"})
		{
			lo::Rule r;
			r.hand = always.kinds[kOgre].empty () ? lo::Hand::Melee : lo::Hand::Sidearm;
			r.weapon = lo::weaponOfKey (weapon);
			r.chance = 100.0f;
			always.kinds[kOgre].pushBack (r);
		}
		lo::set (always);
		vt.relay = bi::spawn ();
		vt.relay.set (&qfields::targetname, Str (PR_SetEngineString ("vr_ogrev_relay")));
		vt.relay.set (&qfields::use, game::Fn (fnum::VR_HUMT_Used));
		ClearFloor (G);
	}
	while (vt.row < kRowCount && !Here (kRows[vt.row]))
	{
		vt.row++;
	}
	if (vt.row >= kRowCount)
	{
		char* const what = Message ();
		snprintf (what, sizeof vt.msgs[0], "ogrevariants: %d of %d cases in this game", vt.tested, kRowCount);
		Check (vt.tested > 0, what);
		Finish (G);
		return;
	}
	const Row& r = kRows[vt.row];
	const armed::OgreVariant& v = *armed::ogreVariant (r.variant);
	const Ent e = G->vr_agt_grunt;
	char* const what = Message ();
	switch ((int)G->vr_agt_step)
	{
		case 0: // the add-on's own
		case 2: // armed
			if (G->time - vt.t0 < 0.2f)
			{
				return; // (the floor just cleared: a weapon removed this frame still struck the one spawned in it)
			}
			SetCvar ("vr_agogre", G->vr_agt_step == 0.0f ? 0.0f : 1.0f);
			G->vr_agt_grunt = Spawn (G, r);
			vt.t0 = G->time;
			G->vr_agt_step = G->vr_agt_step + 1.0f;
			return;
		case 1:
			if (G->time - vt.t0 < 0.5f)
			{
				return; // (it stands)
			}
			vt.health = E (e)->health;
			vt.line = E (e)->ad_deathstring.id ();
			snprintf (what,
			          sizeof vt.msgs[0],
			          "ogrevariants: %s (flags %d) with vr_agogre 0: %s, armed %g, health %g",
			          v.classname,
			          r.flags,
			          PR_GetString (E (e)->classname.id ()),
			          E (e)->vr_ag,
			          vt.health);
			Check (E (e)->vr_ag == 0.0f && E (e)->vr_hum_variant == 0.0f && vt.health > 0.0f, what);
			bi::remove (e);
			ClearFloor (G);
			G->vr_agt_step = 2.0f;
			return;
		case 3:
		{
			if (G->time - vt.t0 < 0.5f)
			{
				return;
			}
			const Ent one = E (e)->vr_ag_prop, two = E (e)->vr_ag_prop2;
			const bool swapped = one && E (one)->vr_ag_left != 0.0f;
			const Ent right = swapped ? two : one, left = swapped ? one : two;
			(void)qc::VR_AG_Decode ((float)r.code);
			const bool rightOk = right && E (right)->weapon == G->vr_ag_dec_wid &&
			                     E (right)->weaponflags == G->vr_ag_dec_flags && E (right)->modelindex > 0.0f;
			// (a gun and an axe: the gun in the right hand while you are far, VR_AGR_GunAxe)
			const bool gunaxe = E (e)->vr_ag_gunaxe != 0.0f && one && two &&
			                    ((E (one)->weapon == (float)r.code && E (two)->weapon == (float)r.code2) ||
			                     (E (two)->weapon == (float)r.code && E (one)->weapon == (float)r.code2));
			const bool leftOk = r.code2 ? left && E (left)->weapon == (float)r.code2 : !left;
			// (a launcher of its own fires id's ogre's grenades, Rogue's boss's the multi-grenades)
			const bool nativeOk = r.code2 != WID_GRENADE_LAUNCHER || (left && E (left)->vr_ag_native != 0.0f);
			const bool flagsOk = r.variant != armed::ogreBoss || ((int)E (e)->spawnflags & 2) != 0;
			const bool lineOk = !v.death[0] ||
			                    strcmp (PR_GetString (vt.line), PR_GetString (E (e)->ad_deathstring.id ())) == 0;
			snprintf (what,
			          sizeof vt.msgs[0],
			          "ogrevariants: %s (flags %d) with vr_agogre 1: kind %g, variant %g, right %g (flags %g), left %g; health %g (its own "
			          "%g); its line %s%s%s",
			          v.classname,
			          r.flags,
			          E (e)->vr_ag != 0.0f ? E (e)->vr_ag_kind : -1.0f,
			          E (e)->vr_hum_variant,
			          right ? E (right)->weapon : -1.0f,
			          right ? E (right)->weaponflags : -1.0f,
			          left ? E (left)->weapon : -1.0f,
			          E (e)->health,
			          vt.health,
			          lineOk ? "kept" : "LOST",
			          nativeOk ? "" : "; its launcher not its own",
			          flagsOk ? "" : "; its spawnflags lost");
			Check (E (e)->vr_ag != 0.0f && E (e)->vr_ag_kind == armed::ogre && E (e)->vr_hum_variant == r.variant &&
			           ((rightOk && leftOk) || gunaxe) && nativeOk && flagsOk && lineOk && E (e)->health == vt.health,
			       what);
			vt.killed = G->killed_monsters;
			vt.used = G->vr_humt_used;
			vt.t0 = G->time;
			qc::T_Damage (e, p, p, E (e)->health + 10.0f);
			G->vr_agt_step = 4.0f;
			return;
		}
		default:
			if (E (e)->health > 0.0f && G->time - vt.t0 < 3.0f)
			{
				qc::T_Damage (e, p, p, E (e)->health + 10.0f); // (a plate of its armour took the last)
				return;
			}
			if (G->time - vt.t0 < 1.0f)
			{
				return;
			}
			const float rockets = RocketsDropped (vt.t0);
			snprintf (what,
			          sizeof vt.msgs[0],
			          "ogrevariants: %s (flags %d) killed: its target fired %g times, counted %g times, a backpack with %g rockets",
			          v.classname,
			          r.flags,
			          G->vr_humt_used - vt.used,
			          G->killed_monsters - vt.killed,
			          rockets);
			Check (G->vr_humt_used - vt.used == 1.0f && G->killed_monsters - vt.killed == 1.0f &&
			           (!r.pack || rockets == v.rockets),
			       what);
			if (e)
			{
				qc::VR_AGT_Remove (e);
			}
			G->vr_agt_grunt = G->world;
			ClearFloor (G);
			vt.row++;
			vt.tested++;
			G->vr_agt_step = 0.0f;
	}
}

} // namespace qc

#endif
