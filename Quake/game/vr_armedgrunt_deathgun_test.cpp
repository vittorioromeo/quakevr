// vr_armedgrunt_deathgun_test.cpp -- deathgun's test (vr_agrunt_test 271), hand-written C++: a dying armed grunt holds its
// gun through an ordinary death, then lets go; sudden deaths drop it at once (vr_armedgrunt_deathgun.cpp).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS). Ends on `agtest: test 271 over`.
//   0 an ordinary death (shot, no last shots, hold 0.8-1.2 s): held on its dead hand, let go in time, a thrown weapon
//   1 last shots (chance 1, at most 3): held, fired at least one (its clip spent), let go after them
//   2 an explosion (T_RadiusDamage): dropped at once
//   3 beheaded (.vr_headless): dropped at once
//   4 gibbed (T_Damage far past its gib health): its gun let go at once or within a few frames
//   5 grabbed from its dead hand (VR_AG_DeathGunGrab): taken at once
//   6 vr_agrunt_deathgun 0: dropped at once (before)
//   7 its gun arm cut off while it holds it dead (VR_Limb_Cut at the hand's forearm): let go at once
//   8 deathrof: kRateDeaths deaths with each gun of kRateWids (chance 1, up to 6 last shots): no gap between two shots
//     of its gun shorter than the gun's refire (deathgunStats.tooFast 0), never more last shots than its clip held;
//     a line per gun with its refire, shots, gaps, the shortest gap over the refire and the gaps the old random gap
//     alone would have made too short (deathgunStats.slowed: "before")
#include "game_rt.h"
#include "game_bi.h"
#include "decls/vr_armedgrunt.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "gview/vr_armedgrunt_deathgun_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "../vr/cvars/vr_cvars_agrunt.hpp"

#ifdef QVR_TESTS

	#include <stdio.h>
	#include <string.h>

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr int kCases = 9;
constexpr int kOrder[kCases + 1] = {0, 1, 5, 7, 2, 3, 4, 6, 8, kCases}; // (the grab before the blast and the gib: their debris flies)
constexpr int kMsgs = 12;
constexpr int kClassname = 28; // (fld::classname)
constexpr float kGiveUp = 6.0f; // s after its death: a gun never let go fails
constexpr float kRateGiveUp = 12.0f; // ... case 8's (six slow shots)
// case 8's guns: shotgun, super shotgun, nailgun, super nailgun, nail pistol, revolver, burst rifle, enforcer's rifle,
// grenade and rocket launchers, thunderbolt
constexpr int kRateGuns = 11;
constexpr float kRateWids[kRateGuns] = {4.0f, 5.0f, 6.0f, 7.0f, 29.0f, 31.0f, 15.0f, 16.0f, 8.0f, 10.0f, 11.0f};
const char* const kRateNames[kRateGuns] =
    {"shotgun",
     "super shotgun",
     "nailgun",
     "super nailgun",
     "nail pistol",
     "revolver",
     "burst rifle",
     "enforcer's rifle",
     "grenade launcher",
     "rocket launcher",
     "thunderbolt"};
constexpr int kRateDeaths = 4;

struct DeathGun
{
	int cases; // the case running
	float t0; // its spawn, then its death
	float heldLast; // s after death its gun was last seen held (its record, its own, it dead)
	float gone; // s after death its record was first seen gone, -1 not yet
	float heldAt03; // its gun held 0.3 s after death (1) or not (0), -1 not seen yet
	int thrown0; // thrown weapons before its death
	float clip0; // its clip at death
	float clipLast; // ... as last seen held
	float hp; // its health after the killing hits
	int heldFrames; // frames its gun was held dead
	float cutAt; // case 7: s after death its gun arm was cut, -1 not yet
	int drawnFrames; // ... of them drawn on its ragdoll's hand (agdrawnframe: the client's)
	qc::DeathGunStats s0; // deathgunStats at its death
	int rateGun; // case 8: the gun (kRateWids), its death
	int rateDeath;
	qc::DeathGunStats rate0; // ... deathgunStats as the gun's first death began
	float rateClipMost; // ... the most its clip held at a death
	int rateOverClip; // ... deaths with more last shots than its clip held
	float keep[7]; // the cvars as they were
	char msgs[kMsgs][300];
	int msg;
};
DeathGun dg;

