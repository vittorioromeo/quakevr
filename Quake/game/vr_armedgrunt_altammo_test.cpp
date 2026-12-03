// vr_armedgrunt_altammo_test.cpp -- altammo's test (vr_agrunt_test 277), hand-written C++: armed humanoids spawning with
// their weapon's alternative ammo, firing it, dropping the gun loaded with it, and picking up a loaded gun
// (vr_armedgrunt_altammo.cpp). A test file: built only with the tests (QVR_TESTS). Ends on `agtest: test 277 over`.
//   0 the chance: the skill's (x0 Easy .. x3 Nightmare) and the arena wave's, at most vr_agrunt_altammo_max
//   1-6 a nailgun, super nailgun, nail pistol, grenade, rocket launcher, lightning gun grunt at chance 1: loaded with it,
//       fires its projectile (lava nails, multi grenades, multi rockets, plasma), killed: its gun dropped still loaded
//       (one this game has no such ammo for: skipped, said so)
//   7 chance 0: a grenade launcher grunt spawns plain
//   8 an unarmed grunt picks up a gun dropped loaded with its alternative ammo (a lava nailgun where the game has lava
//     nails, else a grenade launcher with multi grenades) and fires that ammo
#include "game_rt.h"
#include "game_bi.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "gview/vr_armedgrunt_altammo_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "../vr/cvars/vr_cvars_agrunt.hpp"

#ifdef QVR_TESTS

	#include <math.h>
	#include <stdio.h>
	#include <string.h>

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr int kCases = 9;
constexpr int kMsgs = 12;
constexpr int kClassname = 28; // (fld::classname)
constexpr float kGiveUp = 10.0f; // s: a gun never fired (or never picked up) fails, "timed out"
constexpr int kSecondary = 1; // QVR_WPNFLAG_USE_SECONDARY_AMMO
constexpr float kWids[kCases] = {0.0f, 6.0f, 7.0f, 29.0f, 8.0f, 10.0f, 11.0f, 8.0f, 6.0f};
const char* const kNames[kCases] =
    {"the chance's scaling",
     "nailgun",
     "super nailgun",
     "nail pistol",
     "grenade launcher",
     "rocket launcher",
     "lightning gun",
     "chance 0",
     "a loaded gun picked up"};

struct AltAmmo
{
	int cases; // the case running
	float t0; // its spawn
	float wid; // the gun of the case (the pickup's: lava nailgun or grenade launcher)
	float loaded; // its record's flag as spawned or picked up: 1 loaded, 0 plain, -1 not yet
	int alt; // its alternative projectiles seen (each counted once: the last one's entity number)
	int plain; // ... its plain ones
	int lastAlt, lastPlain;
	float shots0; // its gun's shots at the start
	float skill; // the game's skill as it was
	float keep[4]; // the cvars as they were
	char msgs[kMsgs][300];
	int msg;
};
AltAmmo aa;

const char* const kCvars[4] = {"vr_agrunt_altammo_chance", "vr_agrunt_altammo_wave", "vr_agrunt_altammo_max", "vr_agrunt_rearm"};

void SetCvar (const char* name, float v)
{
	char* val = aa.msgs[aa.msg++ % kMsgs]; // (PR_SetEngineString keeps the pointer: a ring of buffers)
	snprintf (val, sizeof aa.msgs[0], "%g", v);
	bi::cvar_set (Str (PR_SetEngineString (name)), Str (PR_SetEngineString (val)));
}

const char* AltClass (float wid)
{
	if (wid == 8.0f)
		return "MultiGrenade";
	if (wid == 10.0f)
		return "MultiRocket";
	if (wid == 11.0f)
		return "plasma";
	return "lava_spike";
}

const char* PlainClass (float wid)
{
	if (wid == 8.0f)
		return "grenade";
	if (wid == 10.0f)
		return "missile";
	if (wid == 11.0f)
		return "";
	return "spike";
}

