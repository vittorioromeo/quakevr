// vr_agbodypose_test.cpp -- agpose's tests (ROUND29 "agpose"), hand-written C++: the armed humanoids' bodies as they
// are drawn (drawnpose::seen: every drawn frame, undrawn runs too, the bones are placed all the same). Each ends on
// `agtest: test N over`.
//   306 headlook (a tester's words 2026-12-25: "Armed grunts firing their weapons tend to tilt their head to the side
//       instead of looking directly at the player"): every kind firing every sort of gun, one and two, with you ahead, 30
//       degrees aside, above and below: the angle from where its head looks to your eyes, and its head's tilt, over the
//       0.6 s from each shot.
//   307 backslip ("The fuel/gas tanks [...] seem to lag behind/forward a bit as the humanoids move/rotate"): its tank and
//       its backpack in its chest bone's own space, as drawn: how far they move there while it walks, turns, staggers.
//   308 footslide ("they still move a little bit towards the player, which makes it look like they're skating"): the speed
//       of its feet while they are on the floor, firing, turning on the spot, shoved, moved sideways in its aim; how often
//       each is lifted (long calm steps: 5 a second at most as it fires); whether they cross. In a run's frames (chasing you, going round you) its legs are the frames' own:
//       drawn without a difference (the author, 2026-12-25: "The regular run/walk animations were fine").
//       Drawn (run.sh -Draw): a monster's place between the server's steps moves on only as it is drawn.
//   313 painlegs: replay every pain frame, including the grunt's kneeling painb, and check both drawn legs.
// cvar scratch1: one kind alone (its number + 1). scratch2: one loadout alone (+ 1). scratch3: 308 traces every frame.
// scratch4: 308 does one act alone (+ 1; kFootActs).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "game_bi.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_armedgrunt_play.h"
#include "decls/vr.h"
#include "decls/vr_melee.h"
#include "gview/vr_agbodypose_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../cmd.h"
#include "console.h"
#include "vr_armedkinds.h"
#include "../vr/vr_agfeet.hpp"
#include "../vr/vr_drawnpose.hpp"
#include "../vr/vr_flatkick.hpp"
#include "../vr/vr_held.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Fabs.hpp"

#ifdef QVR_TESTS

	#include <stdio.h>
	#include <stdlib.h>
	#include <string.h>
	#include <glm/common.hpp>
	#include <glm/vec2.hpp>
	#include <glm/geometric.hpp>

