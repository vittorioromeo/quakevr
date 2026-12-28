// vr_ai_props.cpp -- the game code of QuakeC's vr_ai_props.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "bspfile.h"
#include "vr/cvars/vr_cvars_enemy.hpp"
#include "decls/vr.h"
#include "decls/vr_arena.h"
#include "decls/vr_grapple.h"
#include "decls/vr_stealth.h"
#include "gview/vr_ai_props.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AI_IsSolidProp = 2144;
constexpr int VR_AI_Detour = 2145;
constexpr int VR_AI_Beside = 2146;
constexpr int VR_AI_PropBlocked = 2147;
constexpr int VR_AI_MoveRound = 2148;
constexpr int VR_NAV_Melee = 2149;
constexpr int VR_NAV_MeleeOff = 2150;
constexpr int VR_NAV_Step = 2151;
constexpr int VR_Shaft_Leave = 2152;
constexpr int VR_Shaft_Stand = 2153;
constexpr int VR_Shaft_Blocked = 2154;
constexpr int VR_AI_MoveToGoal = 2155;
constexpr int dog_leap1 = 5055;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ai_props_s_blocked_by_s {55989}; // "ai_props: %s blocked by %s at %v: round it by %v\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// vr_ai_props.qc:17
float VR_AI_IsSolidProp (Ent e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_IsSolidProp);
	return (e != G->world) && (E (e)->solid == qk::SOLID_BBOX) &&
	       (E (e)->vr_rigid >= 2.0f || E (e)->carry_rigid == 2.0f) && !(float)((int)E (e)->flags & (int)qk::FL_MONSTER);
}

// vr_ai_props.qc:24
float VR_AI_Detour (Ent self, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_Detour);
	glm::vec3 d = self->vr_detour_at - self->origin;
	d.z = 0.0f;
	if (qbi::vlen (d) < 12.0f || G->time > self->vr_detour_until)
	{
		self.set (&qfields::vr_detour_until, 0.0f);
		return 0.0f;
	}
	self.set (&qfields::ideal_yaw, bi::vectoyaw (d));
	bi::ChangeYaw ();
	if (bi::walkmove (self->ideal_yaw, qbi::min_ (dist, qbi::vlen (d))) != 0.0f)
	{
		return 1.0f;
	}
	self.set (&qfields::vr_detour_until, 0.0f);
	return 0.0f;
}

// vr_ai_props.qc:45
glm::vec3 VR_AI_Beside (Ent self, Ent p, glm::vec3 dir, float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_Beside);
	glm::vec3 c = (E (p)->absmin + E (p)->absmax) * 0.5f;
	glm::vec3 half = (E (p)->absmax - E (p)->absmin) * 0.5f;
	half.z = 0.0f;
	float t0 = qbi::vlen (half);
	float t1 = qbi::max_ (self->maxs.x, self->maxs.y) * 1.41999996f;
	float r = (t0 + t1) + 12.0f;
	glm::vec3 side = (glm::vec3 (-1.0f, 0.0f, 0.0f) * dir.y) + (glm::vec3 (0.0f, 1.0f, 0.0f) * dir.x);
	glm::vec3 at = (c + (side * (s * r))) + (dir * 8.0f);
	at.z = self->origin.z;
	bi::tracebox (self->origin, self->mins, self->maxs, at, 0.0f, self);
	t0 = G->trace_fraction < 1.0f;
	if (QI (t0))
	{
		t1 = qbi::vlen (G->trace_endpos - self->origin);
		t1 = t1 < (0.5f * qbi::vlen (at - self->origin));
	}
	if (t0 && t1)
	{
		return glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	return G->trace_endpos;
}

