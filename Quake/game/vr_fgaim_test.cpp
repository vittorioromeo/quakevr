// vr_fgaim_test.cpp -- vr_pickup_test 26, 27 (forcegrab3, 2026-12-17): the force grab's aim, on vrtutorial's shelf kit
// (lesson 5's room: the health kit out of reach on the shelf in its north-east corner). His note, after a YouTuber's
// playthrough: the open palm should aim too, and the cone and the distance be a little more lenient.
//   26, synchronous: scripted hand poses, the main hand's fields set for one call of VR_Forcegrab_FindTarget each and
//       put back after: pointing at the kit (taken), the open palm facing it, the fingers up (taken), the palm facing
//       away (not), the palm facing it with the grip held (not: an open hand only), pointing 4 degrees past the old
//       15-degree cone (taken; at 15 not), the hand past a wall of the room pointing at it (the wall between: not);
//       then room 5's floor measured: from how many of its spots the kit is in reach at the old and the new distance.
//   27, live (the mock headset): the player stood 170 units off the shelf, the main hand held up open, fingers up and
//       the palm to the kit (where it points misses it), the trigger held and the hand flicked back: the kit flies to
//       the hand (a screenshot a third of the way). Ends on "fgaim live: N passed, M failed".
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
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
constexpr float standOff = 170.0f;     // how far off the kit the hand stands (inside the old distance too)

// the tests' state (not saved: a test's run): the texts made, and the live test's steps
struct FgAimState
{
	char checkText[256] {};
	char cmdText[160] {};
	int step = 0;
	int frames = 0;
	Ent kit {};
	float launch = 0.0f, arrive = 0.0f, startDist = 0.0f, nearest = 0.0f;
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

// VR_Forcegrab_FindTarget for the main hand at `pos` turned `rot` (with the grip held: `grip`), the player's own
// fields put back after
Ent aimFrom (Ent p, glm::vec3 pos, glm::vec3 rot, bool grip)
{
	const glm::vec3 oldPos = p->handpos, oldRot = p->handrot;
	const float oldBits = p->vrbits0;
	p.set (&qfields::handpos, pos);
	p.set (&qfields::handrot, rot);
	p.set (&qfields::vrbits0, (float)(grip ? ((int)oldBits | mainGrabbing) : ((int)oldBits & ~mainGrabbing)));
	const Ent picked = qc::VR_Forcegrab_FindTarget (p, mainHand);
	p.set (&qfields::handpos, oldPos);
	p.set (&qfields::handrot, oldRot);
	p.set (&qfields::vrbits0, oldBits);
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


void liveEnd (Ent p)
{
	(void)p;
	bi::localcmd (Str::engine ("vr_mock_button main trigger 0\n"));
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
	const glm::vec3 centre = qc::VR_Forcegrab_Centre (kit);
	const glm::vec3 aim = qbi::normalize (centre - hand);
	const glm::vec3 worldUp (0.0f, 0.0f, 1.0f);
	const glm::vec3 up = qbi::normalize (worldUp - aim * qdot (worldUp, aim)); // (square to the aim)
	const glm::vec3 side = qbi::normalize (glm::vec3 (aim.y, -aim.x, 0.0f));   // (level, square to the aim)
	Con_Printf ("fgaim: the hand %.0f units off the kit, the cone %g degrees, the distance %g units, the palm %g\n",
	            qbi::vlen (centre - hand),
	            qvr::vr_forcegrab_cone.value,
	            qvr::vr_forcegrab_distance.value,
	            qvr::vr_forcegrab_palm.value);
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

	checkPick (true, kit, aimFrom (self, hand, handAngles (aim, side), false), "pointing at the kit");
	checkPick (true, kit, aimFrom (self, hand, palmUp, false), "an open palm facing the kit, the fingers up");
	checkPick (false, kit, aimFrom (self, hand, handAngles (up, aim * -1.0f), false), "the palm facing away, the fingers up");
	checkPick (false, kit, aimFrom (self, hand, palmUp, true), "the palm facing the kit, the grip held (not an open hand)");

	// 4 degrees past the old cone's edge: taken now, not at the old 15 (the palm down, square to it)
	const float off = 19.0f * degToRad;
	const glm::vec3 skew = aim * qbi::cos (off) + side * qbi::sin (off);
	const glm::vec3 skewRot = handAngles (skew, up * -1.0f);
	checkPick (true, kit, aimFrom (self, hand, skewRot, false), "pointing 19 degrees off the kit");
	q_snprintf (fa.cmdText, sizeof fa.cmdText, "%g", qvr::vr_forcegrab_cone.value);
	bi::tune_set (Str::engine ("vr_forcegrab_cone"), Str::engine ("15"));
	checkPick (false, kit, aimFrom (self, hand, skewRot, false), "pointing 19 degrees off the kit, the old cone of 15");
	bi::tune_set (Str::engine ("vr_forcegrab_cone"), Str::engine (fa.cmdText));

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

void VR_FgAimTest_Start (Ent self)
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	qc::VR_Test_BeginFlags (Str::engine ("fgaim live"), 1.0f);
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
			bi::localcmd (Str::engine ("vr_mock_button main trigger 1\n"));
			fa.step = 2;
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
		// the trigger held on it: then the flick, the hand back 0.25 m and up 0.1 m
		if (qc::VR_Forcegrab_GetTarget (p, mainHand) == fa.kit)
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
			check (false, "the trigger held: the kit the hand's force grab target");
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
		liveEnd (p);
	}
}
} // namespace qc

#endif // QVR_TESTS
