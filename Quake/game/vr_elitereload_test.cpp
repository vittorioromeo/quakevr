// vr_elitereload_test.cpp -- vr_systems_test 97 (elitereload: an elite reloads vr_elite_reload times quicker; archive
// notes in docs/vr-port/archive/ROUND26.md, "elitereload"). Prints its verdict line "elitereload: N passed, M failed" (the
// run's -QuitOn) and gives up after giveUp seconds of game time (a FAIL "timed out"). vrtesthall, god (notarget but in part 3).
//   1. Synchronous: an ordinary armed humanoid and an elite holding the same gun (the grunt's shotgun, super shotgun,
//      nailgun, rocket launcher; the enforcer's lightning gun): VR_AG_ReloadTime's ordinary / elite is vr_elite_reload
//      (1.5), the ordinary one's as before (vr_agrunt_reload_time, the super shotgun's x vr_agrunt_reload_ssg).
//   2. A held pair with super shotguns reloading side by side (vr_ag_reload1 at once): the time to the reload's sound
//      frame (vr_ag_reload5's lock4.wav) and to the clip's refill, ordinary / elite, 1.5 (+- a frame each).
//   3. A pair with super shotguns hunting you for a fixed window (shotsWindow s), the elite's other stats set to 1 for
//      it (fire rate, reaction, accuracy, aggression, speed, aim lag, turning: only the reload differs): the elite
//      gets more shots off.
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/base.h" // (FoundTarget)
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "gview/vr_elitereload_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "common.h"
#include "console.h"
#include "cvar.h"

// the functions' numbers (their game_table.cpp lines)
namespace fnum
{
constexpr int vr_ag_reload6 = 20021;
} // namespace fnum

#ifdef QVR_TESTS

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr float giveUp = 30.0f; // s of game time the test may take
constexpr float shotsWindow = 12.0f; // s: part 3's window
constexpr float ratioTol = 0.01f; // part 1: VR_AG_ReloadTime's ratio (exact but for float rounding)
constexpr float frameTol = 0.05f; // part 2: the measured ratio (each time read at a frame's end: 1/72 s)
constexpr float kindGrunt = 0.0f, kindEnforcer = 1.0f; // QC VR_AM_GRUNT, VR_AM_ENFORCER
constexpr float widShotgun = 4.0f, widSsg = 5.0f, widNailgun = 6.0f, widRocket = 10.0f, widLightning = 11.0f;
constexpr float eliteBit = 2.0f; // QC VR_ATTR_ELITE

struct Gun
{
	float kind, wid;
	const char* name;
};
constexpr Gun guns[] = {{kindGrunt, widShotgun, "the grunt's shotgun"},
                        {kindGrunt, widSsg, "the grunt's super shotgun"},
                        {kindGrunt, widNailgun, "the grunt's nailgun"},
                        {kindGrunt, widRocket, "the grunt's rocket launcher"},
                        {kindEnforcer, widLightning, "the enforcer's lightning gun"}};

// the elite's stats other than its reload, set to 1 for part 3 (their values kept to put back)
constexpr const char* otherStats[] = {"vr_elite_firerate",
                                      "vr_elite_reaction",
                                      "vr_elite_accuracy",
                                      "vr_elite_aggression",
                                      "vr_elite_speed",
                                      "vr_elite_aimlag",
                                      "vr_elite_turn"};
constexpr int otherStatCount = sizeof (otherStats) / sizeof (otherStats[0]);

// a reloading one's progress in part 2
struct Reloader
{
	int ent = 0;
	float reloads0 = 0.0f;
	float soundAt = -1.0f, doneAt = -1.0f;
	float restartAt = 0.0f; // s after the start its reload last began again (0: never)
	int restarts = 0;
};

// the run (not saved: a test's own)
struct EliteReloadTest
{
	bool waiting = false, running = false;
	float started = 0.0f;
	int player = 0, phase = 0;
	float flags0 = 0.0f;
	float t0 = 0.0f;
	Reloader ord, elite;
	int hunter = 0, hunterElite = 0;
	float kept[otherStatCount] = {};
	bool statsSet = false;
};
EliteReloadTest er;

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

