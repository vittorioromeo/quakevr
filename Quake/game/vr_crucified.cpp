// vr_crucified.cpp -- id's crucified zombies (monster_zombie, spawnflag 1: start's, e2m6's, e4m3's) torn off their walls.
// id's hang on their wall for good: no damage, nothing reaches them. Here (vr_crucified_tear) they take damage: the hits
// are summed (VR_Cruc_Damage, from T_DamageImpl), and once they reach vr_crucified_tear_damage, or a prop strikes one
// with vr_crucified_tear_impulse of momentum (VR_Cruc_PropHit, from VR_Prop_Flung), it comes off: stepped out of the
// wall, made an ordinary zombie (as walkmonster_start_go makes one) and dropped by zombie_fall, the zombie's own fall
// (a ragdoll knockdown where ragdolls are on, else its fall-down animation), from which it gets up and comes for you.
// A hit of its whole health gibs it on the wall, as a zombie's. AD's and Copper's crucified zombies are their own code
// (ad_zombie_cruc_*, cu_m_zombie), unchanged. archive/ROUND26.md, "Crucified zombies fall off their walls". Written on
// game_ent.h (GAME_CPP_IDIOMS.md): C++ only, no table lines, nothing saved but the zombie's own fields.
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/frikbot.h"
#include "decls/orig_mon_zombie.h"
#include "decls/vr_carry.h"
#include "decls/vr_mg.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_crucified.h"
#include "game_fields.h"
#include "game_ent.h"
#include "console.h"
#include "../vr/cvars/vr_cvars_misc_c.hpp"

// the functions' numbers (their game_table.cpp lines)
namespace fnum
{
constexpr int monster_use = 2451;
constexpr int zombie_pain = 6458;
} // namespace fnum

namespace
{
namespace qb
{
} // namespace qb
namespace bi = game::bi;

using game::Ent;
using game::Fn;
using game::Str;

constexpr int spawnCrucified = 1; // monster_zombie's SPAWN_CRUCIFIED
constexpr int flMonster = 32; // FL_MONSTER
constexpr int flClient = 8; // FL_CLIENT
constexpr float movetypeNone = 0.0f, movetypeStep = 4.0f;
constexpr float solidSlidebox = 3.0f;
constexpr float damageYes = 1.0f, damageAim = 2.0f;
constexpr float zombieHealth = 60.0f;
constexpr float chanVoice = 2.0f, attnNorm = 1.0f;
constexpr float moanGap = 1.0f; // s between its moans at hits that leave it on the wall
constexpr float stepOut = 32.0f; // the farthest it is stepped out of its wall (its box is 12 units into it)

// Out of its wall: the map hangs its box 12 units into the wall (the QUAKED note); the first spot along its facing,
// 4 units at a time, where its box is clear of the level (else where it is).
void stepOutOfWall (Ent z)
{
	QCPP_VM ();
	bi::makevectors (z->angles);
	glm::vec3 fwd = G->v_forward;
	fwd.z = 0.0f;
	if (qbi::vlen (fwd) < 0.001f)
		return;
	fwd = qbi::normalize (fwd);
	const glm::vec3 from = z->origin;
	for (float d = 0.0f; d <= stepOut; d += 4.0f)
	{
		const glm::vec3 at = from + fwd * d;
		bi::tracebox (at, z->mins, z->maxs, at, 1.0f, Ent (z.ofs ())); // (MOVE_NOMONSTERS: the level only)
		if (!game::truthy (G->trace_startsolid) && !game::truthy (G->trace_allsolid))
		{
			if (d > 0.0f)
				bi::setorigin (Ent (z.ofs ()), at);
			return;
		}
	}
}

// Whom it goes after once up: a living player or monster that tore it off (not the level, not a prop's nobody).
bool worthChasing (Ent z, Ent by)
{
	return by && by != z && ((int)by->flags & (flClient | flMonster)) && by->health > 0.0f;
}
} // namespace

