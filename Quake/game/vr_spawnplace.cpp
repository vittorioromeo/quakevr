// vr_spawnplace.cpp -- where a player arrives when another stands in his spawn point (spawnspread, his words 2026-12-12:
// "everyone side by side"; docs/vr-port/archive/ROUND28.md, "spawnspread").
//
// Not in deathmatch (coop, splitscreen: its rules and id's telefrag by teleporters stay as they are): PutClientInServer
// asks VR_SpawnPlace_Arrive about the spot SelectSpawnPoint gave, whatever gave it (a coop start, the only
// info_player_start, a campaign's, a checkpoint, AD's). A living player in it (the arrival's teledeath would touch him):
// the first free place beside it, in the spot's row first (right, left, two right...), then the rows before and behind.
// A place is free when
//   - the player's box slides there from the spot in a straight line (no wall between; over a step's height, 18, if it
//     must), and the spot's eyes see its eyes;
//   - a floor is under it, no lower than a step under the spot's own floor (no pit): he stands on it;
//   - nothing solid is in it (a monster, a box, a door), no living player's box is within spawnGap of it, its feet,
//     middle and eyes are in no liquid;
//   - no trigger touches it that doesn't touch the spot too (a teleporter, a changelevel, an item: what a player in the
//     spot would not have set off either).
// He faces as the spot does (VR_BesideSpotTake's marker). No free place (a closet): he arrives in the spot itself; his
// teledeath spares the other players (VR_SpawnPlace_Tdeath, tdeath_touch) and two living players in each other pass
// through each other until they are apart (the engine's VR_PlayersLetOut, world.c): nobody dies, nobody is stuck.
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/base.h"
#include "decls/vr_util.h"
#include "gview/vr_spawnplace.h"
#include "game_fields.h"
#include "game_ent.h"

namespace bi = game::bi;

namespace
{
namespace place
{
constexpr float solidNot = 0.0f;
constexpr float solidTrigger = 1.0f;
constexpr float contentEmpty = -1.0f;
constexpr float step = 48.0f; // between two places (the box is 32 wide: 16 between two players)
constexpr int order[] = {0, 1, -1, 2, -2, 3, -3}; // a row's places, and the rows: the nearest first, right before left
constexpr float stepUp = 18.0f; // a stair's height (the engine's STEPSIZE)
constexpr float floorReach = 256.0f; // how far under the spot its own floor is looked for

[[nodiscard]] constexpr float referenceFloor (float from, float end, float fraction, bool solid)
{
	return solid || fraction == 1.0f ? from : end;
}

[[nodiscard]] constexpr bool walkable (float fraction, bool solid, float normalZ)
{
	return fraction < 1.0f && !solid && normalZ > 0.7f;
}

// An occupied start over a drop must not admit a neighbour 256 units below it.
static_assert (referenceFloor (0.f, -floorReach, 1.f, false) - stepUp > -floorReach);
static_assert (referenceFloor (0.f, -8.f, 0.03125f, false) == -8.f);
static_assert (!walkable (0.5f, false, 0.7f) && walkable (0.5f, false, 0.71f));
static_assert (!walkable (1.f, false, 1.f) && !walkable (0.f, true, 1.f));
constexpr float spawnGap = 8.0f; // a new place's distance from any living player's box
constexpr float tdeathGap = 1.0f; // a teledeath's box round its owner's (spawn_tdeath)
constexpr const char* arrivalDeath = "teledeath_arrival";

struct Box
{
	glm::vec3 lo, hi;
};

[[nodiscard]] bool overlap (const Box& a, const Box& b)
{
	return a.lo.x < b.hi.x && a.hi.x > b.lo.x && a.lo.y < b.hi.y && a.hi.y > b.lo.y && a.lo.z < b.hi.z && a.hi.z > b.lo.z;
}

// The player's box at `at`, grown by `grow`.
[[nodiscard]] Box hullAt (const glm::vec3& at, float grow)
{
	QCPP_VM ();
	return Box {at + glm::vec3 (-16.0f, -16.0f, -24.0f) - glm::vec3 (grow),
	            at + glm::vec3 (16.0f, 16.0f, 32.0f) + glm::vec3 (grow)};
}

[[nodiscard]] bool traceClear ()
{
	QCPP_VM ();
	return G->trace_fraction == 1.0f && !G->trace_startsolid && !G->trace_allsolid;
}

// A trigger touching the place `at` that doesn't touch the spot `from` as well.
[[nodiscard]] bool newTrigger (const glm::vec3& from, const glm::vec3& at)
{
	QCPP_VM ();
	const Box there = hullAt (at, tdeathGap);
	const Box here = hullAt (from, tdeathGap);
	for (game::Ent e = bi::nextent (G->world); e; e = bi::nextent (e))
	{
		if (e->solid != solidTrigger)
		{
			continue;
		}
		const Box trigger {e->absmin, e->absmax};
		if (overlap (trigger, there) && !overlap (trigger, here))
		{
			return true;
		}
	}
	return false;
}

// The free place `along` (level) from the spot's place `from`, whose floor is at floorZ: where the player's origin
// goes, on its floor.
[[nodiscard]] bool freeAt (game::Ent self, const glm::vec3& from, float floorZ, const glm::vec3& along, glm::vec3& out)
{
	QCPP_VM ();
	const glm::vec3 lo = glm::vec3 (-16.0f, -16.0f, -24.0f);
	const glm::vec3 hi = glm::vec3 (16.0f, 16.0f, 32.0f);
	const glm::vec3 up (0.0f, 0.0f, stepUp);
	glm::vec3 to = from + along;
	bi::tracebox (from, lo, hi, to, 1.0f, self); // (the level alone: a player in the spot is no wall)
	if (!traceClear ())
	{
		bi::tracebox (from, lo, hi, from + up, 1.0f, self);
		if (!traceClear ())
		{
			return false;
		}
		to = to + up;
		bi::tracebox (from + up, lo, hi, to, 1.0f, self);
		if (!traceClear ())
		{
			return false;
		}
	}
	const float deepest = floorZ - stepUp;
	bi::tracebox (to, lo, hi, glm::vec3 (to.x, to.y, deepest), 1.0f, self);
	if (!walkable (G->trace_fraction, G->trace_startsolid || G->trace_allsolid, G->trace_plane_normal.z))
	{
		return false; // a pit or a slope too steep to stand on (vr_pmove.cpp)
	}
	const glm::vec3 floor = G->trace_endpos;
	const glm::vec3 at = floor + glm::vec3 (0.0f, 0.0f, 1.0f); // (PutClientInServer puts him 1 over the spot's origin)
	bi::tracebox (at, lo, hi, at, 0.0f, self);
	if (G->trace_startsolid || G->trace_allsolid)
	{
		return false; // a monster, a box, a door
	}
	const glm::vec3 eyes (0.0f, 0.0f, 22.0f);
	if (bi::pointcontents (at + eyes) != contentEmpty || bi::pointcontents (at) != contentEmpty ||
	    bi::pointcontents (at - glm::vec3 (0.0f, 0.0f, 23.0f)) != contentEmpty)
	{
		return false;
	}
	bi::traceline (from + eyes, at + eyes, 1.0f, self);
	if (G->trace_fraction < 1.0f)
	{
		return false;
	}
	if (qc::VR_SpawnPlace_Taken (self, at, spawnGap) != 0.0f || newTrigger (from, at))
	{
		return false;
	}
	out = floor;
	return true;
}
} // namespace place
} // namespace

