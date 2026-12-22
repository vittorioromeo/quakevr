// vr_fgaim_test.cpp -- vr_pickup_test 26 to 31 (forcegrab3, 2026-12-17; gripgrab, 2026-12-20: 28 to 31): the force grab's aim, on vrtutorial's shelf kit
// (lesson 5's room: the health kit out of reach on the shelf in its north-east corner). His note, after a YouTuber's
// playthrough: the open palm should aim too, and the cone and the distance be a little more lenient.
//   26, synchronous: scripted hand poses, the main hand's fields set for one call of VR_Forcegrab_FindTarget each and
//       put back after. Each aim (vr_forcegrab_aim) at what only the other would pick: Finger takes it pointed at, not
//       faced by the palm; Palm the other way round, and not with the palm facing away. Pointing 19 and 35 degrees off
//       it and from farther back at the leniency's ends (vr_forcegrab_leniency 0.5, 1, 2; past them: held to them); the
//       hand past a wall of the room pointing at it (the wall between: not); then room 5's floor measured: from how many
//       of its spots the kit is in reach at the old and the new distance.
//       On a flat screen (flatAim): the view's aim from the eyes, its cone and distance by the leniency.
//   27, live (the mock headset): the player stood 170 units off the shelf, the main hand held up open, fingers up and
//       the palm to the kit (where it points misses it), the aim Palm, the trigger held and the hand flicked back: the kit flies to
//       the hand (a screenshot a third of the way). Ends on "fgaim live: N passed, M failed".
//   28, synchronous (gripgrab): vr_forcegrab_button's rules, the main hand's state set for VR_Forcegrab_HandFrame's calls.
//   29 to 31, live: 27's pull with the grip (vr_forcegrab_button 1): caught by the grip kept closed (29) or closed
//       again (30); a second kit in the hand's reach gripped instead (31).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/vr_carry.h"
#include "decls/vr_util.h"
#include "gview/vr_fgaim_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "../vr/tunables/vr_tunables_misc_f.hpp"

#ifdef QVR_TESTS

namespace
{
using game::Ent;
using game::Str;
namespace bi = game::bi;

constexpr int fldClassname = 28;
constexpr float mainHand = 1.0f;
constexpr int mainGrabbing = 8; // QVR_VRBITS0_MAINHAND_GRABBING
constexpr float degToRad = 0.0174532925f;
// room 5 (Misc/quakevr/maps/vrtutorial_gen.py R5) and its shelf kit's place
constexpr float roomX0 = 4432.0f, roomY0 = 960.0f, roomX1 = 4944.0f, roomY1 = 1472.0f;
constexpr float shelfKitX = 4896.0f, shelfKitY = 1440.0f;
constexpr float handOverFloor = 56.0f; // the arm raised at a shelf over the head (units: 2.13 m at 3.81 cm a unit)
constexpr float chestOverFloor = 40.0f; // a hand held out at chest height (1.52 m)
constexpr float standOff = 170.0f; // how far off the kit the hand stands (inside the old distance too)

// the tests' state (not saved: a test's run): the texts made, and the live test's steps
struct FgAimState
{
	char checkText[256] {};
	char cmdText[160] {};
	int step = 0;
	int frames = 0;
	int kind = 0; // 0 the trigger's pull (27), else the grip's: 1 kept closed, 2 closed again, 3 a near kit
	Ent kit {};
	Ent nearKit {};
	float launch = 0.0f, arrive = 0.0f, startDist = 0.0f, nearest = 0.0f;
	float aimWas = 0.0f; // vr_forcegrab_aim before the live test
};
FgAimState fa;

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

// the shelf kit: the item_health nearest the shelf's place (world: none within 48 units)
Ent shelfKit ()
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	Ent best = g.world;
	float bestD = 48.0f;
	for (Ent e = bi::find (g.world, fldClassname, Str::engine ("item_health")); e != g.world;
	     e = bi::find (e, fldClassname, Str::engine ("item_health")))
	{
		const float d = qbi::vlen (glm::vec3 (e->origin.x - shelfKitX, e->origin.y - shelfKitY, 0.0f));
		if (d < bestD)
		{
			best = e;
			bestD = d;
		}
	}
	return best;
}

// the floor's height under (x, y), traced down from `fromZ` (false: none, or in a wall)
bool floorUnder (float x, float y, float fromZ, float& z)
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	bi::traceline (glm::vec3 (x, y, fromZ), glm::vec3 (x, y, fromZ - 512.0f), 1.0f, g.world);
	if (g.trace_startsolid != 0.0f || g.trace_allsolid != 0.0f || g.trace_fraction >= 1.0f)
		return false;
	z = g.trace_endpos.z;
	return true;
}

// where the hand stands: `standOff` from the kit towards the room's middle, `handOverFloor` over the floor
bool standSpot (Ent kit, glm::vec3& spot, float& floorZ)
{
	const glm::vec3 mid ((roomX0 + roomX1) * 0.5f, (roomY0 + roomY1) * 0.5f, 0.0f);
	const glm::vec3 way = qbi::normalize (glm::vec3 (mid.x - kit->origin.x, mid.y - kit->origin.y, 0.0f));
	spot = glm::vec3 (kit->origin.x, kit->origin.y, 0.0f) + way * standOff;
	if (!floorUnder (spot.x, spot.y, kit->origin.z, floorZ))
		return false;
	spot.z = floorZ + handOverFloor;
	return true;
}