namespace qc
{
// Whether e is a crucified zombie still on its wall that can come off it (made so by VR_Cruc_Setup at its spawn).
bool VR_Cruc_OnWall (int e)
{
	if (!e)
		return false;
	const Ent z (e);
	return ((int)z->spawnflags & spawnCrucified) && z->movetype == movetypeNone && !((int)z->flags & flMonster) &&
	       game::truthy (z->takedamage) && z->health > 0.0f && z->th_pain == Fn (fnum::zombie_pain);
}

// monster_zombie's crucified branch, after zombie_cruc1 (self the zombie): it takes damage (not aimed at: DAMAGE_YES),
// its full health kept to sum its hits by. Off (vr_crucified_tear 0): id's, untouchable.
void VR_Cruc_Setup (Ent self)
{
	const Ent z = self;
	if (qvr::vr_crucified_tear.value == 0.0f)
		return;
	z.set (&qfields::takedamage, damageYes);
	if (z->max_health <= 0.0f)
		z.set (&qfields::max_health, z->health);
}

// Off its wall: an ordinary zombie (walkmonster_start_go's fields), after whoever tore it off, and (xFall) down by the
// zombie's own fall, from which it gets up.
void VR_Cruc_TearOff (int e, int xBy, bool xFall)
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	const Ent z (e), by (xBy);
	stepOutOfWall (z);
	z.set (&qfields::spawnflags, (float)((int)z->spawnflags & ~spawnCrucified));
	z.set (&qfields::movetype, movetypeStep);
	z.set (&qfields::solid, solidSlidebox);
	z.set (&qfields::takedamage, damageAim);
	z.set (&qfields::flags, (float)((int)z->flags | flMonster));
	if (z->max_health <= 0.0f)
		z.set (&qfields::max_health, zombieHealth);
	z.set (&qfields::health, z->max_health);
	z.set (&qfields::ideal_yaw, z->angles.y);
	if (z->yaw_speed == 0.0f)
		z.set (&qfields::yaw_speed, 20.0f);
	z.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 25.0f));
	z.set (&qfields::use, Fn (Fn (fnum::monster_use)));
	z.set (&qfields::pausetime, 100000000.0f);
	z.set (&qfields::attack_finished, 0.0f);
	// (Dawn of the Machine's campaign leaves crucified zombies out of the count, honey_monsters.cpp
	// monster_add_to_counter: one off its wall counts now; id's counted it all along)
	if (game::truthy (qc::MG_WorldCampaign ()))
		g.total_monsters = g.total_monsters + 1.0f;
	if (worthChasing (z, by))
	{
		z.set (&qfields::enemy, by);
		z.set (&qfields::goalentity, by);
	}
	Con_DPrintf ("crucified: zombie %d torn off its wall by %s%s\n",
	             NUM_FOR_EDICT (z.ed ()),
	             by ? by.str (&qfields::classname).c_str () : "the world",
	             xFall ? "" : " (the hit kills it)");
	if (!xFall)
		return;
	const Ent self0 = g.self;
	g.self = z;
	qc::zombie_fall (Ent (xBy));
	g.self = self0;
}

// A hit on it on its wall (T_DamageImpl, before anything else of the hit): false while the hits summed stay under
// vr_crucified_tear_damage (taken here: it moans), true once they tear it off (T_Damage then deals this hit to it as
// an active zombie: one of its whole health gibs it, as a zombie's).
bool VR_Cruc_Damage (int targ, int inflictor, int attacker, float damage)
{
	QG_VIEW& g = game::glob<QG_VIEW> ();
	const Ent z (targ);
	if (damage <= 0.0f)
		return false;
	const float full = z->max_health > 0.0f ? z->max_health : zombieHealth;
	const float need = qbi::min_ (qbi::max_ (qvr::vr_crucified_tear_damage.value, 1.0f), full - 1.0f);
	const float taken = (full - z->health) + damage;
	if (taken < need)
	{
		z.set (&qfields::health, z->health - damage);
		if (z->attack_finished < g.time)
		{
			qc::sound (z, chanVoice, Str::engine ("zombie/z_pain.wav"), 1.0f, attnNorm);
			z.set (&qfields::attack_finished, g.time + moanGap);
		}
		return false;
	}
	const int by = attacker ? attacker : inflictor;
	VR_Cruc_TearOff (targ, by, damage < full);
	return true;
}

// A prop meeting it on its wall (VR_Prop_Flung: self the prop, other the zombie; the speeds in units/s, or xTouch: a
// touch, its approach worked out here): torn off at vr_crucified_tear_impulse of momentum (kg m/s). Not a held one
// (its blows are melee hits, T_Damage's).
void VR_Cruc_PropHit (float xSpeed, float xOwnSpeed, float xTouch)
{
	const float need = qvr::vr_crucified_tear_impulse.value;
	const Ent prop = game::self (), z = game::other ();
	if (need <= 0.0f || prop == z || prop->carry_player)
		return;
	const float speed = game::truthy (xTouch) ? qc::VR_Prop_Approach (prop, z, prop->velocity - z->velocity)
	                                          : qbi::min_ (xSpeed, xOwnSpeed);
	const float momentum = qc::VR_Thrown_Mass (prop) * qbi::max_ (speed, 0.0f) / qc::VRMetersToUnits ();
	Con_DPrintf ("crucified: %s met zombie %d at %.1f u/s: %.1f kg m/s (tears at %.1f)\n",
	             prop.str (&qfields::classname).c_str (),
	             NUM_FOR_EDICT (z.ed ()),
	             speed,
	             momentum,
	             need);
	if (momentum < need)
		return;
	VR_Cruc_TearOff (z.ofs (), qc::VR_Throw_Thrower (prop).ofs (), true);
}
} // namespace qc
