// vr_ammosync_test.cpp -- ammosync's test (vr_agrunt_test 278), hand-written C++: one count of a gun's rounds, its
// record's (wi_clip), wherever the gun goes. A test file: built only with the tests (QVR_TESTS). Ends on
// `agtest: test 278 over`.
//   0 the flat toolgun (F7) out and away again, reloading off: the shotgun back with its 5 rounds, its own record (its
//     record was freed the frame F7 was pressed: 0 rounds, no reload, no shot)
//   1 ... reloading immersive (vr_reload_mode 3)
//   2 the toolgun out, then a weapon key (impulse 2): the toolgun put away first, the shotgun's 5 rounds kept
//   3 the toolgun out, then gone from the hand (emptied): the shotgun back in it with its 5 rounds (VR_FlatToolgun_Guard)
//   4 a nail pistol with 5 rounds, an unarmed grunt with nails takes it: fires exactly 5, then reloads; killed, its gun
//     dropped with what was left in it, the same record
//   5 an empty nail pistol, a grunt with nails: reloads it first (no shot before the reload)
//   6 an empty nail pistol, a grunt with none: taken, thrown away at once, no shot, never taken again
#include "game_rt.h"
#include "game_bi.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/weapons.h"
#include "decls/combat.h"
#include "decls/vr.h"
#include "decls/vr_util.h"
#include "gview/vr_ammosync_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"

#ifdef QVR_TESTS

	#include <stdio.h>
	#include <string.h>

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr int kCases = 7;
constexpr int kMsgs = 12;
constexpr int kClassname = 28; // (fld::classname)
constexpr float kGiveUp = 14.0f; // s: a grunt case never done fails, "timed out"
constexpr float kPistol = 29.0f; // WID_NAILPISTOL
constexpr float kShotgun = 4.0f; // WID_SHOTGUN
constexpr float kToolgun = 19.0f; // WID_TOOLGUN
const char* const kNames[kCases] = {"toolgun out and away, reloading off",
                                    "toolgun out and away, reloading immersive",
                                    "toolgun out, then a weapon key",
                                    "toolgun out, then gone from the hand",
                                    "a pistol with 5 rounds taken by a grunt with nails",
                                    "an empty pistol taken by a grunt with nails",
                                    "an empty pistol taken by a grunt with none"};

struct AmmoSync
{
	int cases; // the case running
	int frames; // frames into its step
	float t0; // its start
	float uid; // the gun's record's id
	float clipSize; // the grunt's clip of it
	float rounds; // the rounds it was given
	float reloadMode; // vr_reload_mode as it was
	float rearm; // vr_agrunt_rearm as it was
	float shots0, shots, shotsAtReload; // the prop's shots: at the take, now, at its first reload (-1 not yet)
	float reloads0; // the grunt's reloads at the take
	float clipDead; // its clip as it died
	int took; // the take seen
	int pickups0; // its pickups when it took it
	int spurned0, reloadFirst0; // agAmmoSyncStats at the start
	float gone; // s after the take its gun was gone from its hand (-1 not)
	char msgs[kMsgs][360];
	int msg;
};
AmmoSync as;

void SetCvar (const char* name, float v)
{
	char* val = as.msgs[as.msg++ % kMsgs]; // (PR_SetEngineString keeps the pointer: a ring of buffers)
	snprintf (val, sizeof as.msgs[0], "%g", v);
	bi::cvar_set (Str (PR_SetEngineString (name)), Str (PR_SetEngineString (val)));
}