// whether the line from `from` reaches the kit's middle as VR_Forcegrab_FindTargetAlong's did before forcegrab3:
// walls only, ending within 8 units of it
bool middleSeen (glm::vec3 from, glm::vec3 centre, Ent self)
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	bi::traceline (from, centre, 1.0f, self);
	return qbi::vlen (g.trace_endpos - centre) <= 8.0f;
}

// The hand's angles (as makeforward/makevectors read them) whose forward is `fwd` and whose palm (the right
// controller's left: VR_Forcegrab_FindTarget's) faces nearest `palm`.
glm::vec3 handAngles (glm::vec3 fwd, glm::vec3 palm)
{
	glm::vec3 a = bi::vectoangles (fwd);
	a.x = -a.x; // (vectoangles' pitch is up; makevectors' down, v_angle's)
	float bestRoll = 0.0f, bestDot = -2.0f;
	for (int r = 0; r < 360; ++r)
	{
		a.z = (float)r;
		const float d = qdot (bi::makevectors (a).right * -1.0f, palm);
		if (d > bestDot)
		{
			bestDot = d;
			bestRoll = (float)r;
		}
	}
	a.z = bestRoll;
	return a;
}

void setCvar (const char* name, float value)
{
	char text[32];
	q_snprintf (text, sizeof text, "%g", value);
	bi::cvar_set (Str::engine (name), Str::engine (text));
}

// the player's force grab settings, put back by its destructor
struct FgSettings
{
	float button, aim, leniency;
	explicit FgSettings (Ent p)
	{
		QG_VIEW& g = game::glob<QG_VIEW> ();
		button = bi::clientpref (p, g.cvarh_vr_forcegrab_button);
		aim = bi::clientpref (p, g.cvarh_vr_forcegrab_aim);
		leniency = bi::clientpref (p, g.cvarh_vr_forcegrab_leniency);
	}
	FgSettings (const FgSettings&) = delete;
	FgSettings& operator= (const FgSettings&) = delete;
	~FgSettings ()
	{
		setCvar ("vr_forcegrab_button", button);
		setCvar ("vr_forcegrab_aim", aim);
		setCvar ("vr_forcegrab_leniency", leniency);
	}
};

// VR_Forcegrab_FindTarget for the main hand at `pos` turned `rot`, the aim the palm's or the fingers', as lenient as
// `lenient`; the player's own fields put back after
Ent aimFrom (Ent p, glm::vec3 pos, glm::vec3 rot, bool palm, float lenient = 1.0f)
{
	setCvar ("vr_forcegrab_aim", palm ? 1.0f : 0.0f);
	setCvar ("vr_forcegrab_leniency", lenient);
	const glm::vec3 oldPos = p->handpos, oldRot = p->handrot;
	p.set (&qfields::handpos, pos);
	p.set (&qfields::handrot, rot);
	const Ent picked = qc::VR_Forcegrab_FindTarget (p, mainHand);
	p.set (&qfields::handpos, oldPos);
	p.set (&qfields::handrot, oldRot);
	return picked;
}

// VR_Forcegrab_FindTarget for a flat screen's player whose eyes are at `eye`, looking along `rot`
Ent lookFrom (Ent p, glm::vec3 eye, glm::vec3 rot, float lenient)
{
	setCvar ("vr_forcegrab_leniency", lenient);
	const glm::vec3 oldPos = p->headpos, oldRot = p->v_angle;
	p.set (&qfields::headpos, eye);
	p.set (&qfields::v_angle, rot);
	const Ent picked = qc::VR_Forcegrab_FindTarget (p, mainHand);
	p.set (&qfields::headpos, oldPos);
	p.set (&qfields::v_angle, oldRot);
	return picked;
}

const char* nameOf (Ent e)
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	return e == g.world ? "nothing" : e->classname.c_str ();
}

void checkPick (bool wantKit, Ent kit, Ent picked, const char* what)
{
	q_snprintf (fa.checkText,
	            sizeof fa.checkText,
	            "%s: %s (%s)",
	            what,
	            picked == kit ? "the kit taken" : "the kit not taken",
	            nameOf (picked));
	check ((picked == kit) == wantKit, fa.checkText);
}