void removeOne (int& e)
{
	if (e && !Ent (e).ed ()->free)
	{
		qc::VR_AGTT_Remove (Ent (e));
	}
	e = 0;
}

void restoreStats ()
{
	if (!er.statsSet)
	{
		return;
	}
	for (int i = 0; i < otherStatCount; i++)
	{
		Cvar_SetValue (otherStats[i], er.kept[i]);
	}
	er.statsSet = false;
}

void finish ()
{
	QCPP_VM ();
	removeOne (er.ord.ent);
	removeOne (er.elite.ent);
	removeOne (er.hunter);
	removeOne (er.hunterElite);
	restoreStats ();
	const Ent p (er.player);
	if (p)
	{
		p.set (&qfields::flags, er.flags0);
	}
	er = EliteReloadTest {};
	qc::VR_Test_Verdict ();
}

// an armed humanoid of that kind holding that gun, dist ahead of you and side units to your right; elite or not
Ent spawnOne (float kind, float wid, float dist, float side, bool elite)
{
	QCPP_VM ();
	const Ent p (er.player);
	const Ent was = G->vr_agtt_pl;
	G->vr_agtt_pl = p;
	const Ent g = qc::VR_AGTT_Spawn (kind, wid, dist);
	G->vr_agtt_pl = was;
	if (!g.ofs ())
	{
		return g;
	}
	if (side != 0.0f)
	{
		bi::makevectors (glm::vec3 (0.0f, p->angles.y, 0.0f));
		bi::setorigin (g, E (g)->origin + G->v_right * side);
	}
	if (elite)
	{
		qc::VR_Attr_Set (g, eliteBit, 1.0f);
	}
	return g;
}

// part 1: VR_AG_ReloadTime, ordinary beside elite, each gun
void runTimes ()
{
	QCPP_VM ();
	const float div = qbi::max_ (0.1f, Cvar_VariableValue ("vr_elite_reload"));
	const float base = qbi::max_ (0.02f, Cvar_VariableValue ("vr_agrunt_reload_time"));
	const float ssg = qbi::max_ (0.05f, Cvar_VariableValue ("vr_agrunt_reload_ssg"));
	for (const Gun& gun : guns)
	{
		const Ent n = spawnOne (gun.kind, gun.wid, 200.0f, -48.0f, false);
		const Ent e = spawnOne (gun.kind, gun.wid, 200.0f, 48.0f, true);
		const bool made = n.ofs () && e.ofs () && E (n)->vr_ag_prop.ofs () && E (e)->vr_ag_prop.ofs () &&
		                  ((int)E (e)->vr_attrs & (int)eliteBit) && !((int)E (n)->vr_attrs & (int)eliteBit);
		check (made, va ("%s: an ordinary one and an elite spawned with it", gun.name));
		if (made)
		{
			qc::VR_AGTT_Hold (n);
			qc::VR_AGTT_Hold (e);
			const float tn = qc::VR_AG_ReloadTime (n);
			const float te = qc::VR_AG_ReloadTime (e);
			const float own = E (E (n)->vr_ag_prop)->weapon == widSsg ? base * ssg : base;
			Con_Printf ("elitereload: %s: ordinary %.3f s, elite %.3f s (ratio %.3f, vr_elite_reload %g)\n",
			            gun.name,
			            tn,
			            te,
			            te > 0.0f ? tn / te : 0.0f,
			            div);
			check (te > 0.0f && qbi::fabs (tn / te - div) < ratioTol,
			       va ("%s: the elite's reload vr_elite_reload (%g) times quicker", gun.name, div));
			check (qbi::fabs (tn - own) < 0.001f, va ("%s: the ordinary one's as before (%.3f s)", gun.name, own));
		}
		int ni = n.ofs (), ei = e.ofs ();
		removeOne (ni);
		removeOne (ei);
	}
}