namespace
{
namespace bi = game::bi;
using game::Ent;
using game::SelfScope;
using game::Str;
namespace drawnpose = qvr::drawnpose;

constexpr int kMsgs = 8;
constexpr float kDeg = 57.29578f;

struct Words
{
	char text[kMsgs][400];
	int next;
};
Words words;

template <typename... Args>
void Check (bool ok, const char* format, Args... args)
{
	char* const text = words.text[words.next++ % kMsgs];
	snprintf (text, sizeof words.text[0], format, args...);
	qc::VR_AGT_Check (Str (PR_SetEngineString (text)), ok ? 1.0f : 0.0f);
}

struct Load
{
	const char* name;
	float wid, wid2;
};
constexpr Load kLoads[] = {
    {"shotgun", 4.0f, 0.0f},
    {"super shotgun", 5.0f, 0.0f},
    {"nailgun", 6.0f, 0.0f},
    {"grenade launcher", 8.0f, 0.0f},
    {"rocket launcher", 10.0f, 0.0f},
    {"lightning gun", 11.0f, 0.0f},
    {"two shotguns", 4.0f, 4.0f},
    {"two nailguns", 6.0f, 6.0f},
};
constexpr int kLoadCount = (int)(sizeof kLoads / sizeof kLoads[0]);
constexpr Load kFlamer = {"flamethrower", 26.0f, 0.0f};
constexpr Load kNailgun = {"nailgun", 6.0f, 0.0f};
constexpr Load kShotgun = {"shotgun", 4.0f, 0.0f};

constexpr const char* kPlaces[] = {"ahead", "aside", "above", "below"};
constexpr int kPlaceCount = 4;
constexpr float kHeadDist = 220.0f; // units you stand off
constexpr float kHeadUp = 110.0f; // ... above or below it
constexpr float kHeadShotFor = 0.6f; // s after a shot its head is watched
constexpr float kHeadShots = 2.0f; // shots watched at each place
constexpr float kHeadMost = 6.0f; // s at each place at the longest
constexpr float kHeadOff = 10.0f; // degrees off your eyes it may look, on average
constexpr float kHeadWorst = 15.0f; // ... in any frame
constexpr float kHeadTilt = 6.0f; // degrees its head may lean

constexpr const char* kBackActs[] = {"walking", "turning", "staggering"};
constexpr const char* kFootActs[] =
    {"firing", "turning", "shoved", "sidling", "aside", "chasing", "walking", "stopping", "drifting", "fighting", "circled"};
constexpr int kActCount = 3;
constexpr int kFootActsAlone = 11; // (the last two by scratch4 alone: a run, firing near you, a run; firing, then moved aside too)
constexpr int kFootActCount = 7; // (the feet: going sideways round you, running and in its aim, chasing you, far off, and in its walk's frames)
constexpr int kSidling = 3, kAside = 4, kChasing = 5, kWalking = 6, kStopping = 7, kDrifting = 8, kFighting = 9,
              kCircled = 10;
constexpr float kActTime[] = {5.0f, 4.0f, 5.0f, 5.0f, 5.0f, 6.0f, 3.0f, 6.0f, 9.0f, 14.0f, 9.0f};
constexpr float kStrafe = 180.0f, kStrafeFor = 1.3f,
                kFightFrom = 300.0f; // fighting: you go from side to side before it (units/s, s, units), it does what it will
constexpr float kCircle = 50.0f; // circled: degrees/s you run round it
constexpr float kNearAt = 1.7f, kFarAt = 3.3f; // s: you are near it, far off again
constexpr float kDriftAt = 2.2f, kDriftSpeed = 40.0f; // s, units/s: moved on towards you, then to its left
constexpr float kAsideFlip = 2.5f; // s to one side, then to the other
constexpr float kPutFor = 0.4f; // s from its being put back home its feet are not looked at
constexpr float kAsideSpeed = 60.0f; // units/s it is moved sideways in its aim
constexpr float kSlipMost = 0.5f; // units a tank or a pack may move on its back
constexpr float kFootFloor = 0.8f; // units over its lowest a foot is still on the floor (a firing stance has one 2 up)
constexpr float kFootHigh = 2.5f; // units over the floor that lowest is at most: higher is in the air
constexpr float kFootRest = 3.0f; // units/s that lowest comes up after it (a stance changed)
constexpr float kUncross = 0.25f; // s after a run's frame its feet may be crossed yet (those put them down so: a step sets it right)
constexpr float kSlideMost = 6.0f; // units/s a foot on the floor may slide, on average, whatever it does but

// What it does, for the feet (by what it was put to, its animation and its shots), and why a foot on the floor moved.
constexpr const char* kStates[] =
    {"firing", "aiming", "reloading", "turning", "shoved", "walking", "running", "other", "sidling", "aside", "changing", "walking"};
constexpr int kStateCount = 12; // (changing: between a run's frames and a stance's)
constexpr int kStateSidling = 8, kStateAside = 9, kStateChanging = 10, kStateWalking = 11;
constexpr const char* kWhys[] = {"its pose", "a step", "held", "too short", "its joints"};
constexpr int kWhyCount = 5;
constexpr float kStateLeast = 1.0f; // foot seconds on the floor a state is judged by,
constexpr float kRunLeast = 1.0f; // ... seconds of walking or running,
constexpr float kStepsMost = 5.0f; // steps/s while it fires (the author: "the steps are too frequent"; 5 to 7 then)
constexpr float kCrossMost = 0.05f; // share of the time its feet may be crossed
constexpr float kShinsNear = 3.0f; // units between the middles of two shins that go through each other
constexpr float kReloadAt = 2.5f; // s into the firing it reloads, asked to
constexpr float kReloadFor = 1.0f; // s it takes at the least
constexpr float kFireFor = 0.4f; // s after a shot it is still firing

struct Feet
{
	float down, slid; // foot seconds on the floor, units slid
	float why[kWhyCount], whyDown[kWhyCount];
	float way, time; // the body's
	int steps;
	float crossed, near; // s its feet were crossed (from side to side of its body), its shins as good as through each other
	float gap, shins; // the least of its feet from side to side, and between its shins
	int frames, differ; // drawn; its legs not the frames' own in
	float off; // ... by how much at most (rig2::legsOff)
};

struct Box // a point's reach in a space of its own
{
	glm::vec3 lo, hi;
	int n;
	void add (const glm::vec3& p)
	{
		lo = n > 0 ? glm::min (lo, p) : p;
		hi = n > 0 ? glm::max (hi, p) : p;
		n++;
	}
	float reach () const
	{
		return n > 1 ? 0.5f * glm::length (hi - lo) : 0.0f;
	}
};

struct Worst
{
	float off, tilt, sumOff, sumTilt, at; // (at: s from its place that it was furthest off)
	int n;
};

struct BodyPose
{
	bool begun, loading;
	int kind, kinds, load, loads, place, act;
	glm::vec3 home;
	float yaw, t0, last, spawnAt;
	bool armed;
	float shots, shotAt;
	int volleys;
	Worst w;
	int rows, bad;
	float mostOff, mostTilt;
	// the back
	Box tank[2], pack[2]; // (the thing's origin, a point 12 units along its up)
	int tanks, packs;
	float mostSlip;
	int runFrames, runDiffer; // frames of a run drawn, those whose legs weren't the frames' own
	float kicked;
	// the feet
	glm::vec3 sole[2];
	bool had, up[2];
	float ranAt; // when it was last drawn in a run's frame
	int gait; // how many of the frames it was last drawn between are a run's
	float slid[2], down[2], low[2], fast;
	int steps[2];
	Feet states[kStateCount];
	glm::vec3 body;
	float feetShots, feetShotAt;
	int firingStepFrames;
	float floor;
	// Pain animation, sampled in body-relative coordinates.
	int painFrames, painPoses, painDiffer, kneeling;
	glm::vec3 knee[2];
	float kneeJump, soleJump;
};
BodyPose bp;

glm::vec3 Eyes (Ent p)
{
	return E (p)->origin + E (p)->view_ofs;
}

const char* KindName (QG_VIEW* G, int kind)
{
	qc::VR_AM_Row ((float)kind);
	return G->vr_am_name.c_str ();
}

// How far apart two bones are at the nearest (as `n` + 1 points along each).
float Apart (const glm::vec3& a, const glm::vec3& b, const glm::vec3& c, const glm::vec3& d)
{
	constexpr int n = 8;
	float least = 1e9f;
	for (int i = 0; i <= n; i++)
	{
		const glm::vec3 p = glm::mix (a, b, (float)i / n), way = d - c;
		const float t = glm::clamp (glm::dot (p - c, way) / qbi::max_ (glm::dot (way, way), 0.01f), 0.0f, 1.0f);
		least = qbi::min_ (least, glm::distance (p, c + way * t));
	}
	return least;
}

// Its map, an empty room 1,280 units wide: loaded when another runs. True once you are there, the others put away.
bool Room (QG_VIEW* G)
{
	if (strcmp (sv.name, "vrmelee-recording") != 0)
	{
		if (!bp.loading)
			Cbuf_AddText ("map vrmelee-recording\n");
		bp.loading = true;
		return false;
	}
	for (int e = 1; e < qcvm->num_edicts; e++)
	{
		auto* ed = EDICT_NUM (e);
		if (ed->free)
			continue;
		const Ent actor (EDICT_TO_PROG (ed));
		// The first gunner takes the player's place. A freshly loaded room can still have
		// the spawn's telefrag trigger there until its 0.2 s lifetime ends.
		if (actor->owner == G->vr_agt_player && actor->touch == game::Fn (fnum::tdeath_touch))
			return false;
		if (((int)ed->v.flags & FL_MONSTER) != 0)
			bi::remove (actor);
	}
	return true;
}

void SpawnIt (QG_VIEW* G, const Load& load)
{
	const Ent was = G->self;
	const Ent m = bi::spawn ();
	G->self = m;
	bi::setorigin (m, bp.home);
	E (m)->angles = glm::vec3 (0.0f, bp.yaw, 0.0f);
	E (m)->weapon = load.wid;
	E (m)->weapon2 = load.wid2;
	qc::VR_AM_Spawn ((float)bp.kind);
	G->self = was;
	G->vr_agt_grunt = m;
	bi::makevectors (glm::vec3 (0.0f, bp.yaw, 0.0f));
	bi::setorigin (G->vr_agt_player, bp.home + G->v_forward * kHeadDist);
	qc::VR_AGT_Hunt (m);
	bp.t0 = bp.spawnAt = bp.last = G->time;
	bp.armed = false;
	bp.shots = 0.0f;
	bp.shotAt = -10.0f;
	bp.firingStepFrames = 0;
	bp.volleys = 0;
	bp.kicked = 0.0f;
	bp.had = false;
	bp.floor = 0.0f;
}

void Done (QG_VIEW* G)
{
	qc::VR_AGT_Remove (G->vr_agt_grunt);
	qc::VR_AGT_ClearWeapons ();
	G->vr_agt_grunt = G->world;
	G->vr_agt_step = 0.0f;
}

bool Holds (const Load& load, Ent g)
{
	return E (g)->vr_ag_prop && E (E (g)->vr_ag_prop)->weapon == load.wid && (load.wid2 == 0.0f || E (g)->vr_ag_prop2);
}

// You at `at`, still.
void Stand (Ent p, const glm::vec3& at)
{
	bi::setorigin (p, at);
	E (p)->velocity = glm::vec3 (0.0f);
	E (p)->health = 100.0f;
}

bool NextKind ()
{
	bp.kind++;
	while (bp.kind < bp.kinds && (bp.kind == 4 || bp.kind == 5) && Cvar_VariableValue ("vr_ad_mounted") == 0.0)
		bp.kind++; // (AD's knights: with its data)
	return bp.kind < bp.kinds;
}

// ---- 306

void HeadSample (QG_VIEW* G, Ent p, Ent g)
{
	drawnpose::Seen s;
	if (!drawnpose::seen (NUM_FOR_EDICT (g.ed ()), s) || !s.body)
		return;
	const glm::vec3 to = glm::normalize (Eyes (p) - s.headAt);
	const float off = kDeg * za::acos (qbi::max_ (-1.0f, qbi::min_ (1.0f, glm::dot (to, s.headFw))));
	const float tilt = kDeg * za::fabs (za::asin (qbi::max_ (-1.0f, qbi::min_ (1.0f, s.headLeft.z))));
	if (off > bp.w.off)
		bp.w.at = G->time - bp.t0;
	bp.w.off = qbi::max_ (bp.w.off, off);
	bp.w.tilt = qbi::max_ (bp.w.tilt, tilt);
	bp.w.sumOff += off;
	bp.w.sumTilt += tilt;
	bp.w.n++;
}

void HeadFrame (QG_VIEW* G, Ent p, Ent g)
{
	const Load& load = kLoads[bp.load];
	// (you where the place says, against the way it faces: held 30 degrees aside, it cannot turn to you)
	bi::makevectors (glm::vec3 (0.0f, bp.yaw + (bp.place == 1 ? 30.0f : 0.0f), 0.0f));
	const float up = bp.place == 2 ? kHeadUp : bp.place == 3 ? -kHeadUp : 0.0f;
	// (below: it stands on nothing, up in the room, you on the floor)
	bi::setorigin (g, bp.home + glm::vec3 (0.0f, 0.0f, up < 0.0f ? -up : 0.0f));
	E (g)->velocity = glm::vec3 (0.0f);
	E (g)->flags = (float)((int)E (g)->flags | FL_ONGROUND);
	E (g)->angles = glm::vec3 (0.0f, bp.yaw, 0.0f);
	E (g)->health = 1000.0f;
	Stand (p, bp.home + G->v_forward * kHeadDist + glm::vec3 (0.0f, 0.0f, up > 0.0f ? up : 0.0f));
	if (E (g)->vr_ag_shots != bp.shots)
	{
		if (E (g)->vr_ag_shots > 0.0f && G->time > bp.t0 + 0.5f)
		{
			bp.volleys += G->time > bp.shotAt + kHeadShotFor ? 1 : 0;
			bp.shotAt = G->time;
		}
		bp.shots = E (g)->vr_ag_shots;
	}
	if (G->time < bp.shotAt + kHeadShotFor)
		HeadSample (G, p, g);
	if (bp.volleys <= (int)kHeadShots && G->time < bp.t0 + kHeadMost)
		return;
	const Worst& w = bp.w;
	const bool ok = w.n > 0 && w.sumOff <= kHeadOff * (float)w.n && w.off <= kHeadWorst && w.tilt <= kHeadTilt;
	Con_Printf ("headlook: %-16s %-16s you %s: %.1f degrees off your eyes (%.1f at worst, at %.2f s), tilted %.1f (%.1f), %d frames%s\n",
	            KindName (G, bp.kind),
	            load.name,
	            kPlaces[bp.place],
	            w.sumOff / (float)glm::max (w.n, 1),
	            w.off,
	            w.at,
	            w.sumTilt / (float)glm::max (w.n, 1),
	            w.tilt,
	            w.n,
	            w.n == 0 ? ": never fired"
	            : ok     ? ""
	                     : " BAD");
	if (w.n > 0)
	{
		bp.rows++;
		bp.bad += ok ? 0 : 1;
		bp.mostOff = qbi::max_ (bp.mostOff, w.off);
		bp.mostTilt = qbi::max_ (bp.mostTilt, w.tilt);
	}
	bp.w = Worst {};
	bp.t0 = G->time;
	bp.shotAt = -10.0f;
	bp.volleys = 0;
	if (++bp.place < kPlaceCount)
		return;
	bp.place = 0;
	Done (G);
	if (++bp.load >= bp.loads)
	{
		bp.load = bp.loads == kLoadCount ? 0 : bp.loads - 1;
		(void)NextKind ();
	}
}

// ---- 307, 308: what it does

// The one act asked for (scratch4), or -1.
int OneAct ()
{
	return qbi::min_ ((int)Cvar_VariableValue ("scratch4"), kFootActsAlone) - 1;
}

// You make it walk (you run round it far off), turn on the spot (you circle near it) or stagger (you kick it).
void ActFrame (QG_VIEW* G, Ent p, Ent g, bool feet)
{
	const float t = G->time - bp.t0;
	const glm::vec3 from = E (g)->origin;
	// (circled: by the clock; vectoyaw gives whole degrees, a tick's way is less)
	const float now = feet && bp.act == kCircled ? bp.yaw + kCircle * t : bi::vectoyaw (E (p)->origin - from);
	E (g)->health = 1000.0f;
	E (p)->health = 100.0f;
	E (p)->velocity = glm::vec3 (0.0f);
	const bool shoved = bp.act == 2;
	const float dt = G->time - bp.last;
	const float turn = bp.act == 1 ? 120.0f : shoved || feet ? 0.0f : 35.0f; // (degrees/s round it)
	const float dist = shoved && !feet                                             ? 48.0f
	                   : bp.act == 1                                               ? 150.0f
	                   : feet && bp.act == kStopping && t >= kNearAt && t < kFarAt ? 200.0f
	                   : feet && (bp.act < kChasing || bp.act == kWalking || bp.act == kDrifting || bp.act == kCircled)
	                       ? 220.0f
	                       : 520.0f;
	if (feet && bp.act == kFighting)
	{
		// (you before the place it began at, not before it: nothing moves it but itself)
		const int leg = (int)(t / kStrafeFor);
		const float in = t - (float)leg * kStrafeFor;
		const float side = kStrafe * (leg % 2 == 0 ? in - 0.5f * kStrafeFor : 0.5f * kStrafeFor - in);
		bi::makevectors (glm::vec3 (0.0f, bp.yaw, 0.0f));
		bi::setorigin (p, bp.home + G->v_forward * kFightFrom + G->v_right * side);
		return;
	}
	bi::makevectors (glm::vec3 (0.0f, now + turn * dt, 0.0f));
	glm::vec3 at = from + G->v_forward * dist;
	at.z = E (p)->origin.z;
	if (feet && bp.act == kSidling && qc::VR_AG_Ranges (g, g) != 0.0f)
	{
		// (as near as its gun likes you: it goes round you, its shots held)
		at = glm::vec3 (from.x, from.y, at.z) + G->v_forward * G->vr_ag_rpref;
		g.set (&qfields::attack_finished, G->time + 1.0f);
		g.set (&qfields::lefty, t < kAsideFlip ? 1.0f : 0.0f);
		g.set (&qfields::vr_ag_rflip, G->time + 1.0f);
	}
	bi::setorigin (p, at);
	if (feet && bp.act == kWalking)
	{
		// (an armed one fights in its run's frames alone: its walk's put on it as it runs, its shots held)
		const qvr::agfeet::Frames& walk = qvr::agfeet::gaits[bp.kind].walk;
		g.set (&qfields::attack_finished, G->time + 0.3f);
		E (g)->frame = (float)(walk.first + (int)(t * 10.0f) % (walk.last - walk.first + 1));
	}
	if (feet && bp.act == kCircled)
		g.set (&qfields::attack_finished, 0.0f);
	if (feet && bp.act == kDrifting)
	{
		// (it fires on, its own steps to its left as well)
		g.set (&qfields::attack_finished, 0.0f);
		g.set (&qfields::lefty, 1.0f);
		g.set (&qfields::vr_ag_rflip, G->time + 1.0f);
	}
	if (feet && OneAct () >= 0 && (bp.act == kChasing || (bp.act == kStopping && (t < kNearAt || t >= kFarAt))))
		g.set (&qfields::attack_finished, G->time + 0.3f); // (it only runs)
	if (feet && (bp.act == kAside || bp.act == kDrifting) && G->time >= bp.kicked)
	{
		// (a tenth of a second's way, as its own steps)
		constexpr float each = 0.1f;
		bp.kicked = G->time + each;
		const SelfScope selfScope (g);
		const float way = bp.act == kDrifting ? (t < kDriftAt ? 0.0f : 90.0f) : t < kAsideFlip ? 90.0f : -90.0f;
		bi::walkmove (E (g)->angles.y + way, (bp.act == kDrifting ? kDriftSpeed : kAsideSpeed) * each);
	}
	if (feet && bp.act == 0 && bp.kicked == 0.0f && t > kReloadAt)
	{
		bp.kicked = t;
		const SelfScope selfScope (g);
		qc::vr_ag_reload1 (g);
	}
	if (!shoved || t < bp.kicked)
		return;
	bp.kicked = t + 1.3f;
	if (feet)
	{
		// (pushed back, on its feet)
		E (g)->velocity = G->v_forward * -160.0f;
		return;
	}
	bi::vectoangles (from - E (p)->origin);
	E (p)->angles = E (p)->v_angle = glm::vec3 (0.0f, now + 180.0f, 0.0f);
	p.set (&qfields::vr_bash_time, 0.0f);
	const SelfScope selfScope (p);
	qvr::flatkick::setGameKicking (true, false);
	qc::VR_FlatShove (0.0f, 1.0f);
	qvr::flatkick::setGameKicking (false);
}

// A worn thing's origin and up in its wearer's chest bone's space, as drawn.
bool OnBack (int num, const drawnpose::Seen& body, Box (&box)[2])
{
	drawnpose::Seen s;
	if (!drawnpose::seen (num, s))
		return false;
	const glm::quat back = glm::inverse (body.chest.rot);
	const glm::mat3 axes = qvr::held::axesFromAngles (&s.angles[0], false);
	box[0].add (back * (s.origin - body.chest.pos));
	box[1].add (back * (s.origin + axes[2] * 12.0f - body.chest.pos));
	return true;
}

void BackSample (Ent g)
{
	drawnpose::Seen body;
	if (!drawnpose::seen (NUM_FOR_EDICT (g.ed ()), body) || !body.body)
		return;
	const Ent prop = E (g)->vr_ag_prop;
	const Ent tank = prop ? Ent (E (prop)->vr_fuellink) : Ent (0);
	const Ent pack = E (g)->vr_wp_pack;
	if (tank && E (tank)->modelindex)
		bp.tanks += OnBack (NUM_FOR_EDICT (tank.ed ()), body, bp.tank) ? 1 : 0;
	if (pack && E (pack)->vr_wp_state == 1.0f && E (pack)->modelindex)
		bp.packs += OnBack (NUM_FOR_EDICT (pack.ed ()), body, bp.pack) ? 1 : 0;
}

void FootSample (QG_VIEW* G, Ent g)
{
	drawnpose::Seen s;
	const bool put = bp.act >= kSidling && G->time < bp.t0 + kPutFor; // (drawn on its way home)
	if (!drawnpose::seen (NUM_FOR_EDICT (g.ed ()), s) || !s.feet || put)
	{
		bp.had = false;
		return;
	}
	const float dt = G->time - bp.last;
	if (E (g)->vr_ag_shots != bp.feetShots)
	{
		bp.feetShots = E (g)->vr_ag_shots;
		bp.feetShotAt = G->time;
	}
	// (by the frames it is drawn between; the run's are the server's own row's)
	qc::VR_AM_Row ((float)bp.kind);
	const auto runsIn = [&] (int frame) { return frame >= (int)G->vr_am_f_run && frame < (int)G->vr_am_f_run + 8; };
	const auto gaitIn = [&] (int frame)
	{ return runsIn (frame) || (bp.act == kWalking && qvr::agfeet::walks (bp.kind, frame)); };
	const int gait = (gaitIn (s.from) ? 1 : 0) + (gaitIn (s.to) ? 1 : 0);
	const bool moving = bp.had && dt > 0.0f && glm::length (glm::vec2 (s.origin) - glm::vec2 (bp.body)) > 40.0f * dt;
	int state = 7;
	if (gait == 2)
		state = bp.act == kSidling || bp.act == kAside ? kStateSidling : bp.act == kWalking ? kStateWalking : 6;
	else if (gait == 1 || bp.gait > 0) // (its feet's way since the last frame)
		state = kStateChanging;
	else if (bp.act == 1 && !moving)
		state = 3;
	else if (bp.act == 2 && G->time < bp.kicked - 0.5f)
		state = 4;
	else if (bp.act == kAside)
		state = kStateAside;
	else if (E (g)->vr_agp_rl_at > 0.0f && G->time < E (g)->vr_agp_rl_at + kReloadFor)
		state = 2;
	else if (G->time < bp.feetShotAt + kFireFor)
		state = 0;
	else if (E (g)->vr_ag_aimw > 0.0f)
		state = 1;
	bp.gait = gait;
	bp.ranAt = gait > 0 ? G->time : bp.ranAt;
	Feet& f = bp.states[state];
	bp.floor = qbi::min_ (bp.floor, qbi::min_ (s.sole[0].z, s.sole[1].z)); // (some kinds' soles rest under the floor)
	qvr::agfeet::Look look;
	const bool known = qvr::agfeet::lookOf (NUM_FOR_EDICT (g.ed ()), look);
	// A new attack resets vr_ag_shots to zero. Count only steps after a shot,
	// with a visible correction to the firing stance.
	if (state == 0 && bp.feetShots > 0.0f && known && s.legsOff > 0.0f &&
	    (look.why[0] == qvr::agfeet::Why::Step || look.why[1] == qvr::agfeet::Why::Step))
		bp.firingStepFrames++;
	if (bp.had && Cvar_VariableValue ("scratch3") != 0.0)
		Con_Printf ("feettrace: %.3f %s %s body %.1f %.1f yaw %.1f; %s %.2f %.1f %.1f %.1f; %s %.2f %.1f %.1f %.1f; hips %.2f %.2f %.2f chest %.2f %.2f %.2f you %.1f\n",
		            G->time - bp.t0,
		            kStates[state],
		            s.frame,
		            s.origin.x,
		            s.origin.y,
		            s.angles.y,
		            kWhys[(int)look.why[0]],
		            look.missed[0],
		            s.sole[0].x,
		            s.sole[0].y,
		            s.sole[0].z,
		            kWhys[(int)look.why[1]],
		            look.missed[1],
		            s.sole[1].x,
		            s.sole[1].y,
		            s.sole[1].z,
		            0.5f * (s.hip[0].x + s.hip[1].x),
		            0.5f * (s.hip[0].y + s.hip[1].y),
		            0.5f * (s.hip[0].z + s.hip[1].z),
		            s.chest.pos.x,
		            s.chest.pos.y,
		            s.chest.pos.z,
		            bi::vectoyaw (E (G->vr_agt_player)->origin - s.origin));
	if (bp.had)
	{
		f.way += glm::length (glm::vec2 (s.origin) - glm::vec2 (bp.body));
		f.time += dt;
	}
	f.frames++;
	f.differ += s.legsOff != 0.0f ? 1 : 0;
	f.off = qbi::max_ (f.off, s.legsOff);
	if (bp.had && dt > 0.0f)
	{
		bi::makevectors (glm::vec3 (0.0f, s.angles.y, 0.0f));
		const glm::vec2 between = glm::vec2 (s.sole[1]) - glm::vec2 (s.sole[0]);
		const float gap = -glm::dot (between, glm::vec2 (G->v_right));
		const float shins = Apart (s.knee[0], s.ankle[0], s.knee[1], s.ankle[1]);
		f.gap = f.time <= dt * 1.5f ? gap : qbi::min_ (f.gap, gap);
		f.shins = f.time <= dt * 1.5f ? shins : qbi::min_ (f.shins, shins);
		f.crossed += gap < 0.0f && (gait > 0 || G->time > bp.ranAt + kUncross) ? dt : 0.0f;
		f.near += shins < kShinsNear ? dt : 0.0f;
		if (Cvar_VariableValue ("scratch3") != 0.0)
			Con_Printf ("feetgap: %.3f %s %s gap %.1f shins %.1f\n", G->time - bp.t0, kStates[state], s.frame, gap, shins);
	}
	bp.body = s.origin;
	for (int i = 0; i < 2; i++)
	{
		bp.low[i] = bp.had ? qbi::min_ (bp.low[i] + kFootRest * dt, s.sole[i].z) : s.sole[i].z;
		bp.low[i] = qbi::min_ (bp.low[i], bp.floor + kFootHigh);
		const bool up = s.sole[i].z > bp.low[i] + kFootFloor;
		if (bp.had && dt > 0.0f)
		{
			if (!up && !bp.up[i])
			{
				glm::vec3 d = s.sole[i] - bp.sole[i];
				d.z = 0.0f;
				const float way = glm::length (d);
				bp.slid[i] += way;
				bp.down[i] += dt;
				const int why = known ? (int)look.why[i] : 0;
				f.slid += way;
				f.down += dt;
				f.why[why] += way;
				f.whyDown[why] += dt;
				bp.fast = qbi::max_ (bp.fast, way / dt);
			}
			bp.steps[i] += up && !bp.up[i] ? 1 : 0;
			f.steps += up && !bp.up[i] ? 1 : 0;
		}
		bp.up[i] = up;
		bp.sole[i] = s.sole[i];
	}
	bp.had = true;
}

void ActEnd (QG_VIEW* G, bool feet)
{
	const char* name = KindName (G, bp.kind);
	if (feet && (bp.act == kFootActCount - 1 || OneAct () >= 0))
	{
		if (OneAct () < 0)
			Check (bp.firingStepFrames > 0, "footslide: %s steps while firing (%d frames)", name, bp.firingStepFrames);
		for (int i = 0; i < kStateCount; i++)
		{
			const Feet& f = bp.states[i];
			const bool runs = i == 6 || i == kStateSidling || i == kStateWalking;
			if (f.time <= 0.0f)
				continue;
			const float down = qbi::max_ (f.down, 0.001f);
			Con_Printf ("feetstate: %-16s %-10s %5.1f units/s; body %4.0f units/s, %.1f s, %.1f steps/s;",
			            name,
			            kStates[i],
			            f.slid / down,
			            f.way / qbi::max_ (f.time, 0.01f),
			            f.time,
			            f.steps / qbi::max_ (f.time, 0.01f));
			for (int w = 0; w < kWhyCount; w++)
				if (f.whyDown[w] > 0.0f)
					Con_Printf (" %s %.1f (%.0f%% at %.0f)",
					            kWhys[w],
					            f.why[w] / down,
					            100.0f * f.whyDown[w] / down,
					            f.why[w] / f.whyDown[w]);
			const float slide = f.slid / down;
			const bool calm = i != 0 || f.steps <= kStepsMost * f.time;
			const bool ok = runs ? f.differ == 0 : slide <= kSlideMost && f.crossed <= kCrossMost * f.time && calm;
			const bool judged = runs ? f.time >= kRunLeast : i != kStateChanging && f.down >= kStateLeast;
			Con_Printf (" legs not the frames' own in %d of %d frames (%.3f at most)%s\n",
			            f.differ,
			            f.frames,
			            f.off,
			            !judged ? " (too short to judge)"
			            : ok    ? ""
			                    : " BAD");
			Con_Printf ("feetcross: %-16s %-10s crossed %.1f%% of %.1f s, shins near %.1f%%, gap %.1f and shins %.1f at least\n",
			            name,
			            kStates[i],
			            100.0f * f.crossed / f.time,
			            f.time,
			            100.0f * f.near / f.time,
			            f.gap,
			            f.shins);
			if (judged)
			{
				bp.rows++;
				bp.bad += ok ? 0 : 1;
				if (runs)
				{
					bp.runFrames += f.frames;
					bp.runDiffer += f.differ;
				}
				else
					bp.mostSlip = qbi::max_ (bp.mostSlip, slide);
			}
			bp.states[i] = Feet {};
		}
	}
	if (feet)
	{
		const float down = bp.down[0] + bp.down[1];
		const float slide = down > 0.0f ? (bp.slid[0] + bp.slid[1]) / down : 0.0f;
		Con_Printf ("footslide: %-16s %-10s feet on the floor slide %.1f units/s (%.0f at worst); lifted %d and %d times in %.0f s; off the floor %.0f%%\n",
		            name,
		            kFootActs[bp.act],
		            slide,
		            bp.fast,
		            bp.steps[0],
		            bp.steps[1],
		            kActTime[bp.act],
		            100.0f * (1.0f - down / (2.0f * kActTime[bp.act])));
	}
	else
	{
		const float tank = qbi::max_ (bp.tank[0].reach (), bp.tank[1].reach ());
		const float pack = qbi::max_ (bp.pack[0].reach (), bp.pack[1].reach ());
		const bool ok = bp.tanks + bp.packs > 0 && tank <= kSlipMost && pack <= kSlipMost;
		Con_Printf ("backslip: %-16s %-16s %-10s tank %.2f units (%d frames), pack %.2f (%d)%s\n",
		            name,
		            bp.load == 0 ? kFlamer.name : kNailgun.name,
		            kBackActs[bp.act],
		            tank,
		            bp.tanks,
		            pack,
		            bp.packs,
		            ok ? "" : " BAD");
		bp.rows++;
		bp.bad += ok ? 0 : 1;
		bp.mostSlip = qbi::max_ (bp.mostSlip, qbi::max_ (tank, pack));
	}
	for (int i = 0; i < 2; i++)
	{
		bp.tank[i] = bp.pack[i] = Box {};
		bp.slid[i] = bp.down[i] = 0.0f;
		bp.steps[i] = 0;
	}
	bp.fast = 0.0f;
	bp.tanks = bp.packs = 0;
	bp.kicked = 0.0f;
	bp.had = false;
}

// ---- 313

// Get the pain frames from the game's animation functions, independently of the
// renderer. Play them in model order at 10 Hz with a stationary body, so every
// branch of a random pain reaction is covered on every run.
bool PainFrame (QG_VIEW* G, Ent g)
{
	struct Pain
	{
		int first, last;
	};
	constexpr Pain knight = {fnum::knight_pain1, fnum::knight_painb11};
	constexpr Pain clips[] = {
	    {fnum::army_pain1, fnum::army_painc13},
	    {fnum::enf_paina1, fnum::enf_paind19},
	    knight,
	    {fnum::hknight_pain1, fnum::hknight_pain5},
	    knight,
	    knight,
	    {fnum::ogre_pain1, fnum::ogre_paine15},
	};
	static_assert (sizeof clips / sizeof clips[0] == (int)armed::rows);
	const Pain clip = clips[bp.kind];
	const auto modelFrame = [] (int fn) { return (int)game::findFrame (fn)->frame; };
	const int first = modelFrame (clip.first), last = modelFrame (clip.last);
	const int frame = first + (int)((G->time - bp.t0) * 10.0f) - 3; // start in a planted stance
	E (g)->nextthink = G->time + 1.0f;
	E (g)->velocity = glm::vec3 (0.0f);
	E (g)->frame = frame < first || frame > last ? 0.0f : (float)frame;

	const int ent = NUM_FOR_EDICT (g.ed ());
	drawnpose::Seen s;
	if (drawnpose::seen (ent, s) && s.feet && s.from >= first && s.from <= last)
	{
		// Each model frame must appear in order, even when drawn many times.
		if (s.from == first + bp.painPoses)
			bp.painPoses++;
		bp.painFrames++;
		bp.painDiffer += s.legsOff != 0.0f ? 1 : 0;
		// Compare adjacent samples only inside painb. Other clips can start
		// far from the preceding clip's last pose.
		if (bp.kind == 0 && s.from >= modelFrame (fnum::army_painb1) && s.to <= modelFrame (fnum::army_painb14) &&
		    s.to >= s.from)
		{
			for (int i = 0; i < 2; i++)
			{
				const glm::vec3 knee = s.knee[i] - s.origin, sole = s.sole[i] - s.origin;
				if (bp.kneeling)
				{
					bp.kneeJump = qbi::max_ (bp.kneeJump, glm::distance (bp.knee[i], knee));
					bp.soleJump = qbi::max_ (bp.soleJump, glm::distance (bp.sole[i], sole));
				}
				bp.knee[i] = knee;
				bp.sole[i] = sole;
			}
			bp.kneeling++;
		}
	}
	if (frame < last + 4)
		return false;

	const char* name = KindName (G, bp.kind);
	Check (bp.painPoses == last - first + 1 && bp.painDiffer == 0,
	       "painlegs: %s saw %d/%d poses, legs differ from the animation in %d of %d frames",
	       name,
	       bp.painPoses,
	       last - first + 1,
	       bp.painDiffer,
	       bp.painFrames);
	if (bp.kind == 0)
		Check (bp.kneeling >= 14 && bp.kneeJump < 5.0f && bp.soleJump < 5.0f,
		       "painlegs: grunt kneel (%d samples), largest knee and sole moves %.2f and %.2f units",
		       bp.kneeling,
		       bp.kneeJump,
		       bp.soleJump);
	bool pickup = G->vr_am_n_take > 0.0f;
	for (int i = 0; i < (int)G->vr_am_n_take; i++)
	{
		const int take = (int)G->vr_am_f_take + i;
		pickup = pickup && qvr::agfeet::standing (bp.kind, take, take, 1.0f) == 0.0f;
	}
	qvr::agfeet::Look look;
	const bool replanted = qvr::agfeet::lookOf (ent, look) &&
	                       (look.why[0] != qvr::agfeet::Why::Pose || look.why[1] != qvr::agfeet::Why::Pose);
	Check (pickup && qvr::agfeet::standing (bp.kind, 0, first, 0.25f) == 0.75f &&
	           qvr::agfeet::standing (bp.kind, last, 0, 0.5f) == 0.0f && replanted,
	       "painlegs: %s releases feet through pain and pickup, replants on standing",
	       name);
	bp.rows++;
	bp.painFrames = bp.painPoses = bp.painDiffer = bp.kneeling = 0;
	bp.kneeJump = bp.soleJump = 0.0f;
	return true;
}

void Verdict (float test)
{
	if (test == 306.0f)
	{
		Check (bp.rows > 0 && bp.bad == 0, "headlook: %d of %d cases looking away or tilted", bp.bad, bp.rows);
		Check (bp.mostOff <= kHeadWorst,
		       "headlook: at most %.0f degrees off your eyes as it fires (%.1f)",
		       kHeadWorst,
		       bp.mostOff);
		Check (bp.mostTilt <= kHeadTilt, "headlook: at most %.0f degrees tilted (%.1f)", kHeadTilt, bp.mostTilt);
	}
	else if (test == 313.0f)
		Check (bp.rows > 0 && bp.bad == 0, "painlegs: %d kinds tested, %d could not be tested", bp.rows, bp.bad);
	else if (test == 307.0f)
		Check (bp.rows > 0 && bp.bad == 0,
		       "backslip: %d of %d slip on the back (at most %.1f units, %.2f at worst)",
		       bp.bad,
		       bp.rows,
		       kSlipMost,
		       bp.mostSlip);
	else
	{
		Check (bp.rows > 0 && bp.bad == 0,
		       "footslide: %d of %d slide on the floor, cross their feet or run on other legs than their frames'",
		       bp.bad,
		       bp.rows);
		Check (bp.mostSlip <= kSlideMost,
		       "footslide: at most %.0f units/s firing, aiming, reloading, turning, shoved, aside (%.1f)",
		       kSlideMost,
		       bp.mostSlip);
		Check (bp.runFrames > 0 && bp.runDiffer == 0,
		       "footslide: in a run's and a walk's frames the legs are the frames' own (%d frames, %d differ)",
		       bp.runFrames,
		       bp.runDiffer);
	}
	bp = BodyPose {};
	Cvar_SetValueQuick (&qvr::vr_agrunt_test, 0.0f);
}
} // namespace