// 26 on a flat screen: 200 units and 15 degrees as made (vr_forcegrab_flat_distance, _cone), times the leniency
void flatAim (Ent self, Ent kit, glm::vec3 eye)
{
	const glm::vec3 centre = qc::VR_Forcegrab_Centre (kit);
	const glm::vec3 aim = qbi::normalize (centre - eye);
	const glm::vec3 side = qbi::normalize (glm::vec3 (aim.y, -aim.x, 0.0f));
	const auto look = [&] (float degrees)
	{
		const float off = degrees * degToRad;
		return handAngles (aim * qbi::cos (off) + side * qbi::sin (off), glm::vec3 (0.0f, 0.0f, -1.0f));
	};
	const glm::vec3 at = look (0.0f), off12 = look (12.0f), off22 = look (22.0f), off40 = look (40.0f);
	const glm::vec3 nearer = centre - aim * 90.0f, farther = centre - aim * 230.0f;
	checkPick (true, kit, lookFrom (self, eye, at, 1.0f), "looking at the kit");
	checkPick (true, kit, lookFrom (self, eye, off12, 1.0f), "looking 12 degrees off it");
	checkPick (false, kit, lookFrom (self, eye, off22, 1.0f), "looking 22 degrees off it");
	checkPick (true, kit, lookFrom (self, eye, off22, 2.0f), "looking 22 degrees off it, the leniency 2");
	checkPick (false, kit, lookFrom (self, eye, off40, 9.0f), "looking 40 degrees off it, a leniency of 9 (held to 2)");
	checkPick (false, kit, lookFrom (self, eye, at, 0.5f), "looking at it, the leniency 0.5: out of reach");
	checkPick (true, kit, lookFrom (self, nearer, at, 0.5f), "looking at it from 90 units, the leniency 0.5");
	checkPick (false, kit, lookFrom (self, nearer, off12, 0.5f), "12 degrees off it from 90 units, the leniency 0.5");
	checkPick (false, kit, lookFrom (self, farther, at, 1.0f), "looking at it from 230 units");
	checkPick (true, kit, lookFrom (self, farther, at, 2.0f), "looking at it from 230 units, the leniency 2");
}

void mockGrip (bool closed)
{
	bi::localcmd (
	    Str::engine (closed ? "+grabright\nvr_mock_button main grip 1\n" : "-grabright\nvr_mock_button main grip 0\n"));
}

// the main hand's state as the force grab reads it, put back by its destructor
struct MainHandState
{
	Ent p {};
	glm::vec3 pos, rot, vel, avel;
	float bits, trigger, hotspot, grabbed, released;
	explicit MainHandState (Ent player) :
	    p (player),
	    pos (p->handpos),
	    rot (p->handrot),
	    vel (p->handvel),
	    avel (p->handavel),
	    bits (p->vrbits0),
	    trigger (p->button0),
	    hotspot (p->mainhand_hotspot),
	    grabbed (p->mainhand_lastgrabtime),
	    released (p->mainhand_lastreleasetime)
	{
	}
	MainHandState (const MainHandState&) = delete;
	MainHandState& operator= (const MainHandState&) = delete;
	~MainHandState ()
	{
		p.set (&qfields::handpos, pos);
		p.set (&qfields::handrot, rot);
		p.set (&qfields::handvel, vel);
		p.set (&qfields::handavel, avel);
		p.set (&qfields::vrbits0, bits);
		p.set (&qfields::button0, trigger);
		p.set (&qfields::mainhand_hotspot, hotspot);
		p.set (&qfields::mainhand_lastgrabtime, grabbed);
		p.set (&qfields::mainhand_lastreleasetime, released);
	}
};

void liveEnd (Ent p)
{
	(void)p;
	bi::localcmd (Str::engine ("vr_mock_button main trigger 0\n"));
	mockGrip (false);
	setCvar ("vr_forcegrab_aim", fa.aimWas);
	fa.step = 0;
	qc::VR_Test_Verdict ();
}
} // namespace

namespace qc
{
void VR_FgAimTest_Run (Ent self)
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	qc::VR_Test_BeginFlags (Str::engine ("fgaim"), 1.0f); // (loud: its lines printed)
	const Ent kit = shelfKit ();
	glm::vec3 hand;
	float floorZ = 0.0f;
	if (kit == g.world || !standSpot (kit, hand, floorZ))
	{
		check (false, "vrtutorial's shelf kit and the floor before it (map vrtutorial)");
		qc::VR_Test_Verdict ();
		return;
	}
	const FgSettings put (self);
	if (qc::VR_FlatPlay (self) != 0.0f)
	{
		flatAim (self, kit, hand);
		qc::VR_Test_Verdict ();
		return;
	}
	const glm::vec3 centre = qc::VR_Forcegrab_Centre (kit);
	const glm::vec3 aim = qbi::normalize (centre - hand);
	const glm::vec3 worldUp (0.0f, 0.0f, 1.0f);
	const glm::vec3 up = qbi::normalize (worldUp - aim * qdot (worldUp, aim)); // (square to the aim)
	const glm::vec3 side = qbi::normalize (glm::vec3 (aim.y, -aim.x, 0.0f)); // (level, square to the aim)
	Con_Printf ("fgaim: the hand %.0f units off the kit, the cone %g degrees, the distance %g units, the leniency %g to %g\n",
	            qbi::vlen (centre - hand),
	            qvr::vr_forcegrab_cone.value,
	            qvr::vr_forcegrab_distance.value,
	            qvr::vr_forcegrab_lenient_least.value,
	            qvr::vr_forcegrab_lenient_most.value);
	bi::traceline (hand, centre, 1.0f, self);
	Con_Printf ("fgaim: the kit at %.0f %.0f %.0f, its centre %.0f %.0f %.0f; the hand's line to it ends %.0f short (%s)\n",
	            kit->origin.x,
	            kit->origin.y,
	            kit->origin.z,
	            centre.x,
	            centre.y,
	            centre.z,
	            qbi::vlen (centre - g.trace_endpos),
	            nameOf (g.trace_ent));
	Con_Printf ("fgaim: the kit's box %.1f %.1f %.1f .. %.1f %.1f %.1f, the hand at %.0f %.0f %.0f over the floor at %.0f\n",
	            kit->absmin.x,
	            kit->absmin.y,
	            kit->absmin.z,
	            kit->absmax.x,
	            kit->absmax.y,
	            kit->absmax.z,
	            hand.x,
	            hand.y,
	            hand.z,
	            floorZ);

