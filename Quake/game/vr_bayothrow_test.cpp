// vr_bayothrow_test.cpp -- vr_systems_test 93 (bayothrow, archive/ROUND26.md "bayothrow"): a loose bayonet thrown from the hand
// sticks as the dagger thrown the same way does (his VR note 2026-12-04 17:11: "throwing it doesn't. It doesn't stick
// neither into enemies nor into walls or props. It should behave consistently like a dagger").
// Not the synthetic point-first launch of tests 43 and 91 (VR_Carry_Throw from 64 units off): the blade is in his main
// hand (the loose bayonet carried, VR_Carry_Start; the dagger held, VR_EH_Give) and let go by the game's own release:
//   VR    the mock hand swung through the throw (vr_mock_hand_to each frame, the held blade aimed along it), the grip let
//         go at its end: the client's throw estimate, VR_Carry_Release / the weapon's throw, Box3D's flight
//   flat  (-flatscreenmode) the view aimed at the target, the throw key (B) held and let go (vr_mock_key):
//         VR_FlatThrow_Throw
// at four targets: a grunt's chest 128 units ahead (it goes in him, he is hurt), the wall ahead from 120 units, the
// floor 72 units ahead, a wooden crate 96 units ahead (stuck in it, carried as it is moved). Each blade, each target,
// `perSet` throws (speeds and aims varied the same way for both blades): the loose bayonet must stick in each target as
// often as the dagger does (at most one fewer of each set), and in all at least `needShare` of its throws.
// Runs over frames (VR_BayoThrowTest_Frame, from VR_SysTest_Frame) and ends on its verdict line
// ("bayothrow: N passed, M failed"). Written on game_ent.h. A test file: built only with the tests (QVR_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_embed.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_bayothrow_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "common.h"
#include "console.h"
#include "cmd.h"
#include "cvar.h"
#include "../vr/vr_axestick.hpp"
#include "../vr/vr_srvrandom.hpp"

#ifdef QVR_TESTS

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr float giveUp = 12.0f; // s of game time a step may take (a FAIL "timed out")
constexpr float handMain = 1.0f; // QC cVR_MainHand
constexpr int flGodNotarget = 64 | 128; // FL_GODMODE | FL_NOTARGET
constexpr float gruntHealth = 1000.0f; // struck, never killed
constexpr float swordWid = 13.0f; // WID_SWORD (the dagger: VR_DG_Flags)
constexpr za::U64 randomSeed = 93;
constexpr int perSet = 6; // throws of each blade at each target
constexpr float needShare = 0.75f; // of all the loose bayonet's throws that must stick
constexpr int settleFrames = 72; // frames the hand takes to close on what it was given (the carry's ease); a grunt settles
constexpr int spawnAt = 2; // frame of a throw's setup its target is spawned at
constexpr int gruntSettle = 36; // frames a spawned grunt takes to settle on the floor (its own thinks until then)
constexpr int gripAt = 4; // frame of a throw's setup the grip closes at (the last throw's let go first)
constexpr int giveAt = 10; // ... the blade is put in the hand at (the grip held by then: let go, it would drop)
constexpr int swingFrames = 8; // frames of the VR swing at its speed before the grip lets go
constexpr int leaveFrames = 12; // frames the blade may take to leave the hand after the grip let go
constexpr int flyFrames = 144; // frames a throw may take to stick
constexpr int carryFrames = 12; // frames the crate is watched after it was moved
constexpr float crateShift = 24.0f; // units the crate is moved sideways with the blade stuck in it
constexpr float throwGain = 1.45f; // a throw leaves about this much faster than the hand let go (measured: both blades)
constexpr float speeds[perSet] {6.0f, 7.0f, 8.0f, 9.0f, 7.5f, 6.5f}; // m/s: the VR throw leaves at
constexpr float sideOffs[perSet] {0.0f, 3.0f, -3.0f, 0.0f, 5.0f, -5.0f}; // units the aim is off the target's middle
constexpr float flatAimDown = 0.1f; // the flat view aimed under the target by this much of its distance
constexpr float charges[perSet] {0.3f, 0.5f, 0.7f, 1.0f, 0.4f, 0.85f}; // s the flat throw key is held

