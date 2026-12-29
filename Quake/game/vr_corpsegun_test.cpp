// vr_corpsegun_test.cpp -- corpsegrip's test (vr_agrunt_test 280), hand-written C++ (his answer 2026-12-07: "Prefer the
// gun when both are under the hand, but don't make it too lenient"). Ends on `agtest: test 280 over`.
// A shotgun grunt killed on the open floor (an ordinary death: deathgun holds its gun on its dead hand); on that corpse:
//   3 the grip on a limb of it kOutCm beyond the gun's box: the limb (as before)
//   4 the grip on the gun in its dead hand, at a point on it and on a limb by its handle: the gun, not a limb (before:
//     the hand or forearm)
//     That gun then laid level across the corpse's chest (printed: whether it stays on it; corpsegun8)
//   5 that gun lying on the corpse: the grip on a limb kLooseOutCm off its drawn surface
//     (a hand's length): the limb, or the gun only if it slid under the hand as the grip closed (the hand nearer it
//     than kLooseOutCm then; loosegun: no gun taken from 15 cm off it)
//   6 the grip on it there, at a point on its drawn surface and on a limb nearest its handle: the gun, not a limb
//     (loosegun, his approval 2026-12-07: "every time"; before: a limb 4 times in 5)
// Each grip case prints the hand's distance to the gun's box and to its drawn surface (units, cm) and whether it is on
// a limb (ragdollReach).
// The grips: the player kneeling beside the aim, his box clear of the limbs (a standing one's hand stops 50 units from
// his torso, short of the floor), the hand over the aim, then down onto it at a hand's speed (kDescend), the grip
// closed once the hand's point is on the aim, or on the way down once it meets what it reaches for (corpsegun9: a limb
// in the hand's reach, the fist on the gun or the loose gun against the hand), as a player closes his hand on what he
// touches. A gun's aim puts the fist's lowest sphere kPressIn into it; a fist come to rest off it is pressed on. The aims as a player's hand comes down from above (corpsegun8: with
// vr_knockdown_gun_level 1 the dead forearm lies on its gun on the floor): on a gun, the highest point of it no limb
// lies over (GunFromAbove), found again before the reach; on a limb, its top (LimbFromAbove). The corpse's grunt numbered
// below its guns (HoldFreeEdicts: its touch is asked first, as with an older corpse in play). The game's draws differ
// run to run (the corpse's pose, where the let go gun comes to rest): repeat a run to see each case several times.
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_bi.h"
#include "decls/vr_armedgrunt.h"
#include "decls/combat.h"
#include "decls/vr_wpnholster.h"
#include "decls/vr.h"
#include "gview/vr_corpsegun_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "../vr/vr_box3d.hpp"
#include "../vr/vr_held.hpp"
#include "../vr/vr_physics.hpp"
#include "../vr/vr_held.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/Vector.hpp"

#ifdef QVR_TESTS

	#include <math.h>
	#include <stdio.h>

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::Str;

constexpr int kMsgs = 12;
constexpr int kClassname = 28; // (fld::classname)
constexpr float kWatch = 3.0f; // s: the fall, till the corpse lies still (its gun still in its dead hand)
constexpr float kOutCm = 30.0f; // cm: "beyond its reach": the hand's point this far from the gun's box at least (a
// loose gun's own touch takes it from 24 cm off its box)
constexpr float kOnGunSearch = 5.0f; // units round the handle searched for a point on the gun and a limb (its
// touch takes it by the handle from there: vr_weapon_grab_handle_leniency)
constexpr float kLooseOutCm = 15.0f; // cm: a loose gun's "out of reach": the hand's point this far off its drawn
// surface at least (its box is a cube round its handle; its barrel reaches past it: ROUND26 loosegun, case 5)
constexpr float kLooseSearch = 10.0f; // units round a loose gun's handle searched for a point on its surface and a limb
constexpr float kOnSurface = 1.0f; // units: a point this near the gun's drawn surface is on it
constexpr int kHandOver = 3; // frame the mock hand goes over its aim (the player's move has reached the client)
constexpr int kHandOn = 6; // ... and onto it
constexpr float kOver = 12.0f; // units over the aim
constexpr float kDescend = 0.4f; // s: the hand's way down onto its aim (vr_mock_hand_glide: 30 units/s, under
// vr_agrunt_grab_speed's 1.25 m/s, as a hand reaching for a thing on the floor)
// The grip closes once the hand's point (on the server) is on its aim: on a limb or a gun lying loose, as it arrives
// (from kHandOn), before its body has shoved the limb or the gun away; on a dead hand's gun, from kMoveFrames, with the
// hand at rest (a hand moving faster than vr_agrunt_grab_speed goes through an armed monster's weapon untaken, and the
// mock's hand jumps there). kRestWait frames after that at most (then on whatever the hand is on).
constexpr int kMoveFrames = 12;
constexpr int kGripFrames = 14; // frames the grip is held before its result is read
constexpr float kArrived = 0.25f; // units: the hand on its aim (corpsegun8: was 1, the grip closing a frame or two
// before the hand got there, its fist 1.5-2 units over the gun)
constexpr float kStopped = 0.05f; // units a frame: the hand stopped on its way down (on the gun or a limb)
constexpr int kStartFrames = 4; // frames after a move's command before its hand is read as stopped (the move reaching the
// server)
constexpr int kRestWait = 60; // frames after kMoveFrames the hand is given to come to rest there (then gripped anyway;
// its way down takes kDescend, 29 frames)
constexpr int kLetGoFrames = 40; // frames after letting go (the hold and the gun's let go settled)
constexpr float kSpawnDist = 200.0f;
constexpr int kHolds = 96; // the most free edicts held
constexpr float kClearGun = 3.0f; // units: the player's box this far off a loose gun's
constexpr int kStillFrames = 10; // frames the let go gun lies still: at rest
constexpr int kSettleMax = 300; // frames it is given to come to rest
constexpr float kDropOver = 3.0f; // units over the corpse's top (its limbs' reach) the gun is let go of
// (corpsegun8: over the corpse's chest, carried there kOver over it and put down at a hand's speed, kDescend)
constexpr int kDropUp = 6; // frames after the grip's read the hand lifts the gun over the drop point
constexpr int kDropDown = 36; // ... and puts it down onto it (the lift's glide, kDropLift, done)
constexpr float kDropLift = 0.3f; // s: the lift's glide
constexpr float kDropBack = 4.0f; // units the hand is put back from the legs' middle (the gun reaching ahead of it)
constexpr float kDropTol = 1.5f; // units: the hand on the drop point
constexpr int kDropWait = 60; // frames the hand is given to get there
constexpr int kPlaceFrames = 3; // frames for the console's setpos to run before the grunt is spawned
constexpr float kGunMoved = 1.0f; // units: the loose gun moved this far since its aim was found: found again
constexpr float kRetryCm = 5.0f; // cm: the hand this far off its aim when it should grip: the reach made again
constexpr int kRetries = 3;
// The grips on a gun (4, 6): the hand's point on the gun leaves its fist a few cm off it (the point is the fist's
// front top); the fist pressed onto it instead, as a player closes his hand on what he sees: its lowest sphere aimed
// kPressIn into the gun (GunAim), and if the hand comes to rest off it, its nearest sphere moved kPressIn into the gun's
// drawn shape (fistcontact: before held::fistContact's fix the fist 5.7 cm off read sunk 18 cm in, seed 2, and the gun
// was taken from there; corpsegun9: the fist 0.1 cm off, not pressed under fistcontact's 0.25 units, was not taken:
// a loose gun's take away from its handle has no slack).
constexpr float kPressIn = 0.5f; // units
constexpr int kPresses = 2;
constexpr float kMinGlide = 0.03f; // s: the shortest glide (two frames)
constexpr float kExposedSearch = 20.0f; // units round a dead hand's gun's handle searched for its exposed part (its
// barrel reaches about that far)