	// the poses' own sanity: makeforward of each pose's angles is its forward
	const glm::vec3 palmUp = handAngles (up, aim);
	check (qdot (bi::makevectors (palmUp).forward, up) > 0.999f && qdot (bi::makevectors (palmUp).right * -1.0f, aim) > 0.99f,
	       "the open-palm pose: the fingers up, the palm to the kit");

	const glm::vec3 pointing = handAngles (aim, side);
	checkPick (true, kit, aimFrom (self, hand, pointing, false), "Finger: pointing at the kit");
	checkPick (false, kit, aimFrom (self, hand, palmUp, false), "Finger: an open palm facing the kit, the fingers up");
	checkPick (true, kit, aimFrom (self, hand, palmUp, true), "Palm: an open palm facing the kit, the fingers up");
	checkPick (false, kit, aimFrom (self, hand, pointing, true), "Palm: pointing at the kit, the palm to its side");
	checkPick (false, kit, aimFrom (self, hand, handAngles (up, aim * -1.0f), true), "Palm: the palm facing away, the fingers up");

	// the leniency: how far off the aim (the palm down, square to it)
	const auto skewed = [&] (float degrees)
	{
		const float off = degrees * degToRad;
		return handAngles (aim * qbi::cos (off) + side * qbi::sin (off), up * -1.0f);
	};
	const glm::vec3 skew19 = skewed (19.0f), skew35 = skewed (35.0f), skew50 = skewed (50.0f);
	checkPick (true, kit, aimFrom (self, hand, skew19, false), "pointing 19 degrees off the kit");
	checkPick (false, kit, aimFrom (self, hand, skew35, false), "pointing 35 degrees off the kit");
	checkPick (true, kit, aimFrom (self, hand, skew35, false, 2.0f), "pointing 35 degrees off it, the leniency 2");
	checkPick (false, kit, aimFrom (self, hand, skew50, false, 9.0f), "pointing 50 degrees off it, a leniency of 9 (held to 2)");
	// ... and how far: 170 units on the level is past half the distance, nearer is not
	checkPick (false, kit, aimFrom (self, hand, pointing, false, 0.5f), "pointing at the kit, the leniency 0.5: out of reach");
	checkPick (false, kit, aimFrom (self, hand, pointing, false, 0.0f), "pointing at the kit, a leniency of 0 (held to 0.5)");
	const glm::vec3 nearer = centre - aim * 110.0f;
	checkPick (true, kit, aimFrom (self, nearer, pointing, false, 0.5f), "pointing at it from 110 units, the leniency 0.5");
	checkPick (false, kit, aimFrom (self, nearer, skew19, false, 0.5f), "19 degrees off it from 110 units, the leniency 0.5");
	setCvar ("vr_forcegrab_leniency", 1.0f);

	// a wall between: the hand in the open past one of room 5's walls round the kit (the first way, east, north, west,
	// south, whose wall has air 24 units past it), pointing at the kit through the wall
	bool walled = false;
	const glm::vec3 ways[4] = {glm::vec3 (1.0f, 0.0f, 0.0f),
	                           glm::vec3 (0.0f, 1.0f, 0.0f),
	                           glm::vec3 (-1.0f, 0.0f, 0.0f),
	                           glm::vec3 (0.0f, -1.0f, 0.0f)};
	for (const glm::vec3& way : ways)
	{
		const glm::vec3 from (centre.x, centre.y, centre.z + 8.0f);
		bi::traceline (from, from + way * 512.0f, 1.0f, self);
		if (g.trace_fraction >= 1.0f)
			continue;
		const glm::vec3 wallNear = g.trace_endpos;
		bi::traceline (wallNear + way * 256.0f, wallNear, 1.0f, self);
		if (g.trace_startsolid != 0.0f || g.trace_fraction >= 1.0f)
			continue;
		const glm::vec3 past = g.trace_endpos + way * 24.0f;
		bi::traceline (g.trace_endpos + way * 1.0f, past, 1.0f, self);
		if (g.trace_fraction < 1.0f || qbi::vlen (past - centre) > 200.0f)
			continue;
		walled = true;
		q_snprintf (fa.checkText,
		            sizeof fa.checkText,
		            "past the wall %.0f units off, pointing at the kit through it",
		            qbi::vlen (wallNear - from));
		checkPick (false, kit, aimFrom (self, past, handAngles (qbi::normalize (centre - past), worldUp), false), fa.checkText);
		break;
	}
	check (walled, "a wall round the kit with air past it, the kit in reach of it");