// part 2: both start a reload at once (clip empty, rounds in reserve)
void startReload (Reloader& r, Ent g)
{
	QCPP_VM ();
	r.ent = g.ofs ();
	qc::VR_AGTT_Hold (g);
	Ent (E (E (g)->vr_ag_prop)->weaponinst).set (&qfields::wi_clip, 0.0f);
	g.set (&qfields::vr_ag_reserve, 50.0f);
	r.reloads0 = E (g)->vr_ag_reloads;
	const game::SelfScope selfScope (g);
	qc::vr_ag_reload1 (game::self ());
}

void beginReloads ()
{
	QCPP_VM ();
	const Ent n = spawnOne (kindGrunt, widSsg, 200.0f, -48.0f, false);
	const Ent e = spawnOne (kindGrunt, widSsg, 200.0f, 48.0f, true);
	if (!n.ofs () || !e.ofs () || !E (n)->vr_ag_prop.ofs () || !E (e)->vr_ag_prop.ofs ())
	{
		check (false, "part 2: the super shotgun pair spawned");
		finish ();
		return;
	}
	startReload (er.ord, n);
	startReload (er.elite, e);
	er.t0 = G->time;
	er.phase = 2;
}

void trackReload (Reloader& r)
{
	QCPP_VM ();
	const Ent g (r.ent);
	// timed from the reload's own start (vr_ag_reload1 sets .vr_agp_rl_at): one broken off and begun again (seen
	// rarely: the ordinary one's chain cut after its sound frame, its AI reloading anew later) counts from its restart
	if (r.doneAt < 0.0f && E (g)->vr_agp_rl_at > er.t0 + r.restartAt)
	{
		r.restartAt = E (g)->vr_agp_rl_at - er.t0;
		r.soundAt = -1.0f;
		r.restarts++;
	}
	if (r.soundAt < 0.0f && E (g)->think == game::Fn (fnum::vr_ag_reload6)) // (vr_ag_reload5 ran: its lock4.wav played)
	{
		r.soundAt = G->time - er.t0 - r.restartAt;
	}
	if (r.doneAt < 0.0f && E (g)->vr_ag_reloads > r.reloads0)
	{
		r.doneAt = G->time - er.t0 - r.restartAt;
		qc::VR_AGTT_Hold (g); // (held again: it waits for the other still)
	}
}

void reloadsFrame ()
{
	QCPP_VM ();
	trackReload (er.ord);
	trackReload (er.elite);
	if (er.ord.doneAt < 0.0f || er.elite.doneAt < 0.0f)
	{
		return;
	}
	const float div = qbi::max_ (0.1f, Cvar_VariableValue ("vr_elite_reload"));
	const float soundRatio = er.elite.soundAt > 0.0f ? er.ord.soundAt / er.elite.soundAt : 0.0f;
	const float doneRatio = er.ord.doneAt / er.elite.doneAt;
	Con_Printf (
	    "elitereload: super shotguns reloading side by side: the sound frame at %.3f s ordinary, %.3f s elite (%.3f); "
	    "the refill at %.3f s, %.3f s (%.3f)\n",
	    er.ord.soundAt,
	    er.elite.soundAt,
	    soundRatio,
	    er.ord.doneAt,
	    er.elite.doneAt,
	    doneRatio);
	if (er.ord.restarts || er.elite.restarts)
	{
		Con_Printf ("elitereload: reloads begun again: ordinary %d, elite %d (timed from the last start)\n",
		            er.ord.restarts,
		            er.elite.restarts);
	}
	check (er.ord.soundAt > 0.0f && er.elite.soundAt > 0.0f && qbi::fabs (soundRatio - div) < frameTol,
	       "the reload's sound frame vr_elite_reload times sooner for the elite (the animation's frames in step)");
	check (qbi::fabs (doneRatio - div) < frameTol, "the elite's clip refilled vr_elite_reload times sooner");
	removeOne (er.ord.ent);
	removeOne (er.elite.ent);
	// part 3: a hunting pair, only the reload differing (you targetable now)
	Ent (er.player).set (&qfields::flags, (float)((int)E (Ent (er.player))->flags & ~128));
	for (int i = 0; i < otherStatCount; i++)
	{
		er.kept[i] = Cvar_VariableValue (otherStats[i]);
		Cvar_SetValue (otherStats[i], 1.0f);
	}
	er.statsSet = true;
	const Ent n = spawnOne (kindGrunt, widSsg, 300.0f, -64.0f, false);
	const Ent e = spawnOne (kindGrunt, widSsg, 300.0f, 64.0f, true);
	er.hunter = n.ofs ();
	er.hunterElite = e.ofs ();
	if (!er.hunter || !er.hunterElite || !E (n)->vr_ag_prop.ofs () || !E (e)->vr_ag_prop.ofs ())
	{
		check (false, "part 3: the hunting pair spawned");
		finish ();
		return;
	}
	const Ent p (er.player);
	const Ent huntPair[] = {n, e};
	for (const Ent& g : huntPair)
	{
		g.set (&qfields::health, 1000.0f);
		g.set (&qfields::vr_ag_reserve, 200.0f);
		const game::SelfScope selfScope (g);
		game::self ().set (&qfields::enemy, p);
		qc::FoundTarget (game::self ());
	}
	er.t0 = G->time;
	er.phase = 3;
}