void Check (bool ok, const char* what)
{
	qc::VR_AGT_Check (Str (PR_SetEngineString (what)), ok ? 1.0f : 0.0f);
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

// the thrown weapon whose record is `uid` (world: none)
Ent ThrownOf (Ent world, float uid)
{
	const Str cls (PR_SetEngineString ("thrown_weapon"));
	for (Ent e = bi::find (world, kClassname, cls); e; e = bi::find (e, kClassname, cls))
		if (E (e)->weaponinst && E (E (e)->weaponinst)->wi_uid == uid)
			return e;
	return world;
}

// a record alive and a record (not freed, not another entity in its slot)
bool RecordOk (Ent r)
{
	return r && !r.ed ()->free && strcmp (E (r)->classname.c_str (), "weapon_inst") == 0;
}

// the player's record `uid`: his main hand's (*where: its weapon), a holster's (100 + i), the toolgun's keeping (200);
// world: none of them
Ent FindRecord (Ent p, float uid, float* where = nullptr)
{
	const Ent slots[8] = {E (p)->weaponinst,
	                      E (p)->holsterweaponinst0,
	                      E (p)->holsterweaponinst1,
	                      E (p)->holsterweaponinst2,
	                      E (p)->holsterweaponinst3,
	                      E (p)->holsterweaponinst4,
	                      E (p)->holsterweaponinst5,
	                      E (p)->vr_flattg_inst};
	for (int i = 0; i < 8; i++)
		if (slots[i] && E (slots[i])->wi_uid == uid)
		{
			if (where)
				*where = i == 0 ? E (p)->weapon : i == 7 ? 200.0f : 99.0f + i;
			return slots[i];
		}
	if (where)
		*where = E (p)->weapon;
	return Ent (0);
}
} // namespace

namespace qc
{

void VR_AGAS_Frame ()
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const Ent p = G->vr_agt_player;
	Ent g_ = G->vr_agt_grunt;
	const int c = as.cases < kCases ? as.cases : kCases;
	char* const what = as.msgs[as.msg++ % kMsgs];