namespace qc
{

void VR_AGBP_Frame (float test)
{
	float* const qg = qcvm->globals;
	QG_VIEW* const G = (QG_VIEW*)qg;
	const Ent p = G->vr_agt_player;
	const Ent g = G->vr_agt_grunt;
	const bool heads = test == 306.0f, pain = test == 313.0f, feet = test == 308.0f || pain;
	E (p)->health = 100.0f;
	if (G->vr_agt_step == 0.0f)
	{
		if (!bp.begun)
		{
			if (!Room (G))
				return;
			bp = BodyPose {};
			bp.begun = true;
			qc::VR_AGT_NeedsDrawn (); // (the drawn pose is what they look at)
			p.set (&qfields::flags, (float)((int)E (p)->flags | 64)); // (FL_GODMODE)
			bp.home = E (p)->origin;
			bp.yaw = E (p)->angles.y;
			const int kind = (int)Cvar_VariableValue ("scratch1"), load = (int)Cvar_VariableValue ("scratch2");
			bp.kind = kind > 0 ? kind - 1 : 0;
			bp.kinds = kind > 0 ? kind : (int)armed::rows;
			bp.load = load > 0 ? load - 1 : 0;
			bp.loads = load > 0 ? load : heads ? kLoadCount : feet ? 1 : 2;
		}
		qc::VR_AGT_ClearShots ();
		if (bp.kind >= bp.kinds)
		{
			Verdict (test);
			return;
		}
		qc::VR_AGPT_EmptyHand (p);
		SpawnIt (G, heads ? kLoads[bp.load] : feet ? kShotgun : bp.load == 0 ? kFlamer : kNailgun);
		G->vr_agt_step = 1.0f;
		return;
	}
	if (!bp.armed)
	{
		// (its weapon made and in its hands; no such one for it: the next)
		const Load& load = heads ? kLoads[bp.load] : feet ? kShotgun : bp.load == 0 ? kFlamer : kNailgun;
		const bool holds = Holds (load, g);
		if (G->time < bp.spawnAt + (holds ? 1.0f : 1.5f))
			return;
		if (!holds)
		{
			if (pain)
				bp.bad++;
			Con_Printf ("agbodypose: %s cannot hold a %s\n", KindName (G, bp.kind), load.name);
			Done (G);
			if (++bp.load >= bp.loads)
			{
				bp.load = 0;
				(void)NextKind ();
			}
			return;
		}
		bp.armed = true;
		bp.act = feet && OneAct () > 0 ? OneAct () : bp.act;
		srand (1); // (the same draws every time: one act alone goes the same way in every run)
		bp.t0 = bp.last = G->time;
		return;
	}
	if (heads)
	{
		HeadFrame (G, p, g);
		return;
	}
	if (g.ed ()->free || E (g)->health <= 0.0f)
	{
		if (pain)
			bp.bad++;
		Con_Printf ("agbodypose: it died\n");
		Done (G);
		(void)NextKind ();
		return;
	}
	if (pain)
	{
		if (PainFrame (G, g))
		{
			Done (G);
			(void)NextKind ();
		}
		return;
	}
	if (feet)
		FootSample (G, g);
	else
		BackSample (g);
	ActFrame (G, p, g, feet);
	bp.last = G->time;
	if (G->time < bp.t0 + kActTime[bp.act])
		return;
	ActEnd (G, feet);
	bp.t0 = G->time;
	if (++bp.act < (feet ? kFootActCount : kActCount) && !(feet && OneAct () >= 0))
	{
		// (another: its fuel and its rounds run out)
		if (!feet)
			Done (G);
		else if (bp.act >= kSidling)
			bi::setorigin (g, bp.home); // (room to go)
		if (feet && bp.act == kWalking)
			bi::setorigin (p, bp.home); // (back in the room, on its floor: the chase leads you out through its wall)
		return;
	}
	bp.act = 0;
	Done (G);
	if (++bp.load >= bp.loads)
	{
		bp.load = 0;
		(void)NextKind ();
	}
}

} // namespace qc

#endif