const char* const kCvars[7] = {"vr_agrunt_deathgun",
                               "vr_agrunt_deathgun_hold_min",
                               "vr_agrunt_deathgun_hold_max",
                               "vr_agrunt_deathgun_shots_chance",
                               "vr_agrunt_deathgun_shots",
                               "vr_agrunt_deathgun_wild",
                               "vr_agrunt_shotdisarm"};
const char* const kNames[kCases] =
    {"an ordinary death",
     "last shots",
     "an explosion",
     "beheaded",
     "gibbed",
     "grabbed from its dead hand",
     "deathgun off",
     "its gun arm cut off",
     "its gun's refire"};

void SetCvar (const char* name, float v)
{
	char* val = dg.msgs[dg.msg++ % kMsgs]; // (PR_SetEngineString keeps the pointer: a ring of buffers)
	snprintf (val, sizeof dg.msgs[0], "%g", v);
	bi::cvar_set (Str (PR_SetEngineString (name)), Str (PR_SetEngineString (val)));
}

int CountThrown (Ent world)
{
	int n = 0;
	const Str cls (PR_SetEngineString ("thrown_weapon"));
	for (Ent e = bi::find (world, kClassname, cls); e; e = bi::find (e, kClassname, cls))
		n++;
	return n;
}

// The last cases' dropped guns taken away (one tumbling into the next grunt's gun knocks it out: "disarmed (a thrown at
// its weapon)").
void RemoveThrown (Ent world)
{
	const Str cls (PR_SetEngineString ("thrown_weapon"));
	for (Ent e = bi::find (world, kClassname, cls); e; e = bi::find (world, kClassname, cls))
	{
		e.set (&qfields::weaponinst, world);
		bi::remove (e);
	}
}
void RemoveClass (Ent world, const char* name)
{
	const Str cls (PR_SetEngineString (name));
	for (Ent e = bi::find (world, kClassname, cls); e; e = bi::find (world, kClassname, cls))
		bi::remove (e);
}
} // namespace

namespace qc
{

namespace
{
// Case 8: a death with kRateWids[rateGun] over; its gun's line after its last death.
void RateDeathOver (QG_VIEW* G, Ent g_)
{
	const DeathGunStats& s = deathgunStats ();
	dg.rateClipMost = qbi::max_ (dg.rateClipMost, dg.clip0);
	dg.rateOverClip += (float)s.lastShots * (kRateWids[dg.rateGun] == 5.0f ? 2.0f : 1.0f) > dg.clip0 ? 1 : 0;
	qc::VR_AGT_Remove (g_);
	G->vr_agt_grunt = G->world;
	G->vr_agt_step = 0.0f;
	if (++dg.rateDeath < kRateDeaths)
		return;
	const int shots = s.shots - dg.rate0.shots;
	const int gaps = s.gaps - dg.rate0.gaps;
	const int tooFast = s.tooFast - dg.rate0.tooFast;
	const int slowed = s.slowed - dg.rate0.slowed;
	const int capped = s.capped - dg.rate0.capped;
	const int released = s.released - dg.rate0.released;
	// (a gap needs two shots in its clip: the super shotgun's two shells a shot, its clip of two fires once)
	const float perShot = kRateWids[dg.rateGun] == 5.0f ? 2.0f : 1.0f;
	const bool ok = tooFast == 0 && dg.rateOverClip == 0 && shots >= 1 && released == kRateDeaths &&
	                (gaps >= 1 || dg.rateClipMost < 2.0f * perShot);
	char* const what = dg.msgs[dg.msg++ % kMsgs];
	snprintf (what,
	          sizeof dg.msgs[0],
	          "deathrof: %s (refire %.2f s): %d deaths, %d last shots (clip up to %g, %d cut to it, %d over it), %d gaps, "
	          "shortest %.2fx its refire, too fast %d (before deathrof: %d)",
	          kRateNames[dg.rateGun],
	          s.lastRefire,
	          kRateDeaths,
	          shots,
	          dg.rateClipMost,
	          capped,
	          dg.rateOverClip,
	          gaps,
	          s.leastRatio,
	          tooFast,
	          slowed);
	qc::VR_AGT_Check (Str (PR_SetEngineString (what)), ok ? 1.0f : 0.0f);
	dg.rateDeath = 0;
	if (++dg.rateGun >= kRateGuns)
	{
		dg.rateGun = 0;
		dg.cases++;
	}
}
} // namespace

void VR_AGDG_Frame ()
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const Ent p = G->vr_agt_player;
	Ent g_ = G->vr_agt_grunt;
	const int c = kOrder[dg.cases < kCases ? dg.cases : kCases];

