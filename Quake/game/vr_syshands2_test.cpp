// vr_syshands2_test.cpp -- vr_systems_test 72-75 (syshands2, the systems audit's remaining 1.2 hands items, part A Armed
// 4/5/9/10: archive notes in docs/vr-port/archive/ROUND26.md, "syshands2"). Each prints its verdict line "syshands2: N passed, M
// failed" (the run's -QuitOn) and gives up after giveUp seconds of game time (a FAIL "timed out").
//   72 (any open floor ahead; Armed 4) an armed grunt 36 units ahead: you with your axe raised overhead, a second
//      "player" idling nearer it: the wind-up guard reads your raised hand (before, only the nearest player's); alone,
//      the same; both at rest: nothing read.
//   73 (any open floor ahead; Armed 9) the grunt's reload time: the uniform vr_agrunt_reload_time with weapons.txt's
//      ag_reload unset (every weapon's); its shotgun's ag_reload set to 3: 3 s scaled by the tunable.
//   74 (flat-screen play, -flatscreenmode; Armed 5) the axe's button swing (vr_flat_punch main): its hand lines are
//      kept every frame (VR_HandLinesKept: the flat mode's hands count as tracked), its line sweeps, and a blow from it
//      is read by its line (VR_DRP_PvpApplies), so a VR player can parry it with the directional parry.
//   75 (any open floor ahead; Armed 10) the vore's shove kind is a field (.vr_eshove_kind), not its classname: a
//      spawned vore's is 1, an enforcer's 0; in pain the vore still shoves, the enforcer doesn't, and the vore with
//      its field set to 0 doesn't either. Synchronous.
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_util.h"
#include "gview/vr_syshands2_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "common.h"
#include "console.h"
#include "cvar.h"

#include <cstring>

#ifdef QVR_TESTS

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr float giveUp = 6.0f; // s of game time the test may take
constexpr float widShotgun = 4.0f; // QC WID_SHOTGUN: the grunt's gun
constexpr float spawnDist = 60.0f; // VR_AGT_Spawn: 24 short of this ahead of you
constexpr float hMain = 1.0f; // cVR_MainHand
constexpr int swingFrames = 90; // the flat swing's frames (57 at its default strike) and a settle
constexpr float freshAge = 2.5f / 72.0f; // s: a hand line this new was recorded this frame or the one before
constexpr float swingTravel = 8.0f; // units the swing's line's far end must move

// the run (not saved: a test's own)
struct SysHands2Test
{
	int ask = 0;
	bool waiting = false, running = false;
	float started = 0.0f;
	int player = 0, grunt = 0, frames = 0;
	float flags0 = 0.0f, agtPlayer0 = 0.0f;
	int fresh = 0, read = 0;
	bool haveFirst = false;
	glm::vec3 firstB {0.0f}, lastB {0.0f};
	float travel = 0.0f;
};
SysHands2Test sh;

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

void finish ()
{
	QCPP_VM ();
	if (sh.grunt && !Ent (sh.grunt).ed ()->free)
	{
		qc::VR_AGT_Remove (Ent (sh.grunt));
	}
	const Ent p (sh.player);
	if (p)
	{
		p.set (&qfields::flags, sh.flags0);
	}
	sh = SysHands2Test {};
	qc::VR_Test_Verdict ();
}

// The wind-up read's per-hand timers, cleared (VR_AGG_Frame starts one when it reads a raised hand)
void clearRead (Ent g)
{
	g.set (&qfields::vr_agg_state, 0.0f);
	g.set (&qfields::vr_agg_wup0, 0.0f);
	g.set (&qfields::vr_agg_wup1, 0.0f);
	g.set (&qfields::vr_agg_wread0, 0.0f);
	g.set (&qfields::vr_agg_wread1, 0.0f);
}

bool readStarted (Ent g)
{
	return E (g)->vr_agg_wup0 != 0.0f || E (g)->vr_agg_wup1 != 0.0f;
}

// One VR_AGG_Frame with you posed `yourPose` (VR_AGPP_Place: 0 at rest, 1 overhead) and, if `second`, another
// "player" (classname player, living) idling halfway between you and the grunt: whether a wind-up read started.
bool guardReads (Ent g, float yourPose, bool second)
{
	QCPP_VM ();
	const Ent p (sh.player);
	clearRead (g);
	Ent other = G->world;
	if (second)
	{
		other = bi::spawn ();
		other.set (&qfields::classname, Str::engine ("player"));
		other.set (&qfields::health, 100.0f);
		other.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 22.0f));
		bi::setorigin (other, (E (g)->origin + p->origin) * 0.5f);
		qc::VR_AGPP_Place (other, g, 0.0f);
	}
	qc::VR_AGPP_Place (p, g, yourPose);
	qc::VR_AGG_Frame (g, g);
	const bool got = readStarted (g);
	if (second)
	{
		bi::remove (other);
	}
	clearRead (g);
	return got;
}