enum class Blade
{
	Bayonet,
	Dagger,
	Count
};
constexpr const char* bladeNames[] {"loose bayonet", "dagger"};

enum class Target
{
	Grunt,
	Wall,
	Floor,
	Crate,
	Count
};
constexpr const char* targetNames[] {"a grunt", "the wall", "the floor", "a crate"};

enum class Step
{
	Idle,
	Waiting, // asked: until your client is in the game
	Setup, // the blade in the hand, the target spawned: settling
	Swing, // VR: the hand's swing, the grip let go at its end; flat: the key held, let go
	Leave, // until the blade has left the hand
	Fly, // until it sticks or the time is up
	Carry, // stuck in the crate: the crate moved, the blade with it
};

struct Tally
{
	int throws = 0, stuck = 0, inTarget = 0, carried = 0, hurt = 0;
};

struct BayoThrowTest
{
	Step step = Step::Idle;
	float started = 0.0f, stepStart = 0.0f;
	int player = 0, target = 0, blade = 0, frames = 0, index = 0;
	bool flat = false;
	float flags0 = 0.0f, flat0 = 0.0f, embed0 = 0.0f, stagger0 = 0.0f, push0 = 0.0f, debug0 = 0.0f;
	glm::vec3 home {0.0f}, homeAngles {0.0f}, aimAt {0.0f}, swingDir {0.0f}, swingFrom {0.0f}, crateAt {0.0f};
	glm::vec3 bladeAt {0.0f};
	glm::vec3 rest {0.0f}; // the main hand's place at the start (forward, right, up of his origin)
	float health0 = 0.0f, swingStep = 0.0f;
	bool stuck = false;
	Tally tally[static_cast<int> (Blade::Count)][static_cast<int> (Target::Count)];
};
BayoThrowTest bt;

constexpr int throwsTotal = static_cast<int> (Blade::Count) * static_cast<int> (Target::Count) * perSet;

// throw `i`: the target's set, in it each blade's throws one for one (the dagger's the same speed and aim)
Target targetOf (int i)
{
	return static_cast<Target> (i / (perSet * 2));
}
Blade bladeOf (int i)
{
	return static_cast<Blade> (i % 2);
}
int shotOf (int i)
{
	return (i % (perSet * 2)) / 2;
}

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

void removeEnt (int& e)
{
	QCPP_VM ();
	const Ent x (e);
	if (e && !x.ed ()->free)
	{
		qc::VR_Carry_Forget (x);
		bi::remove (x);
	}
	e = 0;
}

void emptyHands ()
{
	QCPP_VM ();
	const Ent p (bt.player);
	Cbuf_AddText ("-grabmain\nvr_mock_hand_aim main off\n");
	removeEnt (bt.blade);
	qc::VRSetHandEmpty (p, handMain);
}

void verdict ()
{
	char what[220];
	int bayAll = 0, bayStuck = 0;
	for (int t = 0; t < static_cast<int> (Target::Count); ++t)
	{
		const Tally& b = bt.tally[0][t];
		const Tally& d = bt.tally[1][t];
		bayAll += b.throws;
		bayStuck += b.stuck;
		Con_Printf (
		    "bayothrow: %s: %s at %s: loose bayonet stuck %d of %d (in it %d, carried %d, hurt %d); dagger %d of %d "
		    "(in it %d, carried %d, hurt %d)\n",
		    bt.flat ? "flat" : "VR",
		    "thrown",
		    targetNames[t],
		    b.stuck,
		    b.throws,
		    b.inTarget,
		    b.carried,
		    b.hurt,
		    d.stuck,
		    d.throws,
		    d.inTarget,
		    d.carried,
		    d.hurt);
		q_snprintf (what,
		            sizeof (what),
		            "%s: the loose bayonet thrown at %s sticks as often as the dagger (%d of %d; the dagger %d)",
		            bt.flat ? "flat" : "VR",
		            targetNames[t],
		            b.stuck,
		            b.throws,
		            d.stuck);
		check (b.stuck >= d.stuck - 1 && b.stuck > 0, what);
		if (static_cast<Target> (t) == Target::Grunt)
		{
			q_snprintf (what,
			            sizeof (what),
			            "the loose bayonet stuck in the grunt goes in him and hurts him (%d, %d of %d)",
			            b.inTarget,
			            b.hurt,
			            b.stuck);
			check (b.inTarget == b.stuck && b.hurt == b.stuck, what);
		}
		if (static_cast<Target> (t) == Target::Crate)
		{
			q_snprintf (what,
			            sizeof (what),
			            "the loose bayonet stuck in the crate is carried as it moves (%d of %d)",
			            b.carried,
			            b.stuck);
			check (b.carried == b.stuck, what);
		}
	}
	q_snprintf (what,
	            sizeof (what),
	            "%s: the loose bayonet's throws stick (%d of %d, at least %.0f%%)",
	            bt.flat ? "flat" : "VR",
	            bayStuck,
	            bayAll,
	            needShare * 100.0f);
	check (static_cast<float> (bayStuck) >= needShare * static_cast<float> (bayAll), what);
}