	E (p)->flags = (float)((int)E (p)->flags | 128); // (FL_GODMODE)
	if (G->vr_agt_step == 0.0f)
	{
		if (c == 0)
		{
			dg.keep[0] = qvr::vr_agrunt_deathgun.value;
			dg.keep[1] = qvr::vr_agrunt_deathgun_hold_min.value;
			dg.keep[2] = qvr::vr_agrunt_deathgun_hold_max.value;
			dg.keep[3] = qvr::vr_agrunt_deathgun_shots_chance.value;
			dg.keep[4] = qvr::vr_agrunt_deathgun_shots.value;
			dg.keep[5] = qvr::vr_agrunt_deathgun_wild.value;
			dg.keep[6] = qvr::vr_agrunt_shotdisarm.value;
		}
		if (c >= kCases)
		{
			for (int i = 0; i < 7; i++)
				SetCvar (kCvars[i], dg.keep[i]);
			SetCvar ("vr_agrunt_test", 0.0f);
			E (p)->flags = (float)((int)E (p)->flags & ~(64 | 128)); // (FL_NOTARGET | FL_GODMODE)
			dg.cases = 0;
			return;
		}
		SetCvar (kCvars[0], c == 6 ? 0.0f : 1.0f);
		SetCvar (kCvars[1], 0.8f);
		SetCvar (kCvars[2], 1.2f);
		SetCvar (kCvars[3], c == 1 || c == 8 ? 1.0f : 0.0f);
		SetCvar (kCvars[4], c == 8 ? 6.0f : 3.0f);
		SetCvar (kCvars[5], 20.0f);
		SetCvar (kCvars[6], 0.0f); // (its killing shots never knock its gun out of its hand: a case of its own)
		E (p)->flags = (float)((int)E (p)->flags | 64); // (FL_NOTARGET: it stands)
		RemoveThrown (G->world);
		RemoveClass (G->world, "grenade"); // (the last one's dying grenades and rockets: none kills the next first)
		RemoveClass (G->world, "missile");
		float wid = 4.0f; // (WID_SHOTGUN)
		float dist = 120.0f;
		if (c == 8)
		{
			wid = kRateWids[dg.rateGun];
			dist = wid == 8.0f || wid == 10.0f ? 320.0f : 120.0f; // (the launchers: far enough to fire, not held back)
			if (dg.rateDeath == 0)
			{
				deathgunStats ().leastRatio = 0.0f; // (the gun's own shortest)
				dg.rate0 = deathgunStats ();
				dg.rateClipMost = 0.0f;
				dg.rateOverClip = 0;
			}
		}
		G->vr_agt_grunt = g_ = qc::VR_AGT_Spawn (wid, dist);
		dg.t0 = G->time;
		G->vr_agt_step = 1.0f;
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		if (G->time >= dg.t0 + 5.0f) // (never posed armed and alive: a check failed, the next case)
		{
			char* const what = dg.msgs[dg.msg++ % kMsgs];
			snprintf (what,
			          sizeof dg.msgs[0],
			          "deathgun: %s: its grunt never stood armed (takedamage %g, health %g, gun %d)",
			          kNames[c],
			          E (g_)->takedamage,
			          E (g_)->health,
			          E (g_)->vr_ag_prop ? 1 : 0);
			qc::VR_AGT_Check (Str (PR_SetEngineString (what)), 0.0f);
			qc::VR_AGT_Remove (g_);
			G->vr_agt_grunt = G->world;
			G->vr_agt_step = 0.0f;
			dg.rateGun = dg.rateDeath = 0;
			dg.cases++;
			return;
		}
		if (!E (g_)->takedamage || G->time < dg.t0 + 0.3f || !E (g_)->vr_ag_prop)
			return; // (its arms posed and sent first)
		dg.s0 = deathgunStats ();
		dg.thrown0 = CountThrown (G->world);
		dg.clip0 = dg.clipLast = E (E (E (g_)->vr_ag_prop)->weaponinst)->wi_clip;
		dg.heldLast = 0.0f;
		dg.gone = dg.heldAt03 = -1.0f;
		dg.heldFrames = dg.drawnFrames = 0;
		dg.cutAt = -1.0f;
		E (g_)->health = 20.0f;
		if (c == 3)
			E (g_)->vr_headless = 1.0f;
		E (g_)->armorvalue = 0.0f; // (no armour taking its share: one hit kills)
		E (g_)->armortype = 0.0f;
		// (hits until it dies: one wearing armour plates (vr_agarmor) takes a few; small ones, never past its gib health)
		for (int hit = 0; hit < 40 && E (g_)->health > 0.0f; hit++)
		{
			if (c == 2)
			{
				const Ent b = bi::spawn ();
				bi::setorigin (b, E (g_)->origin);
				qc::T_RadiusDamage (b, p, 30.0f, G->world); // (~26 points a blast: dead, not gibbed)
				bi::remove (b);
			}
			else
			{
				qc::T_Damage (g_, p, p, c == 4 ? 300.0f : 25.0f); // (the gib: far past -35, army_die's, its armour plates or not)
			}
		}
		dg.t0 = G->time;
		dg.hp = E (g_)->health;
		G->vr_agt_step = 2.0f;
		return;
	}
	// step 2: its gun held on its dead hand, then let go
	const float waited = G->time - dg.t0;
	const Ent prop = E (g_)->vr_ag_prop;
	const bool held = prop && E (prop)->owner == g_ && E (g_)->health <= 0.0f;
	if (held && dg.gone < 0.0f)
	{
		dg.heldLast = waited;
		dg.clipLast = E (E (prop)->weaponinst)->wi_clip;
		dg.heldFrames++;
		dg.drawnFrames += bi::agdrawnframe (prop) != 0.0f ? 1 : 0;
	}
	else if (dg.gone < 0.0f)
	{
		dg.gone = waited;
		Con_DPrintf (
		    "deathgun test: its gun gone at %.2f s: record %d (owner %d), it %d (health %g), its other %d, "
		    "hold until %.2f\n",
		    waited,
		    prop ? NUM_FOR_EDICT (prop.ed ()) : 0,
		    prop ? NUM_FOR_EDICT (E (prop)->owner.ed ()) : 0,
		    NUM_FOR_EDICT (g_.ed ()),
		    E (g_)->health,
		    E (g_)->vr_ag_prop2 ? NUM_FOR_EDICT (E (g_)->vr_ag_prop2.ed ()) : 0,
		    E (g_)->vr_ag_dg_until - G->time);
	}
	if (dg.heldAt03 < 0.0f && waited >= 0.3f)
		dg.heldAt03 = held && dg.gone < 0.0f ? 1.0f : 0.0f;
	if (c == 7 && held && waited >= 0.3f && dg.cutAt < 0.0f)
	{
		const float hand = E (prop)->vr_ag_rb - 1.0f; // (its gun's part: VR_AG_RagProp)
		const float arm = hand >= 0.0f ? bi::ragdolllimbs (g_, 5.0f, hand) : -1.0f; // (its parent: the forearm)
		dg.cutAt = waited;
		if (arm >= 0.0f)
			qc::VR_Limb_Cut (g_, p, glm::vec3 (0.0f, 0.0f, 60.0f), 0.0f, arm, 0.0f);
	}
	if (c == 5 && held && waited >= 0.3f)
		qc::VR_AG_DeathGunGrab (g_, prop, p, G->TRUE_);
	if (dg.gone < 0.0f && waited < (c == 8 ? kRateGiveUp : kGiveUp))
		return;
	if (waited < dg.gone + 0.1f)
		return; // (its thrown weapon made)
	if (c == 8)
	{
		RateDeathOver (G, g_);
		return;
	}