struct CorpseGun
{
	int cs; // 0 running, 1 over
	float t0; // when the step began
	int frames; // frames into a grip step
	int gripAt; // frame the grip closes (-1: on the dead hand's gun, once the hand is at rest)
	int readAt; // frame its result is read
	int gun; // the gun's entity on the corpse (its dead hand's, then the thrown one)
	int grabbed0; // deathgunStats.grabbed before a grip
	int yields0; // qvr::physics::corpseYields () before a grip
	float gap; // the hand's point's distance to the gun's box as the grip began (units)
	float drawn; // ... and to its drawn surface (units; -1 none)
	bool onLimb; // ... and on a limb then
	glm::vec3 out; // the hand's aim (the out-of-reach point, the gun's handle)
	glm::vec3 drop; // where the dead hand's gun is let go of, over the torso
	glm::vec3 last; // where the let go gun was last frame
	int still; // frames it has not moved
	int letGo; // frame it was let go of (-1: not yet)
	int hold[kHolds]; // edicts held (HoldFreeEdicts)
	int holds;
	int placed; // frames since the player was put on the open floor (kPlaceFrames: done)
	glm::vec3 gunAt; // the loose gun's place when its aim was last found
	int retries; // reaches made again this grip (kRetries at most)
	bool pressing; // use PressFist's measured correction on the next descent
	int presses; // the fist pressed onto the loose gun this grip (kPresses at most)
	int waited; // frames the loose gun's cases waited for it to lie still before the reach
	glm::vec3 onGunAt; // the point on the gun the fist is put on (GunAim)
	float turn; // degrees the hand was turned to lay the gun on the body (yaw; turned back at the next reach)
	float tilt; // ... and pitched (vr_gunangle: the gun level)
	bool turned; // the hand turned so (till the next reach)
	glm::vec3 lastHand; // the hand's point last frame
	float minDrawn; // the hand's nearest to the loose gun's drawn surface while the grip closed (units)
	float keep[8]; // the cvars as they were
	char msgs[kMsgs][300];
	int msg;
};
CorpseGun cg;

const char* const kCvars[8] = {"vr_agrunt_ragfire",
                               "vr_knockdown_time_min",
                               "vr_knockdown_time_max",
                               "vr_agrunt_deathgun_hold_min",
                               "vr_agrunt_deathgun_hold_max",
                               "vr_agrunt_deathgun_shots_chance",
                               "vr_agrunt_shotdisarm",
                               "vr_agrunt_deathgun"};

char* Msg ()
{
	return cg.msgs[cg.msg++ % kMsgs];
}

void SetCvar (const char* name, float v)
{
	char* val = Msg (); // (PR_SetEngineString keeps the pointer: a ring of buffers)
	snprintf (val, sizeof cg.msgs[0], "%g", v);
	bi::cvar_set (Str (PR_SetEngineString (name)), Str (PR_SetEngineString (val)));
}

void Cmd (const char* text)
{
	bi::localcmd (Str (PR_SetEngineString (text)));
}

void Check (const char* what, bool ok)
{
	qc::VR_AGT_Check (Str (PR_SetEngineString (what)), ok ? 1.0f : 0.0f);
}

Ent ThrownNear (Ent world, const glm::vec3& at)
{
	const Str cls (PR_SetEngineString ("thrown_weapon"));
	Ent best = world;
	float bestD = 1e30f;
	for (Ent e = bi::find (world, kClassname, cls); e; e = bi::find (e, kClassname, cls))
	{
		const float d = glm::length (E (e)->origin - at);
		if (d < bestD)
		{
			bestD = d;
			best = e;
		}
	}
	return best;
}

