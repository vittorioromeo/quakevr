// vr_arena_ogre_test.cpp -- the Survival Arena's ogres (vr_arena_test 46, vr_arena_ogre.cpp; `map vrarena`), hand-written
// C++. With vr_agogre 0, the waves of 4 seeds, the budget director's and the classic ones: every ogre planned with a
// weapon its wave has unlocked, most with a chainsaw or a drill beside it; each pair of weapons met is then spawned by the
// arena's own spawn: an armed ogre that holds them.
// A test file: built only with the tests (QVR_TESTS).
#include "game_rt.h"
#include "game_bi.h"
#include "game_consts.h"
#include "decls/vr_arena.h"
#include "decls/vr_armedgrunt.h"
#include "gview/vr_arena_ogre_test.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_armedkinds.h"

#ifdef QVR_TESTS

	#include <stdio.h>

namespace bi = game::bi;
using game::Ent;
using game::Str;

namespace
{
namespace arenaogretest
{
constexpr int maxPairs = 96;
constexpr int spawned = 16; // the pairs spawned, spread over those met
constexpr float seeds = 4.0f;

struct Pairs
{
	int n {0};
	float gun[maxPairs] {};
	float gun2[maxPairs] {};
};

struct Count
{
	int ogres {0}, bosses {0}, saws {0}, bad {0};
	char firstBad[160] {};
};

void check (bool ok, const char* what)
{
	qc::VR_AT_Check (ok ? 1.0f : 0.0f, Str::engine (what));
}

void meet (Pairs& pairs, float gun, float gun2)
{
	for (int k = 0; k < pairs.n; k++)
	{
		if (pairs.gun[k] == gun && pairs.gun2[k] == gun2)
		{
			return;
		}
	}
	if (pairs.n < maxPairs)
	{
		pairs.gun[pairs.n] = gun;
		pairs.gun2[pairs.n++] = gun2;
	}
}

// The waves 8 to 30 of this seed.
void waves (float seed, bool director, Count& c, Pairs& pairs)
{
	QCPP_VM ();
	char text[32];
	snprintf (text, sizeof text, "%g", seed);
	bi::cvar_set (Str::engine ("vr_arena_seed"), Str::engine (text));
	G->ar_dir = director ? G->vr_at_dir0 : 0.0f;
	for (float w = 8.0f; w <= 30.0f; w += 1.0f)
	{
		qc::VR_ARENA_Plan (w);
		for (float i = 0.0f; i < G->ar_plan_n; i += 1.0f)
		{
			if ((qc::ArrayGet_ar_plan_kind (i), F (OFS_RETURN)) != qc::VR_ARENA_KIND_OGRE)
			{
				continue;
			}
			const float gun = (qc::ArrayGet_ar_plan_gun (i), F (OFS_RETURN));
			const float gun2 = (qc::ArrayGet_ar_plan_gun2 (i), F (OFS_RETURN));
			const bool saw = gun2 > 0.0f;
			const float row = qc::VR_ARENA_GunRow (saw ? gun2 : gun);
			c.ogres++;
			c.bosses += (qc::ArrayGet_ar_plan_boss (i), F (OFS_RETURN)) > 0.0f ? 1 : 0;
			c.saws += saw ? 1 : 0;
			if (gun <= 0.0f || row < 0.0f || w < qc::VR_ARENA_GunEligible (row) ||
			    (saw && !qc::VR_ARENA_OgrePairs (gun, gun2)))
			{
				if (!c.bad++)
				{
					snprintf (c.firstBad, sizeof c.firstBad, " (seed %g wave %g: %g and %g, row %g)", seed, w, gun, gun2, row);
				}
			}
			meet (pairs, gun, gun2);
		}
	}
}

void planned (const char* who, const Count& c, const Pairs& pairs)
{
	char what[320];
	snprintf (what,
	          sizeof what,
	          "%s waves: %d ogres (%d bosses), %d with a saw or a drill, %d without a weapon of their wave%s; %d loadouts",
	          who,
	          c.ogres,
	          c.bosses,
	          c.saws,
	          c.bad,
	          c.firstBad,
	          pairs.n);
	bi::dprint (Str::engine (what));
	bi::dprint (Str::engine ("\n"));
	check (c.ogres > 0 && c.bosses > 0 && c.bad == 0 && c.saws * 2 > c.ogres && c.saws < c.ogres && pairs.n >= 4, what);
}

// Spawned as a wave's: an armed ogre with both weapons in its hands.
void spawnOne (float gun, float gun2, bool own = false)
{
	QCPP_VM ();
	char what[256];
	G->ar_spawn_gun2 = gun2;
	const Ent m = qc::VR_ARENA_SpawnMonster (qc::VR_ARENA_KIND_OGRE, gun, 2.0f, 0.0f, 0.0f, 0.0f);
	G->ar_spawn_gun2 = 0.0f;
	if (!m)
	{
		check (false, "an ogre finds a place to come in");
		return;
	}
	const Ent one = m->vr_ag_prop, two = m->vr_ag_prop2;
	if (own)
	{
		gun = armed::chainsaw;
		gun2 = armed::grenadeLauncher;
	}
	(void)qc::VR_AG_Decode (gun);
	const float wid = G->vr_ag_dec_wid, flags = G->vr_ag_dec_flags;
	(void)qc::VR_AG_Decode (gun2 > 0.0f ? gun2 : gun);
	const auto holds = [&] (float w, float f)
	{ return (one && one->weapon == w && one->weaponflags == f) || (two && two->weapon == w && two->weaponflags == f); };
	const bool both = holds (wid, flags) && holds (G->vr_ag_dec_wid, G->vr_ag_dec_flags) && (gun2 <= 0.0f || (one && two));
	snprintf (what,
	          sizeof what,
	          "an ogre planned with %g and %g: armed %g kind %g, holds %g and %g",
	          gun,
	          gun2,
	          m->vr_ag,
	          m->vr_ag_kind,
	          one ? one->weapon : -1.0f,
	          two ? two->weapon : -1.0f);
	check (m->vr_ag != 0.0f && m->vr_ag_kind == armed::ogre && both, what);
	qc::VR_AGT_Remove (m);
}
} // namespace arenaogretest
} // namespace

namespace qc
{

void VR_AT46_Begin ()
{
	using namespace arenaogretest;
	QCPP_VM ();
	bi::cvar_set (Str::engine ("vr_agogre"), Str::engine ("0"));
	Pairs director, classic;
	Count dirCount, classicCount;
	for (float seed = 1.0f; seed <= seeds; seed += 1.0f)
	{
		waves (seed, true, dirCount, director);
		waves (seed, false, classicCount, classic);
	}
	planned ("the director's", dirCount, director);
	planned ("the classic", classicCount, classic);
	for (int k = 0; k < spawned && k < director.n; k++)
	{
		const int at = director.n <= spawned ? k : k * director.n / spawned;
		spawnOne (director.gun[at], director.gun2[at]);
	}
	spawnOne (0.0f, 0.0f, true); // (none planned: its own two)
	qc::VR_AT_End ();
}

} // namespace qc

#endif
