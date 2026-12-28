// vr_arena_nav.cpp -- the game code of QuakeC's vr_arena_nav.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/vr_arena.h"
#include "gview/vr_arena_nav.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
constexpr int targetname = 91;
constexpr int ar_nav_until = 2084;
} // namespace fld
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
}

// vr_arena_nav.qc:34
void VR_ARENA_NavScan ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_NavScan);
	G->ar_nav_scanned = 1.0f;
	int e = bi::find (G->world, fld::classname, qstr::info_arena_nav).ofs ();
	while (frame.turn () && e)
	{
		if (QI (QCPP_SNE (E (e)->target, qstr::empty)))
		{
			int top = bi::find (G->world, fld::targetname, E (e)->target).ofs ();
			if (top)
			{
				Ent (e).set (&qfields::ar_nav_other, Ent (top));
				Ent (top).set (&qfields::ar_nav_other, Ent (e));
			}
		}
		Ent (e).set (&qfields::ar_nav_next, G->ar_nav_first);
		G->ar_nav_first = Ent (e);
		e = bi::find (Ent (e), fld::classname, qstr::info_arena_nav).ofs ();
	}
}

// vr_arena_nav.qc:56
Ent VR_ARENA_NavPick (Ent self, float xFeet, float xGoalFeet, glm::vec3 xGoal)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_NavPick);
	float t0 = F (77519); // (read before written on a path: the VM's slot)
	float t2 = F (80712); // (read before written on a path: the VM's slot)
	int best = G->world.ofs ();
	float bestCost = 0.0f;
	float off = qbi::fabs (xFeet - xGoalFeet);
	int n = G->ar_nav_first.ofs ();
	while (frame.turn () && n)
	{
		int e = E (n)->ar_nav_other.ofs ();
		if (e)
		{
			t0 = qbi::fabs (E (n)->origin.z - xFeet) <= qk::AR_NAV_NEAR;
		}
		t0 = QF (e) && t0;
		if (QI (t0))
		{
			t2 = (qbi::fabs (E (e)->origin.z - xGoalFeet) < off) || (off > qk::AR_NAV_AWAY);
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			t0 = qbi::min_ (E (n)->origin.z, E (e)->origin.z) + 8.0f;
			t0 = xFeet > t0;
			if (QI (t0))
			{
				t2 = qbi::max_ (E (n)->origin.z, E (e)->origin.z) - 8.0f;
				t2 = xFeet < t2;
			}
			float partway = t0 && t2;
			glm::vec3 d = (partway != 0.0f ? E (e)->origin : E (n)->origin) - self->origin;
			d.z = 0.0f;
			float cost = (qbi::vlen (d) + qbi::vlen (E (e)->origin - xGoal)) +
			             (partway != 0.0f ? 0.0f : qbi::vlen (E (n)->origin - E (e)->origin));
			t2 = cost < bestCost;
			t0 = (best == G->world.ofs ()) || t2;
			if (QI (t0))
			{
				t0 = partway != 0.0f;
				best = QI (t0) ? e : n;
				bestCost = cost;
				G->ar_nav_pick_far = partway;
			}
		}
		n = E (n)->ar_nav_next.ofs ();
	}
	return Ent (best);
}

// vr_arena_nav.qc:86
float VR_ARENA_NavOn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_NavOn);
	if (!QI (G->ar_nav_scanned))
	{
		qc::VR_ARENA_NavScan ();
	}
	return (G->ar_nav_first != G->world) && qbi::cvar_hget (G->cvarh_vr_arena_nav);
}

// vr_arena_nav.qc:93
Ent VR_ARENA_NavStep (Ent self, float xDist)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_ARENA_NavStep);
	glm::vec3 v0;
	if (!QI (qc::VR_ARENA_NavOn ()))
	{
		return G->world;
	}
	int g_ = self->goalentity.ofs ();
	// if(g == world || g != self.enemy || !(self.flags & FL_MONSTER) || (self.flags & (FL_FLY | FL_SWIM))) { return world; }
	if ((g_ == G->world.ofs ()) || (g_ != self->enemy.ofs ()) || !(float)((int)self->flags & (int)qk::FL_MONSTER) ||
	    (float)((int)self->flags & (int)3.0f))
	{
		return G->world;
	}
	float feet = self->origin.z + self->mins.z;
	float t0 = E (g_)->origin.z;
	float goalFeet = t0 + E (g_)->mins.z;
	int at = self->ar_nav_at.ofs ();
	if (at)
	{
		t0 = G->time > self->ar_nav_until;
	}
	if (QF (at) && t0)
	{
		at = G->world.ofs ();
	}
	if ((qbi::fabs (feet - goalFeet) <= qk::AR_NAV_LEVEL) && ((at == G->world.ofs ()) || !self->ar_nav_far))
	{
		self.set (&qfields::ar_nav_at, G->world);
		return G->world;
	}
	if (at)
	{
		glm::vec3 d = E (at)->origin - self->origin;
		d.z = 0.0f;
		if ((qbi::vlen (d) < (24.0f + xDist)) && (qbi::fabs (feet - E (at)->origin.z) <= 24.0f))
		{
			at = self->ar_nav_far != 0.0f ? G->world.ofs () : E (at)->ar_nav_other.ofs ();
			self.set (&qfields::ar_nav_far, 1.0f);
			QSETF (self, fld::ar_nav_until, 167280, G->time + qk::AR_NAV_GIVEUP);
		}
	}
	if (at == G->world.ofs ())
	{
		if (!(float)((int)E (g_)->flags & (int)qk::FL_ONGROUND) || (qbi::fabs (feet - goalFeet) <= qk::AR_NAV_LEVEL))
		{
			self.set (&qfields::ar_nav_at, G->world);
			return G->world;
		}
		v0.x = E (g_)->origin.x;
		v0.y = E (g_)->origin.y;
		v0.z = goalFeet;
		at = qc::VR_ARENA_NavPick (self, feet, goalFeet, v0).ofs ();
		self.set (&qfields::ar_nav_far, G->ar_nav_pick_far);
		self.set (&qfields::ar_nav_until, G->time + qk::AR_NAV_GIVEUP);
	}
	self.set (&qfields::ar_nav_at, Ent (at));
	return Ent (at);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