void runGuard (Ent g)
{
	QCPP_VM ();
	const Ent p (sh.player);
	const float parry0 = Cvar_VariableValue ("vr_agrunt_parry");
	const float wup0 = Cvar_VariableValue ("vr_agrunt_windup_parry");
	const float pre0 = Cvar_VariableValue ("vr_agrunt_preparry");
	Cvar_SetValue ("vr_agrunt_parry", 1.0f);
	Cvar_SetValue ("vr_agrunt_windup_parry", 1.0f);
	Cvar_SetValue ("vr_agrunt_preparry", 0.0f);
	const glm::vec3 hand0 = p->handpos, off0 = p->offhandpos;
	const float cat = qc::VR_AGG_Cat (p, hMain);
	Con_Printf ("syshands2: your main hand's threat kind %g (weapon %g), the grunt %.0f units away\n",
	            cat,
	            p->weapon,
	            qbi::vlen (glm::vec3 (E (g)->origin.x - p->origin.x, E (g)->origin.y - p->origin.y, 0.0f)));
	const bool both = guardReads (g, 1.0f, true);
	const bool alone = guardReads (g, 1.0f, false);
	const bool rest = guardReads (g, 0.0f, true);
	p.set (&qfields::handpos, hand0);
	p.set (&qfields::offhandpos, off0);
	Cvar_SetValue ("vr_agrunt_parry", parry0);
	Cvar_SetValue ("vr_agrunt_windup_parry", wup0);
	Cvar_SetValue ("vr_agrunt_preparry", pre0);
	check (cat >= 0.0f, "your main hand holds a threat (its kind read)");
	check (both, "your axe raised overhead, another player idling nearer: the guard reads your wind-up");
	check (alone, "your axe raised overhead, alone: the guard reads your wind-up");
	check (!rest, "both at rest: no wind-up read");
}

void runReload (Ent g)
{
	QCPP_VM ();
	const Ent prop = E (g)->vr_ag_prop;
	const float uniform = qbi::max_ (0.0199999996f, Cvar_VariableValue ("vr_agrunt_reload_time"));
	const float unset = qc::VR_AG_ReloadTime (g);
	check (qbi::fabs (unset - uniform) < 0.001f, "ag_reload unset: the uniform vr_agrunt_reload_time");
	Cvar_Set ("vr_wofs_ag_reload_02", "3"); // (the shotgun's slot, 1)
	const float key = bi::weaponvalue (E (prop)->model, Str::engine ("ag_reload"));
	const float own = qc::VR_AG_ReloadTime (g);
	Cvar_Set ("vr_wofs_ag_reload_02", "0");
	const float back = qc::VR_AG_ReloadTime (g);
	Con_Printf ("syshands2: reload %g s unset, %g s with ag_reload %g (%s), %g s unset again\n",
	            unset,
	            own,
	            key,
	            E (prop)->model.c_str (),
	            back);
	check (key == 3.0f && qbi::fabs (own - 3.0f * uniform / 1.5f) < 0.001f,
	       "the shotgun's ag_reload 3: 3 s scaled by vr_agrunt_reload_time / 1.5");
	check (qbi::fabs (back - uniform) < 0.001f, "unset again: the uniform time");
}

void beginSwing ()
{
	QCPP_VM ();
	const Ent p (sh.player);
	Con_Printf ("syshands2: the swing with weapon %g in the main hand, lines kept %g\n", p->weapon, qc::VR_HandLinesKept (p));
	bi::localcmd (Str::engine ("vr_flat_punch main\n"));
}

void swingFrame ()
{
	QCPP_VM ();
	const Ent p (sh.player);
	sh.frames++;
	const float at = bi::handlineat (p, hMain, 0.0f);
	if (at >= 0.0f && G->time - at <= freshAge) // (recorded this frame or the last: the player's think runs apart from this)
	{
		sh.fresh++;
		if (!sh.haveFirst)
		{
			sh.haveFirst = true;
			sh.firstB = G->vr_blow_b;
		}
		sh.travel = qbi::max_ (sh.travel, qbi::vlen (G->vr_blow_b - sh.firstB));
	}
	const float keep = G->vr_drp_pvp;
	if (qc::VR_DRP_PvpApplies (p, hMain + 1.0f) != 0.0f)
	{
		sh.read++;
	}
	G->vr_drp_pvp = keep;
	if (sh.frames < swingFrames)
	{
		return;
	}
	Con_Printf ("syshands2: %d frames, %d with a fresh hand line, %d read by its line, its far end moved %.1f units\n",
	            sh.frames,
	            sh.fresh,
	            sh.read,
	            sh.travel);
	check (sh.fresh >= swingFrames - 2, "the flat swing's hand lines kept every frame");
	check (sh.travel >= swingTravel, "the line sweeps with the swing");
	check (sh.read > 0, "a blow from it is read by its line (the directional parry's PvP kind)");
	finish ();
}

