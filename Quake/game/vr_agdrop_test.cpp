// vr_agdrop_test.cpp -- agdrop's test (vr_agrunt_test 279), hand-written C++: an armed humanoid that lets go of a gun
// because it is empty, with nothing to load it with, knows it empty: it never takes it up again while it still is (and
// the monsters in sight of the drop know too); a gun the player put down empty is taken once, then thrown away (none of
// them knew). A test file: built only with the tests (QVR_TESTS). Ends on `agtest: test 279 over`.
//   0 a nail pistol with 3 rounds, an unarmed grunt with no nails takes it and fights you: its 3 rounds fired, it throws
//     the pistol away; 20 s on it has not taken it again; a shotgun grunt standing by (in sight) knows it empty too
//   1 ... the same pistol given 3 rounds again (a magazine put in): the grunt takes it again
//   2 an empty nail pistol put down by the player, a fresh grunt with no nails: taken once, thrown away, not again (10 s)
// His note (2026-12-04): a grunt that dropped a pistol it had fired dry took it up once more before dropping it again.

#include "game_rt.h"
#include "game_bi.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "gview/vr_agdrop_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"

#ifdef QVR_TESTS

	#include <stdio.h>

namespace agd // (named: the unity build puts vr_ammosync_test.cpp's helpers beside these)
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr int kCases = 3;
constexpr int kMsgs = 8;
constexpr int kClassname = 28; // (fld::classname)
constexpr float kGiveUp = 14.0f; // s: a take or a drop never seen fails, "timed out"
constexpr float kNever = 20.0f; // s: case 0's watch for a second take
constexpr float kOnce = 10.0f; // s: case 2's
constexpr float kPistol = 29.0f; // WID_NAILPISTOL
constexpr float kShotgun = 4.0f; // WID_SHOTGUN
constexpr float kRounds = 3.0f;
const char* const kNames[kCases] = {"a pistol it fired dry and threw away",
                                    "that pistol given rounds again",
                                    "an empty pistol the player put down"};

// steps: 0 set up, 1 to its take, 2 to its drop, 3 the watch after the drop
struct AgDrop
{
	int cases; // the case running
	glm::vec3 home;
	float t0; // the step's start
	float uid; // the pistol's record's id
	float rearm; // vr_agrunt_rearm as it was
	int pickupsDrop; // the grunt's pickups at the step's start (its take), at the drop (a take again)
	int spurned0; // qc::agAmmoSyncStats.spurned at the drop (a take of it empty, thrown away again)
	int witness; // case 0's shotgun grunt standing by
	float witnessKnew; // its knowledge of the pistol at the drop (1 knew it empty)
	char msgs[kMsgs][320];
	int msg;
};
AgDrop ad;

void SetCvar (const char* name, float v)
{
	char* val = ad.msgs[ad.msg++ % kMsgs]; // (PR_SetEngineString keeps the pointer: a ring of buffers)
	snprintf (val, sizeof ad.msgs[0], "%g", v);
	bi::cvar_set (Str (PR_SetEngineString (name)), Str (PR_SetEngineString (val)));
}

void Check (bool ok, const char* what)
{
	qc::VR_AGT_Check (Str (PR_SetEngineString (what)), ok ? 1.0f : 0.0f);
}

void RemoveThrown (Ent world)
{
	const Str kind (PR_SetEngineString ("thrown_weapon"));
	for (Ent e = bi::find (world, kClassname, kind); e; e = bi::find (world, kClassname, kind))
	{
		e.set (&qfields::weaponinst, world);
		bi::remove (e);
	}
}

// the thrown weapon whose record is `uid` (world: none)
Ent ThrownOf (Ent world, float uid)
{
	const Str kind (PR_SetEngineString ("thrown_weapon"));
	for (Ent e = bi::find (world, kClassname, kind); e; e = bi::find (e, kClassname, kind))
		if (E (e)->weaponinst && E (E (e)->weaponinst)->wi_uid == uid)
			return e;
	return world;
}

bool Holds (Ent g, float uid)
{
	const Ent p = E (g)->vr_ag_prop;
	const Ent q = E (g)->vr_ag_prop2;
	return (p && E (p)->weaponinst && E (E (p)->weaponinst)->wi_uid == uid) ||
	       (q && E (q)->weaponinst && E (E (q)->weaponinst)->wi_uid == uid);
}

