// vr_bladedrop_test.cpp -- vr_systems_test 42 (any open floor ahead: bayostick; his answer 2026-12-03 to "Should a bayonet
// gun dropped gently point-down stick in a stone floor, or only when thrown?": "Same behavior as any other pointy blade such
// as a dagger or sword").
//   A dagger, a sword and the shotgun with its bayonet on, each let go of by the player (his throw: its owner him):
//   - dropped point down from a still hand (its point at the hand's height less a dagger's length, at rest, no spin): all
//     three the same, stuck or not (one rule: vr_axestick.cpp stickByPoint, the point's own speed into the floor);
//   - thrown point first at the floor ahead (6 m/s, 45 degrees down): all three stick;
//   - dropped lying flat (level, at rest): none sticks.
// Runs over frames (VR_BladeDropTest_Frame, from VR_SysTest_Frame) and ends on its verdict line
// "bladedrop: N passed, M failed"; a case's give-up after giveUp seconds of game time is a FAIL "timed out".
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_embed.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_bladedrop_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "common.h"
#include "console.h"
#include "cvar.h"

#ifdef QVR_TESTS

namespace
{
namespace bi = game::bi;

using game::Ent;
using game::Str;

constexpr float giveUp = 6.0f; // s of game time a case may take
constexpr float widShotgun = 4.0f, widSword = 13.0f; // QC WID_SHOTGUN, WID_SWORD (the dagger: a sword kind)
constexpr float attBayonet = 1.0f; // QC VR_ATT_BAYONET
constexpr float stickLevel = 1.0f; // QC AXESTICK_LEVEL: a blade stuck in the level
constexpr float ahead = 40.0f; // units ahead of the player each is let go of (clear of his body)
constexpr float daggerReach = 12.0f; // units: a dagger's point below the hand holding it point down
constexpr float throwSpeed = 6.0f; // m/s: the throw's (a gentle one; vr_embed_sword_speed 2.5 the least)
constexpr float pointDown = -0.95f; // the point's line at least this far down (its z, normalised) for a point-down drop
constexpr float moved = 30.0f; // u/s: it has fallen once it went this fast
constexpr int stillFrames = 8; // frames at rest (under 1 u/s) that end a case not stuck

enum class Blade
{
	Dagger,
	Sword,
	Bayonet
};
enum class How
{
	Drop, // point down, at rest
	Throw, // point first, 45 degrees down at the floor
	Flat // lying level, at rest
};
constexpr Blade blades[] = {Blade::Dagger, Blade::Sword, Blade::Bayonet};
constexpr How hows[] = {How::Drop, How::Throw, How::Flat};
constexpr int bladeCount = 3, howCount = 3;

// the run (not saved: a test's own)
struct BladeDropTest
{
	bool waiting = false, running = false;
	float started = 0.0f, caseStart = 0.0f;
	int player = 0, index = 0, w = 0, frames = 0, still = 0;
	float fastest = 0.0f; // u/s: its fastest before it stopped (the drop's: its speed at the floor)
	bool stuck = false;
	float embed0 = 0.0f, flags0 = 0.0f;
	int dropStuck[bladeCount] = {}; // the point-down drops: 1 stuck, 0 not
	float dropSpeed[bladeCount] = {};
};
BladeDropTest bd;

Blade blade ()
{
	return blades[bd.index % bladeCount];
}

How how ()
{
	return hows[bd.index / bladeCount];
}

const char* bladeName ()
{
	return blade () == Blade::Dagger ? "dagger" : blade () == Blade::Sword ? "sword" : "bayonet shotgun";
}

const char* howName ()
{
	return how () == How::Drop    ? "dropped point down from a still hand"
	       : how () == How::Throw ? "thrown point first at the floor"
	                              : "dropped lying flat";
}

void check (bool ok, const char* what)
{
	char line[256];
	q_snprintf (line, sizeof (line), "%s %s: %s", bladeName (), howName (), what);
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (line));
}

void removeBlade ()
{
	if (bd.w && !Ent (bd.w).ed ()->free)
		bi::remove (Ent (bd.w));
	bd.w = 0;
}