// vr_ai_props.qc:64
float VR_AI_PropBlocked (Ent self, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_PropBlocked);
	float t1 = F (77523); // (read before written on a path: the VM's slot)
	float t2 = F (77524); // (read before written on a path: the VM's slot)
	glm::vec3 goal = E (self->goalentity)->origin;
	glm::vec3 dir = goal - self->origin;
	dir.z = 0.0f;
	if (qbi::vlen (dir) < 1.0f)
	{
		return 0.0f;
	}
	dir = qbi::normalize (dir);
	bi::tracebox (self->origin,
	              self->mins,
	              self->maxs,
	              self->origin + (dir * qbi::min_ (dist + 32.0f, qbi::vlen (goal - self->origin))),
	              0.0f,
	              self);
	int p = G->trace_ent.ofs ();
	int t0 = QI (G->trace_fraction >= 1.0f);
	if (!t0)
	{
		t1 = !qc::VR_AI_IsSolidProp (Ent (p));
	}
	if (QF (t0) || t1)
	{
		return 0.0f;
	}
	if (qbi::cvar_hget (G->cvarh_vr_ai_prop_push) != 0.0f)
	{
		glm::vec3 v0 = dir * qbi::max_ (self->maxs.x, 8.0f);
		v0 = G->trace_endpos + v0;
		glm::vec3 v1 = (dir * dist) * 10.0f;
		bi::physicspush (Ent (p), v0, v1, qc::VR_Grapple_MonsterMass (self));
	}
	glm::vec3 a = qc::VR_AI_Beside (self, Ent (p), dir, 1.0f);
	glm::vec3 b = qc::VR_AI_Beside (self, Ent (p), dir, -1.0f);
	glm::vec3 at = a;
	t0 = QI (qveq (a, glm::vec3 (0.0f, 0.0f, 0.0f)));
	if (!t0)
	{
		t1 = qvne (b, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (QI (t1))
		{
			t2 = qbi::vlen (b - self->origin);
			t2 = t2 + qbi::vlen (goal - b);
			t2 = t2 < (qbi::vlen (a - self->origin) + qbi::vlen (goal - a));
		}
		t1 = t1 && t2;
	}
	if (QF (t0) || t1)
	{
		at = b;
	}
	if (qveq (at, glm::vec3 (0.0f, 0.0f, 0.0f)) || (qbi::vlen (at - self->origin) < 4.0f))
	{
		return 0.0f;
	}
	self.set (&qfields::vr_detour_at, at);
	self.set (&qfields::vr_detour_prop, Ent (p));
	self.set (&qfields::vr_detour_until, (G->time + 1.0f) + (qbi::vlen (at - self->origin) / 50.0f));
	if (qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f)
	{
		bi::dprint (
		    bi::sprintf (qstr::ai_props_s_blocked_by_s, self->classname.bits (), E (p)->classname.bits (), E (p)->origin, at));
	}
	return qc::VR_AI_Detour (self, dist);
}

// vr_ai_props.qc:107
void VR_AI_MoveRound (Ent self, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_MoveRound);
	// if(!cvar_hget(cvarh_vr_ai_props) || !VR_Stealth_On() || !(self.flags & FL_MONSTER) || (self.flags & (FL_FLY | FL_SWIM)) ||
	if (!qbi::cvar_hget (G->cvarh_vr_ai_props) || !qc::VR_Stealth_On () ||
	    !(float)((int)self->flags & (int)qk::FL_MONSTER) || (float)((int)self->flags & (int)3.0f) ||
	    (self->goalentity == G->world))
	{
		bi::movetogoal (dist);
		return;
	}
	if (self->vr_detour_until > G->time && qc::VR_AI_Detour (self, dist))
	{
		return;
	}
	if (dist >= 1.0f && qc::VR_AI_PropBlocked (self, dist))
	{
		return;
	}
	bi::movetogoal (dist);
}

// vr_ai_props.qc:133
float VR_NAV_Melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NAV_Melee);
	if (self->vr_ag != 0.0f)
	{
		return float (!qc::VR_WP_CarriesRanged (self));
	}
	return !(self->th_missile) || (self->th_missile == game::Fn (fnum::dog_leap1));
}