void Frame ()
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const Ent p = G->vr_agt_player;
	Ent g_ = G->vr_agt_grunt;
	const int c = ad.cases;
	char* const what = ad.msgs[ad.msg++ % kMsgs];
	E (p)->flags = (float)((int)E (p)->flags | 128); // (FL_GODMODE)

	const auto next = [&] (bool removeGrunt)
	{
		if (removeGrunt && g_)
		{
			qc::VR_AGT_Remove (g_);
			G->vr_agt_grunt = G->world;
		}
		ad.cases++;
		G->vr_agt_step = 0.0f;
	};
	const auto removeWitness = [&] ()
	{
		if (ad.witness)
		{
			qc::VR_AGT_Remove (Ent (ad.witness));
			ad.witness = 0;
		}
	};

	if (G->vr_agt_step == 0.0f)
	{
		if (c == 0)
		{
			ad.home = E (p)->origin;
			ad.rearm = bi::cvar (Str (PR_SetEngineString ("vr_agrunt_rearm")));
		}
		if (c == 2)
		{
			// Punches in the first encounter can carry the player to the water.
			// Start the independent empty-pistol case on the same dry floor.
			bi::setorigin (p, ad.home);
			p.set (&qfields::velocity, glm::vec3 (0.0f));
		}
		if (c >= kCases)
		{
			removeWitness ();
			RemoveThrown (G->world);
			SetCvar ("vr_agrunt_rearm", ad.rearm);
			E (p)->flags = (float)((int)E (p)->flags & ~(64 | 128)); // (FL_NOTARGET | FL_GODMODE)
			ad.cases = 0;
			SetCvar ("vr_agrunt_test", 0.0f);
			return;
		}
		if (c == 1)
		{
			// case 0's grunt and pistol: the pistol given rounds again where it lies
			const Ent w = ThrownOf (G->world, ad.uid);
			if (!g_ || !w)
			{
				Check (false, "agdrop: that pistol given rounds again: NO grunt or pistol left from case 0");
				next (true);
				return;
			}
			// It can chase the player beyond its search radius during the
			// twenty-second watch. Bring it back beside the same dropped gun.
			bi::setorigin (g_, E (w)->origin + glm::vec3 (0.0f, 42.0f, 24.0f));
			g_.set (&qfields::velocity, glm::vec3 (0.0f));
			E (w)->weaponinst.set (&qfields::wi_clip, kRounds);
			ad.t0 = G->time;
			ad.pickupsDrop = (int)E (g_)->vr_ag_pickups; // (its take: one more)
			G->vr_agt_step = 1.0f;
			return;
		}
		SetCvar ("vr_agrunt_rearm", 1.0f);
		RemoveThrown (G->world);
		G->vr_agt_grunt = g_ = qc::VR_AGT_Spawn (-1.0f, 200.0f); // (its fists: it goes for the gun)
		qc::VR_AG_PocketClear (g_);
		g_.set (&qfields::ammo_nails, 0.0f); // (nothing to load it with)
		g_.set (&qfields::vr_ag_spurn, 0.0f);
		g_.set (&qfields::vr_ag_spurn2, 0.0f);
		bi::makevectors (glm::vec3 (0.0f, E (g_)->angles.y, 0.0f));
		const glm::vec3 spot = E (g_)->origin + G->v_forward * 40.0f + G->v_right * 24.0f - glm::vec3 (0.0f, 0.0f, 18.0f);
		const Ent w = qc::VR_AGPT_Weapon (kPistol, spot, 1.0f);
		if (!w || !E (w)->weaponinst)
		{
			snprintf (what, sizeof ad.msgs[0], "agdrop: %s: NO pistol made", kNames[c]);
			Check (false, what);
			next (true);
			return;
		}
		w.set (&qfields::owner, p); // (as you would drop it)
		w.set (&qfields::vr_depleted, 0.0f);
		E (w)->weaponinst.set (&qfields::wi_clip, c == 0 ? kRounds : 0.0f);
		ad.uid = E (E (w)->weaponinst)->wi_uid;
		if (c == 0)
		{
			// a shotgun grunt standing by, off to the side: in sight of the drop
			const Ent s = qc::VR_AGT_Spawn (kShotgun, 260.0f);
			bi::makevectors (glm::vec3 (0.0f, E (p)->angles.y, 0.0f));
			bi::setorigin (s, E (s)->origin + G->v_right * 96.0f);
			s.set (&qfields::vr_ag_spurn, 0.0f);
			s.set (&qfields::vr_ag_spurn2, 0.0f);
			ad.witness = s.ofs ();
		}
		E (p)->flags = (float)((int)E (p)->flags | 64); // (FL_NOTARGET: out of a fight it walks to the gun)
		ad.t0 = G->time;
		ad.pickupsDrop = (int)E (g_)->vr_ag_pickups; // (its take: one more; holding it in its reach is not yet a take)
		G->vr_agt_step = 1.0f;
		return;
	}
	const float waited = G->time - ad.t0;
	const bool holds = g_ && Holds (g_, ad.uid);
	if (G->vr_agt_step == 1.0f)
	{
		if (!holds || (int)E (g_)->vr_ag_pickups <= ad.pickupsDrop)
		{
			if (waited < kGiveUp)
				return;
			snprintf (what, sizeof ad.msgs[0], "agdrop: %s: never taken (timed out)", kNames[c]);
			Check (false, what);
			next (true);
			return;
		}
		if (c == 1)
		{
			snprintf (what, sizeof ad.msgs[0], "agdrop: %s: taken again %.2f s after its rounds", kNames[c], waited);
			Check (true, what);
			next (true);
			return;
		}
		if (c == 0)
		{
			E (p)->flags = (float)((int)E (p)->flags & ~64);
			qc::VR_AGT_Hunt (g_); // (told of you: it fights, its 3 rounds fired)
		}
		ad.t0 = G->time;
		G->vr_agt_step = 2.0f;
		return;
	}
	if (G->vr_agt_step == 2.0f)
	{
		if (holds)
		{
			if (waited < kGiveUp)
				return;
			snprintf (what, sizeof ad.msgs[0], "agdrop: %s: never let go of (timed out)", kNames[c]);
			Check (false, what);
			next (true);
			return;
		}
		ad.pickupsDrop = (int)E (g_)->vr_ag_pickups;
		ad.spurned0 = qc::agAmmoSyncStats ().spurned;
		const Ent wt = ThrownOf (G->world, ad.uid);
		ad.witnessKnew = ad.witness && wt ? qc::VR_AG_Spurned (Ent (ad.witness), wt) : -1.0f;
		ad.t0 = G->time;
		G->vr_agt_step = 3.0f;
		return;
	}
	// 3: the watch
	const int again = (int)E (g_)->vr_ag_pickups - ad.pickupsDrop;
	const float watch = c == 0 ? kNever : kOnce;
	if (waited < watch && again == 0 && !holds)
		return;
	const Ent w = ThrownOf (G->world, ad.uid);
	const float clip = w ? E (E (w)->weaponinst)->wi_clip : -1.0f;
	snprintf (what,
	          sizeof ad.msgs[0],
	          "agdrop: %s: let go of; %.1f s on taken again %d (thrown away again %d), lying %s (clip %g)%s",
	          kNames[c],
	          waited,
	          again,
	          qc::agAmmoSyncStats ().spurned - ad.spurned0,
	          w ? "yes" : "NO",
	          clip,
	          c == 0 ? (ad.witnessKnew == 1.0f ? "; the grunt standing by knew it empty"
	                                           : "; the grunt standing by did NOT know it empty")
	                 : "");
	Check (again == 0 && !holds && w && clip == 0.0f && (c != 0 || ad.witnessKnew == 1.0f), what);
	if (c == 0)
	{
		removeWitness ();
		ad.cases++;
		G->vr_agt_step = 0.0f; // (case 1: the same grunt, the same pistol)
		return;
	}
	next (true);
}

} // namespace agd

namespace qc
{
void VR_AGDrop_Frame ()
{
	agd::Frame ();
}
} // namespace qc

#endif