// the weapon thrown by the player from `from`, its point's line along `line`, going along `go` (VR_ET_ThrowSword: his
// throw, its own record); the shotgun's record with its bayonet on
int make (const glm::vec3& from, const glm::vec3& go, const glm::vec3& line)
{
	QCPP_VM ();
	G->vr_et_flags = blade () == Blade::Dagger ? qc::VR_DG_Flags () : 0.0f;
	const float wid = blade () == Blade::Bayonet ? widShotgun : widSword;
	const Ent w = qc::VR_ET_ThrowSword (Ent (bd.player), wid, from, go, line, 0.0f);
	G->vr_et_flags = 0.0f;
	if (w == G->world)
		return 0;
	if (blade () == Blade::Bayonet)
		Ent (E (w)->weaponinst).set (&qfields::wi_attach, attBayonet);
	return w.ofs ();
}

void finish ()
{
	QCPP_VM ();
	removeBlade ();
	const Ent p (bd.player);
	if (p)
		p.set (&qfields::flags, bd.flags0);
	Cvar_SetValue ("vr_embed", bd.embed0);
	bd = BladeDropTest {};
	qc::VR_Test_Verdict ();
}

// the point-down drops alike: all three stuck, or none
void dropsAlike ()
{
	const bool same = bd.dropStuck[0] == bd.dropStuck[1] && bd.dropStuck[1] == bd.dropStuck[2];
	Con_Printf (
	    "bladedrop: point down from a still hand: dagger %s at %.1f m/s, sword %s at %.1f m/s, bayonet shotgun %s at "
	    "%.1f m/s (vr_embed_sword_speed %.2f m/s)\n",
	    bd.dropStuck[0] ? "stuck" : "not stuck",
	    bd.dropSpeed[0],
	    bd.dropStuck[1] ? "stuck" : "not stuck",
	    bd.dropSpeed[1],
	    bd.dropStuck[2] ? "stuck" : "not stuck",
	    bd.dropSpeed[2],
	    Cvar_VariableValue ("vr_embed_sword_speed"));
	char line[160];
	q_snprintf (line,
	            sizeof (line),
	            "dropped point down from a still hand: dagger, sword and bayonet shotgun alike (%s)",
	            bd.dropStuck[0] ? "all stick" : "none sticks");
	qc::VR_Test_Check (same ? 1.0f : 0.0f, Str::engine (line));
}

void startCase (int i)
{
	QCPP_VM ();
	removeBlade ();
	if (i == bladeCount)
		dropsAlike ();
	if (i >= bladeCount * howCount)
	{
		finish ();
		return;
	}
	bd.index = i;
	bd.frames = 0;
	bd.still = 0;
	bd.fastest = 0.0f;
	bd.stuck = false;
	bd.caseStart = G->time;
	const Ent p (bd.player);
	const float yaw = p->angles.y * 0.0174532924f;
	const glm::vec3 fw (qbi::cos (yaw), qbi::sin (yaw), 0.0f), up (0.0f, 0.0f, 1.0f);
	const glm::vec3 at (p->origin.x + fw.x * ahead, p->origin.y + fw.y * ahead, p->handpos.z);
	const float m2u = qc::VRMetersToUnits ();
	if (how () == How::Drop)
	{
		// its point at the hand's height less a dagger's reach, whatever its length: the same fall for each point
		const int t = make (at, fw, -up);
		if (!t)
		{
			check (false, "made");
			startCase (i + 1);
			return;
		}
		const glm::vec3 shift = glm::vec3 (at.x, at.y, at.z - daggerReach) - qc::weaponmuzzle (Ent (t));
		bi::remove (Ent (t));
		bd.w = make (at + shift, fw, -up);
		if (bd.w)
		{
			Ent (bd.w).set (&qfields::velocity, glm::vec3 (0.0f));
			const glm::vec3 line = qbi::normalize (qc::weaponmuzzle (Ent (bd.w)) - E (bd.w)->origin);
			Con_Printf ("bladedrop: %s point down: its point %.1f units over the floor, its line's z %.2f\n",
			            bladeName (),
			            qc::weaponmuzzle (Ent (bd.w)).z - p->absmin.z,
			            line.z);
			check (line.z < pointDown, "starts point down");
		}
	}
	else if (how () == How::Throw)
	{
		const glm::vec3 go = qbi::normalize (fw - up);
		bd.w = make (at, go, go);
		if (bd.w)
			Ent (bd.w).set (&qfields::velocity, go * (throwSpeed * m2u));
	}
	else
	{
		bd.w = make (at, fw, fw);
		if (bd.w)
			Ent (bd.w).set (&qfields::velocity, glm::vec3 (0.0f));
	}
	if (!bd.w)
	{
		check (false, "made");
		startCase (i + 1);
	}
}

