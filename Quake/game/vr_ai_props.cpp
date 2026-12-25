// vr_ai_props.cpp -- the game code of QuakeC's vr_ai_props.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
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
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
} // namespace qb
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
	float t1 = F (80712); // (read before written on a path: the VM's slot)
	float t0;
	// return e != world && e.solid == SOLID_BBOX && (e.vr_rigid >= 2 || e.carry_rigid == 2) && !(e.flags & FL_MONSTER);
	t0 = e != G->world;
	if (QI (t0))
	{
		t1 = E (e)->solid == G->VR_ATT_DAGGER_;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = E (e)->vr_rigid >= 2.0f || E (e)->carry_rigid == 2.0f;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		t1 = !(float)((int)E (e)->flags & (int)G->FL_MONSTER_);
	}
	return t0 && t1;
}

// vr_ai_props.qc:24
float VR_AI_Detour (Ent self, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_Detour);
	float t1;
	glm::vec3 d;
	// vector d = self.vr_detour_at - self.origin;
	d = self->vr_detour_at - self->origin;
	// d_z = 0;
	d.z = 0.0f;
	// if(vlen(d) < 12 || time > self.vr_detour_until)
	if (qbi::vlen (d) < 12.0f || G->time > self->vr_detour_until)
	{
		// self.vr_detour_until = 0;
		self.set (&qfields::vr_detour_until, 0.0f);
		// return FALSE;
		return 0.0f;
	}
	// self.ideal_yaw = vectoyaw(d);
	self.set (&qfields::ideal_yaw, bi::vectoyaw (d));
	// ChangeYaw();
	bi::ChangeYaw ();
	// if(walkmove(self.ideal_yaw, min(dist, vlen(d))))
	F (OFS_RETURN) = qbi::vlen (d);
	F (OFS_RETURN) = qbi::min_ (dist, F (OFS_RETURN));
	t1 = bi::walkmove (self->ideal_yaw, F (OFS_RETURN)) != 0.0f;
	if (QI (t1))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// self.vr_detour_until = 0;
	self.set (&qfields::vr_detour_until, 0.0f);
	// return FALSE;
	return 0.0f;
}

// vr_ai_props.qc:45
glm::vec3 VR_AI_Beside (Ent self, Ent p, glm::vec3 dir, float s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_Beside);
	float r, t0, t1, t4;
	glm::vec3 c, half, side, at;
	// vector c = (p.absmin + p.absmax) * 0.5;
	c = (E (p)->absmin + E (p)->absmax) * 0.5f;
	// vector half = (p.absmax - p.absmin) * 0.5;
	half = (E (p)->absmax - E (p)->absmin) * 0.5f;
	// half_z = 0;
	half.z = 0.0f;
	// float r = vlen(half) + max(self.maxs_x, self.maxs_y) * 1.42 + 12;
	t0 = qbi::vlen (half);
	t1 = qbi::max_ (self->maxs.x, self->maxs.y) * 1.41999996f;
	r = (t0 + t1) + 12.0f;
	// vector side = '-1 0 0' * dir_y + '0 1 0' * dir_x;
	side = (glm::vec3 (-1.0f, 0.0f, 0.0f) * dir.y) + (glm::vec3 (0.0f, 1.0f, 0.0f) * dir.x);
	// vector at = c + side * (s * r) + dir * 8;
	at = (c + (side * (s * r))) + (dir * 8.0f);
	// at_z = self.origin_z;
	at.z = self->origin.z;
	// tracebox(self.origin, self.mins, self.maxs, at, FALSE, self);
	bi::tracebox (self->origin, self->mins, self->maxs, at, G->cVR_OffHand, self);
	// if(trace_fraction < 1 && vlen(trace_endpos - self.origin) < 0.5 * vlen(at - self.origin))
	t0 = G->trace_fraction < 1.0f;
	if (QI (t0))
	{
		t1 = qbi::vlen (G->trace_endpos - self->origin);
		t4 = 0.5f * qbi::vlen (at - self->origin);
		t1 = t1 < t4;
	}
	if (t0 && t1)
	{
		// return '0 0 0';
		return glm::vec3 (0.0f, 0.0f, 0.0f);
	}
	// return trace_endpos;
	return G->trace_endpos;
}