// vr_ai_props.qc:144
float VR_NAV_MeleeOff (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NAV_MeleeOff);
	float t1 = F (80712); // (read before written on a path: the VM's slot)
	// if(!cvar_hget(cvarh_vr_nav) || !(self.flags & FL_MONSTER) || (self.flags & (FL_FLY | FL_SWIM)) || self.enemy == world)
	float t0 = !qbi::cvar_hget (G->cvarh_vr_nav);
	if (!QI (t0))
	{
		t1 = !(float)((int)self->flags & (int)qk::FL_MONSTER);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = (float)((int)self->flags & (int)3.0f);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = self->enemy == G->world;
	}
	if (t0 || t1)
	{
		return 0.0f;
	}
	float lev = qbi::cvar_hget (G->cvarh_vr_nav_melee_level);
	t0 = lev <= 0.0f;
	if (!QI (t0))
	{
		t1 = E (self->enemy)->origin.z + E (self->enemy)->mins.z;
		t1 = qbi::fabs (t1 - (self->origin.z + self->mins.z)) <= lev;
	}
	if (t0 || t1)
	{
		return 0.0f;
	}
	return float (bi::navreach (self, self->enemy) > 0.0f);
}

// A step along its path over a floor as steep as the mesh allows (45 degrees: a crater's sides), where a wide monster's
// corner hangs more than a step over the ground and Quake's walkmove refuses it (SV_CheckBottom): an ogre stood at the rim
// of a crater with you in it. Taken when there is a floor within a step under its box; over a real ledge, never.
static float VR_NAV_UnevenStep (Ent self, float yaw, float dist)
{
	QCPP_VM ();
	const glm::vec3 was = self->origin;
	const float flags = self->flags;
	// In short steps, as far as they go: a dog's whole one (up to 70 units) spans a crater's rim or its bottom.
	bool went = false;
	for (float left = dist; left > 0.0f; left -= 8.0f)
	{
		const glm::vec3 at = self->origin;
		self.set (&qfields::flags, (float)((int)flags | 1024));
		const bool walked = bi::walkmove (yaw, qbi::min_ (left, 8.0f)) != 0.0f;
		const bool stands = ((int)self->flags & (int)qk::FL_ONGROUND) != 0;
		self.set (&qfields::flags, flags);
		if (walked && !stands)
		{
			bi::setorigin (self, at);
		}
		if (!walked || !stands)
		{
			break;
		}
		went = true;
	}
	if (went)
	{
		return 1.0f;
	}
	// Nothing under it (what it stood on is gone): it falls. Quake's own check takes a floor up to 36 under it for its
	// ground, but no step goes down more than 18: it stood in the air for good.
	bi::tracebox (was, self->mins, self->maxs, was - glm::vec3 (0.0f, 0.0f, 4.0f), 0.0f, self);
	if (G->trace_fraction == 1.0f)
	{
		self.set (&qfields::flags, (float)((int)flags & ~(int)qk::FL_ONGROUND));
		return 1.0f;
	}
	return 0.0f;
}