void finish ()
{
	QCPP_VM ();
	const Ent p (bt.player);
	if (p)
	{
		emptyHands ();
		p.set (&qfields::flags, bt.flags0);
		p.set (&qfields::vr_flatscreen, bt.flat0);
		bi::setorigin (p, bt.home);
	}
	removeEnt (bt.target);
	Cvar_SetValue ("vr_embed", bt.embed0);
	Cvar_SetValue ("vr_hit_stagger", bt.stagger0);
	Cvar_SetValue ("vr_melee_push", bt.push0);
	Cvar_SetValue ("vr_debug_axestick", bt.debug0);
	Cbuf_AddText ("vr_mock_hand_to_absolute 0\nvr_mock_hand_glide 0\n");
	G->vr_et_m = G->world;
	bt.step = Step::Idle;
	qc::VR_Test_Verdict ();
}

// the blade in his main hand: the loose bayonet carried (as a hand's grip takes one), the dagger held
void giveBlade (Blade blade)
{
	QCPP_VM ();
	const Ent p (bt.player);
	if (blade == Blade::Dagger)
	{
		qc::VR_EH_Give (p, swordWid, qc::VR_DG_Flags ());
		return;
	}
	const Ent b = bi::spawn ();
	const Ent was = G->self;
	G->self = b;
	qc::vr_bayonet (b);
	G->self = was;
	bi::setorigin (b, p->handpos);
	// (taken by its handle with its point along the hand's aim, as a knife is picked up to throw: the grip keeps the
	// turn it was taken at about the palm)
	bi::makevectors (bt.flat ? glm::vec3 (0.0f, p->v_angle.y, 0.0f) : p->handrot); // (flat: his facing, the hand drawn in front)
	glm::vec3 a = qc::VR_AxeStick_Angles (G->v_forward, G->v_up);
	a.x = -a.x; // (a prop's angles as drawn: an alias model's pitch is Quake's other way round)
	b.set (&qfields::angles, a);
	qc::VR_Carry_Start (p, handMain, b);
	bt.blade = b.ofs ();
}

// where throw `i` aims (its target's middle, `sideOffs` aside)
glm::vec3 aimPoint (int i)
{
	QCPP_VM ();
	const Ent p (bt.player);
	bi::makevectors (glm::vec3 (0.0f, p->v_viewangle.y, 0.0f)); // (the way VR_ET_FaceWall faced the wall)
	const glm::vec3 side = G->v_right * sideOffs[shotOf (i)];
	const Ent t (bt.target);
	switch (targetOf (i))
	{
		case Target::Grunt:
			return qc::VR_ET_Chest (t) + side;
		case Target::Crate:
			return (t->absmin + t->absmax) * 0.5f + side;
		case Target::Wall:
		{
			const glm::vec3 eye = p->origin + glm::vec3 (0.0f, 0.0f, 22.0f);
			bi::traceline (eye, eye + G->v_forward * 400.0f, G->TRUE_, p);
			return G->trace_endpos + side;
		}
		default:
		{
			const glm::vec3 ahead = p->origin + G->v_forward * 72.0f + side;
			bi::traceline (ahead, ahead - glm::vec3 (0.0f, 0.0f, 200.0f), G->TRUE_, p);
			return G->trace_endpos;
		}
	}
}