	// room 5's floor: from how many spots (16 units apart) the kit is in reach, aimed at straight: the old rules (200
	// units, its middle seen) and the new (VR_Forcegrab_FindTargetAlong itself), the hand at chest height and raised
	int spots = 0, oldChest = 0, newChest = 0, oldRaised = 0, newRaised = 0;
	for (float y = roomY0 + 8.0f; y < roomY1; y += 16.0f)
	{
		for (float x = roomX0 + 8.0f; x < roomX1; x += 16.0f)
		{
			float z = 0.0f;
			if (!floorUnder (x, y, kit->origin.z - 8.0f, z))
				continue;
			++spots;
			for (int raised = 0; raised < 2; ++raised)
			{
				const glm::vec3 from (x, y, z + (raised ? handOverFloor : chestOverFloor));
				const bool was = middleSeen (from, centre, self) && qbi::vlen (centre - from) <= 200.0f;
				const bool now = qc::VR_Forcegrab_FindTargetAlong (self, from, qbi::normalize (centre - from)) == kit;
				(raised ? oldRaised : oldChest) += was;
				(raised ? newRaised : newChest) += now;
			}
		}
	}
	const float share = 100.0f / (float)(spots > 0 ? spots : 1);
	Con_Printf ("fgaim: room 5's floor, %d spots; the kit in reach by the old rules / the new:\n", spots);
	Con_Printf ("fgaim:   the hand at chest height %d (%.0f%%) / %d (%.0f%%)\n",
	            oldChest,
	            (float)oldChest * share,
	            newChest,
	            (float)newChest * share);
	Con_Printf ("fgaim:   the hand raised %d (%.0f%%) / %d (%.0f%%)\n",
	            oldRaised,
	            (float)oldRaised * share,
	            newRaised,
	            (float)newRaised * share);
	check (spots > 100 && newRaised > oldRaised * 2 && newChest >= oldChest,
	       "room 5's floor measured: far more of it in reach by the new rules");
	qc::VR_Test_Verdict ();
}