// vr_ai_props.qc:164
float VR_NAV_Step (Ent self, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NAV_Step);
	float yaw;
	int g_ = self->goalentity.ofs ();
	float toGate = (g_ != G->world.ofs ()) && (g_ == self->stl_marker.ofs ()) && (self->stl_trail_gate != G->world);
	float via = 0.0f;
	if ((g_ != G->world.ofs ()) && (g_ == self->stl_marker.ofs ()))
	{
		via = qc::VR_Stealth_MarkerVia (self);
	}
	float trail = ((g_ != G->world.ofs ()) && (g_ == self->stl_marker.ofs ()) && (!toGate) && (!via)) &&
	              qc::VR_Stealth_TrailNav (self);
	// !(self.flags & FL_MONSTER) || (self.flags & (FL_FLY | FL_SWIM)))
	if (!qbi::cvar_hget (G->cvarh_vr_nav) || (dist <= 0.0f) || (g_ == G->world.ofs ()) ||
	    ((g_ != self->enemy.ofs ()) && (!toGate) && (!via) && (!trail)) ||
	    !(float)((int)self->flags & (int)qk::FL_MONSTER) || (float)((int)self->flags & (int)3.0f))
	{
		return 0.0f;
	}
	self.set (&qfields::vr_nav_melee, trail != 0.0f ? 0.0f : qc::VR_NAV_Melee (self));
	if (via != 0.0f)
	{
		glm::vec3 keep = E (g_)->origin;
		bi::setorigin (Ent (g_), bi::portal_ai_gate (via, 3.0f, keep));
		yaw = bi::navsteer (self, Ent (g_));
		bi::setorigin (Ent (g_), keep);
	}
	else
	{
		yaw = bi::navsteer (self, Ent (g_));
	}
	if (yaw < 0.0f)
	{
		return 0.0f;
	}
	if (trail != 0.0f)
	{
		G->vr_nav_trail_steps = G->vr_nav_trail_steps + 1.0f;
	}
	float act = bi::navlink (self);
	self.set (&qfields::ideal_yaw, yaw);
	bi::ChangeYaw ();
	// (waiting for a lift, riding one, or falling off a ledge: standing)
	if (act == 2.0f)
	{
		return 1.0f;
	}
	// Along its path it never walks off a ledge (a link's drop is act 1). Quake lets a monster with a corner over one do so
	// (FL_PARTIALGROUND, "the ground pulled out"): dogs at the narrow top of a tower's stair ran over its side and died.
	if (act == 0.0f)
	{
		self.set (&qfields::flags, (float)((int)self->flags & ~(int)qk::FL_PARTIALGROUND));
	}
	if (bi::walkmove (yaw, dist) != 0.0f)
	{
		return 1.0f;
	}
	if (act == 1.0f)
	{
		self.set (&qfields::flags, (float)((int)self->flags | (int)qk::FL_PARTIALGROUND));
		// In short steps, till its box is over the ledge: a dog's whole step (up to 70 units) took it past a stair's 64
		// below, down the far side.
		float t0 = 0.0f;
		for (float left = dist; left > 0.0f && (int)self->flags & (int)qk::FL_ONGROUND; left -= 8.0f)
		{
			if (!QI (bi::walkmove (yaw, qbi::min_ (left, 8.0f))))
			{
				break;
			}
			t0 = 1.0f;
		}
		if (!QI (t0))
		{
			return 0.0f;
		}
		if (!QI ((float)((int)self->flags & (int)qk::FL_ONGROUND)))
		{
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * yaw);
			self.set (&qfields::velocity, G->v_forward * qbi::cvar_hget (G->cvarh_vr_nav_drop_push));
		}
		return 1.0f;
	}
	float side = qbi::cvar_hget (G->cvarh_vr_nav_sidestep);
	if (side <= 0.0f)
	{
		return 0.0f;
	}
	if (qbi::random () < 0.5f)
	{
		side = 0.0f - side;
	}
	if (bi::walkmove (yaw + side, dist) != 0.0f)
	{
		return 1.0f;
	}
	if (bi::walkmove (yaw - side, dist) != 0.0f)
	{
		return 1.0f;
	}
	return VR_NAV_UnevenStep (self, yaw, dist);
}