// The gibs lying about (one on the corpse was taken by a grip on a limb and read as the gun: seed 3, loosegun): a gib
// or a head (vr_gib, vr_sgib, or its model a gib's, whatever its classname), and a worn backpack (vr_wp_state: the corpse's, in the suite's set-up its pack was taken: seed 1).
void RemoveSmallGibs ()
{
	int removed = 0;
	for (int i = svs.maxclients + 1; i < qcvm->num_edicts; i++)
	{
		edict_t* const ed = EDICT_NUM (i);
		const Ent e (EDICT_TO_PROG (ed));
		const char* const model = ed->free ? "" : PR_GetString (ed->v.model);
		const char* const cls = ed->free ? "" : PR_GetString (ed->v.classname);
		// (a small gib torn out by a hit (vr_smallgibs: its classname, vr_sgib not always set) lying by the aim was taken
		// by the grip on a limb and read as the gun: seeds 3 and 5 with vr_knockdown_gun_level 1, corpsegun7)
		if (!ed->free && (E (e)->vr_gib != 0.0f || E (e)->vr_sgib != 0.0f || ZA_STRNCMP (model, "progs/gib", 9) == 0 ||
		                  ZA_STRNCMP (cls, "vr_smallgib", 12) == 0 || E (e)->vr_wp_state != 0.0f))
		{
			// (a pack's state cleared first: a removed edict keeps its fields, and the corpse's VR_WP_HandOnPack still
			// read it as worn there and refused the limb under it: seed 1, case 3 nothing taken)
			E (e)->vr_wp_state = 0.0f;
			bi::remove (e);
			removed++;
		}
	}
	Con_Printf ("corpsegrip: %d gibs and packs removed\n", removed);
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

// The free edicts below the last one taken (held till the test ends), so that the corpse's grunt, then its gun and the
// gun thrown from its hand, are numbered in that order: the hands' touches go in edict order, and the corpse's comes
// first, as it does in play with an older corpse (the case gunUnderHand settles for its dead hand's gun; a gun numbered
// below the corpse is asked first and would pass without it; the gun let go of is a new edict, numbered either way). False: edicts freed under half a second ago (ED_Alloc skips them
// till then): asked again next frame.
bool HoldFreeEdicts ()
{
	const int first = svs.maxclients + 1;
	for (int i = first; i < qcvm->num_edicts; i++)
	{
		const edict_t* const e = EDICT_NUM (i);
		if (e->free && e->freetime >= 2.0f && qcvm->time - e->freetime <= 0.5)
			return false;
	}
	while (cg.holds < kHolds)
	{
		bool any = false;
		for (int i = first; i < qcvm->num_edicts && !any; i++)
			any = EDICT_NUM (i)->free;
		if (!any)
			break;
		cg.hold[cg.holds++] = NUM_FOR_EDICT (bi::spawn ().ed ());
	}
	return true;
}

// A point on a limb of corpse `g` at least kOutCm from gun `gun`'s box: along the way from the gun to each of a few
// points round the corpse's middle, the first point on a limb that far off. False: none found.
// Whether point `p` is on a limb of corpse `num` with kDeep units of it round it every way (the hand coming down there
// nudges a limb: an aim on its edge was off it by the grip, nothing taken).
constexpr float kDeep = 2.0f;
bool DeepInLimb (int num, const glm::vec3& p)
{
	for (int a = 0; a < 3; a++)
		for (const float s : {-kDeep, kDeep})
		{
			glm::vec3 q = p;
			q[a] += s;
			if (!qvr::box3d::ragdollReach (num, q))
				return false;
		}
	return true;
}

// (`loose`: a loose gun, kLooseOutCm off its drawn surface)
float GunGap (int gun, const glm::vec3& p, bool loose)
{
	return loose ? qvr::box3d::weaponSurfaceGap (gun, p) : qvr::box3d::weaponGap (gun, p);
}

bool LimbFromAbove (Ent g, int gun, bool loose, float need, float x, float y, glm::vec3& at);

// (`fromAbove`: the limb's top, LimbFromAbove; false, the first point on a limb along the way)
bool OutOfReach (Ent g, int gun, bool loose, glm::vec3& at, bool fromAbove = true)
{
	const int num = NUM_FOR_EDICT (g.ed ());
	const float need = (loose ? kLooseOutCm : kOutCm) * 0.01f * qc::VRMetersToUnits ();
	const float* const o = EDICT_NUM (gun)->v.origin;
	const glm::vec3 from (o[0], o[1], o[2]);
	const glm::vec3 mid = (glm::vec3 (E (g)->absmin) + glm::vec3 (E (g)->absmax)) * 0.5f;
	const glm::vec3 offs[5] =
	    {glm::vec3 (0.0f), glm::vec3 (12, 0, 0), glm::vec3 (-12, 0, 0), glm::vec3 (0, 12, 0), glm::vec3 (0, -12, 0)};
	for (const glm::vec3& o : offs)
	{
		const glm::vec3 to = mid + o;
		const float len = glm::length (to - from);
		// (corpsegun9: from the corpse's middle out to the gun, then past the middle: its torso first, which a hand coming
		// down on it doesn't push away; the first limb out from the gun was a light forearm or hand the fist pushed out
		// of the hand's reach before its point got there: seed 1, case 3 nothing taken)
		for (float s = 0.0f; s <= len + 24.0f; s += 0.5f)
		{
			const float t = s <= len ? len - s : s;
			const glm::vec3 p = from + (to - from) * (t / (len > 0.0f ? len : 1.0f));
			// (corpsegun8: the limb's top there, as a hand coming down from above meets it; before, a point on the way
			// from the handle, low on a limb's side with the gun arm on the floor: the hand shoved the limb aside)
			if (fromAbove)
			{
				if (LimbFromAbove (g, gun, loose, need, p.x, p.y, at))
					return true;
			}
			else if (GunGap (gun, p, loose) >= need && qvr::box3d::ragdollReach (num, p) && (!loose || DeepInLimb (num, p)))
			{
				at = p;
				return true;
			}
		}
	}
	return false;
}
// corpsegun8: where a player's hand comes down from above. The corpse lies flat with its gun arm on the floor (with
// vr_knockdown_gun_level 1 its gun meets the floor and the dead forearm lies on it): an aim under a limb is never reached
// (the fist stops on the limb over it), and an aim low on a limb's side is reached by shoving the limb aside.
// The top of the corpse's limbs over (x, y): the first point coming down from over its box (and the gun's) within
// ragdollReach. False: no limb under that column.
bool LimbTop (Ent g, int gun, float x, float y, glm::vec3& top)
{
	const int num = NUM_FOR_EDICT (g.ed ());
	const float z1 = fmaxf (E (g)->absmax.z, gun > 0 ? EDICT_NUM (gun)->v.absmax[2] : E (g)->absmax.z) + 8.0f;
	for (float z = z1; z > E (g)->absmin.z - 8.0f; z -= 0.5f)
		if (qvr::box3d::ragdollReach (num, glm::vec3 (x, y, z)))
		{
			top = glm::vec3 (x, y, z);
			return true;
		}
	return false;
}

// A limb point a hand coming down from above takes: kTopIn units under the top of the limb in its column (in its grab
// reach, on it), the limb kDeep wide round the point under that (not its edge), the column over it kept `need` off gun
// `gun` (the hand's way down not by the gun).
constexpr float kTopIn = 1.0f;
bool LimbFromAbove (Ent g, int gun, bool loose, float need, float x, float y, glm::vec3& at)
{
	const int num = NUM_FOR_EDICT (g.ed ());
	glm::vec3 top;
	if (!LimbTop (g, gun, x, y, top) || !DeepInLimb (num, top - glm::vec3 (0.0f, 0.0f, kDeep + kTopIn)))
		return false;
	at = top - glm::vec3 (0.0f, 0.0f, kTopIn);
	for (float z = at.z; z <= at.z + kOver; z += 2.0f)
		if (GunGap (gun, glm::vec3 (x, y, z), loose) < need)
			return false;
	return true;
}

// The highest point on gun `gun`'s drawn surface (within kOnSurface) within `search` units (across) of its handle that a
// hand coming down from above reaches before a limb: no point of its column over it in a limb (DeepInLimb: the dead
// forearm lying on the gun). A dead hand's gun (`loose` false): also in its box (its touch's). False: none exposed.
struct GunColumns
{
	int blocked; // GunFromAbove's columns with a limb over the gun
	int exposed; // ... and with the gun's surface reached
};
GunColumns gunColumns;

bool GunFromAbove (Ent g, int gun, bool loose, float search, glm::vec3& at)
{
	const int num = NUM_FOR_EDICT (g.ed ());
	const edict_t* const w = EDICT_NUM (gun);
	const glm::vec3 handle (w->v.origin[0], w->v.origin[1], w->v.origin[2]);
	const float z1 = fmaxf (E (g)->absmax.z, w->v.absmax[2]) + 4.0f;
	const float z0 = w->v.absmin[2] - 1.0f;
	float bestZ = -1e30f;
	float bestD = 1e30f;
	for (float x = -search; x <= search; x += 1.0f)
		for (float y = -search; y <= search; y += 1.0f)
		{
			const float d = x * x + y * y;
			if (d > search * search)
				continue;
			for (float z = z1; z >= z0; z -= 0.5f)
			{
				const glm::vec3 p (handle.x + x, handle.y + y, z);
				if (qvr::box3d::ragdollReach (num, p) && DeepInLimb (num, p))
				{
					gunColumns.blocked++;
					break; // (a limb over the gun here)
				}
				const float box = qvr::box3d::weaponGap (gun, p);
				if (box < 0.0f || box > kOnSurface)
					continue;
				const float gap = qvr::box3d::weaponSurfaceGap (gun, p);
				if (gap >= 0.0f && gap <= kOnSurface && (loose || box == 0.0f))
				{
					gunColumns.exposed++;
					// (on down to the surface itself: the nearest to it within kOnSurface more)
					glm::vec3 q = p;
					float least = gap;
					for (float dz = 0.125f; dz <= kOnSurface; dz += 0.125f)
					{
						const float g2 = qvr::box3d::weaponSurfaceGap (gun, p - glm::vec3 (0.0f, 0.0f, dz));
						if (g2 < 0.0f || g2 >= least)
							break;
						least = g2;
						q = p - glm::vec3 (0.0f, 0.0f, dz);
					}
					if (z > bestZ + 0.25f || (z > bestZ - 0.25f && d < bestD))
					{
						bestZ = z;
						bestD = d;
						at = q;
					}
					break;
				}
			}
		}
	return bestZ > -1e29f;
}

// The point on gun `gun` (in its model's box) that is on a limb of corpse `g` too (ragdollReach) nearest its handle (the
// weapon entity's origin), within kOnGunSearch of it: the hand put there is under both, the choice the grip makes.
// False: none (the gun not on the corpse). `loose`: a loose gun, a point on its drawn surface (within kOnSurface)
// within kLooseSearch of its handle (its box is a cube round the handle: a point in it was 6.5 cm off the gun itself).
bool OnGunAndLimb (Ent g, int gun, bool loose, glm::vec3& at)
{
	const int num = NUM_FOR_EDICT (g.ed ());
	const float* const o = EDICT_NUM (gun)->v.origin;
	const glm::vec3 handle (o[0], o[1], o[2]);
	const float search = loose ? kLooseSearch : kOnGunSearch;
	float best = 1e30f;
	for (float x = -search; x <= search; x += 1.0f)
		for (float y = -search; y <= search; y += 1.0f)
			for (float z = -search; z <= search; z += 1.0f)
			{
				const glm::vec3 p = handle + glm::vec3 (x, y, z);
				const float d = x * x + y * y + z * z;
				if (d >= best || !qvr::box3d::ragdollReach (num, p))
					continue;
				const float gap = GunGap (gun, p, loose);
				if (loose ? gap >= 0.0f && gap <= kOnSurface : gap == 0.0f)
				{
					best = d;
					at = p;
				}
			}
	return best < 1e30f;
}

// The main hand's fist as the server's touch poses it (held::fistOf at the hand's point and angles), world units.
za::Vector<glm::vec4> fistSpheres;
bool PoseFist (Ent p)
{
	qvr::held::fistInWorld (p.ed (), 1, E (p)->handpos, E (p)->handrot, fistSpheres);
	return !fistSpheres.empty ();
}

// How far (units) the main hand's fist is off gun `gun`'s drawn surface (what the gun's touch measures): its spheres'
// nearest, each its middle's distance less its radius (held::fistContact's sign for a sphere's middle inside misread a
// fist 20 cm off as sunk 30 cm in); else the hand's point's (no fist known).
float FistGap (Ent p, int gun)
{
	if (!PoseFist (p))
		return qvr::box3d::weaponSurfaceGap (gun, E (p)->handpos);
	float gap = 1e30f;
	for (const glm::vec4& s : fistSpheres)
	{
		const float d = qvr::box3d::weaponSurfaceGap (gun, glm::vec3 (s));
		if (d >= 0.0f)
			gap = fminf (gap, d - s.w);
	}
	return gap;
}

// The hand's aim for a grip on gun `gun` (corpsegun8): the point on it a hand coming down from above reaches
// (GunFromAbove, else OnGunAndLimb), with the hand's point put where its fist's lowest point lands on it (the gun's touch
// is its fist's: the hand's point on the gun left its fist 4.8 cm off it, nothing taken). False: no point on it found.
bool GunAim (Ent p, Ent g, int gun, bool loose, glm::vec3& at)
{
	glm::vec3 on;
	gunColumns = {};
	// (a dead hand's gun: by its handle first, in its box; else (corpsegun9: with vr_knockdown_gun_level 1 the dead hand
	// and forearm lie over the handle) its exposed part farther along it, where a player takes hold of it: its take is
	// its fist on its drawn surface, not its box)
	if (!GunFromAbove (g, gun, loose, loose ? kLooseSearch : kOnGunSearch, on) &&
	    (loose || !GunFromAbove (g, gun, true, kExposedSearch, on)) && !OnGunAndLimb (g, gun, true, on) &&
	    !OnGunAndLimb (g, gun, loose, on))
		return false;
	at = on;
	if (PoseFist (p))
	{
		// (its lowest sphere's bottom on the point)
		glm::vec4 low = fistSpheres[0];
		for (const glm::vec4& s : fistSpheres)
			if (s.z - s.w < low.z - low.w)
				low = s;
		at = on - (glm::vec3 (low) - glm::vec3 (E (p)->handpos)) + glm::vec3 (0.0f, 0.0f, low.w - kPressIn);
	}
	cg.onGunAt = on;
	return true;
}

// Whether the player's box standing at `at` (level) is clear of corpse `num`'s limbs (ragdollReach: with a hand's slack
// round them) and of loose gun `gun` (0: none; a loose gun his body touches is picked up), on a grid every 4 units.
bool BoxClear (Ent p, int num, int gun, const glm::vec3& at)
{
	const float z0 = E (p)->origin.z + E (p)->mins.z;
	const float z1 = E (p)->origin.z + E (p)->maxs.z;
	for (float x = -16.0f; x <= 16.0f; x += 4.0f)
		for (float y = -16.0f; y <= 16.0f; y += 4.0f)
			for (float z = z0; z <= z1; z += 4.0f)
			{
				const glm::vec3 q (at.x + x, at.y + y, z);
				if (qvr::box3d::ragdollReach (num, q) || (gun > 0 && qvr::box3d::weaponGap (gun, q) < kClearGun))
					return false;
			}
	return true;
}

// The kneeling player put beside point `from` on corpse `g` as near as his box is clear of its limbs (put among them,
// his body shoved them and the gun on them) and of loose gun `gun`: a hand stays within 50 units of the torso
// (vr_handpose.cpp maxReach), and from the corpse's box's edge it stopped short of a gun on the floor. The nearest of
// eight ways out.
// How far (units) the main hand's fist is off gun `gun`'s drawn surface as the gun's take measures it
// (held::fistContact); 1e30: not known.
float FistTouch (Ent p, int gun)
{
	edict_t* const gunEd = gun > 0 ? EDICT_NUM (gun) : nullptr;
	if (!gunEd || gunEd->free || !PoseFist (p))
		return 1e30f;
	qvr::held::FistContact c;
	return qvr::held::fistContact (gunEd, fistSpheres, 64.0f, c) ? c.gap : 1e30f;
}

// The fist pressed onto the loose gun lying on the corpse (6: kPressIn): true when the hand is sent on (its aim moved,
// the reach from kHandOn again), false when its fist is on the gun already, or kPresses were made.
bool PressFist (Ent p, int step, bool onGun, int gun, int frame)
{
	edict_t* const gunEd = gun > 0 ? EDICT_NUM (gun) : nullptr;
	if (step < 4 || !onGun || !gunEd || gunEd->free || cg.presses >= kPresses)
		return false;
	za::Vector<glm::vec4> fist;
	qvr::held::fistInWorld (p.ed (), 1, E (p)->handpos, E (p)->handrot, fist);
	qvr::held::FistContact c;
	if (fist.empty () || !qvr::held::fistContact (gunEd, fist, 64.0f, c) || c.gap <= 0.0f)
		return false;
	const glm::vec3 to = c.at - c.from;
	const float len = glm::length (to);
	if (len <= 0.0f)
		return false;
	cg.out = E (p)->handpos + to / len * (c.gap + kPressIn);
	cg.presses++;
	cg.pressing = true;
	Con_Printf ("corpsegrip: grip %d: the fist %.1f cm off the gun at frame %d: pressed onto it\n",
	            step,
	            c.gap / qc::VRMetersToUnits () * 100.0f,
	            frame);
	cg.frames = kHandOn - 1;
	return true;
}

void StandBeside (Ent p, Ent g, int gun, const glm::vec3& from)
{
	const int num = NUM_FOR_EDICT (g.ed ());
	const edict_t* const w = gun > 0 ? EDICT_NUM (gun) : nullptr;
	const int loose = w && !w->free ? gun : 0;
	glm::vec3 best = from + glm::vec3 (96.0f, 0.0f, 0.0f);
	float bestT = 1e30f;
	for (int k = 0; k < 8; k++)
	{
		const float a = (float)k * 0.785398f;
		const glm::vec3 d (cosf (a), sinf (a), 0.0f);
		for (float t = 0.0f; t < 96.0f && t < bestT; t += 1.0f)
		{
			if (BoxClear (p, num, loose, from + d * t))
			{
				bestT = t;
				best = from + d * t;
				break;
			}
		}
	}
	bi::setorigin (p, glm::vec3 (best.x, best.y, E (p)->origin.z));
	E (p)->velocity = glm::vec3 (0.0f);
}
} // namespace