void startThrow (int i)
{
	QCPP_VM ();
	emptyHands ();
	removeEnt (bt.target);
	const Ent p (bt.player);
	if (i >= throwsTotal)
	{
		verdict ();
		finish ();
		return;
	}
	bt.index = i;
	const Target t = targetOf (i);
	// every throw from his place (the wall's set: 120 units before the wall ahead), facing as he started
	bi::setorigin (p, bt.home);
	p.set (&qfields::velocity, glm::vec3 (0.0f));
	if (t == Target::Wall)
		qc::VR_ET_FaceWall (p, 120.0f);
	if (!bt.flat)
	{
		// (the hand back at its rest by him, from wherever the last swing left it)
		bi::makevectors (glm::vec3 (0.0f, p->v_angle.y, 0.0f));
		const glm::vec3 rest = p->origin + G->v_forward * bt.rest.x + G->v_right * bt.rest.y +
		                       glm::vec3 (0.0f, 0.0f, bt.rest.z);
		char cmd[160];
		q_snprintf (cmd, sizeof (cmd), "vr_mock_hand_to main %g %g %g\n", rest.x, rest.y, rest.z);
		Cbuf_AddText (cmd);
	}
	bt.frames = 0;
	bt.stepStart = G->time;
	bt.stuck = false;
	bt.step = Step::Setup;
}

// settled: aimed, the swing (VR) or the throw key (flat) starts
void setupFrame ()
{
	QCPP_VM ();
	const Ent p (bt.player);
	if (bt.frames == spawnAt)
	{
		// (a frame after the last throw's target went: spawned in its place at once, the old one not in the way)
		const Target t = targetOf (bt.index);
		if (t == Target::Grunt)
		{
			const Ent m = qc::VR_ET_Grunt (128.0f);
			m.set (&qfields::health, gruntHealth);
			bt.target = m.ofs ();
		}
		else if (t == Target::Crate)
			bt.target = qc::VR_EP_Crate (1.0f, 96.0f).ofs ();
	}
	if (bt.frames == gripAt && !bt.flat)
		Cbuf_AddText ("+grabmain\n");
	if (bt.frames == giveAt)
		giveBlade (bladeOf (bt.index));
	if (bt.frames == gripAt && !bt.flat)
	{
		// (the hand turned so the held blade points at the target: the aim before the swing)
		const glm::vec3 at = aimPoint (bt.index);
		char cmd[160];
		q_snprintf (cmd, sizeof (cmd), "vr_mock_hand_aim main %g %g %g\n", at.x, at.y, at.z);
		Cbuf_AddText (cmd);
	}
	if (bt.frames < settleFrames)
		return;
	if (targetOf (bt.index) == Target::Grunt)
		bt.health0 = Ent (bt.target)->health;
	bt.aimAt = aimPoint (bt.index);
	if (bt.flat)
	{
		// the view at the target (a little under it: the flat throw leaves rising), the key held
		const glm::vec3 eye = p->origin + p->view_ofs;
		glm::vec3 d = bt.aimAt - eye;
		const float dist = qbi::vlen (d);
		d.z -= dist * flatAimDown; // (the flat throw lifts its own arc: VR_FlatThrow_Up)
		const glm::vec3 ang = bi::vectoangles (d);
		char cmd[200];
		q_snprintf (cmd,
		            sizeof (cmd),
		            "setpos %g %g %g %g %g 0\nvr_mock_key b down\n",
		            p->origin.x,
		            p->origin.y,
		            p->origin.z,
		            -ang.x,
		            ang.y);
		Cbuf_AddText (cmd);
	}
	else
	{
		// the hand swung from behind it along the throw (aimed over the target by its drop at this speed), the
		// grip let go at the swing's end
		const float m2u = qc::VRMetersToUnits ();
		const float speed = speeds[shotOf (bt.index)] * m2u;
		const glm::vec3 hand = p->handpos;
		glm::vec3 d = bt.aimAt - hand;
		const float dist = qbi::vlen (d);
		const float tFly = dist / speed;
		const float g = Cvar_VariableValue ("sv_gravity") *
		                (qc::VR_Throw_GravityScale () > 0.0f ? qc::VR_Throw_GravityScale () : 1.0f);
		d = d / tFly + glm::vec3 (0.0f, 0.0f, 0.5f * g * tFly);
		bt.swingDir = qbi::normalize (d);
		bt.swingStep = qbi::vlen (d) / (72.0f * throwGain);
		bt.swingFrom = hand - bt.swingDir * (bt.swingStep * static_cast<float> (swingFrames));
	}
	// (the carried blade's point as it lies in the hand: along the aim, as the dagger's)
	glm::vec3 grip (0.0f), tip (0.0f);
	if (bladeOf (bt.index) == Blade::Bayonet && qvr::axestick::pointLine (Ent (bt.blade).ed (), grip, tip))
		Con_Printf ("bayothrow: throw %d: the loose bayonet's point along the aim in the hand: cos %.2f (1 along it, -1 back)\n",
		            bt.index,
		            qdot (qbi::normalize (tip - grip), qbi::normalize (bt.aimAt - grip)));
	bt.frames = 0;
	bt.stepStart = G->time;
	bt.step = Step::Swing;
}