// vr_ai_props.qc:223
float VR_Shaft_Leave (Ent self, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Shaft_Leave);
	// (FALSE on a no-step frame is not "out of the shaft": ai_walk asks navshaft itself before it stands one -- reviewfix)
	if (((dist <= 0.0f) || !(float)((int)self->flags & (int)qk::FL_MONSTER)) ||
	    !(float)((int)self->flags & (int)qk::FL_ONGROUND))
	{
		return 0.0f;
	}
	float yaw = bi::navshaft (self, float (G->time < self->vr_shaft_flee));
	if (yaw < 0.0f)
	{
		return 0.0f;
	}
	self.set (&qfields::ideal_yaw, yaw);
	bi::ChangeYaw ();
	if (bi::walkmove (yaw, dist) != 0.0f)
	{
		return 1.0f;
	}
	if (bi::walkmove (yaw + 45.0f, dist) != 0.0f)
	{
		return 1.0f;
	}
	if (bi::walkmove (yaw - 45.0f, dist) != 0.0f)
	{
		return 1.0f;
	}
	if (bi::walkmove (yaw + 90.0f, dist) != 0.0f)
	{
		return 1.0f;
	}
	bi::walkmove (yaw - 90.0f, dist);
	return 1.0f;
}

// vr_ai_props.qc:246
float VR_Shaft_Stand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Shaft_Stand);
	if ((!(float)((int)E (G->self)->flags & (int)qk::FL_MONSTER) ||
	     !(float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND)) ||
	    !(E (G->self)->th_walk))
	{
		return 0.0f;
	}
	if (bi::navshaft (G->self, float (G->time < E (G->self)->vr_shaft_flee)) < 0.0f)
	{
		return 0.0f;
	}
	// reviewfix: never re-entered through its own th_walk (a mod's th_walk that is a stand: ai_stand -> here -> th_walk
	// -> ai_stand ... the stack): .vr_shaft_walked is 2 while that call runs (the field, not a C++ static: a Host_Error's
	// longjmp leaves nothing stale past the map), and the inner stand stands as usual. ai_walk leaves a 2 alone.
	if (E (G->self)->vr_shaft_walked == 2.0f)
	{
		return 0.0f;
	}
	game::self ().set (&qfields::vr_shaft_walked, 2.0f);
	QCALLD (E (G->self)->th_walk);
	// self.vr_shaft_walked = 1; (after its walk's first frame: from now on its walk stands it again once out)
	if (E (G->self)->vr_shaft_walked == 2.0f)
	{
		game::self ().set (&qfields::vr_shaft_walked, 1.0f);
	}
	return 1.0f;
}

// vr_ai_props.qc:264
void VR_Shaft_Blocked (Ent xBlocker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Shaft_Blocked);
	if (((float)((int)E (xBlocker)->flags & (int)qk::FL_MONSTER) ||
	     ((float)((int)E (xBlocker)->flags & (int)qk::FL_CLIENT) && !E (xBlocker)->ishuman)) &&
	    E (xBlocker)->health > 0.0f && qbi::cvar_hget (G->cvarh_vr_shaft))
	{
		xBlocker.set (&qfields::vr_shaft_flee, G->time + 3.0f);
	}
}