void huntFrame ()
{
	QCPP_VM ();
	if (G->time < er.t0 + shotsWindow)
	{
		return;
	}
	const Ent n (er.hunter), e (er.hunterElite);
	const float sn = E (E (n)->vr_ag_prop)->vr_ag_total_shots, se = E (E (e)->vr_ag_prop)->vr_ag_total_shots;
	Con_Printf (
	    "elitereload: %g s hunting you with super shotguns (the elite's other stats at 1): ordinary %g shots, %g reloads; "
	    "elite %g shots, %g reloads\n",
	    shotsWindow,
	    sn,
	    E (n)->vr_ag_reloads,
	    se,
	    E (e)->vr_ag_reloads);
	check (sn > 0.0f, "the ordinary one fired at you");
	check (se > sn, "the elite got more shots off in the same window (its quicker reloads alone)");
	finish ();
}

void begin ()
{
	QCPP_VM ();
	qc::VR_Test_BeginFlags (Str::engine ("elitereload"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	er.player = Ent (EDICT_TO_PROG (EDICT_NUM (1))).ofs ();
	const Ent p (er.player);
	er.flags0 = p->flags;
	// FL_GODMODE | FL_NOTARGET: parts 1 and 2's held pair never wakes to you (a wake-up broke a reload's think chain);
	// part 3 clears FL_NOTARGET (it hunts you)
	p.set (&qfields::flags, (float)((int)er.flags0 | 64 | 128));
	er.running = true;
	runTimes ();
	beginReloads ();
}
} // namespace

namespace qc
{
void VR_EliteReloadTest_Start ()
{
	er = EliteReloadTest {};
	er.started = game::glob<QG_VIEW> ().time;
	er.waiting = true;
}

void VR_EliteReloadTest_Frame ()
{
	if (!er.waiting && !er.running)
	{
		return;
	}
	QCPP_VM ();
	if (er.waiting)
	{
		if (svs.maxclients >= 1 && svs.clients[0].active && svs.clients[0].spawned)
		{
			er.waiting = false;
			const Ent was = G->self;
			G->self = Ent (EDICT_TO_PROG (EDICT_NUM (1)));
			begin ();
			G->self = was;
		}
		else if (G->time > er.started + giveUp)
		{
			er = EliteReloadTest {};
			Con_Printf ("elitereload: 0 passed, 1 failed (timed out: no player in the game)\n");
		}
		return;
	}
	if (G->time > er.started + giveUp)
	{
		check (false, "timed out");
		finish ();
		return;
	}
	const Ent was = G->self;
	G->self = Ent (er.player);
	if (er.phase == 2)
	{
		reloadsFrame ();
	}
	else if (er.phase == 3)
	{
		huntFrame ();
	}
	G->self = was;
}
} // namespace qc
#endif // QVR_TESTS