	const qc::DeathGunStats& s = deathgunStats ();
	const int holds = s.holds - dg.s0.holds;
	const int atOnce = s.atOnce - dg.s0.atOnce;
	const int released = s.released - dg.s0.released;
	const int shots = s.shots - dg.s0.shots;
	const int grabbed = s.grabbed - dg.s0.grabbed;
	const int thrown = CountThrown (G->world) - dg.thrown0;
	bool ok = dg.gone >= 0.0f;
	switch (c)
	{
		case 0:
			ok = ok && holds == 1 && atOnce == 0 && dg.heldAt03 == 1.0f && dg.gone >= 0.3f && dg.gone <= 1.2f + 0.1f &&
			     released == 1 && shots == 0 && thrown >= 1 &&
			     dg.drawnFrames * 4 >= dg.heldFrames; // (drawn: the client's frames, fewer in a busy batch)
			break;
		case 1:
			ok = ok && holds == 1 && shots >= 1 && dg.clipLast < dg.clip0 && released == 1 && thrown >= 1;
			break;
		case 2:
			ok = ok && atOnce == 1 && holds == 0 && dg.gone < 0.05f && strcmp (s.lastWhy, "an explosion") == 0;
			break;
		case 3:
			ok = ok && atOnce == 1 && holds == 0 && dg.gone < 0.05f && strcmp (s.lastWhy, "a headshot") == 0;
			break;
		case 4:
			ok = ok && dg.gone < 0.2f && (atOnce == 1 || (released == 1 && strcmp (s.lastWhy, "gibbed") == 0));
			break;
		case 5:
			ok = ok && holds == 1 && grabbed == 1 && dg.gone >= 0.3f && dg.gone < 0.4f;
			break;
		case 7:
			ok = ok && holds == 1 && dg.cutAt >= 0.0f && dg.gone >= dg.cutAt && dg.gone < dg.cutAt + 0.1f &&
			     released == 1 && strcmp (s.lastWhy, "its gun arm cut off") == 0;
			break;
		default:
			ok = ok && atOnce == 1 && holds == 0 && dg.gone < 0.05f && strcmp (s.lastWhy, "off") == 0;
			break;
	}
	char* const what = dg.msgs[dg.msg++ % kMsgs];
	snprintf (what,
	          sizeof dg.msgs[0],
	          "deathgun: %s: held %.2f s (at 0.3 s %g), gone at %.2f s; holds %d, at once %d, let go %d (%s, held %.2f s), "
	          "grabbed %d, last shots %d (clip %g -> %g, last %.0f deg off), thrown weapons %d, health %g, drawn on its hand %d of %d frames",
	          kNames[c],
	          dg.heldLast,
	          dg.heldAt03,
	          dg.gone,
	          holds,
	          atOnce,
	          released,
	          s.lastWhy,
	          s.lastHeld,
	          grabbed,
	          shots,
	          dg.clip0,
	          dg.clipLast,
	          s.lastOff,
	          thrown,
	          dg.hp,
	          dg.drawnFrames,
	          dg.heldFrames);
	qc::VR_AGT_Check (Str (PR_SetEngineString (what)), ok ? 1.0f : 0.0f);
	qc::VR_AGT_Remove (g_);
	G->vr_agt_grunt = G->world;
	dg.cases++;
	G->vr_agt_step = 0.0f;
}

} // namespace qc

#endif