namespace qc
{

void VR_AGCG_Frame ()
{
	qcvm_t* const vm = qcvm;
	float* const qg = vm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	(void)vm;
	const Ent p = G->vr_agt_player;
	Ent g_ = G->vr_agt_grunt;
	const float m2u = qc::VRMetersToUnits ();

	E (p)->flags = (float)((int)E (p)->flags | 128 | 64); // (FL_GODMODE, FL_NOTARGET)
	if (G->vr_agt_step == 0.0f)
	{
		if (cg.cs == 0 && cg.placed == 0) // (once: the cvars kept as they were, not as set)
		{
			for (int i = 0; i < 8; i++)
				cg.keep[i] = bi::cvar (Str (PR_SetEngineString (kCvars[i])));
			SetCvar (kCvars[0], 0.0f); // (no shots from the floor)
			SetCvar (kCvars[1], 40.0f); // (it stays down)
			SetCvar (kCvars[2], 40.0f);
			SetCvar (kCvars[3], 60.0f); // (the dead one holds its gun through the grips)
			SetCvar (kCvars[4], 60.0f);
			SetCvar (kCvars[5], 0.0f); // (no last shots)
			SetCvar (kCvars[6], 0.0f); // (its killing shots never knock its gun out of its hand)
			SetCvar (kCvars[7], 1.0f);
		}
		if (cg.cs >= 1)
		{
			for (int i = 0; i < 8; i++)
				SetCvar (kCvars[i], cg.keep[i]);
			Cmd ("-grabmain\nvr_mock_hand_glide 0\nvr_mock_hand head\nvr_mock_hand_to_absolute 0\n");
			RemoveThrown (G->world);
			for (int i = 0; i < cg.holds; i++)
				bi::remove (Ent (EDICT_TO_PROG (EDICT_NUM (cg.hold[i]))));
			cg.holds = 0;
			cg.placed = 0;
			SetCvar ("vr_agrunt_test", 0.0f);
			E (p)->flags = (float)((int)E (p)->flags & ~(64 | 128));
			cg.cs = 0;
			return;
		}
		// (the player put on vrtesthall's open floor first, facing +x, as corpsegrip's runs did by hand: from the suite's
		// start the corpse fell where the kneeling hand stopped 85 cm short of its aim; the console's setpos, then
		// kPlaceFrames frames for it to run)
		if (cg.placed < kPlaceFrames)
		{
			if (cg.placed++ == 0)
				Cmd ("setpos 0 300 25 0 0 0\n");
			return;
		}
		RemoveThrown (G->world);
		if (!HoldFreeEdicts ())
			return; // (till the edicts freed a moment ago may be taken again)
		// (2000: the wall the player faces; it stands 24 units before it, facing him; 4: a shotgun grunt)
		// (4: a shotgun grunt; 200 units before the player, on the open floor: killed, it lies on its back there)
		G->vr_agt_grunt = g_ = qc::VR_AGT_Spawn (4.0f, kSpawnDist);
		E (g_)->health = 20.0f;
		cg.t0 = G->time;
		G->vr_agt_step = 1.0f;
		return;
	}
	if (G->vr_agt_step == 1.0f)
	{
		if (!E (g_)->takedamage || G->time < cg.t0 + 0.3f || !E (g_)->vr_ag_prop)
		{
			if (G->time > cg.t0 + 5.0f)
			{
				Check ("corpsegrip: its grunt never stood armed", false);
				qc::VR_AGT_Remove (g_);
				cg.cs = 1;
				G->vr_agt_step = 0.0f;
			}
			return; // (its arms posed and sent first)
		}
		E (g_)->armorvalue = 0.0f;
		E (g_)->armortype = 0.0f;
		for (int hit = 0; hit < 40 && E (g_)->health > 0.0f; hit++)
			qc::T_Damage (g_, p, p, 25.0f); // (from the player before it: it falls back, against the wall)
		cg.t0 = G->time;
		G->vr_agt_step = 2.0f;
		return;
	}
	const int num = NUM_FOR_EDICT (g_.ed ());
	if (G->vr_agt_step == 2.0f)
	{
		if (G->time < cg.t0 + kWatch)
			return; // (the fall: the corpse lying still)
		cg.gun = E (g_)->vr_ag_prop && E (E (g_)->vr_ag_prop)->owner == g_ ? NUM_FOR_EDICT (E (g_)->vr_ag_prop.ed ()) : 0;
		cg.frames = 0;
		RemoveSmallGibs ();
		// (the player kneeling, as a player reaching for a thing on the floor does: a standing player's hand stopped 8-15
		// units short of a gun on the floor; each grip step puts him by the gun: StandBeside)
		Cmd ("vr_mock_hand head 0 0.9 0\nvr_mock_hand_to_absolute 1\n");
		G->vr_agt_step = 3.0f;
		return;
	}
	// steps 3-6: the grips on the corpse (3, 5: beyond the gun's reach; 4, 6: on it)
	const int step = (int)G->vr_agt_step;
	const bool onGun = step == 4 || step == 6;
	const edict_t* gunEd = cg.gun > 0 ? EDICT_NUM (cg.gun) : nullptr;
	char line[160];
	// (corpsegun8: the loose gun's cases reach for it once it lies still, kStillFrames, kSettleMax at most: the limb
	// taken and let go of in case 5 rocked the corpse under it, and case 6 reached for where it had been)
	if (step >= 5 && cg.frames == 0 && gunEd && !gunEd->free)
	{
		const glm::vec3 at (gunEd->v.origin[0], gunEd->v.origin[1], gunEd->v.origin[2]);
		cg.still = glm::length (at - cg.last) < 0.05f ? cg.still + 1 : 0;
		cg.last = at;
		if (cg.still < kStillFrames && cg.waited++ < kSettleMax)
			return;
	}
	if (cg.frames == 0)
	{
		if (gunEd)
			Con_Printf ("corpsegrip: grip %d: gun %d %s %s at %.0f %.0f %.0f (%s the corpse, still after %d), corpse at %.0f %.0f %.0f\n",
			            step,
			            cg.gun,
			            gunEd->free ? "free" : "",
			            PR_GetString (gunEd->v.classname),
			            gunEd->v.origin[0],
			            gunEd->v.origin[1],
			            gunEd->v.origin[2],
			            !gunEd->free && qvr::box3d::restsOnRagdoll (cg.gun) ? "on" : "not on",
			            cg.waited,
			            E (g_)->origin.x,
			            E (g_)->origin.y,
			            E (g_)->origin.z);
		cg.waited = 0;
		cg.gripAt = -1;
		cg.retries = 0;
		cg.presses = 0;
		cg.pressing = false;
		cg.still = 0;
		cg.letGo = -1;
		cg.readAt = 1 << 30;
		if (!gunEd || gunEd->free)
		{
			snprintf (line, sizeof line, "corpsegrip: grip %d: no gun on the corpse", step);
			Check (line, false);
			cg.cs = 1;
			G->vr_agt_step = 0.0f;
			return;
		}
		const float* const o = gunEd->v.origin;
		// the aim: on the gun, its highest point no limb lies over within reach of its handle (the weapon entity's origin,
		// which follows the gun's shape on the dead hand), else the point on it and on a limb nearest its handle, else its
		// handle; beyond its reach, a limb's top that far off it
		bool found = false;
		if (onGun)
			found = GunAim (p, g_, cg.gun, step >= 5, cg.out);
		else
			found = OutOfReach (g_, cg.gun, step >= 5, cg.out);
		if (step == 5)
		{
			// (case 5 before loosegun: a limb kOutCm off the gun's box; how far that is off its drawn surface)
			glm::vec3 boxAim;
			if (OutOfReach (g_, cg.gun, false, boxAim))
				Con_Printf ("corpsegrip: grip 5: a limb %g cm off its box is %.1f cm off its drawn surface\n",
				            kOutCm,
				            qvr::box3d::weaponSurfaceGap (cg.gun, boxAim) / m2u * 100.0f);
		}
		if (!found)
			cg.out = onGun ? glm::vec3 (o[0], o[1], o[2]) : glm::vec3 (E (g_)->origin);
		// (the kneeling player beside the aim: within the arm's reach)
		StandBeside (p, g_, step >= 5 ? cg.gun : 0, cg.out);
	}
	// (the hand put there from the play space (vr_mock_hand_to_absolute 1) once the player's move reached it: over the
	// aim first, then down onto it, not swept sideways through the gun)
	// (the loose gun's cases: the aim found again from where the gun is just before the reach, and again as the hand comes
	// down if the gun moved since: the take measured, not where the gun was a moment before)
	// (corpsegun8: every case's, the dead hand's gun's too: the corpse settles under its gun for a while)
	// (the loose gun moved on the way down: the aim found again and the hand sent on there)
	const bool reaim = step >= 5 && cg.frames > kHandOn && cg.gripAt < 0 &&
	                   glm::length (glm::vec3 (gunEd->v.origin[0], gunEd->v.origin[1], gunEd->v.origin[2]) - cg.gunAt) >
	                       kGunMoved;
	if (cg.frames == kHandOver || cg.frames == kHandOn || reaim)
	{
		const bool loose = step >= 5;
		const glm::vec3 now (gunEd->v.origin[0], gunEd->v.origin[1], gunEd->v.origin[2]);
		if (reaim)
			Con_Printf ("corpsegrip: grip %d: the gun moved %.1f u at frame %d: aimed again\n",
			            step,
			            glm::length (now - cg.gunAt),
			            cg.frames);
		// (a gun's aim found again over it too: the fist posed as it comes down, GunAim)
		if (cg.frames == kHandOver || (onGun && cg.frames == kHandOn && !cg.pressing) ||
		    glm::length (now - cg.gunAt) > kGunMoved)
		{
			glm::vec3 aim;
			if (onGun ? GunAim (p, g_, cg.gun, loose, aim) : OutOfReach (g_, cg.gun, loose, aim))
				cg.out = aim;
			else if (onGun && loose)
				cg.out = now;
		}
		cg.pressing = false;
		cg.gunAt = now;
	}
	// (over the aim at once, then down onto it at a hand's speed, kDescend: the mock's hand jumping onto a limb shoved it
	// aside and tore small gibs out of it, seeds 3 and 5 with vr_knockdown_gun_level 1, corpsegun7)
	if (cg.frames == kHandOver || cg.frames == kHandOn || reaim)
	{
		const bool over = cg.frames == kHandOver;
		const glm::vec3 at = cg.out + glm::vec3 (0.0f, 0.0f, over ? kOver : 0.0f);
		// (corpsegun9: at the hand's speed, kOver in kDescend, however short the way: a press's half unit glided over
		// kDescend moved under kStopped a frame, read as the hand stopped short of the gun, the fist 0.9 cm off it)
		const float way = glm::length (at - E (p)->handpos);
		snprintf (line,
		          sizeof line,
		          "vr_mock_hand_glide %g\nvr_mock_hand_to main %g %g %g\n",
		          over ? 0.0f : fmaxf (fminf (way / kOver, 1.0f) * kDescend, kMinGlide),
		          at.x,
		          at.y,
		          at.z);
		Cmd (line);
		if (over && cg.turned)
		{
			// (the hand turned back from laying the gun on the body, away from it now)
			snprintf (line, sizeof line, "vr_mock_hand_turn main %g 0 0\nvr_mock_hand_turn main 0 %g 0\n", -cg.tilt, -cg.turn);
			Cmd (line);
			cg.turned = false;
		}
	}
	const int from = step == 4 ? kMoveFrames : kHandOn;
	// (the hand at rest: on its aim, or stopped on the way down (on the gun or a limb: pressed on, it shoved it), or
	// kRestWait frames on)
	const float handMoved = glm::length (E (p)->handpos - cg.lastHand);
	cg.lastHand = E (p)->handpos;
	const bool stopped = cg.frames > kHandOn + kStartFrames && handMoved < kStopped &&
	                     glm::length (E (p)->handpos - cg.out) < kOver - 1.0f;
	// (corpsegun9: or on what it reaches for on the way down, as a player closes his hand on what he touches: a limb's
	// once the hand's point is in its reach (ragdollReach, the limb's take); a gun's once the fist meets its drawn
	// surface (held::fistContact, its take's measure). Coming on down to the aim (1 unit into a limb) the hand pushed
	// the limb out of its reach: seed 1, case 3 nothing taken)
	const bool touching = cg.gripAt < 0 && cg.frames >= from && cg.frames > kHandOn + kStartFrames &&
	                      (onGun ? FistTouch (p, cg.gun) <= 0.0f ||
	                                   (step >= 5 && qvr::box3d::restsOnHand (cg.gun, NUM_FOR_EDICT (p.ed ()), 1, -2.0f))
	                             : qvr::box3d::ragdollReach (num, E (p)->handpos));
	const bool atRest = cg.gripAt < 0 && cg.frames >= from &&
	                    (touching || glm::length (E (p)->handpos - cg.out) < kArrived || stopped ||
	                     cg.frames >= from + kRestWait);
	const float offAim = glm::length (E (p)->handpos - cg.out);
	if (touching && atRest)
		Con_Printf ("corpsegrip: grip %d: the hand on %s at frame %d, %.1f u off its aim\n",
		            step,
		            onGun ? "the gun" : "a limb",
		            cg.frames,
		            offAim);
	if (atRest && !touching && step >= 5 && offAim > kRetryCm * 0.01f * m2u && cg.retries < kRetries)
	{
		// (the hand short of its aim: the reach again, from over the aim found anew; logged)
		Con_Printf ("corpsegrip: grip %d: the hand %.1f cm off its aim at frame %d: reaching again\n",
		            step,
		            offAim / m2u * 100.0f,
		            cg.frames);
		cg.retries++;
		cg.frames = kHandOver - 1;
	}
	else if (atRest && !touching && !onGun && cg.retries < kRetries)
	{
		// (small1213b: a limb's aim reached and no limb there: it moved from under the aim while the hand came down
		// (seed 1, case 3: the raised limb fell 2.3 units in the reach's last nine frames, nothing of the hand on it:
		// no contact on the hand's bodies, its fist 3.4 units off). A player puts his hand on the limb where it is:
		// the aim found anew and the reach again, as the loose gun's cases do. The verdict's rule is unchanged.)
		Con_Printf ("corpsegrip: grip %d: no limb at the aim at frame %d (the hand's point %.1f u off the nearest): the limb moved, reaching again\n",
		            step,
		            cg.frames,
		            qvr::box3d::ragdollGap (num, E (p)->handpos));
		cg.retries++;
		cg.frames = kHandOver - 1;
	}
	else if (atRest && !touching && PressFist (p, step, onGun, cg.gun, cg.frames))
	{
	}
	else if (atRest)
	{
		cg.gripAt = cg.frames;
		cg.readAt = cg.frames + kGripFrames;
		cg.minDrawn = 1e30f;
	}
	// (the loose gun: the hand's nearest to its drawn surface while the grip closes, the gun not yet taken: its point's or
	// its fist's, the gun's touch's, corpsegun8)
	if (step >= 5 && cg.gripAt >= 0 && cg.frames >= cg.gripAt && cg.frames <= cg.readAt && !gunEd->free)
	{
		const float pt = qvr::box3d::weaponSurfaceGap (cg.gun, E (p)->handpos);
		const float d = fminf (pt >= 0.0f ? pt : 1e30f, fmaxf (FistGap (p, cg.gun), 0.0f));
		if (d < cg.minDrawn)
			cg.minDrawn = d;
	}
	if (cg.frames == cg.gripAt)
	{
		cg.grabbed0 = deathgunStats ().grabbed;
		cg.yields0 = qvr::physics::corpseYields ();
		// If a moving gun just changed the aim, stop on the limb we touched
		// instead of gliding to another limb as the hand closes.
		if (step == 5 && touching && offAim > kArrived)
		{
			const glm::vec3 hand = E (p)->handpos;
			snprintf (line, sizeof line, "vr_mock_hand_glide 0\nvr_mock_hand_to main %g %g %g\n", hand.x, hand.y, hand.z);
			Cmd (line);
		}
		Cmd ("+grabmain\n");
	}
	if (cg.frames == cg.gripAt)
	{
		cg.gap = qvr::box3d::weaponGap (cg.gun, E (p)->handpos);
		cg.drawn = qvr::box3d::weaponSurfaceGap (cg.gun, E (p)->handpos);
		cg.onLimb = qvr::box3d::ragdollReach (num, E (p)->handpos);
		if (onGun && PoseFist (p))
		{
			glm::vec4 low = fistSpheres[0];
			for (const glm::vec4& s : fistSpheres)
				if (s.z - s.w < low.z - low.w)
					low = s;
			const glm::vec3 d = glm::vec3 (low.x, low.y, low.z - low.w) - cg.onGunAt;
			Con_Printf ("corpsegrip: grip %d: the fist's bottom %.1f %.1f %.1f u off its point on the gun (%.1f u from its surface; columns %d exposed, %d under a limb; gun z %.1f-%.1f)\n",
			            step,
			            d.x,
			            d.y,
			            d.z,
			            qvr::box3d::weaponSurfaceGap (cg.gun, cg.onGunAt),
			            gunColumns.exposed,
			            gunColumns.blocked,
			            gunEd->v.absmin[2],
			            gunEd->v.absmax[2]);
		}
		{
			// (short: the console wraps a line at its width, and a test filter sees the first part only)
			const glm::vec3 h = E (p)->handpos;
			const float* const go = gunEd->v.origin;
			Con_Printf ("corpsegrip: grip %d at frame %d (gun %d, corpse %d): hand %.1f u off its aim, %.1f off the handle, fist %.1f cm off the gun, %s a limb\n",
			            step,
			            cg.frames,
			            cg.gun,
			            num,
			            glm::length (h - cg.out),
			            glm::length (h - glm::vec3 (go[0], go[1], go[2])),
			            FistGap (p, cg.gun) / m2u * 100.0f,
			            cg.onLimb ? "on" : "not on");
			if (!onGun)
			{
				// (a limb's aim: where the limb's top is now in its column, against the aim and the hand)
				glm::vec3 top (0.0f, 0.0f, -999.0f);
				LimbTop (g_, cg.gun, cg.out.x, cg.out.y, top);
				Con_Printf ("corpsegrip: grip %d: the aim at z %.1f, the limb's top now %.1f, the hand at %.1f (%.1f %.1f off across)\n",
				            step,
				            cg.out.z,
				            top.z,
				            h.z,
				            h.x - cg.out.x,
				            h.y - cg.out.y);
				// (small1213b: the hand's point and the closed fist against the limb: a fist resting on a limb its
				// point is beyond the reach of is a limb touched and not taken)
				float fistGap = 1e30f, lowest = 1e30f;
				if (PoseFist (p))
					for (const glm::vec4& s : fistSpheres)
					{
						const float d = qvr::box3d::ragdollGap (num, glm::vec3 (s));
						if (d >= 0.0f)
							fistGap = fminf (fistGap, d - s.w);
						lowest = fminf (lowest, s.z - s.w);
					}
				Con_Printf ("corpsegrip: grip %d: the hand's point %.1f u off the limb, its fist %.1f u (%d spheres, the lowest at z %.1f)\n",
				            step,
				            qvr::box3d::ragdollGap (num, h),
				            fistGap,
				            (int)fistSpheres.size (),
				            lowest);
			}
		}
	}
	if (cg.frames == cg.readAt)
	{
		const bool limb = qvr::box3d::ragdollHeld (p.ed (), 1) != 0;
		// (its dead hand's: deathgun's count of guns taken from a dead hand; the lying one: gone, or the hand full and
		// not with a limb)
		const bool gunTaken = step == 4 ? deathgunStats ().grabbed > cg.grabbed0
		                                : !gunEd || gunEd->free || (!limb && qc::VR_Hand_Free (p, 1.0f, 0.0f) == 0.0f);
		// (on the gun: a limb under the hand too, the choice this tests; beyond its reach, the limb taken shows the hand
		// was on one: the hand coming down on a limb may push it a little out of ragdollReach before the grip. The dead
		// hand's gun (4): the gun taken, the corpse yielding when a limb was under the hand too (now and then the corpse
		// settles off the aim before the grip: the gun's alone, "not on"). The loose gun (6): the gun taken, whatever the
		// edict order (the let go gun is a new edict, numbered either way: below the corpse its touch takes it first, the
		// corpse not asked to yield; above it, the corpse yields: printed)
		// The limb beyond the loose gun (5): the limb, or the gun when it slid under the hand as the grip closed (the hand
		// nearer its drawn shape than kLooseOutCm then: its fist test passed, a take that is right); a take of a gun
		// kLooseOutCm or more off the hand all the while is the failure this catches.
		const bool yielded = qvr::physics::corpseYields () != cg.yields0;
		const bool slidUnder = gunTaken && cg.minDrawn < kLooseOutCm * 0.01f * m2u;
		const bool ok = step == 4   ? gunTaken && !limb && (yielded || !cg.onLimb)
		                : onGun     ? gunTaken && !limb
		                : step == 5 ? (limb && !gunTaken) || slidUnder
		                            : limb && !gunTaken;
		static constexpr const char* names[4] = {"a limb beyond its dead hand's gun",
		                                         "its dead hand's gun",
		                                         "a limb beyond the gun lying on it",
		                                         "the gun lying on it"};
		char* const what = Msg ();
		snprintf (what,
		          sizeof cg.msgs[0],
		          "corpsegrip: the grip on %s: %s (the hand %.1f cm from the gun's box, %.1f cm from it, nearest %.1f, %s a limb%s)",
		          names[step - 3],
		          gunTaken ? "the gun taken"
		          : limb   ? "a limb taken"
		                   : "nothing taken",
		          cg.gap / m2u * 100.0f,
		          cg.drawn / m2u * 100.0f,
		          step >= 5 && cg.minDrawn < 1e29f ? cg.minDrawn / m2u * 100.0f : -1.0f,
		          cg.onLimb ? "on" : "not on",
		          yielded ? "; the corpse yielded" : "");
		Check (what, ok);
		Cmd ("vr_mock_hand_glide 0\n");
		if (step == 5 || step == 6 || !gunTaken)
			Cmd ("-grabmain\n");
	}
	if (step == 4 && cg.frames == cg.readAt + kDropUp)
	{
		// (laid level across its chest, as a player puts a thing down on a body lying on its back: a beam over its chest,
		// its ends over its arms. Let go of where it lay, over the dead forearm lying flat on the floor with
		// vr_knockdown_gun_level 1, it rolled off onto the floor every time, corpsegun7; held as the mock's level
		// controller holds it, vr_gunangle down, it stood on its muzzle and toppled off; laid across its thighs, it fell
		// between them, corpsegun8. The player stays where he knelt for its dead hand's gun, the chest within the arm's
		// reach: moved beside the corpse's middle, he was among its limbs. Without a chest: over its box's middle.)
		glm::vec3 chest;
		glm::vec3 pelvis, head, feet;
		const bool body = qvr::box3d::ragdollPartCentre (E (g_)->origin, -4, chest, "chest") == num &&
		                  qvr::box3d::ragdollStance (num, pelvis, head, feet) &&
		                  glm::length (glm::vec2 (head - pelvis)) > 1.0f;
		glm::vec3 mid = body ? chest : (glm::vec3 (E (g_)->absmin) + glm::vec3 (E (g_)->absmax)) * 0.5f;
		float top = -1e30f;
		glm::vec3 t;
		if (LimbTop (g_, 0, mid.x, mid.y, t))
			top = t.z;
		cg.turn = 0.0f;
		if (body)
		{
			// (its barrel across the body, away from the hand: the hand turned to it over the drop point, kDropDown;
			// turned back at the next reach)
			const glm::vec2 along = glm::normalize (glm::vec2 (head - pelvis));
			const glm::vec2 across (-along.y, along.x);
			const float yawR = atan2f (across.y, across.x) * 57.29578f;
			const glm::vec2 toHand (E (p)->handpos.x - mid.x, E (p)->handpos.y - mid.y);
			const float yaw = glm::dot (toHand, across) > 0.0f ? yawR + 180.0f : yawR;
			float turn = yaw - E (p)->handrot.y;
			turn -= 360.0f * floorf ((turn + 180.0f) / 360.0f); // (-180..180)
			cg.turn = turn;
			// (the hand kDropBack back from the chest along the barrel: the gun's middle over it)
			const float rad = yaw / 57.29578f;
			mid -= glm::vec3 (cosf (rad), sinf (rad), 0.0f) * kDropBack;
		}
		cg.drop = top > -1e29f ? glm::vec3 (mid.x, mid.y, top + kDropOver) : E (p)->handpos;
		Con_Printf ("corpsegrip: drop: %s at %.0f %.0f %.1f (the top %.1f), the hand turned %.0f from %.0f %.0f %.0f\n",
		            body ? "across its chest" : "over its box's middle",
		            cg.drop.x,
		            cg.drop.y,
		            cg.drop.z,
		            top,
		            cg.turn,
		            E (p)->handpos.x,
		            E (p)->handpos.y,
		            E (p)->handpos.z);
	}
	// (glided over it, as a hand moves, then down onto it and held still: let go of at rest, not thrown; carried there
	// at the drop's height, the gun under the hand swept the limbs on the way)
	if (step == 4 && (cg.frames == cg.readAt + kDropUp || cg.frames == cg.readAt + kDropDown))
	{
		const bool up = cg.frames == cg.readAt + kDropUp;
		if (!up)
		{
			// (its yaw, then level: the hand pitched by vr_gunangle, the gun held level; with the mock's controller
			// level the gun points vr_gunangle down, it stood on its muzzle on the body and toppled off)
			cg.tilt = bi::cvar (Str (PR_SetEngineString ("vr_gunangle")));
			snprintf (line, sizeof line, "vr_mock_hand_turn main 0 %g 0\nvr_mock_hand_turn main %g 0 0\n", cg.turn, cg.tilt);
			Cmd (line);
			cg.turned = true;
		}
		snprintf (line,
		          sizeof line,
		          "vr_mock_hand_glide %g\nvr_mock_hand_to main %g %g %g\n",
		          up ? kDropLift : kDescend,
		          cg.drop.x,
		          cg.drop.y,
		          cg.drop.z + (up ? kOver : 0.0f));
		Cmd (line);
	}
	// (let go of once the hand is on the drop point, kDropWait frames at most)
	// (or once it stops on the way down: the gun under it on the body, pressed on, shoved it)
	if (step == 4 && cg.letGo < 0 && cg.frames > cg.readAt + kDropDown &&
	    (glm::length (E (p)->handpos - cg.drop) < kDropTol || cg.frames >= cg.readAt + kDropDown + kDropWait ||
	     (cg.frames > cg.readAt + kDropDown + kStartFrames && handMoved < kStopped)))
	{
		cg.letGo = cg.frames;
		Con_Printf ("corpsegrip: let go %.1f u off the drop point (over the corpse by %g), %d frames after the grip, the hand turned %.0f to yaw %.0f\n",
		            glm::length (E (p)->handpos - cg.drop),
		            kDropOver,
		            cg.frames - cg.gripAt,
		            cg.turn,
		            E (p)->handrot.y);
		Cmd ("-grabmain\nvr_mock_hand_glide 0\n");
	}
	// (the let go gun come to rest: kStillFrames frames without moving, kSettleMax at most)
	bool settled = false;
	if (step == 4 && cg.letGo >= 0 && cg.frames > cg.letGo + kStillFrames)
	{
		const Ent t = ThrownNear (G->world, E (g_)->origin);
		const glm::vec3 at = t ? E (t)->origin : glm::vec3 (0.0f);
		cg.still = t && glm::length (at - cg.last) < 0.05f ? cg.still + 1 : 0;
		cg.last = at;
		settled = cg.still >= kStillFrames || cg.frames >= cg.letGo + kSettleMax;
		if (settled)
		{
			cg.gun = t ? NUM_FOR_EDICT (t.ed ()) : 0;
			Con_Printf ("corpsegrip: the let go gun %d at rest %d frames after (%s): %.1f u from the drop point, %s a limb\n",
			            cg.gun,
			            cg.frames - cg.letGo,
			            cg.still >= kStillFrames ? "still" : "given up",
			            glm::length (at - cg.drop),
			            qvr::box3d::ragdollReach (num, at) ? "on" : "not on");
			// (corpsegun8: whether it stayed on the corpse, held up by a limb (restsOnRagdoll, its touch's own test).
			// Printed, not checked: laid level across the chest it still slid off 2 times in 5 with
			// vr_knockdown_gun_level 1 (ROUND26 corpsegun8); cases 5 and 6 then grip it where it lies, by the corpse)
			Con_Printf ("corpsegrip: the gun let go of over its chest: %s (%.1f u from the drop point, %.1f u up)\n",
			            cg.gun > 0 && qvr::box3d::restsOnRagdoll (cg.gun) ? "it lies on the corpse" : "it slid off the corpse",
			            glm::length (at - cg.drop),
			            at.z - E (g_)->absmin.z);
		}
	}
	if (step == 4 ? settled : cg.frames == cg.readAt + kLetGoFrames)
	{
		cg.frames = 0;
		G->vr_agt_step = step == 6 ? 0.0f : (float)(step + 1);
		if (step == 6)
		{
			qc::VR_AGT_Remove (g_);
			G->vr_agt_grunt = G->world;
			cg.cs = 1;
		}
		return;
	}
	cg.frames++;
}

} // namespace qc

#endif