namespace qc
{

float VR_SpawnPlace_Taken (game::Ent self, glm::vec3 at, float gap)
{
	QCPP_VM ();
	const place::Box mine = place::hullAt (at, gap);
	for (game::Ent p = qc::VR_Player (); p; p = qc::VR_NextPlayer (p))
	{
		if (p == self || p->health <= 0.0f || p->deadflag != 0.0f || p->solid == place::solidNot)
		{
			continue;
		}
		if (place::overlap (mine, place::Box {p->origin + p->mins, p->origin + p->maxs}))
		{
			return 1.0f;
		}
	}
	return 0.0f;
}

float VR_SpawnPlace_Beside (game::Ent self, game::Ent spot)
{
	QCPP_VM ();
	const glm::vec3 from = spot->origin + glm::vec3 (0.0f, 0.0f, 1.0f);
	bi::tracebox (from,
	              glm::vec3 (-16.0f, -16.0f, -24.0f),
	              glm::vec3 (16.0f, 16.0f, 32.0f),
	              from - glm::vec3 (0.0f, 0.0f, place::floorReach),
	              1.0f,
	              self);
	// Without a floor under the start, the end of the search is no reference for a safe step down.
	const float floorZ = place::referenceFloor (from.z, G->trace_endpos.z, G->trace_fraction, G->trace_startsolid || G->trace_allsolid);
	bi::makevectors (glm::vec3 (0.0f, spot->angles.y, 0.0f));
	const glm::vec3 forward = G->v_forward;
	const glm::vec3 right = G->v_right;
	for (const int row : place::order)
	{
		for (const int col : place::order)
		{
			if (!row && !col)
			{
				continue;
			}
			const glm::vec3 along = (right * (place::step * static_cast<float> (col))) +
			                        (forward * (place::step * static_cast<float> (row)));
			glm::vec3 at;
			if (place::freeAt (self, from, floorZ, glm::vec3 (along.x, along.y, 0.0f), at))
			{
				G->vr_dm_beside_at = at;
				return 1.0f;
			}
		}
	}
	return 0.0f;
}

game::Ent VR_SpawnPlace_Arrive (game::Ent self, game::Ent spot)
{
	QCPP_VM ();
	if (G->deathmatch != 0.0f || !spot ||
	    qc::VR_SpawnPlace_Taken (self, spot->origin + glm::vec3 (0.0f, 0.0f, 1.0f), place::tdeathGap) == 0.0f)
	{
		return spot;
	}
	if (qc::VR_SpawnPlace_Beside (self, spot) == 0.0f)
	{
		game::dprint (game::Str::engine ("spawn: a player in the spot at "),
		              spot->origin,
		              game::Str::engine (", no free place beside it: in it, through each other\n"));
		return spot;
	}
	game::dprint (game::Str::engine ("spawn: a player in the spot at "),
	              spot->origin,
	              game::Str::engine (": beside it at "),
	              G->vr_dm_beside_at,
	              game::Str::engine ("\n"));
	return qc::VR_BesideSpotTake (spot);
}

void VR_SpawnPlace_Tdeath (game::Ent self)
{
	QCPP_VM ();
	const game::Ent death = qc::spawn_tdeath (self->origin, self);
	if (!G->deathmatch)
	{
		death.set (&qfields::classname, game::Str (PR_SetConstEngineString (place::arrivalDeath)));
	}
}

float VR_SpawnPlace_Spares (game::Ent death, game::Ent other)
{
	return !ZA_STRCMP (death->classname.c_str (), place::arrivalDeath) && !ZA_STRCMP (other->classname.c_str (), "player")
	           ? 1.0f
	           : 0.0f;
}

} // namespace qc