// vr_ai_props.qc:274
// vr_liquid_air is set by the liquid tick only for a drowning monster.
// Probe short, walkable rises first, then level paths to a nearby bank.
// Use the ordinary walk for the actual step, never teleport or grant swimming.
bool seekShore (Ent self, float dist)
{
	QCPP_VM ();
	const bool submerged = self->vr_liquid_air != 0.f;
	if ((!submerged && self->watertype != CONTENTS_WATER) || dist <= 0.f ||
	    static_cast<int> (self->movetype) != MOVETYPE_STEP ||
	    (static_cast<int> (self->flags) & (FL_FLY | FL_SWIM | FL_ONGROUND)) != FL_ONGROUND)
		return false;
	const auto at = self->origin;
	const float eye = self->view_ofs.z > 0.f ? self->view_ofs.z : self->mins.z + .75f * (self->maxs.z - self->mins.z);
	const auto head = at + glm::vec3 (0, 0, eye);
	// Once it can breathe, a pursuing monster can resume the chase.
	// An idle one keeps walking up the bank until it has dry footing.
	if (!qvr::vr_enemy_liquid_damage.value || (!submerged && (self->enemy != G->world || qc::VR_Liquid_Immune (self))))
		return false;
	const float probeHeight = submerged ? eye : self->mins.z + 1.f;
	if (bi::pointcontents (at + glm::vec3 (0, 0, probeHeight)) != CONTENTS_WATER)
		return false;
	constexpr float diagonal = .70710678f;
	constexpr glm::vec3 dirs[] = {{1, 0, 0},
	                              {diagonal, diagonal, 0},
	                              {0, 1, 0},
	                              {-diagonal, diagonal, 0},
	                              {-1, 0, 0},
	                              {-diagonal, -diagonal, 0},
	                              {0, -1, 0},
	                              {diagonal, -diagonal, 0}};
	const float foot = at.z + self->mins.z;
	float best = 0.f;
	int which = -1;
	for (int i = 0; i < 8; i++)
	{
		// A wall or a drop is not an exit. Follow the floor outwards in
		// step-sized increments, so a staircase can lead out of a deep pool.
		float z = foot;
		for (int j = 1; j <= 6; j++)
		{
			const auto offset = dirs[i] * (j * 24.f);
			const glm::vec3 high (at.x + offset.x, at.y + offset.y, z + 18.5f);
			bi::traceline (high, high - glm::vec3 (0, 0, 36.f), 1.f, self);
			if (G->trace_startsolid || G->trace_fraction == 1.f || G->trace_plane_normal.z < .7f)
				break;
			z = G->trace_endpos.z;
			const auto end = head + offset + glm::vec3 (0, 0, z - foot);
			const auto contents = bi::pointcontents (end + glm::vec3 (0, 0, probeHeight - eye));
			if (contents != CONTENTS_EMPTY && contents != CONTENTS_WATER)
				break;
			const float score = (contents == CONTENTS_EMPTY ? 160.f : 0.f) + z - foot - 2.f * j;
			if (score > best)
			{
				bi::traceline (head, end, 1.f, self);
				if (G->trace_fraction < 1.f)
					break;
				best = score;
				which = i;
			}
			if (contents == CONTENTS_EMPTY)
				break;
		}
	}
	if (which < 0)
		return false;
	const float yaw = which * 45.f;
	const float previous = self->ideal_yaw;
	self.set (&qfields::ideal_yaw, yaw);
	bi::ChangeYaw ();
	if (bi::walkmove (yaw, dist))
		return true;
	self.set (&qfields::ideal_yaw, previous);
	return false;
}

void VR_AI_MoveToGoal (Ent self, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_MoveToGoal);
	if (seekShore (self, dist))
		return;
	if (qc::VR_Shaft_Leave (self, dist) != 0.0f)
	{
		return;
	}
	if (qc::VR_NAV_Step (self, dist) != 0.0f)
	{
		return;
	}
	if ((self->stl_trail_gate != G->world) && (self->goalentity == self->stl_marker) && (self->stl_marker != G->world))
	{
		glm::vec3 keep = E (self->stl_marker)->origin;
		QSETV (OFS_RETURN, qc::VR_Stealth_GateMid (self->stl_trail_gate));
		bi::setorigin (self->stl_marker, QV (OFS_RETURN));
		qc::VR_AI_MoveRound (self, dist);
		bi::setorigin (self->stl_marker, keep);
		return;
	}
	int nav = qc::VR_ARENA_NavStep (self, dist).ofs ();
	if (nav == G->world.ofs ())
	{
		qc::VR_AI_MoveRound (self, dist);
		return;
	}
	int goal = self->goalentity.ofs ();
	self.set (&qfields::goalentity, Ent (nav));
	self.set (&qfields::ideal_yaw, bi::vectoyaw (E (nav)->origin - self->origin));
	qc::VR_AI_MoveRound (self, dist);
	self.set (&qfields::goalentity, Ent (goal));
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