// 75: a vore and an enforcer spawned 200 and 300 units ahead (VR_Test_Spawn kinds 10 and 8, func_enemy_dispenser's)
bool shoveReadyInPain (Ent m)
{
	QCPP_VM ();
	m.set (&qfields::flags, (float)((int)E (m)->flags | 512)); // FL_ONGROUND
	m.set (&qfields::pain_finished, G->time + 5.0f);
	const bool ready = qc::VR_EnemyShove_Ready (m) != 0.0f;
	m.set (&qfields::pain_finished, 0.0f);
	return ready;
}

void runVore ()
{
	QCPP_VM ();
	const Ent p (sh.player);
	bi::makevectors (glm::vec3 (0.0f, p->v_angle.y, 0.0f));
	const Ent vore = qc::VR_Test_Spawn (p, 10.0f, p->origin + G->v_forward * 200.0f, -1.0f);
	const Ent enf = qc::VR_Test_Spawn (p, 8.0f, p->origin + G->v_forward * 300.0f, -1.0f);
	const bool made = vore.ofs () && enf.ofs () && !strcmp (E (vore)->classname.c_str (), "monster_shalrath") &&
	                  !strcmp (E (enf)->classname.c_str (), "monster_enforcer");
	check (made, "a vore and an enforcer spawned");
	if (made)
	{
		Con_Printf ("syshands2: shove kinds: the vore %g, the enforcer %g\n", E (vore)->vr_eshove_kind, E (enf)->vr_eshove_kind);
		check (E (vore)->vr_eshove_kind == 1.0f && E (enf)->vr_eshove_kind == 0.0f,
		       "the vore's shove kind is the vore's (1), the enforcer's the plain one (0)");
		const bool voreInPain = shoveReadyInPain (vore);
		const bool enfInPain = shoveReadyInPain (enf);
		vore.set (&qfields::vr_eshove_kind, 0.0f);
		const bool plainVore = shoveReadyInPain (vore);
		check (voreInPain && !enfInPain && !plainVore,
		       "in pain: the vore still shoves, the enforcer doesn't; the vore set to the plain kind doesn't (the field rules)");
	}
	if (vore.ofs ())
	{
		bi::remove (vore);
	}
	if (enf.ofs ())
	{
		bi::remove (enf);
	}
}

void begin ()
{
	QCPP_VM ();
	qc::VR_Test_BeginFlags (Str::engine ("syshands2"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	sh.player = Ent (EDICT_TO_PROG (EDICT_NUM (1))).ofs ();
	const Ent p (sh.player);
	sh.flags0 = p->flags;
	p.set (&qfields::flags, (float)((int)sh.flags0 | 64 | 128)); // FL_GODMODE | FL_NOTARGET
	sh.running = true;
	if (sh.ask == 75)
	{
		runVore ();
		finish ();
		return;
	}
	if (sh.ask == 74)
	{
		beginSwing ();
		return;
	}
	const Ent was = G->vr_agt_player;
	const float w2 = G->vr_agt_weapon2;
	G->vr_agt_player = p;
	G->vr_agt_weapon2 = 0.0f;
	sh.grunt = qc::VR_AGT_Spawn (widShotgun, spawnDist).ofs ();
	G->vr_agt_player = was;
	G->vr_agt_weapon2 = w2;
}

// the grunt armed (its prop made by its first thinks): the case's checks
void gruntFrame ()
{
	QCPP_VM ();
	const Ent g (sh.grunt);
	if (!sh.grunt || g.ed ()->free || !E (g)->vr_ag_prop.ofs ())
	{
		return;
	}
	if (sh.ask == 72)
	{
		runGuard (g);
	}
	else
	{
		runReload (g);
	}
	finish ();
}
} // namespace

namespace qc
{
void VR_SysHands2Test_Start (float ask)
{
	sh = SysHands2Test {};
	sh.ask = static_cast<int> (ask);
	sh.started = game::glob<QG_VIEW> ().time;
	sh.waiting = true;
}

void VR_SysHands2Test_Frame ()
{
	if (!sh.waiting && !sh.running)
	{
		return;
	}
	QCPP_VM ();
	if (sh.waiting)
	{
		if (svs.maxclients >= 1 && svs.clients[0].active && svs.clients[0].spawned)
		{
			sh.waiting = false;
			const Ent was = G->self;
			G->self = Ent (EDICT_TO_PROG (EDICT_NUM (1)));
			begin ();
			G->self = was;
		}
		else if (G->time > sh.started + giveUp)
		{
			sh = SysHands2Test {};
			Con_Printf ("syshands2: 0 passed, 1 failed (timed out: no player in the game)\n");
		}
		return;
	}
	if (G->time > sh.started + giveUp)
	{
		check (false, "timed out");
		finish ();
		return;
	}
	const Ent was = G->self;
	G->self = Ent (sh.player);
	if (sh.ask == 74)
	{
		swingFrame ();
	}
	else
	{
		gruntFrame ();
	}
	G->self = was;
}
} // namespace qc
#endif // QVR_TESTS