void swingFrame ()
{
	QCPP_VM ();
	if (bt.flat)
	{
		const int hold = static_cast<int> (charges[shotOf (bt.index)] * 72.0f);
		if (bt.frames == hold)
			Cbuf_AddText ("vr_mock_key b up\n");
		if (bt.frames < hold + 1)
			return;
	}
	else
	{
		if (bt.frames <= swingFrames)
		{
			const glm::vec3 at = bt.swingFrom + bt.swingDir * (bt.swingStep * static_cast<float> (bt.frames));
			char cmd[200];
			q_snprintf (cmd, sizeof (cmd), "vr_mock_hand_to main %g %g %g\n", at.x, at.y, at.z);
			Cbuf_AddText (cmd);
			return;
		}
		Cbuf_AddText ("-grabmain\n");
	}
	bt.frames = 0;
	bt.stepStart = G->time;
	bt.step = Step::Leave;
}

void leaveFrame ()
{
	QCPP_VM ();
	const Ent p (bt.player);
	if (bladeOf (bt.index) == Blade::Dagger)
	{
		if (p->weapon == 0.0f && G->vr_wpn_dropped != G->world)
			bt.blade = G->vr_wpn_dropped.ofs ();
		else if (bt.frames < leaveFrames)
			return;
	}
	else if (qc::VR_Carry_Held (p, handMain).ofs () == bt.blade && bt.frames < leaveFrames)
		return;
	const Ent b (bt.blade);
	if (!bt.blade || b.ed ()->free || (bladeOf (bt.index) == Blade::Bayonet && qc::VR_Carry_Held (p, handMain) == b) ||
	    (bladeOf (bt.index) == Blade::Dagger && p->weapon != 0.0f))
	{
		Con_Printf ("bayothrow: throw %d: the %s never left the hand\n",
		            bt.index,
		            bladeNames[static_cast<int> (bladeOf (bt.index))]);
		Tally& ty = bt.tally[static_cast<int> (bladeOf (bt.index))][static_cast<int> (targetOf (bt.index))];
		ty.throws++;
		startThrow (bt.index + 1);
		return;
	}
	const glm::vec3 want = bt.swingDir * (bt.swingStep * 72.0f);
	Con_Printf (
	    "bayothrow: throw %d (%s at %s): left at %.0f u/s (%.0f %.0f %.0f; the swing %.0f %.0f %.0f), its spin %.1f, from "
	    "%.0f %.0f %.0f at %.0f %.0f %.0f\n",
	    bt.index,
	    bladeNames[static_cast<int> (bladeOf (bt.index))],
	    targetNames[static_cast<int> (targetOf (bt.index))],
	    qbi::vlen (b->velocity),
	    b->velocity.x,
	    b->velocity.y,
	    b->velocity.z,
	    want.x,
	    want.y,
	    want.z,
	    qbi::vlen (b->vr_spin),
	    b->origin.x,
	    b->origin.y,
	    b->origin.z,
	    bt.aimAt.x,
	    bt.aimAt.y,
	    bt.aimAt.z);
	G->vr_wpn_dropped = G->world;
	bt.frames = 0;
	bt.stepStart = G->time;
	bt.step = Step::Fly;
}