// 28: every case starts with the open hand pointing at the shelf kit (`open`), then its grip or trigger.
void VR_FgButtonTest_Run (Ent self)
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	qc::VR_Test_BeginFlags (Str::engine ("fgbutton"), 1.0f);
	const Ent kit = shelfKit ();
	glm::vec3 hand;
	float floorZ = 0.0f;
	if (kit == g.world || !standSpot (kit, hand, floorZ))
	{
		check (false, "vrtutorial's shelf kit and the floor before it (map vrtutorial)");
		qc::VR_Test_Verdict ();
		return;
	}
	const FgSettings put (self);
	setCvar ("vr_forcegrab_aim", 0.0f);
	setCvar ("vr_forcegrab_leniency", 1.0f);
	constexpr int climbing = 65536; // QVR_VRBITS0_MAINHAND_CLIMBING
	constexpr float hipHolster = 5.0f; // a holster's hotspot
	constexpr float longAgo = 10.0f;
	const glm::vec3 aim = qbi::normalize (qc::VR_Forcegrab_Centre (kit) - hand);
	const glm::vec3 atKit = handAngles (aim, glm::vec3 (0.0f, 0.0f, -1.0f));
	const MainHandState hands (self);
	const int bitsOpen = (int)self->vrbits0 & ~(mainGrabbing | climbing);
	const auto frame = [&] { qc::VR_Forcegrab_HandFrame (self, mainHand); };
	const auto grip = [&] (bool closed, float ago)
	{
		self.set (&qfields::vrbits0, (float)(closed ? bitsOpen | mainGrabbing : bitsOpen));
		self.set (&qfields::mainhand_lastgrabtime, g.time - ago);
	};
	const auto trigger = [&] (bool held) { self.set (&qfields::button0, held ? 1.0f : 0.0f); };
	const auto open = [&]
	{
		self.set (&qfields::handpos, hand);
		self.set (&qfields::handrot, atKit);
		self.set (&qfields::handvel, glm::vec3 (0.0f));
		self.set (&qfields::handavel, glm::vec3 (0.0f));
		self.set (&qfields::mainhand_hotspot, 0.0f);
		grip (false, longAgo);
		trigger (false);
		frame ();
		frame (); // (what it waited for let go of, then its target)
	};
	// the squeeze, then the same a moment later: the lock's time
	const auto squeeze = [&]
	{
		grip (true, 0.0f);
		frame ();
		grip (true, 0.06f);
		frame ();
	};
	const auto locked = [&] { return self->mainhand_fglocked != 0.0f && self->mainhand_fgtarget == kit; };
	const auto idle = [&] { return self->mainhand_fglocked == 0.0f && self->mainhand_fgtarget == g.world; };
	const auto say = [&] (bool ok, int mode, const char* what)
	{
		q_snprintf (fa.checkText, sizeof fa.checkText, "button %d: %s", mode, what);
		check (ok, fa.checkText);
	};
	for (int mode = 0; mode < 2; ++mode)
	{
		const bool byGrip = mode == 1, byTrigger = mode == 0;
		setCvar ("vr_forcegrab_button", (float)mode);
		open ();
		say (self->mainhand_fgtarget == kit && self->mainhand_fglocked == 0.0f, mode, "the open hand points at the kit");
		trigger (true);
		frame ();
		say (locked () == byTrigger, mode, byTrigger ? "the trigger locks on" : "the trigger does nothing");
		say ((qc::VR_Hand_Free (self, mainHand, 0.0f) == 0.0f) == byTrigger, mode, "a hand locked on by its trigger is busy");
		trigger (false);
		frame ();
		say (self->mainhand_fglocked == 0.0f && kit->fg_state == 0.0f, mode, "the trigger let go without a flick: nothing");

		open ();
		grip (true, 0.0f);
		frame ();
		say (self->mainhand_fglocked == 0.0f, mode, "the squeeze itself: not locked yet (what is near comes first)");
		grip (true, 0.06f);
		frame ();
		say (locked () == byGrip, mode, byGrip ? "the squeeze locks on" : "the grip does nothing");
		if (!byGrip)
		{
			continue;
		}
		say (qc::VR_Hand_Free (self, mainHand, 0.0f) != 0.0f, mode, "... the hand still free for what comes into its reach");
		grip (false, 0.2f);
		frame ();
		say (self->mainhand_fglocked == 0.0f && kit->fg_state == 0.0f, mode, "let go without a flick: nothing");

		// the open palm facing the kit, the fingers up, the aim Palm: the squeeze keeps its aim
		setCvar ("vr_forcegrab_aim", 1.0f);
		open ();
		const glm::vec3 worldUp (0.0f, 0.0f, 1.0f);
		self.set (&qfields::handrot, handAngles (qbi::normalize (worldUp - aim * qdot (worldUp, aim)), aim));
		frame ();
		squeeze ();
		say (locked (), mode, "the palm's aim: the squeeze locks on");
		setCvar ("vr_forcegrab_aim", 0.0f);

		// a grip closed on nothing, then swept over the kit
		open ();
		self.set (&qfields::handrot, handAngles (aim * -1.0f, worldUp));
		frame ();
		squeeze ();
		self.set (&qfields::handrot, atKit);
		grip (true, 0.3f);
		frame ();
		frame ();
		say (idle (), mode, "a grip held, swept over the kit: nothing");

		open ();
		self.set (&qfields::mainhand_hotspot, hipHolster);
		squeeze ();
		say (idle (), mode, "the squeeze at a holster: the holster's");
		self.set (&qfields::mainhand_hotspot, 0.0f);
		frame ();
		say (idle (), mode, "... out of it, still closed: nothing");

		open ();
		grip (true, 0.0f);
		self.set (&qfields::vrbits0, (float)(bitsOpen | climbing)); // (a hold hides its grip: vr_climb.cpp hideHeldGrips)
		frame ();
		squeeze ();
		say (idle (), mode, "a grip that climbed, still closed after: nothing");
		open ();
		squeeze ();
		say (locked (), mode, "... opened and closed again: locks on");

		// held by the body's grip: the hand busy while the squeeze is fresh, then free with the grip still closed
		open ();
		qc::VR_Hand_Busy (self, mainHand, g.AID_PLASMA_, g.world, Str::engine ("test")); // (VR_HOLD_FLASHLIGHT)
		squeeze ();
		qc::VR_Hand_Unbusy (self, mainHand, g.AID_PLASMA_, Str::engine ("test"));
		squeeze ();
		say (idle (), mode, "the squeeze that took the flashlight, the hand free again: nothing");

		// a punch: the closed hand thrust at the kit
		open ();
		self.set (&qfields::handvel, aim * 2.5f);
		squeeze ();
		self.set (&qfields::handvel, aim * -2.5f);
		frame ();
		frame ();
		say (idle () && kit->fg_state == 0.0f, mode, "a punch and its way back: no pull");
		open ();
		squeeze ();
		self.set (&qfields::handvel, aim * 2.5f);
		frame ();
		self.set (&qfields::handvel, aim * -2.5f);
		frame ();
		say (idle () && kit->fg_state == 0.0f, mode, "a punch after the lock: no pull");

		// a fist drawn back after the lock, then the punch
		open ();
		squeeze ();
		self.set (&qfields::handvel, glm::vec3 (aim.x, aim.y, 0.0f) * -2.5f);
		frame ();
		frame ();
		say (locked () && kit->fg_state == 0.0f, mode, "a fist drawn back: no pull");
		self.set (&qfields::handvel, aim * 3.0f);
		frame ();
		self.set (&qfields::handvel, glm::vec3 (0.0f, 0.0f, 2.0f));
		frame ();
		say (idle () && kit->fg_state == 0.0f, mode, "... and its punch: no pull, nor after it");
	}
	// what is a flick, by each button (the motion alone: nothing flies)
	{
		const glm::vec3 worldUp (0.0f, 0.0f, 1.0f);
		const glm::vec3 level = qbi::normalize (glm::vec3 (aim.x, aim.y, 0.0f));
		const glm::vec3 side (level.y, -level.x, 0.0f); // (to the right)
		const glm::vec3 fistAt = handAngles (level, side); // (the knuckles at it, the palm in)
		const glm::vec3 palmAt = handAngles (worldUp, level);
		const glm::vec3 tipsUp = side * degToRad; // (the fingers up, 1 degree/s; 0.71 of it counts, along the pull)
		struct Motion
		{
			const char* what;
			glm::vec3 rot, vel, avel;
			bool byTrigger, byGrip;
		};
		const glm::vec3 still (0.0f);
		const Motion motions[] =
		    {{"a fist drawn straight back", fistAt, level * -2.5f, still, true, false},
		     {"a fist drawn back, rising 20 degrees", fistAt, level * -2.35f + worldUp * 0.86f, still, true, false},
		     {"a fist drawn back and down", fistAt, level * -3.0f + worldUp * -0.8f, still, true, false},
		     {"a fist drawn back to the side (a hook)", fistAt, level * -2.0f + side * 2.0f, still, true, false},
		     {"a fist drawn back, the wrist at 450 degrees/s", fistAt, level * -2.5f, tipsUp * 450.0f, true, false},
		     {"a hand drawn back with a sharp wrist", fistAt, level * -1.5f, tipsUp * 800.0f, true, true},
		     {"the hand up", fistAt, worldUp * 2.0f, still, true, true},
		     {"the hand up and back, 45 degrees", fistAt, level * -1.5f + worldUp * 1.5f, still, true, true},
		     {"the wrist alone", fistAt, still, tipsUp * 450.0f, true, true},
		     {"the open palm's hand drawn back", palmAt, level * -2.5f, still, true, true}};
		for (int mode = 0; mode < 2; ++mode)
		{
			setCvar ("vr_forcegrab_button", (float)mode);
			for (const Motion& m : motions)
			{
				open ();
				self.set (&qfields::handrot, m.rot);
				self.set (&qfields::handvel, m.vel);
				self.set (&qfields::handavel, m.avel);
				const bool want = mode == 1 ? m.byGrip : m.byTrigger;
				const bool flick = qc::VR_Forcegrab_Flicked (self, mainHand, kit) != 0.0f;
				q_snprintf (fa.checkText, sizeof fa.checkText, "button %d: %s: %s", mode, m.what, want ? "a flick" : "no flick");
				check (flick == want, fa.checkText);
			}
		}
	}
	// the flick, last (the kit flies): the grip's
	open ();
	squeeze ();
	self.set (&qfields::handvel, aim * -1.0f + glm::vec3 (0.0f, 0.0f, 2.0f));
	frame ();
	say (kit->fg_state == 1.0f && kit->fg_hand == mainHand, 1, "the flick: the kit flies");
	say (qc::VR_Forcegrab_CanCatch (self, mainHand, g.time + 5.0f) != 0.0f, 1, "the grip that pulled it, kept closed, catches");
	grip (false, longAgo);
	frame ();
	grip (true, longAgo);
	frame ();
	say (qc::VR_Forcegrab_CanCatch (self, mainHand, g.time) == 0.0f, 1, "opened and closed long before it arrives: no catch");
	grip (true, 0.1f);
	say (qc::VR_Forcegrab_CanCatch (self, mainHand, g.time) != 0.0f, 1, "closed again as it arrives: catches");
	qc::VR_Forcegrab_Miss (kit);
	qc::VR_Forcegrab_Restore (kit);
	qc::VR_Forcegrab_Reset (self);
	qc::VR_Test_Verdict ();
}