void caseFrame ()
{
	QCPP_VM ();
	const Ent w (bd.w);
	if (w.ed ()->free)
	{
		check (false, "still there");
		startCase (bd.index + 1);
		return;
	}
	const float speed = qbi::vlen (E (w)->velocity);
	bd.stuck = bd.stuck || E (w)->vr_stick_kind == stickLevel;
	if (!bd.stuck)
		bd.fastest = qbi::max_ (bd.fastest, speed);
	bd.still = speed < 1.0f && bd.fastest > moved ? bd.still + 1 : 0;
	if (!bd.stuck && bd.still < stillFrames)
		return;
	const float m2u = qc::VRMetersToUnits ();
	Con_Printf ("bladedrop: %s %s: %s, %.1f m/s at its fastest (stick kind %g)\n",
	            bladeName (),
	            howName (),
	            bd.stuck ? "stuck in the floor" : "lying",
	            bd.fastest / m2u,
	            E (w)->vr_stick_kind);
	if (how () == How::Drop)
	{
		bd.dropStuck[bd.index] = bd.stuck ? 1 : 0;
		bd.dropSpeed[bd.index] = bd.fastest / m2u;
		check (true, "came to rest");
	}
	else if (how () == How::Throw)
		check (bd.stuck, "sticks in the floor");
	else
		check (!bd.stuck, "does not stick (lies on the floor)");
	startCase (bd.index + 1);
}

void begin ()
{
	QCPP_VM ();
	qc::VR_Test_BeginFlags (Str::engine ("bladedrop"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	bd.player = Ent (EDICT_TO_PROG (EDICT_NUM (1))).ofs ();
	const Ent p (bd.player);
	bd.flags0 = p->flags;
	bd.embed0 = Cvar_VariableValue ("vr_embed");
	p.set (&qfields::flags, (float)((int)bd.flags0 | 64 | 128)); // FL_GODMODE | FL_NOTARGET
	Cvar_Set ("vr_embed", "1");
	bd.running = true;
	startCase (0);
}
} // namespace

namespace qc
{
void VR_BladeDropTest_Start ()
{
	bd = BladeDropTest {};
	bd.started = game::glob<QG_VIEW> ().time;
	bd.waiting = true;
}

void VR_BladeDropTest_Frame ()
{
	if (!bd.waiting && !bd.running)
		return;
	QCPP_VM ();
	if (bd.waiting)
	{
		if (svs.maxclients >= 1 && svs.clients[0].active && svs.clients[0].spawned)
		{
			bd.waiting = false;
			const Ent was = G->self;
			G->self = Ent (EDICT_TO_PROG (EDICT_NUM (1)));
			begin ();
			G->self = was;
		}
		else if (G->time > bd.started + giveUp)
		{
			bd = BladeDropTest {};
			Con_Printf ("bladedrop: 0 passed, 1 failed (timed out: no player in the game)\n");
		}
		return;
	}
	const Ent was = G->self;
	G->self = Ent (bd.player);
	qc::VR_PE_HoldStill ();
	bd.frames++;
	if (G->time > bd.caseStart + giveUp)
	{
		Con_Printf ("bladedrop: %s %s timed out\n", bladeName (), howName ());
		check (false, "timed out");
		startCase (bd.index + 1);
	}
	else
		caseFrame ();
	G->self = was;
}
} // namespace qc
#endif // QVR_TESTS