void record (bool stuck, bool inTarget, bool carried)
{
	QCPP_VM ();
	const Blade blade = bladeOf (bt.index);
	const Target t = targetOf (bt.index);
	Tally& ty = bt.tally[static_cast<int> (blade)][static_cast<int> (t)];
	ty.throws++;
	ty.stuck += stuck ? 1 : 0;
	ty.inTarget += inTarget ? 1 : 0;
	ty.carried += carried ? 1 : 0;
	const Ent m (bt.target);
	const bool hurt = t == Target::Grunt && bt.target && !m.ed ()->free && m->health < bt.health0;
	ty.hurt += stuck && hurt ? 1 : 0;
	const Ent b (bt.blade);
	Con_Printf ("bayothrow: throw %d (%s at %s, %.1f m/s or %.2f s): stuck %d (kind %g, in #%d, the target #%d), in it %d, carried %d, hurt %d\n",
	            bt.index,
	            bladeNames[static_cast<int> (blade)],
	            targetNames[static_cast<int> (t)],
	            speeds[shotOf (bt.index)],
	            charges[shotOf (bt.index)],
	            stuck,
	            bt.blade && !b.ed ()->free ? b->vr_stick_kind : -1.0f,
	            bt.blade && !b.ed ()->free ? b->vr_stick_ent.ofs () : -1,
	            bt.target,
	            inTarget,
	            carried,
	            hurt);
	if (bt.blade && !b.ed ()->free)
		Con_Printf ("bayothrow:   it ended at %.0f %.0f %.0f (aimed at %.0f %.0f %.0f)\n",
		            b->origin.x,
		            b->origin.y,
		            b->origin.z,
		            bt.aimAt.x,
		            bt.aimAt.y,
		            bt.aimAt.z);
	startThrow (bt.index + 1);
}

void flyFrame ()
{
	QCPP_VM ();
	const Ent b (bt.blade);
	const bool alive = bt.blade && !b.ed ()->free;
	const bool stuck = alive && qc::VR_AxeStick_IsStuck (b) != 0.0f;
	if (!stuck && alive && bt.frames < flyFrames)
		return;
	const Target t = targetOf (bt.index);
	bool in = false;
	if (stuck && t == Target::Grunt)
		in = qc::VR_AxeStick_InMonster (b) != 0.0f;
	else if (stuck && t == Target::Crate)
		in = b->vr_stick_ent.ofs () == bt.target;
	else if (stuck)
		in = b->vr_stick_ent == G->world;
	if (stuck && in && t == Target::Crate)
	{
		// the crate moved sideways: the blade goes with it
		const Ent c (bt.target);
		bt.crateAt = c->origin;
		bt.bladeAt = b->origin;
		bi::makevectors (glm::vec3 (0.0f, Ent (bt.player)->v_angle.y, 0.0f));
		bi::setorigin (c, c->origin + G->v_right * crateShift);
		bt.stuck = true;
		bt.frames = 0;
		bt.stepStart = G->time;
		bt.step = Step::Carry;
		return;
	}
	record (stuck, in, false);
}

void carryFrame ()
{
	QCPP_VM ();
	if (bt.frames < carryFrames)
		return;
	const Ent b (bt.blade);
	const Ent c (bt.target);
	const bool alive = bt.blade && !b.ed ()->free;
	const glm::vec3 moved = c->origin - bt.crateAt;
	const glm::vec3 went = alive ? b->origin - bt.bladeAt : glm::vec3 (0.0f);
	const bool carried = alive && qc::VR_AxeStick_IsStuck (b) != 0.0f && qbi::vlen (moved) > 8.0f &&
	                     qbi::vlen (went - moved) < 4.0f;
	Con_Printf ("bayothrow: the crate moved %.1f, the blade %.1f (%.1f off it)\n",
	            qbi::vlen (moved),
	            qbi::vlen (went),
	            qbi::vlen (went - moved));
	record (true, true, carried);
}