// Its shots of class `cls` alive now, owned by `g`: the newest's entity number (0 none).
int Newest (Ent world, Ent g, const char* cls)
{
	if (!cls[0])
		return 0;
	int newest = 0;
	const Str c (PR_SetEngineString (cls));
	for (Ent e = bi::find (world, kClassname, c); e; e = bi::find (e, kClassname, c))
	{
		const int n = NUM_FOR_EDICT (e.ed ());
		if (E (e)->owner == g && n > newest)
			newest = n;
	}
	return newest;
}

// The thrown weapon `wid` nearest `at` (world: none).
Ent NearestThrown (Ent world, float wid, glm::vec3 at)
{
	const Str cls (PR_SetEngineString ("thrown_weapon"));
	Ent best = world;
	float bd = 1e9f;
	for (Ent e = bi::find (world, kClassname, cls); e; e = bi::find (e, kClassname, cls))
	{
		const float d = qbi::vlen (E (e)->origin - at);
		if (E (e)->weapon == wid && d < bd)
		{
			best = e;
			bd = d;
		}
	}
	return best;
}

void RemoveThrown (Ent world)
{
	const Str cls (PR_SetEngineString ("thrown_weapon"));
	for (Ent e = bi::find (world, kClassname, cls); e; e = bi::find (world, kClassname, cls))
	{
		e.set (&qfields::weaponinst, world);
		bi::remove (e);
	}
}

bool Near (float a, float b)
{
	return fabsf (a - b) < 0.0001f;
}

void Check (bool ok, const char* what)
{
	qc::VR_AGT_Check (Str (PR_SetEngineString (what)), ok ? 1.0f : 0.0f);
}
} // namespace

namespace qc
{

void VR_AGAA_Frame ()
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const Ent p = G->vr_agt_player;
	Ent g_ = G->vr_agt_grunt;
	const int c = aa.cases < kCases ? aa.cases : kCases;