void VR_FgAimTest_Start (Ent self, int kind)
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	qc::VR_Test_BeginFlags (Str::engine ("fgaim live"), 1.0f);
	fa.kind = kind;
	fa.aimWas = bi::clientpref (self, g.cvarh_vr_forcegrab_aim);
	const Ent kit = shelfKit ();
	glm::vec3 hand;
	float floorZ = 0.0f;
	if (kit == g.world || !standSpot (kit, hand, floorZ))
	{
		check (false, "vrtutorial's shelf kit and the floor before it (map vrtutorial)");
		qc::VR_Test_Verdict ();
		return;
	}
	const glm::vec3 centre = qc::VR_Forcegrab_Centre (kit);
	const glm::vec3 to = centre - hand;
	const float yaw = bi::atan2 (to.y, to.x) / degToRad;
	self.set (&qfields::velocity, glm::vec3 (0.0f));
	bi::setorigin (self, glm::vec3 (hand.x, hand.y, floorZ - self->mins.z + 1.0f));
	self.set (&qfields::angles, glm::vec3 (0.0f, yaw, 0.0f));
	self.set (&qfields::v_angle, glm::vec3 (0.0f, yaw, 0.0f));
	self.set (&qfields::fixangle, 1.0f);
	// the main hand held out open: the fingers up, the palm to the kit (vr_mock_hand: pitch up, roll right side up;
	// pitch 90 and roll 90 stand the fingers up with the palm forward, more pitch tips the palm up to the shelf)
	const float rise = bi::atan2 (to.z, qbi::vlen (glm::vec3 (to.x, to.y, 0.0f))) / degToRad;
	q_snprintf (fa.cmdText, sizeof fa.cmdText, "vr_mock_look -12 -8\nvr_mock_hand main 0.3 1.9 -0.55 %.0f 0 90\n", 90.0f + rise);
	bi::localcmd (Str::engine (fa.cmdText));
	setCvar ("vr_forcegrab_aim", 1.0f); // (the palm's; put back by liveEnd)
	fa.kit = kit;
	fa.startDist = qbi::vlen (to);
	fa.nearest = fa.startDist;
	fa.frames = 0;
	fa.step = 1;
	Con_Printf ("fgaim live: stood %.0f units off the shelf kit, the palm tipped up %.0f degrees\n", fa.startDist, rise);
}