	E (p)->flags = (float)((int)E (p)->flags | 128); // (FL_GODMODE)
	if (G->vr_agt_step == 0.0f)
	{
		if (c == 0)
		{
			as.reloadMode = bi::cvar (Str (PR_SetEngineString ("vr_reload_mode")));
			as.rearm = bi::cvar (Str (PR_SetEngineString ("vr_agrunt_rearm")));
			as.spurned0 = agAmmoSyncStats.spurned;
			as.reloadFirst0 = agAmmoSyncStats.reloadFirst;
		}
		if (c >= kCases)
		{
			SetCvar ("vr_reload_mode", as.reloadMode);
			SetCvar ("vr_agrunt_rearm", as.rearm);
			RemoveThrown (G->world);
			SetCvar ("vr_agrunt_test", 0.0f);
			E (p)->flags = (float)((int)E (p)->flags & ~(64 | 128)); // (FL_NOTARGET | FL_GODMODE)
			as.cases = 0;
			return;
		}
		RemoveThrown (G->world);
		as.frames = 0;
		as.t0 = G->time;
		if (c <= 3)
		{
			SetCvar ("vr_reload_mode", c == 1 ? 3.0f : 0.0f);
			if (E (p)->vr_flattg_on != 0.0f)
				qc::VR_FlatToolgun_PutAway (p);
			qc::VRGiveEntWeapon (p, G->TRUE_, kShotgun, 0.0f, 5.0f);
			as.uid = E (E (p)->weaponinst)->wi_uid;
			qc::W_SetCurrentAmmo (p);
			qc::VR_FlatToolgun_Toggle (p); // (F7: the toolgun out)
			G->vr_agt_step = 1.0f;
			return;
		}
		// a grunt takes a nail pistol lying beside it
		SetCvar ("vr_agrunt_rearm", 1.0f);
		G->vr_agt_grunt = g_ = qc::VR_AGT_Spawn (-1.0f, 200.0f); // (its fists: it goes for the gun)
		qc::VR_AG_PocketClear (g_);
		if (c != 6)
			g_.set (&qfields::ammo_nails, 40.0f); // (rounds for it)
		g_.set (&qfields::vr_ag_spurn, 0.0f);
		bi::makevectors (glm::vec3 (0.0f, E (g_)->angles.y, 0.0f));
		const Ent w = qc::VR_AGPT_Weapon (kPistol,
		                                  E (g_)->origin + G->v_forward * 40.0f + G->v_right * 24.0f -
		                                      glm::vec3 (0.0f, 0.0f, 18.0f),
		                                  G->TRUE_);
		w.set (&qfields::owner, p); // (as you would drop it)
		as.clipSize = qc::VR_AG_ClipOf (g_, kPistol, E (w)->weaponinst);
		as.rounds = c == 4 ? (as.clipSize < 5.0f ? as.clipSize : 5.0f) : 0.0f;
		E (w)->weaponinst.set (&qfields::wi_clip, as.rounds);
		w.set (&qfields::vr_depleted, 0.0f);
		as.uid = E (E (w)->weaponinst)->wi_uid;
		as.took = 0;
		as.pickups0 = (int)E (g_)->vr_ag_pickups; // (before its take: the take is one, a second one taking it again)
		as.shots0 = as.shots = 0.0f;
		as.shotsAtReload = -1.0f;
		as.gone = -1.0f;
		as.clipDead = -1.0f;
		E (p)->flags = (float)((int)E (p)->flags | 64); // (FL_NOTARGET: out of a fight it walks to the gun, then told of you)
		G->vr_agt_step = 1.0f;
		return;
	}
	as.frames++;
	const float waited = G->time - as.t0;
	if (c <= 3)
	{
		// the toolgun cases: frames for the server's sweep of records nothing holds (each frame's end) to run
		if (G->vr_agt_step == 1.0f)
		{
			if (as.frames < 4)
				return;
			// kept: in the toolgun's keeping, or (the mock headset's open hand let the toolgun fall meanwhile: the batch's
			// runs) already given back by VR_FlatToolgun_Guard
			const bool early = E (p)->weapon != kToolgun;
			const Ent kept = early ? FindRecord (p, as.uid) : E (p)->vr_flattg_inst;
			const bool keptOk = RecordOk (kept) && E (kept)->wi_uid == as.uid;
			as.clipSize = early ? 1.0f : 0.0f; // (noted in the verdict)
			if (!early && c == 2)
			{
				p.set (&qfields::impulse, 2.0f); // (the weapon key: the shotgun)
				const Ent oldself = G->self;
				G->self = p;
				qc::ImpulseCommands ();
				G->self = oldself;
			}
			else if (!early && c == 3)
			{
				qc::VRSetHandEmpty (p, G->TRUE_); // (the toolgun gone from the hand: dropped, thrown)
			}
			else if (!early)
			{
				qc::VR_FlatToolgun_Toggle (p); // (F7 again)
			}
			as.shots0 = keptOk ? 1.0f : 0.0f;
			G->vr_agt_step = 2.0f;
			as.frames = 0;
			return;
		}
		if (as.frames < 3)
			return; // (the guard's frame, the sweep's)
		// back in the hand (or, in a headset, its grip open as the toolgun left it: a holster)
		float where = 0.0f;
		const Ent r = FindRecord (p, as.uid, &where);
		const bool inHand = where == kShotgun;
		const bool ok = as.shots0 == 1.0f && (inHand || ((c == 3 || as.clipSize == 1.0f) && where >= 100.0f)) &&
		                RecordOk (r) && E (r)->wi_clip == 5.0f && E (p)->vr_flattg_on == 0.0f;
		snprintf (what,
		          sizeof as.msgs[0],
		          "ammosync: %s: kept while out %s%s; back: weapon %g (100+: in holster), record #%g (%s, #%g given), clip %g "
		          "(5 given), toolgun on %g",
		          kNames[c],
		          as.shots0 == 1.0f ? "yes" : "NO",
		          as.clipSize == 1.0f ? " (the toolgun fell from the open hand first: given back)" : "",
		          where,
		          r ? E (r)->wi_uid : 0.0f,
		          RecordOk (r) ? "alive" : "FREED",
		          as.uid,
		          r ? E (r)->wi_clip : -1.0f,
		          E (p)->vr_flattg_on);
		Check (ok, what);
		as.cases++;
		G->vr_agt_step = 0.0f;
		return;
	}
	const Ent prop = E (g_)->vr_ag_prop;
	const bool holds = prop && E (prop)->weaponinst && E (E (prop)->weaponinst)->wi_uid == as.uid;
	if (G->vr_agt_step == 1.0f)
	{
		if (!as.took && holds)
		{
			as.took = 1;
			as.t0 = G->time;
			as.shots0 = E (prop)->vr_ag_total_shots;
			as.reloads0 = E (g_)->vr_ag_reloads;
			if (c != 6)
			{
				E (p)->flags = (float)((int)E (p)->flags & ~64);
				qc::VR_AGT_Hunt (g_); // (told of you: it fights)
			}
			return;
		}
		if (!as.took)
		{
			if (waited < kGiveUp)
				return;
			snprintf (what, sizeof as.msgs[0], "ammosync: %s: never taken (timed out)", kNames[c]);
			Check (false, what);
			qc::VR_AGT_Remove (g_);
			G->vr_agt_grunt = G->world;
			as.cases++;
			G->vr_agt_step = 0.0f;
			return;
		}
		const float took = G->time - as.t0;
		if (holds)
			as.shots = E (prop)->vr_ag_total_shots - as.shots0;
		if (as.shotsAtReload < 0.0f && E (g_)->vr_ag_reloads > as.reloads0)
			as.shotsAtReload = as.shots;
		if (c == 6)
		{
			if (!holds && as.gone < 0.0f)
				as.gone = took;
			if (took < 4.0f)
				return; // (time to take it again, were it to)
			const Ent w = ThrownOf (G->world, as.uid);
			const int again = (int)E (g_)->vr_ag_pickups - as.pickups0 - 1;
			snprintf (what,
			          sizeof as.msgs[0],
			          "ammosync: %s: thrown away %.2f s after the take, shots %g, taken again %d, lying %s (clip %g), "
			          "spurned %d",
			          kNames[c],
			          as.gone,
			          as.shots,
			          again,
			          w ? "yes" : "NO",
			          w ? E (E (w)->weaponinst)->wi_clip : -1.0f,
			          agAmmoSyncStats.spurned - as.spurned0);
			Check (as.gone >= 0.0f && as.gone < 1.5f && as.shots == 0.0f && again == 0 && w &&
			           E (E (w)->weaponinst)->wi_clip == 0.0f,
			       what);
			qc::VR_AGT_Remove (g_);
			G->vr_agt_grunt = G->world;
			as.cases++;
			G->vr_agt_step = 0.0f;
			return;
		}
		// 4, 5: until its first reload and a shot after it
		const bool done = as.shotsAtReload >= 0.0f && as.shots > as.shotsAtReload;
		if (!done && took < kGiveUp && E (g_)->health > 0.0f)
			return;
		if (c == 5 || !done)
		{
			snprintf (what,
			          sizeof as.msgs[0],
			          "ammosync: %s: clip size %g, given %g; shots before its first reload %g, shots %g, reloads %g%s",
			          kNames[c],
			          as.clipSize,
			          as.rounds,
			          as.shotsAtReload,
			          as.shots,
			          E (g_)->vr_ag_reloads - as.reloads0,
			          done ? "" : " (timed out)");
			Check (done && as.shotsAtReload == as.rounds, what);
			qc::VR_AGT_Remove (g_);
			G->vr_agt_grunt = G->world;
			as.cases++;
			G->vr_agt_step = 0.0f;
			return;
		}
		// 4: killed: its gun dropped with what is in it
		as.clipDead = E (E (prop)->weaponinst)->wi_clip;
		E (g_)->armorvalue = 0.0f;
		E (g_)->armortype = 0.0f;
		for (int hit = 0; hit < 40 && E (g_)->health > 0.0f; hit++)
			qc::T_Damage (g_, p, p, 25.0f);
		as.t0 = G->time;
		G->vr_agt_step = 2.0f;
		return;
	}
	if (waited < 0.3f)
		return; // (its thrown weapon made)
	const Ent w = ThrownOf (G->world, as.uid);
	const float clip = w ? E (E (w)->weaponinst)->wi_clip : -1.0f;
	snprintf (what,
	          sizeof as.msgs[0],
	          "ammosync: %s: clip size %g, given %g; shots before its first reload %g (all it was given), shots %g; killed "
	          "with %g in it: dropped %s with %g",
	          kNames[c],
	          as.clipSize,
	          as.rounds,
	          as.shotsAtReload,
	          as.shots,
	          as.clipDead,
	          w ? "its gun (its record)" : "NOTHING of its record",
	          clip);
	Check (as.shotsAtReload == as.rounds && w && clip == as.clipDead && clip >= 0.0f, what);
	qc::VR_AGT_Remove (g_);
	G->vr_agt_grunt = G->world;
	as.cases++;
	G->vr_agt_step = 0.0f;
}

} // namespace qc

#endif
