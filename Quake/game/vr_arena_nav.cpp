// vr_arena_nav.cpp -- the game code of QuakeC's vr_arena_nav.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/vr_arena.h"
#include "gview/vr_arena_nav.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int targetname = 91;
constexpr int ar_nav_until = 2084;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int info_arena_nav = 2139;
constexpr int VR_ARENA_NavScan = 2140;
constexpr int VR_ARENA_NavPick = 2141;
constexpr int VR_ARENA_NavOn = 2142;
constexpr int VR_ARENA_NavStep = 2143;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm info_arena_nav {55987}; // "info_arena_nav"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

/*QUAKED info_arena_nav (.8 .5 0) (-8 -8 0) (8 8 16)
One end of a flight of stairs or a ramp a walking monster can use, on the step or the floor itself. Pairs: the lower end
has "target", the upper end "targetname". A monster whose enemy's feet are on another level walks through the pair that
serves it best. Maps with none: Quake's own chase.
*/
// vr_arena_nav.qc:30
void info_arena_nav ()
{
	const FnFrame frame (fnum::info_arena_nav);
	// }
}

// vr_arena_nav.qc:34
void VR_ARENA_NavScan ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_NavScan);
	int e, top;
	// ar_nav_scanned = 1;
	G->ar_nav_scanned = 1.0f;
	// entity e = find(world, classname, "info_arena_nav");
	e = bi::find (G->world, fld::classname, qstr::info_arena_nav).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.target != "")
		if (QI (QCPP_SNE (E (e)->target, qstr::empty)))
		{
			// entity top = find(world, targetname, e.target);
			top = bi::find (G->world, fld::targetname, E (e)->target).ofs ();
			// if(top)
			if (top)
			{
				// e.ar_nav_other = top;
				Ent (e).set (&qfields::ar_nav_other, Ent (top));
				// top.ar_nav_other = e;
				Ent (top).set (&qfields::ar_nav_other, Ent (e));
			}
			// e.ar_nav_next = ar_nav_first;
		}
		Ent (e).set (&qfields::ar_nav_next, G->ar_nav_first);
		// ar_nav_first = e;
		G->ar_nav_first = Ent (e);
		// e = find(e, classname, "info_arena_nav");
		e = bi::find (Ent (e), fld::classname, qstr::info_arena_nav).ofs ();
	}
	// }
	// }
}

// vr_arena_nav.qc:56
Ent VR_ARENA_NavPick (Ent self, float xFeet, float xGoalFeet, glm::vec3 xGoal)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_NavPick);
	float t0 = F (77519); // (read before written on a path: the VM's slot)
	float t2 = F (80712); // (read before written on a path: the VM's slot)
	float bestCost, off, partway, cost, ternary_77517;
	int best, n, e, ternary_77518;
	glm::vec3 d, ternary;
	// entity best = world;
	best = G->world.ofs ();
	// float bestCost = 0;
	bestCost = 0.0f;
	// float off = fabs(xFeet - xGoalFeet);
	off = qbi::fabs (xFeet - xGoalFeet);
	// entity n = ar_nav_first;
	n = G->ar_nav_first.ofs ();
	// while(n)
	for (;;)
	{
		frame.loop ();
		if (!n)
			break;
		// entity e = n.ar_nav_other;
		e = E (n)->ar_nav_other.ofs ();
		// if(e && fabs(n.origin_z - xFeet) <= AR_NAV_NEAR && (fabs(e.origin_z - xGoalFeet) < off || off > AR_NAV_AWAY))
		if (e)
		{
			t0 = qbi::fabs (E (n)->origin.z - xFeet) <= G->AR_NAV_NEAR_;
		}
		t0 = QF (e) && t0;
		if (QI (t0))
		{
			t2 = qbi::fabs (E (e)->origin.z - xGoalFeet) < off;
			t2 = t2 || (off > G->TOOCLOSE_CHARMER_DISTANCE_);
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			// float partway = xFeet > min(n.origin_z, e.origin_z) + 8 && xFeet < max(n.origin_z, e.origin_z) - 8;
			t0 = qbi::min_ (E (n)->origin.z, E (e)->origin.z) + 8.0f;
			t0 = xFeet > t0;
			if (QI (t0))
			{
				t2 = qbi::max_ (E (n)->origin.z, E (e)->origin.z) - 8.0f;
				t2 = xFeet < t2;
			}
			partway = t0 && t2;
			// vector d = (partway ? e.origin : n.origin) - self.origin;
			if (partway != 0.0f)
			{
				ternary = E (e)->origin;
			}
			else
			{
				ternary = E (n)->origin;
			}
			d = ternary - self->origin;
			// d_z = 0;
			d.z = 0.0f;
			// float cost = vlen(d) + vlen(e.origin - xGoal) + (partway ? 0 : vlen(n.origin - e.origin));
			t0 = qbi::vlen (d);
			t0 = t0 + qbi::vlen (E (e)->origin - xGoal);
			if (partway != 0.0f)
			{
				ternary_77517 = 0.0f;
			}
			else
			{
				ternary_77517 = qbi::vlen (E (n)->origin - E (e)->origin);
			}
			cost = t0 + ternary_77517;
			// if(best == world || cost < bestCost)
			t2 = cost < bestCost;
			t0 = (best == G->world.ofs ()) || t2;
			if (QI (t0))
			{
				// best = partway ? e : n;
				t0 = partway != 0.0f;
				if (QI (t0))
				{
					ternary_77518 = e;
				}
				else
				{
					ternary_77518 = n;
				}
				best = ternary_77518;
				// bestCost = cost;
				bestCost = cost;
				// ar_nav_pick_far = partway;
				G->ar_nav_pick_far = partway;
			}
			// n = n.ar_nav_next;
		}
		n = E (n)->ar_nav_next.ofs ();
	}
	// }
	// return best;
	return Ent (best);
}