void begin ()
{
	QCPP_VM ();
	qc::VR_Test_BeginFlags (Str::engine ("bayothrow"), 1.0f); // (VR_TEST_LOUD: seen with developer 0)
	bt.started = G->time;
	qvr::srvrandom::seedNow (randomSeed);
	bt.player = Ent (EDICT_TO_PROG (EDICT_NUM (1))).ofs ();
	const Ent p (bt.player);
	bt.flags0 = p->flags;
	bt.flat0 = p->vr_flatscreen;
	bt.flat = bt.flat0 != 0.0f;
	bt.embed0 = Cvar_VariableValue ("vr_embed");
	bt.stagger0 = Cvar_VariableValue ("vr_hit_stagger");
	bt.push0 = Cvar_VariableValue ("vr_melee_push");
	bt.debug0 = Cvar_VariableValue ("vr_debug_axestick");
	bt.home = p->origin;
	bi::makevectors (glm::vec3 (0.0f, p->v_angle.y, 0.0f));
	const glm::vec3 r = p->handpos - p->origin;
	bt.rest = glm::vec3 (qdot (r, G->v_forward), qdot (r, G->v_right), r.z);
	p.set (&qfields::flags, (float)((int)bt.flags0 | flGodNotarget));
	Cvar_Set ("vr_embed", "1");
	Cvar_Set ("vr_hit_stagger", "0");
	Cvar_Set ("vr_melee_push", "0");
	if (!bt.flat)
		Cbuf_AddText ("vr_mock_hand_to_absolute 1\nvr_mock_hand_glide 0\n");
	Con_Printf ("bayothrow: %s throws, %d of each blade at each target\n", bt.flat ? "flat" : "VR", perSet);
	G->vr_et_m = G->world;
	startThrow (0);
}
} // namespace

namespace qc
{
void VR_BayoThrowTest_Start ()
{
	bt = BayoThrowTest {};
	bt.started = game::glob<QG_VIEW> ().time;
	bt.step = Step::Waiting;
}

void VR_BayoThrowTest_Frame ()
{
	if (bt.step == Step::Idle)
		return;
	QCPP_VM ();
	if (bt.step == Step::Waiting)
	{
		if (svs.maxclients >= 1 && svs.clients[0].active && svs.clients[0].spawned)
		{
			const Ent was = G->self;
			G->self = Ent (EDICT_TO_PROG (EDICT_NUM (1)));
			begin ();
			G->self = was;
		}
		else if (G->time > bt.started + giveUp)
		{
			bt = BayoThrowTest {};
			Con_Printf ("bayothrow: 0 passed, 1 failed (timed out: no player in the game)\n");
		}
		return;
	}
	const Ent was = G->self;
	G->self = Ent (bt.player);
	bt.frames++;
	if (G->time > bt.stepStart + giveUp)
	{
		Con_Printf ("bayothrow: timed out at step %d, throw %d\n", (int)bt.step, bt.index);
		check (false, "timed out");
		finish ();
		G->self = was;
		return;
	}
	// the grunt stands where it settled (its AI's next think put off each frame: no walking, no taking up a thrown
	// dagger lying by it, as an armed humanoid does: agdrop)
	const Ent m (bt.target);
	if (targetOf (bt.index) == Target::Grunt && bt.target && !m.ed ()->free &&
	    (bt.step != Step::Setup || bt.frames > spawnAt + gruntSettle))
		m.set (&qfields::nextthink, G->time + 0.5f);
	if (bt.step == Step::Setup)
		setupFrame ();
	else if (bt.step == Step::Swing)
		swingFrame ();
	else if (bt.step == Step::Leave)
		leaveFrame ();
	else if (bt.step == Step::Fly)
		flyFrame ();
	else if (bt.step == Step::Carry)
		carryFrame ();
	G->self = was;
}
} // namespace qc

#endif