// vr_ai_props.qc:64
float VR_AI_PropBlocked (Ent self, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_PropBlocked);
	float t1 = F (77523); // (read before written on a path: the VM's slot)
	float t2 = F (77524); // (read before written on a path: the VM's slot)
	float t3;
	int p, t0;
	glm::vec3 goal, dir, a, b, at, v0, v1;
	// vector goal = self.goalentity.origin;
	goal = E (self->goalentity)->origin;
	// vector dir = goal - self.origin;
	dir = goal - self->origin;
	// dir_z = 0;
	dir.z = 0.0f;
	// if(vlen(dir) < 1)
	t0 = QI (qbi::vlen (dir) < 1.0f);
	if (t0)
	{
		// return FALSE;
		return 0.0f;
	}
	// dir = normalize(dir);
	dir = qbi::normalize (dir);
	// tracebox(self.origin, self.mins, self.maxs, self.origin + dir * min(dist + 32, vlen(goal - self.origin)), FALSE, self);
	v0 = self->origin;
	t0 = QI (dist + 32.0f);
	v1 = dir * qbi::min_ (QF (t0), qbi::vlen (goal - self->origin));
	bi::tracebox (self->origin, self->mins, self->maxs, v0 + v1, G->cVR_OffHand, self);
	// entity p = trace_ent;
	p = G->trace_ent.ofs ();
	// if(trace_fraction >= 1 || !VR_AI_IsSolidProp(p))
	t0 = QI (G->trace_fraction >= 1.0f);
	if (!t0)
	{
		t1 = !qc::VR_AI_IsSolidProp (Ent (p));
	}
	if (QF (t0) || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(cvar_hget(cvarh_vr_ai_prop_push))
	t0 = QI (qbi::cvar_hget (G->cvarh_vr_ai_prop_push) != 0.0f);
	if (t0)
	{
		// physicspush(p, trace_endpos + dir * max(self.maxs_x, 8), dir * dist * 10, VR_Grapple_MonsterMass(self));
		v0 = dir * qbi::max_ (self->maxs.x, 8.0f);
		v0 = G->trace_endpos + v0;
		v1 = (dir * dist) * 10.0f;
		bi::physicspush (Ent (p), v0, v1, qc::VR_Grapple_MonsterMass (self));
	}
	// vector a = VR_AI_Beside(p, dir, 1);
	a = qc::VR_AI_Beside (self, Ent (p), dir, 1.0f);
	// vector b = VR_AI_Beside(p, dir, -1);
	b = qc::VR_AI_Beside (self, Ent (p), dir, -1.0f);
	// vector at = a;
	at = a;
	// if(a == '0 0 0' || (b != '0 0 0' && vlen(b - self.origin) + vlen(goal - b) < vlen(a - self.origin) + vlen(goal - a)))
	t0 = QI (qveq (a, glm::vec3 (0.0f, 0.0f, 0.0f)));
	if (!t0)
	{
		t1 = qvne (b, glm::vec3 (0.0f, 0.0f, 0.0f));
		if (QI (t1))
		{
			t2 = qbi::vlen (b - self->origin);
			t2 = t2 + qbi::vlen (goal - b);
			t3 = qbi::vlen (a - self->origin);
			t3 = t3 + qbi::vlen (goal - a);
			t2 = t2 < t3;
		}
		t1 = t1 && t2;
	}
	if (QF (t0) || t1)
	{
		// at = b;
		at = b;
	}
	// if(at == '0 0 0' || vlen(at - self.origin) < 4)
	t0 = QI (qveq (at, glm::vec3 (0.0f, 0.0f, 0.0f)));
	if (!t0)
	{
		t1 = qbi::vlen (at - self->origin) < 4.0f;
	}
	if (QF (t0) || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// self.vr_detour_at = at;
	self.set (&qfields::vr_detour_at, at);
	// self.vr_detour_prop = p;
	self.set (&qfields::vr_detour_prop, Ent (p));
	// self.vr_detour_until = time + 1 + vlen(at - self.origin) / 50;
	t0 = QI (G->time + 1.0f);
	t1 = qbi::vlen (at - self->origin) / 50.0f;
	t0 = QI (QF (t0) + t1);
	self.set (&qfields::vr_detour_until, QF (t0));
	// if(cvar_hget(cvarh_vr_stealth_debug))
	t0 = QI (qbi::cvar_hget (G->cvarh_vr_stealth_debug) != 0.0f);
	if (t0)
	{
		// dprint(sprintf("ai_props: %s blocked by %s at %v: round it by %v\n", self.classname, p.classname, p.origin, at));
		bi::dprint (
		    bi::sprintf (qstr::ai_props_s_blocked_by_s, self->classname.bits (), E (p)->classname.bits (), E (p)->origin, at));
	}
	// return VR_AI_Detour(dist);
	return qc::VR_AI_Detour (self, dist);
}

// vr_ai_props.qc:107
void VR_AI_MoveRound (Ent self, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AI_MoveRound);
	float t1 = F (80712); // (read before written on a path: the VM's slot)
	float t0;
	// if(!cvar_hget(cvarh_vr_ai_props) || !VR_Stealth_On() || !(self.flags & FL_MONSTER) || (self.flags & (FL_FLY | FL_SWIM)) ||
	t0 = !qbi::cvar_hget (G->cvarh_vr_ai_props);
	if (!QI (t0))
	{
		t1 = !qc::VR_Stealth_On ();
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = !(float)((int)self->flags & (int)G->FL_MONSTER_);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = (float)((int)self->flags & (int)3.0f);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		// self.goalentity == world)
		t1 = self->goalentity == G->world;
	}
	if (t0 || t1)
	{
		// movetogoal(dist);
		bi::movetogoal (dist);
		// return;
		return;
	}
	// if(self.vr_detour_until > time && VR_AI_Detour(dist))
	if (self->vr_detour_until > G->time && qc::VR_AI_Detour (self, dist))
	{
		// return;
		return;
	}
	// if(dist >= 1 && VR_AI_PropBlocked(dist))
	if (dist >= 1.0f && qc::VR_AI_PropBlocked (self, dist))
	{
		// return;
		return;
	}
	// movetogoal(dist);
	bi::movetogoal (dist);
	// };
}