	E (p)->flags = (float)((int)E (p)->flags | 128); // (FL_GODMODE)
	if (G->vr_agt_step == 0.0f)
	{
		if (c == 0)
		{
			aa.keep[0] = qvr::vr_agrunt_altammo_chance.value;
			aa.keep[1] = qvr::vr_agrunt_altammo_wave.value;
			aa.keep[2] = qvr::vr_agrunt_altammo_max.value;
			aa.keep[3] = qvr::vr_agrunt_rearm.value;
			aa.skill = G->skill;
		}
		if (c >= kCases)
		{
			for (int i = 0; i < 4; i++)
				SetCvar (kCvars[i], aa.keep[i]);
			G->skill = aa.skill;
			RemoveThrown (G->world);
			SetCvar ("vr_agrunt_test", 0.0f);
			E (p)->flags = (float)((int)E (p)->flags & ~(64 | 128)); // (FL_NOTARGET | FL_GODMODE)
			aa.cases = 0;
			return;
		}
		RemoveThrown (G->world);
		char* const what = aa.msgs[aa.msg++ % kMsgs];
		if (c == 0)
		{
			// The chance: 0.04 a skill step, 0.01 a wave, at most 0.35 (its defaults); then a big base capped.
			SetCvar (kCvars[0], 0.04f);
			SetCvar (kCvars[1], 0.01f);
			SetCvar (kCvars[2], 0.35f);
			const float s0 = VR_AG_AltAmmoChance (0.0f, 0.0f, 0.0f), s1 = VR_AG_AltAmmoChance (1.0f, 0.0f, 0.0f),
			            s2 = VR_AG_AltAmmoChance (2.0f, 0.0f, 0.0f), s3 = VR_AG_AltAmmoChance (3.0f, 0.0f, 0.0f),
			            w1 = VR_AG_AltAmmoChance (3.0f, 1.0f, 1.0f), w10 = VR_AG_AltAmmoChance (0.0f, 1.0f, 10.0f),
			            w50 = VR_AG_AltAmmoChance (1.0f, 1.0f, 50.0f);
			SetCvar (kCvars[0], 0.2f);
			const float big = VR_AG_AltAmmoChance (3.0f, 0.0f, 0.0f);
			snprintf (what,
			          sizeof aa.msgs[0],
			          "altammo: %s: skill 0..3 %.3f %.3f %.3f %.3f; arena wave 1 %.3f, 10 %.3f, 50 %.3f; 0.2 on Nightmare %.3f",
			          kNames[c],
			          s0,
			          s1,
			          s2,
			          s3,
			          w1,
			          w10,
			          w50,
			          big);
			Check (Near (s0, 0.0f) && Near (s1, 0.04f) && Near (s2, 0.08f) && Near (s3, 0.12f) && Near (w1, 0.01f) &&
			           Near (w10, 0.1f) && Near (w50, 0.35f) && Near (big, 0.35f),
			       what);
			aa.cases++;
			return;
		}
		aa.wid = kWids[c];
		if (c == 8 && VR_AG_AltAmmoTakes (6.0f, G->world) == 0.0f)
			aa.wid = 8.0f; // (no lava nails in this game: the grenade launcher's multi grenades)
		if (c != 7 && VR_AG_AltAmmoTakes (aa.wid, G->world) == 0.0f)
		{
			snprintf (what, sizeof aa.msgs[0], "altammo: %s: skipped (this game has no such ammo)", kNames[c]);
			Check (true, what);
			aa.cases++;
			return;
		}
		SetCvar (kCvars[0], c >= 7 ? 0.0f : 1.0f);
		SetCvar (kCvars[2], 1.0f);
		SetCvar (kCvars[3], 1.0f);
		G->skill = qbi::max_ (1.0f, aa.skill); // (Easy: no chance)
		aa.loaded = -1.0f;
		aa.alt = aa.plain = aa.lastAlt = aa.lastPlain = 0;
		aa.shots0 = 0.0f;
		if (c == 8)
		{
			G->vr_agt_grunt = g_ = qc::VR_AGT_Spawn (-1.0f, 200.0f); // (its fists: it goes for the gun)
			bi::makevectors (glm::vec3 (0.0f, E (g_)->angles.y, 0.0f));
			const Ent w = qc::VR_AGPT_Weapon (aa.wid,
			                                  E (g_)->origin + G->v_forward * 40.0f + G->v_right * 24.0f -
			                                      glm::vec3 (0.0f, 0.0f, 18.0f),
			                                  G->TRUE_);
			w.set (&qfields::weaponflags, (float)((int)E (w)->weaponflags | kSecondary)); // (as you would drop it)
			w.set (&qfields::owner, p);
		}
		else
		{
			G->vr_agt_grunt = g_ = qc::VR_AGT_Spawn (aa.wid, 400.0f);
			const Ent prop = E (g_)->vr_ag_prop;
			aa.loaded = prop ? (float)((int)E (prop)->weaponflags & kSecondary) : -1.0f;
			aa.shots0 = prop ? E (prop)->vr_ag_total_shots : 0.0f;
		}
		if (c == 8)
			E (p)->flags = (float)((int)E (p)->flags | 64); // (FL_NOTARGET: out of a fight it walks to the gun, then told of you)
		else
			qc::VR_AGT_Hunt (g_); // (told of you: it fights)
		G->skill = aa.skill;
		aa.t0 = G->time;
		G->vr_agt_step = 1.0f;
		return;
	}
	char* const what = aa.msgs[aa.msg++ % kMsgs];
	const float waited = G->time - aa.t0;
	if (c == 7)
	{
		snprintf (what, sizeof aa.msgs[0], "altammo: %s: a grenade launcher grunt loaded %g (0: plain)", kNames[c], aa.loaded);
		Check (aa.loaded == 0.0f, what);
		qc::VR_AGT_Remove (g_);
		G->vr_agt_grunt = G->world;
		aa.cases++;
		G->vr_agt_step = 0.0f;
		return;
	}
	const Ent prop = E (g_)->vr_ag_prop;
	if (G->vr_agt_step == 1.0f)
	{
		// its shots: the alternative's projectiles and the plain ones, each counted once
		if (c == 8 && aa.loaded < 0.0f && prop && E (prop)->weapon == aa.wid)
		{
			aa.loaded = (float)((int)E (prop)->weaponflags & kSecondary);
			aa.shots0 = E (prop)->vr_ag_total_shots;
			E (p)->flags = (float)((int)E (p)->flags & ~64);
			qc::VR_AGT_Hunt (g_);
		}
		const int na = Newest (G->world, g_, AltClass (aa.wid)), np = Newest (G->world, g_, PlainClass (aa.wid));
		if (na > aa.lastAlt)
		{
			aa.alt++;
			aa.lastAlt = na;
		}
		if (np > aa.lastPlain)
		{
			aa.plain++;
			aa.lastPlain = np;
		}
		const float shots = prop ? E (prop)->vr_ag_total_shots - aa.shots0 : 0.0f;
		const bool fired = aa.alt >= 1 && shots >= 1.0f;
		if (!fired && waited < kGiveUp && E (g_)->health > 0.0f)
			return;
		if (c == 8 || !fired)
		{
			snprintf (what,
			          sizeof aa.msgs[0],
			          "altammo: %s: weapon %g, loaded %g, %s shots %g: its %s seen %d, plain %d%s",
			          kNames[c],
			          aa.wid,
			          aa.loaded,
			          c == 8 ? "picked up," : "",
			          shots,
			          AltClass (aa.wid),
			          aa.alt,
			          aa.plain,
			          fired ? "" : " (timed out)");
			Check (fired && aa.loaded == 1.0f && aa.plain == 0, what);
			qc::VR_AGT_Remove (g_);
			G->vr_agt_grunt = G->world;
			aa.cases++;
			G->vr_agt_step = 0.0f;
			return;
		}
		// killed: its gun dropped at once (deathgun off for these tests)
		E (g_)->armorvalue = 0.0f;
		E (g_)->armortype = 0.0f;
		for (int hit = 0; hit < 40 && E (g_)->health > 0.0f; hit++)
			qc::T_Damage (g_, p, p, 25.0f);
		aa.t0 = G->time;
		G->vr_agt_step = 2.0f;
		return;
	}
	if (waited < 0.2f)
		return; // (its thrown weapon made)
	const Ent w = NearestThrown (G->world, aa.wid, E (g_)->origin);
	const float wflags = w ? E (w)->weaponflags : -1.0f;
	const float clip = w && E (w)->weaponinst ? E (E (w)->weaponinst)->wi_clip : -1.0f;
	const float aid = w ? qc::WeaponIdToAmmoId (aa.wid, wflags) : -1.0f;
	snprintf (what,
	          sizeof aa.msgs[0],
	          "altammo: %s: loaded %g; its %s seen %d, plain %d; dropped %s, flags %g, clip %g, its ammo %g (the alternative %g)",
	          kNames[c],
	          aa.loaded,
	          AltClass (aa.wid),
	          aa.alt,
	          aa.plain,
	          w ? "one" : "none",
	          wflags,
	          clip,
	          aid,
	          qc::WeaponIdToAmmoId (aa.wid, (float)kSecondary));
	Check (aa.loaded == 1.0f && aa.alt >= 1 && aa.plain == 0 && w && ((int)wflags & kSecondary) != 0 && clip > 0.0f &&
	           aid == qc::WeaponIdToAmmoId (aa.wid, (float)kSecondary),
	       what);
	qc::VR_AGT_Remove (g_);
	G->vr_agt_grunt = G->world;
	aa.cases++;
	G->vr_agt_step = 0.0f;
}

} // namespace qc

#endif