// vr_arena_nav.qc:86
float VR_ARENA_NavOn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_NavOn);
	float t0;
	// if(!ar_nav_scanned) { VR_ARENA_NavScan(); }
	if (!QI (G->ar_nav_scanned))
	{
		qc::VR_ARENA_NavScan ();
	}
	// return ar_nav_first != world && cvar_hget(cvarh_vr_arena_nav);
	t0 = G->ar_nav_first != G->world;
	if (QI (t0))
	{
		F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_arena_nav);
	}
	return t0 && F (OFS_RETURN);
}

// vr_arena_nav.qc:93
Ent VR_ARENA_NavStep (Ent self, float xDist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_NavStep);
	float t3 = F (80715); // (read before written on a path: the VM's slot)
	float feet, goalFeet, t0;
	int t2 = I (80712); // (read before written on a path: the VM's slot)
	int g_, at, ternary;
	glm::vec3 d, v0;
	// if(!VR_ARENA_NavOn()) { return world; }
	t0 = qc::VR_ARENA_NavOn ();
	if (!QI (t0))
	{
		return G->world;
	}
	// entity g = self.goalentity;
	g_ = self->goalentity.ofs ();
	// if(g == world || g != self.enemy || !(self.flags & FL_MONSTER) || (self.flags & (FL_FLY | FL_SWIM))) { return world; }
	t0 = g_ == G->world.ofs ();
	if (!QI (t0))
	{
		t2 = QI (g_ != self->enemy.ofs ());
	}
	t0 = t0 || QF (t2);
	if (!QI (t0))
	{
		t2 = QI (!(float)((int)self->flags & (int)G->FL_MONSTER_));
	}
	t0 = t0 || QF (t2);
	if (!QI (t0))
	{
		t2 = QI ((float)((int)self->flags & (int)3.0f));
	}
	if (t0 || QF (t2))
	{
		return G->world;
	}
	// float feet = self.origin_z + self.mins_z;
	feet = self->origin.z + self->mins.z;
	// float goalFeet = g.origin_z + g.mins_z;
	t0 = E (g_)->origin.z;
	t2 = QI (E (g_)->mins.z);
	goalFeet = t0 + QF (t2);
	// entity at = self.ar_nav_at;
	at = self->ar_nav_at.ofs ();
	// if(at && time > self.ar_nav_until) { at = world; }
	if (at)
	{
		t0 = G->time > self->ar_nav_until;
	}
	if (QF (at) && t0)
	{
		at = G->world.ofs ();
	}
	// if(fabs(feet - goalFeet) <= AR_NAV_LEVEL && (at == world || !self.ar_nav_far))
	t0 = qbi::fabs (feet - goalFeet) <= G->IID_ANTIGRAV_;
	if (QI (t0))
	{
		t2 = QI (at == G->world.ofs ());
		if (!t2)
		{
			t3 = !self->ar_nav_far;
		}
		t2 = QI (QF (t2) || t3);
	}
	if (t0 && QF (t2))
	{
		// self.ar_nav_at = world;
		self.set (&qfields::ar_nav_at, G->world);
		// return world;
		return G->world;
	}
	// if(at)
	if (at)
	{
		// vector d = at.origin - self.origin;
		d = E (at)->origin - self->origin;
		// d_z = 0;
		d.z = 0.0f;
		// if(vlen(d) < 24 + xDist && fabs(feet - at.origin_z) <= 24)
		t0 = qbi::vlen (d) < (24.0f + xDist);
		if (QI (t0))
		{
			t2 = QI (qbi::fabs (feet - E (at)->origin.z) <= 24.0f);
		}
		if (t0 && QF (t2))
		{
			// at = self.ar_nav_far ? world : at.ar_nav_other;
			if (self->ar_nav_far != 0.0f)
			{
				ternary = G->world.ofs ();
			}
			else
			{
				ternary = E (at)->ar_nav_other.ofs ();
			}
			at = ternary;
			// self.ar_nav_far = 1;
			self.set (&qfields::ar_nav_far, 1.0f);
			// self.ar_nav_until = time + AR_NAV_GIVEUP;
			t2 = QCPP_ADDRESS (self, fld::ar_nav_until, 167280);
			QCPP_STOREP (t2, QI (G->time + G->IID_EMPATHY_SHIELDS_));
		}
		// if(at == world)
	}
	if (at == G->world.ofs ())
	{
		// if(!(g.flags & FL_ONGROUND) || fabs(feet - goalFeet) <= AR_NAV_LEVEL)
		t0 = !(float)((int)E (g_)->flags & (int)G->FL_ONGROUND_);
		if (!QI (t0))
		{
			t2 = QI (qbi::fabs (feet - goalFeet) <= G->IID_ANTIGRAV_);
		}
		if (t0 || QF (t2))
		{
			// self.ar_nav_at = world;
			self.set (&qfields::ar_nav_at, G->world);
			// return world;
			return G->world;
		}
		// at = VR_ARENA_NavPick(feet, goalFeet, [g.origin_x, g.origin_y, goalFeet]);
		v0.x = E (g_)->origin.x;
		v0.y = E (g_)->origin.y;
		v0.z = goalFeet;
		at = qc::VR_ARENA_NavPick (self, feet, goalFeet, v0).ofs ();
		// self.ar_nav_far = ar_nav_pick_far;
		self.set (&qfields::ar_nav_far, G->ar_nav_pick_far);
		// self.ar_nav_until = time + AR_NAV_GIVEUP;
		self.set (&qfields::ar_nav_until, G->time + G->IID_EMPATHY_SHIELDS_);
	}
	// self.ar_nav_at = at;
	self.set (&qfields::ar_nav_at, Ent (at));
	// return at;
	return Ent (at);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void info_arena_nav ()
{
	float* const qg = qcvm->globals;
	qc::info_arena_nav ();
	QCPP_DONEG ();
}
void VR_ARENA_NavScan ()
{
	float* const qg = qcvm->globals;
	qc::VR_ARENA_NavScan ();
	QCPP_DONEG ();
}
void VR_ARENA_NavPick ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ARENA_NavPick (game::self (), F (OFS_PARM0), F (OFS_PARM1), QV (OFS_PARM2)).ofs ();
}
void VR_ARENA_NavOn ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_ARENA_NavOn ();
}
void VR_ARENA_NavStep ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_ARENA_NavStep (game::self (), F (OFS_PARM0)).ofs ();
}
} // namespace qct