// vr_ai_props.qc:133
float VR_NAV_Melee (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NAV_Melee);
	float t0;
	int t1 = I (80712); // (read before written on a path: the VM's slot)
	// if(self.vr_ag) { return !VR_WP_CarriesRanged(self); }
	if (self->vr_ag != 0.0f)
	{
		t0 = !qc::VR_WP_CarriesRanged (self);
		return t0;
	}
	// return !self.th_missile || self.th_missile == dog_leap1;
	t0 = !(self->th_missile);
	if (!QI (t0))
	{
		t1 = QI (self->th_missile == G->dog_leap1);
	}
	return t0 || QF (t1);
}

// vr_ai_props.qc:144
float VR_NAV_MeleeOff (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NAV_MeleeOff);
	float t1 = F (80712); // (read before written on a path: the VM's slot)
	float lev, t0;
	// if(!cvar_hget(cvarh_vr_nav) || !(self.flags & FL_MONSTER) || (self.flags & (FL_FLY | FL_SWIM)) || self.enemy == world)
	t0 = !qbi::cvar_hget (G->cvarh_vr_nav);
	if (!QI (t0))
	{
		t1 = !(float)((int)self->flags & (int)G->FL_MONSTER_);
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
		// return FALSE;
		return 0.0f;
	}
	// float lev = cvar_hget(cvarh_vr_nav_melee_level);
	lev = qbi::cvar_hget (G->cvarh_vr_nav_melee_level);
	// if(lev <= 0 || fabs((self.enemy.origin_z + self.enemy.mins_z) - (self.origin_z + self.mins_z)) <= lev)
	t0 = lev <= 0.0f;
	if (!QI (t0))
	{
		t1 = E (self->enemy)->origin.z + E (self->enemy)->mins.z;
		t1 = qbi::fabs (t1 - (self->origin.z + self->mins.z)) <= lev;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// return navreach(self, self.enemy) > 0;
	t0 = bi::navreach (self, self->enemy) > 0.0f;
	return t0;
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
		self.set (&qfields::flags, (float)((int)flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
		const bool walked = bi::walkmove (yaw, qbi::min_ (left, 8.0f)) != 0.0f;
		const bool stands = ((int)self->flags & (int)G->FL_ONGROUND_) != 0;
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
		return G->TRUE_;
	}
	// Nothing under it (what it stood on is gone): it falls. Quake's own check takes a floor up to 36 under it for its
	// ground, but no step goes down more than 18: it stood in the air for good.
	bi::tracebox (was, self->mins, self->maxs, was - glm::vec3 (0.0f, 0.0f, 4.0f), 0.0f, self);
	if (G->trace_fraction == 1.0f)
	{
		self.set (&qfields::flags, (float)((int)flags & ~(int)G->FL_ONGROUND_));
		return G->TRUE_;
	}
	return 0.0f;
}

// vr_ai_props.qc:164
float VR_NAV_Step (Ent self, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_NAV_Step);
	float toGate, via, trail, ternary, yaw, act, side, t0;
	int t1 = I (80712); // (read before written on a path: the VM's slot)
	int g_;
	glm::vec3 keep;
	// entity g = self.goalentity;
	g_ = self->goalentity.ofs ();
	// float toGate = g != world && g == self.stl_marker && self.stl_trail_gate != world;
	t0 = g_ != G->world.ofs ();
	if (QI (t0))
	{
		t1 = QI (g_ == self->stl_marker.ofs ());
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (self->stl_trail_gate != G->world);
	}
	toGate = t0 && QF (t1);
	// float via = 0;
	via = 0.0f;
	// if(g != world && g == self.stl_marker) { via = VR_Stealth_MarkerVia(self); }
	t0 = g_ != G->world.ofs ();
	if (QI (t0))
	{
		t1 = QI (g_ == self->stl_marker.ofs ());
	}
	if (t0 && QF (t1))
	{
		via = qc::VR_Stealth_MarkerVia (self);
	}
	// float trail = g != world && g == self.stl_marker && !toGate && !via && VR_Stealth_TrailNav(self);
	t0 = g_ != G->world.ofs ();
	if (QI (t0))
	{
		t1 = QI (g_ == self->stl_marker.ofs ());
	}
	t0 = t0 && QF (t1);
	t0 = t0 && (!toGate);
	trail = (t0 && (!via)) && qc::VR_Stealth_TrailNav (self);
	// if(!cvar_hget(cvarh_vr_nav) || dist <= 0 || g == world || (g != self.enemy && !toGate && !via && !trail) ||
	t0 = !qbi::cvar_hget (G->cvarh_vr_nav);
	t0 = t0 || (dist <= 0.0f);
	t1 = QI (g_ == G->world.ofs ());
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI ((g_ != self->enemy.ofs ()) && (!toGate));
		t1 = QI (QF (t1) && (!via));
		t1 = QI (QF (t1) && (!trail));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		// !(self.flags & FL_MONSTER) || (self.flags & (FL_FLY | FL_SWIM)))
		t1 = QI (!(float)((int)self->flags & (int)G->FL_MONSTER_));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		t1 = QI ((float)((int)self->flags & (int)3.0f));
	}
	if (t0 || QF (t1))
	{
		// return FALSE;
		return 0.0f;
	}
	// self.vr_nav_melee = trail ? FALSE : VR_NAV_Melee();
	if (trail != 0.0f)
	{
		ternary = G->cVR_OffHand;
	}
	else
	{
		ternary = qc::VR_NAV_Melee (self);
	}
	self.set (&qfields::vr_nav_melee, ternary);
	// if(via)
	if (via != 0.0f)
	{
		// vector keep = g.origin;
		keep = E (g_)->origin;
		// setorigin(g, portal_ai_gate(via, 3, keep));
		bi::setorigin (Ent (g_), bi::portal_ai_gate (via, 3.0f, keep));
		// yaw = navsteer(self, g);
		yaw = bi::navsteer (self, Ent (g_));
		// setorigin(g, keep);
		bi::setorigin (Ent (g_), keep);
		// else
		// yaw = navsteer(self, g);
	}
	else
	{
		yaw = bi::navsteer (self, Ent (g_));
		// if(yaw < 0) { return FALSE; }
	}
	if (yaw < 0.0f)
	{
		return 0.0f;
	}
	// if(trail) { vr_nav_trail_steps = vr_nav_trail_steps + 1; }
	if (trail != 0.0f)
	{
		G->vr_nav_trail_steps = G->vr_nav_trail_steps + 1.0f;
	}
	// float act = navlink(self);
	act = bi::navlink (self);
	// self.ideal_yaw = yaw;
	self.set (&qfields::ideal_yaw, yaw);
	// ChangeYaw();
	bi::ChangeYaw ();
	// if(act == 2) { return TRUE; } // (waiting for a lift, riding one, or falling off a ledge: standing)
	if (act == 2.0f)
	{
		return G->TRUE_;
	}
	// Along its path it never walks off a ledge (a link's drop is act 1). Quake lets a monster with a corner over one do so
	// (FL_PARTIALGROUND, "the ground pulled out"): dogs at the narrow top of a tower's stair ran over its side and died.
	if (act == 0.0f)
	{
		self.set (&qfields::flags, (float)((int)self->flags & ~(int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
	}
	// if(walkmove(yaw, dist)) { return TRUE; }
	t0 = bi::walkmove (yaw, dist) != 0.0f;
	if (QI (t0))
	{
		return G->TRUE_;
	}
	// if(act == 1)
	if (act == 1.0f)
	{
		// self.flags = self.flags | FL_PARTIALGROUND;
		self.set (&qfields::flags, (float)((int)self->flags | (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
		// if(!walkmove(yaw, dist)) { return FALSE; }
		// In short steps, till its box is over the ledge: a dog's whole step (up to 70 units) took it past a stair's 64
		// below, down the far side.
		t0 = 0.0f;
		for (float left = dist; left > 0.0f && (int)self->flags & (int)G->FL_ONGROUND_; left -= 8.0f)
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
		// if(!(self.flags & FL_ONGROUND))
		if (!QI ((float)((int)self->flags & (int)G->FL_ONGROUND_)))
		{
			// makevectors('0 1 0' * yaw);
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * yaw);
			// self.velocity = v_forward * cvar_hget(cvarh_vr_nav_drop_push);
			self.set (&qfields::velocity, G->v_forward * qbi::cvar_hget (G->cvarh_vr_nav_drop_push));
		}
		// return TRUE;
		return G->TRUE_;
	}
	// float side = cvar_hget(cvarh_vr_nav_sidestep);
	side = qbi::cvar_hget (G->cvarh_vr_nav_sidestep);
	// if(side <= 0) { return FALSE; }
	if (side <= 0.0f)
	{
		return 0.0f;
	}
	// if(random() < 0.5) { side = 0 - side; }
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		side = 0.0f - side;
	}
	// if(walkmove(yaw + side, dist)) { return TRUE; }
	t0 = bi::walkmove (yaw + side, dist) != 0.0f;
	if (QI (t0))
	{
		return G->TRUE_;
	}
	if (bi::walkmove (yaw - side, dist) != 0.0f)
	{
		return G->TRUE_;
	}
	return VR_NAV_UnevenStep (self, yaw, dist);
}

// vr_ai_props.qc:223
float VR_Shaft_Leave (Ent self, float dist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Shaft_Leave);
	float t1 = F (80712); // (read before written on a path: the VM's slot)
	float yaw, t0;
	// if(dist <= 0 || !(self.flags & FL_MONSTER) || !(self.flags & FL_ONGROUND))
	// (FALSE on a no-step frame is not "out of the shaft": ai_walk asks navshaft itself before it stands one -- reviewfix)
	t0 = dist <= 0.0f;
	if (!QI (t0))
	{
		t1 = !(float)((int)self->flags & (int)G->FL_MONSTER_);
	}
	if ((t0 || t1) || !(float)((int)self->flags & (int)G->FL_ONGROUND_))
	{
		// return FALSE;
		return 0.0f;
	}
	// float yaw = navshaft(self, time < self.vr_shaft_flee);
	yaw = bi::navshaft (self, float (G->time < self->vr_shaft_flee));
	// if(yaw < 0)
	if (yaw < 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// self.ideal_yaw = yaw;
	self.set (&qfields::ideal_yaw, yaw);
	// ChangeYaw();
	bi::ChangeYaw ();
	// if(walkmove(yaw, dist)) { return TRUE; }
	t0 = bi::walkmove (yaw, dist) != 0.0f;
	if (QI (t0))
	{
		return G->TRUE_;
	}
	// if(walkmove(yaw + 45, dist)) { return TRUE; }
	t0 = bi::walkmove (yaw + 45.0f, dist) != 0.0f;
	if (QI (t0))
	{
		return G->TRUE_;
	}
	// if(walkmove(yaw - 45, dist)) { return TRUE; }
	t0 = bi::walkmove (yaw - 45.0f, dist) != 0.0f;
	if (QI (t0))
	{
		return G->TRUE_;
	}
	// if(walkmove(yaw + 90, dist)) { return TRUE; }
	t0 = bi::walkmove (yaw + 90.0f, dist) != 0.0f;
	if (QI (t0))
	{
		return G->TRUE_;
	}
	// walkmove(yaw - 90, dist);
	bi::walkmove (yaw - 90.0f, dist);
	// return TRUE;
	return G->TRUE_;
}

// vr_ai_props.qc:246
float VR_Shaft_Stand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Shaft_Stand);
	float t1 = F (80712); // (read before written on a path: the VM's slot)
	float t0;
	// if(!(self.flags & FL_MONSTER) || !(self.flags & FL_ONGROUND) || !self.th_walk)
	t0 = !(float)((int)E (G->self)->flags & (int)G->FL_MONSTER_);
	if (!QI (t0))
	{
		t1 = !(float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_);
	}
	if ((t0 || t1) || !(E (G->self)->th_walk))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(navshaft(self, time < self.vr_shaft_flee) < 0)
	t0 = bi::navshaft (G->self, float (G->time < E (G->self)->vr_shaft_flee)) < 0.0f;
	if (QI (t0))
	{
		// return FALSE;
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
	// self.th_walk();
	QCALLD (E (G->self)->th_walk);
	// self.vr_shaft_walked = 1; (after its walk's first frame: from now on its walk stands it again once out)
	if (E (G->self)->vr_shaft_walked == 2.0f)
	{
		game::self ().set (&qfields::vr_shaft_walked, 1.0f);
	}
	// return TRUE;
	return G->TRUE_;
}

// vr_ai_props.qc:264
void VR_Shaft_Blocked (Ent xBlocker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Shaft_Blocked);
	float t0, t1, t2;
	// if((xBlocker.flags & FL_MONSTER || (xBlocker.flags & FL_CLIENT && !xBlocker.ishuman)) && xBlocker.health > 0 &&
	t0 = (float)((int)E (xBlocker)->flags & (int)G->FL_MONSTER_);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = (float)((int)E (xBlocker)->flags & (int)G->FL_CLIENT_);
		t2 = t1 != 0.0f;
		if (QI (t2))
		{
			t2 = !E (xBlocker)->ishuman;
		}
		t1 = t1 && t2;
	}
	t0 = (t0 || t1) && E (xBlocker)->health > 0.0f;
	if (QI (t0))
	{
		// cvar_hget(cvarh_vr_shaft))
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_shaft);
	}
	if (t0 && F (OFS_RETURN))
	{
		// xBlocker.vr_shaft_flee = time + 3;
		xBlocker.set (&qfields::vr_shaft_flee, G->time + 3.0f);
	}
	// };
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
	float t0;
	int t1 = I (80712); // (read before written on a path: the VM's slot)
	int nav, goal;
	glm::vec3 keep;
	if (seekShore (self, dist))
		return;
	// if(VR_Shaft_Leave(dist)) { return; }
	t0 = qc::VR_Shaft_Leave (self, dist) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(VR_NAV_Step(dist)) { return; }
	t0 = qc::VR_NAV_Step (self, dist) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(self.stl_trail_gate != world && self.goalentity == self.stl_marker && self.stl_marker != world)
	t0 = self->stl_trail_gate != G->world;
	if (QI (t0))
	{
		t1 = QI (self->goalentity == self->stl_marker);
	}
	t0 = t0 && QF (t1);
	if (QI (t0))
	{
		t1 = QI (self->stl_marker != G->world);
	}
	if (t0 && QF (t1))
	{
		// vector keep = self.stl_marker.origin;
		keep = E (self->stl_marker)->origin;
		// setorigin(self.stl_marker, VR_Stealth_GateMid(self.stl_trail_gate));
		QSETV (OFS_RETURN, qc::VR_Stealth_GateMid (self->stl_trail_gate));
		bi::setorigin (self->stl_marker, QV (OFS_RETURN));
		// VR_AI_MoveRound(dist);
		qc::VR_AI_MoveRound (self, dist);
		// setorigin(self.stl_marker, keep);
		bi::setorigin (self->stl_marker, keep);
		// return;
		return;
	}
	// entity nav = VR_ARENA_NavStep(dist);
	nav = qc::VR_ARENA_NavStep (self, dist).ofs ();
	// if(nav == world)
	if (nav == G->world.ofs ())
	{
		// VR_AI_MoveRound(dist);
		qc::VR_AI_MoveRound (self, dist);
		// return;
		return;
	}
	// entity goal = self.goalentity;
	goal = self->goalentity.ofs ();
	// self.goalentity = nav;
	self.set (&qfields::goalentity, Ent (nav));
	// self.ideal_yaw = vectoyaw(nav.origin - self.origin);
	self.set (&qfields::ideal_yaw, bi::vectoyaw (E (nav)->origin - self->origin));
	// VR_AI_MoveRound(dist);
	qc::VR_AI_MoveRound (self, dist);
	// self.goalentity = goal;
	self.set (&qfields::goalentity, Ent (goal));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_AI_IsSolidProp ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AI_IsSolidProp (Ent (I (OFS_PARM0)));
}
void VR_AI_Detour ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AI_Detour (game::self (), F (OFS_PARM0));
}
void VR_AI_Beside ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AI_Beside (game::self (), Ent (I (OFS_PARM0)), QV (OFS_PARM1), F (OFS_PARM2));
	QSETV (OFS_RETURN, r);
}
void VR_AI_PropBlocked ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AI_PropBlocked (game::self (), F (OFS_PARM0));
}
void VR_AI_MoveRound ()
{
	float* const qg = qcvm->globals;
	qc::VR_AI_MoveRound (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_NAV_Melee ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_NAV_Melee (game::self ());
}
void VR_NAV_MeleeOff ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_NAV_MeleeOff (game::self ());
}
void VR_NAV_Step ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_NAV_Step (game::self (), F (OFS_PARM0));
}
void VR_Shaft_Leave ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Shaft_Leave (game::self (), F (OFS_PARM0));
}
void VR_Shaft_Stand ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_Shaft_Stand ();
}
void VR_Shaft_Blocked ()
{
	float* const qg = qcvm->globals;
	qc::VR_Shaft_Blocked (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AI_MoveToGoal ()
{
	float* const qg = qcvm->globals;
	qc::VR_AI_MoveToGoal (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct
