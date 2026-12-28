// hip_clock_test.cpp -- vr_systems_test 18: Hipnotic's func_clock (hip_clock.cpp) in the current map: a clock hand
// spawned beside a lamp its event toggles, its spawn's fields checked, then 200 of its thinks run as SV_RunThink runs
// them (time = its nextthink, self the clock, other world), each hand angle checked against the time and each pass of
// 12 against the lamp's toggles. Synchronous (one server frame), both entities removed after; a hash of every angle
// for comparing builds (the idiomatic rewrite's proof, GAME_CPP_IDIOMS.md). Written on game_ent.h.
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/hip.h"
#include "decls/vr.h"
#include "gview/hip_clock_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"

#include "Zancle/Base/Strcmp.hpp"

// the functions' numbers (their game_table.cpp lines)
namespace fnum
{
constexpr int light_use = 2404;
constexpr int clock_think = 6493;
constexpr int clock_firstthink = 6494;
} // namespace fnum

#ifdef QVR_TESTS

namespace
{
using game::Ent;
using game::Fn;
using game::Str;

constexpr int numThinks = 200;
constexpr float startAt = 5.0f; // the clock's cnt: x count / 12 at its spawn

// the hand's angle at time t, as clock_setpos works it out (the same float steps)
float handAngle (float t, float cnt, float count)
{
	float pos = (t + cnt) / count;
	pos = pos - qbi::floor (pos);
	return 360.0f * pos;
}

unsigned hashFloat (unsigned h, float f)
{
	return (h ^ (unsigned)QI (f)) * 16777619u;
}

// every field of an entity, bit for bit (qfields: the progs' fields, entvars_t's first)
unsigned hashFields (unsigned h, Ent e)
{
	const int* const f = (const int*)e.operator->();
	for (unsigned i = 0; i < sizeof (qfields) / sizeof (int); ++i)
		h = (h ^ (unsigned)f[i]) * 16777619u;
	return h;
}

void check (bool ok, const char* what)
{
	qc::VR_Test_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}
namespace bi = game::bi;
} // namespace

namespace qc
{
void HipClock_Test ()
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	const float time0 = g.time;
	const Ent self0 = game::self (), other0 = game::other ();
	qc::VR_Test_Begin (Str::engine ("hipclock_test"));

	// the clock: facing yaw 90, a full turn a minute (count 0: its default 60)
	const Ent clock = game::bi::spawn ();
	clock.set (&qfields::angles, glm::vec3 (0.0f, 90.0f, 0.0f));
	clock.set (&qfields::cnt, startAt);
	clock.set (&qfields::event, Str::engine ("hipclock_t"));
	// what its event fires: light_use toggles START_OFF (spawnflags 1) at each use (style 63: one no map draws)
	const Ent lamp = game::bi::spawn ();
	lamp.set (&qfields::targetname, Str::engine ("hipclock_t"));
	lamp.set (&qfields::style, 63.0f);
	lamp.set (&qfields::use, Fn (Fn (fnum::light_use)));

	g.self = clock;
	qc::func_clock (game::self ());
	g.self = self0;
	unsigned fieldHash = hashFields (2166136261u, clock);
	check (!ZA_STRCMP (clock.str (&qfields::classname).c_str (), "clock"), "its classname is clock");
	check (clock.fn (&qfields::think) == Fn (Fn (fnum::clock_firstthink)), "its first think is clock_firstthink");
	check (clock->nextthink == time0 + 0.1f && clock->ltime == time0, "it thinks in 0.1 s, its last angle the time");
	check (clock->count == 60.0f && clock->cnt == startAt * 5.0f, "a turn a minute, started at cnt x count / 12");
	const glm::vec3 dir = clock->movedir; // (yaw 90: SetMovedir's forward (0 1 0), turned to the hand's axis)
	check (qbi::fabs (dir.x + 1.0f) < 1e-5f && qbi::fabs (dir.y) < 1e-5f && qbi::fabs (dir.z) < 1e-5f,
	       "its axis is -x for a clock facing +y");

	// its thinks
	int fires = 0, passes = 0, badAngles = 0, badThinks = 0;
	unsigned hash = 2166136261u;
	float last = clock->ltime;
	for (int i = 0; i < numThinks; ++i)
	{
		const float t = clock->nextthink;
		const float lit = lamp->spawnflags;
		g.time = t;
		g.self = clock;
		g.other = Ent ();
		game::call (clock.fn (&qfields::think));
		const float ang = handAngle (t, clock->cnt, clock->count);
		const glm::vec3 want = ang * dir;
		if (QI (clock->ltime) != QI (ang) || QI (clock->angles.x) != QI (want.x) ||
		    QI (clock->angles.y) != QI (want.y) || QI (clock->angles.z) != QI (want.z))
			++badAngles;
		if (clock->nextthink != t + 1.0f || clock.fn (&qfields::think) != Fn (Fn (fnum::clock_think)))
			++badThinks;
		passes += last > ang;
		fires += lamp->spawnflags != lit;
		last = ang;
		hash = hashFloat (hashFloat (hashFloat (hashFloat (hash, clock->ltime), clock->angles.x), clock->angles.y),
		                  clock->angles.z);
	}
	check (badAngles == 0, "every hand angle is the time's");
	check (badThinks == 0, "each think sets the next a second on, as clock_think");
	check (passes >= 3 && fires == passes, "its event fires each time the hand passes 12");

	fieldHash = hashFields (hashFields (fieldHash, clock), lamp);
	game::bi::remove (clock);
	game::bi::remove (lamp);
	g.time = time0;
	g.self = self0;
	g.other = other0;
	Con_Printf ("hipclock_test: %d thinks, %d passes of 12, %d fires, %d bad angles, hash %08x, fields %08x\n",
	            numThinks,
	            passes,
	            fires,
	            badAngles,
	            hash,
	            fieldHash);
	qc::VR_Test_Verdict ();
}
} // namespace qc

#endif