void VR_FgAimTest_Frame ()
{
	if (fa.step == 0)
		return;
	QG_VIEW& g = game::glob<QG_VIEW> ();
	const Ent p = qc::VR_Player ();
	if (p == g.world)
		return;
	++fa.frames;
	if (fa.step == 1)
	{
		// the hand in place: its open palm aims at the kit, its pointing line does not
		const Ent picked = qc::VR_Forcegrab_FindTarget (p, mainHand);
		if (picked == fa.kit && fa.frames >= 10)
		{
			const Ent pointed = qc::VR_Forcegrab_FindTargetAlong (p, p->handpos, bi::makevectors (p->handrot).forward);
			check (true, "the open palm aims at the shelf kit");
			q_snprintf (fa.checkText, sizeof fa.checkText, "where the fingers point misses it (%s)", nameOf (pointed));
			check (pointed != fa.kit, fa.checkText);
			if (fa.kind == 3)
			{
				// another kit of the map, put in the hand's reach
				fa.nearKit = bi::find (g.world, fldClassname, Str::engine ("item_health"));
				if (fa.nearKit == fa.kit)
					fa.nearKit = bi::find (fa.nearKit, fldClassname, Str::engine ("item_health"));
				const glm::vec3 off = p->handpos - qc::VR_Forcegrab_Centre (fa.nearKit);
				fa.nearKit.set (&qfields::velocity, glm::vec3 (0.0f));
				bi::setorigin (fa.nearKit, fa.nearKit->origin + off);
			}
			if (fa.kind == 0)
				bi::localcmd (Str::engine ("vr_mock_button main trigger 1\n"));
			else
				mockGrip (true);
			fa.step = fa.kind == 3 ? 6 : 2;
			fa.frames = 0;
		}
		else if (fa.frames > 300)
		{
			check (false, "the open palm aims at the shelf kit within 300 frames");
			liveEnd (p);
		}
		return;
	}
	if (fa.step == 2)
	{
		// the trigger (or the grip) held on it: then the flick, the hand back 0.25 m and up 0.1 m
		if (qc::VR_Forcegrab_GetTarget (p, mainHand) == fa.kit && (fa.kind == 0 || p->mainhand_fglocked != 0.0f))
		{
			const float rise = bi::atan2 (qc::VR_Forcegrab_Centre (fa.kit).z - p->handpos.z,
			                              qbi::vlen (glm::vec3 (fa.kit->origin.x - p->handpos.x,
			                                                    fa.kit->origin.y - p->handpos.y,
			                                                    0.0f))) /
			                   degToRad;
			q_snprintf (fa.cmdText, sizeof fa.cmdText, "vr_mock_hand main 0.3 2.0 -0.3 %.0f 0 90\n", 90.0f + rise);
			bi::localcmd (Str::engine (fa.cmdText));
			fa.step = 3;
			fa.frames = 0;
		}
		else if (fa.frames > 100)
		{
			check (false, "the button held: the kit the hand's force grab target");
			liveEnd (p);
		}
		return;
	}
	if (fa.step == 6)
	{
		// (31) the near kit in the hand, the shelf's not locked on nor pulled, for half a second
		if (p->mainhand_fglocked != 0.0f || fa.kit->fg_state != 0.0f)
		{
			check (false, "a kit in the hand's reach gripped: the shelf kit left alone");
			liveEnd (p);
		}
		else if (fa.frames > 36)
		{
			check (qc::VR_Carry_Held (p, mainHand) == fa.nearKit, "a kit in the hand's reach gripped: it is in the hand");
			check (true, "... the shelf kit left alone");
			liveEnd (p);
		}
		return;
	}
	if (fa.step == 3)
	{
		if (fa.kit->fg_arrive > g.time)
		{
			check (true, "the flick back: the kit flies to the hand");
			fa.launch = g.time;
			fa.arrive = fa.kit->fg_arrive;
			if (fa.kind == 2)
				mockGrip (false); // (closed again as it arrives, below)
			fa.step = 4;
			fa.frames = 0;
		}
		else if (fa.frames > 100)
		{
			check (false, "the flick back: the kit flies to the hand within 100 frames");
			liveEnd (p);
		}
		return;
	}
	{
		const float d = qbi::vlen (qc::VR_Forcegrab_Centre (fa.kit) - p->handpos);
		fa.nearest = d < fa.nearest ? d : fa.nearest;
	}
	if (fa.step == 5 && fa.kind == 2 && g.time >= fa.arrive - 0.1f)
	{
		mockGrip (true);
		fa.kind = 1; // (from here as the grip kept closed)
	}
	if (fa.step == 4 && g.time >= fa.launch + (fa.arrive - fa.launch) * 0.35f)
	{
		bi::localcmd (Str::engine ("screenshot\n"));
		fa.step = 5;
		return;
	}
	if (fa.step == 5 && g.time >= fa.arrive + 0.1f)
	{
		q_snprintf (fa.checkText,
		            sizeof fa.checkText,
		            "the kit reached the hand: %.0f units from it at the nearest (from %.0f)",
		            fa.nearest,
		            fa.startDist);
		check (fa.nearest < 24.0f, fa.checkText);
		if (fa.kind != 0)
			check (qc::VR_Carry_Held (p, mainHand) == fa.kit, "the kit caught: in the hand");
		liveEnd (p);
	}
}
} // namespace qc

#endif // QVR_TESTS
