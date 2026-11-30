// bot_way.cpp -- the game code of QuakeC's frikbot/bot_way.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/frikbot.h"
#include "gview/frikbot/bot_way.h"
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
} // namespace fld
namespace qb
{
constexpr int spawn = 13;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int setmodel = 4;
constexpr int pointcontents = 36;
constexpr int remove = 14;
constexpr int find = 17;
constexpr int traceline = 15;
constexpr int localcmd = 39;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int CheckLinked = 9494;
constexpr int LinkWays = 9495;
constexpr int TeleLinkWays = 9496;
constexpr int UnlinkWays = 9497;
constexpr int FindWayPoint = 9498;
constexpr int make_waypoint = 9499;
constexpr int DynamicWaypoint = 9500;
constexpr int ClearAllWays = 9501;
constexpr int WaypointForNum = 9502;
constexpr int FixThisWaypoint = 9503;
constexpr int FixWaypoints = 9504;
constexpr int delete_waypoint = 9505;
constexpr int FindThing = 9506;
constexpr int FindRoute = 9507;
constexpr int ClearRouteTable = 9508;
constexpr int ClearMyRoute = 9509;
constexpr int mark_path = 9510;
constexpr int FollowLink = 9511;
constexpr int WaypointThink = 9512;
constexpr int begin_route = 9513;
constexpr int bot_get_path = 9514;
constexpr int waypoint = 9515;
constexpr int make_way = 9516;
constexpr int SpawnTempWaypoint = 9517;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// frikbot/bot_way.qc:57
float CheckLinked (int e1, int e2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CheckLinked, 6);
	float t0;
	// if((e1 == e2) || (e2 == world) || (e1 == world))
	t0 = (e1 == e2) || (e2 == G->world.ofs ());
	if (t0 || (e1 == G->world.ofs ()))
	{
		// return FALSE;
		return 0.0f;
	}
	// else if(e1.target1 == e2)
	if (E(e1)->target1.ofs () == e2)
	{
		// if(e1.b_aiflags & AI_TELELINK_1)
		if ((float)((int)E(e1)->b_aiflags & (int)G->TRUE_) != 0.0f)
		{
			// return 2;
			return 2.0f;
		}
		// else return TRUE;
		return G->TRUE_;
	}
	// else if(e1.target2 == e2)
	if (E(e1)->target2.ofs () == e2)
	{
		// if(e1.b_aiflags & AI_TELELINK_2)
		if ((float)((int)E(e1)->b_aiflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// return 2;
			return 2.0f;
		}
		// else return TRUE;
		return G->TRUE_;
	}
	// else if(e1.target3 == e2)
	if (E(e1)->target3.ofs () == e2)
	{
		// if(e1.b_aiflags & AI_TELELINK_3)
		if ((float)((int)E(e1)->b_aiflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// return 2;
			return 2.0f;
		}
		// else return TRUE;
		return G->TRUE_;
	}
	// else if(e1.target4 == e2)
	if (E(e1)->target4.ofs () == e2)
	{
		// if(e1.b_aiflags & AI_TELELINK_4)
		if ((float)((int)E(e1)->b_aiflags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// return 2;
			return 2.0f;
		}
		// else return TRUE;
		return G->TRUE_;
	}
	// else return FALSE;
	return 0.0f;
}

// frikbot/bot_way.qc:90
float LinkWays (int e1, int e2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::LinkWays, 6);
	float t0;
	// if((e1 == e2) || (e2 == world) || (e1 == world))
	t0 = (e1 == e2) || (e2 == G->world.ofs ());
	if (t0 || (e1 == G->world.ofs ()))
	{
		// return FALSE;
		return 0.0f;
	}
	// else if(CheckLinked(e1, e2))
	t0 = qc::CheckLinked(e1, e2) != 0.0f;
	if (QI(t0))
	{
		// return FALSE; // already linked!!!
		return 0.0f;
	}
	// if(e1.target1 == world)
	if (E(e1)->target1 == G->world)
	{
		// e1.target1 = e2;
		Ent (e1).set (&qfields::target1, Ent (e2));
		// return TRUE;
		return G->TRUE_;
	}
	// else if(e1.target2 == world)
	if (E(e1)->target2 == G->world)
	{
		// e1.target2 = e2;
		Ent (e1).set (&qfields::target2, Ent (e2));
		// return TRUE;
		return G->TRUE_;
	}
	// else if(e1.target3 == world)
	if (E(e1)->target3 == G->world)
	{
		// e1.target3 = e2;
		Ent (e1).set (&qfields::target3, Ent (e2));
		// return TRUE;
		return G->TRUE_;
	}
	// else if(e1.target4 == world)
	if (E(e1)->target4 == G->world)
	{
		// e1.target4 = e2;
		Ent (e1).set (&qfields::target4, Ent (e2));
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// frikbot/bot_way.qc:129
float TeleLinkWays (int e1, int e2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeleLinkWays, 6);
	float t0;
	// if((e1 == e2) || (e2 == world) || (e1 == world))
	t0 = (e1 == e2) || (e2 == G->world.ofs ());
	if (t0 || (e1 == G->world.ofs ()))
	{
		// return FALSE;
		return 0.0f;
	}
	// else if(CheckLinked(e1, e2))
	t0 = qc::CheckLinked(e1, e2) != 0.0f;
	if (QI(t0))
	{
		// return FALSE; // already linked!!!
		return 0.0f;
	}
	// if(e1.target1 == world)
	if (E(e1)->target1 == G->world)
	{
		// e1.target1 = e2;
		Ent (e1).set (&qfields::target1, Ent (e2));
		// e1.b_aiflags = e1.b_aiflags | AI_TELELINK_1;
		Ent (e1).set (&qfields::b_aiflags, (float)((int)E(e1)->b_aiflags | (int)G->TRUE_));
		// return TRUE;
		return G->TRUE_;
	}
	// else if(e1.target2 == world)
	if (E(e1)->target2 == G->world)
	{
		// e1.target2 = e2;
		Ent (e1).set (&qfields::target2, Ent (e2));
		// e1.b_aiflags = e1.b_aiflags | AI_TELELINK_2;
		Ent (e1).set (&qfields::b_aiflags, (float)((int)E(e1)->b_aiflags | (int)G->VR_ATT_DAGGER_));
		// return TRUE;
		return G->TRUE_;
	}
	// else if(e1.target3 == world)
	if (E(e1)->target3 == G->world)
	{
		// e1.target3 = e2;
		Ent (e1).set (&qfields::target3, Ent (e2));
		// e1.b_aiflags = e1.b_aiflags | AI_TELELINK_3;
		Ent (e1).set (&qfields::b_aiflags, (float)((int)E(e1)->b_aiflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		// return TRUE;
		return G->TRUE_;
	}
	// else if(e1.target4 == world)
	if (E(e1)->target4 == G->world)
	{
		// e1.target4 = e2;
		Ent (e1).set (&qfields::target4, Ent (e2));
		// e1.b_aiflags = e1.b_aiflags | AI_TELELINK_4;
		Ent (e1).set (&qfields::b_aiflags, (float)((int)E(e1)->b_aiflags | (int)G->FL_CLIENT_));
		// return TRUE;
		return G->TRUE_;
	}
	// return FALSE;
	return 0.0f;
}

// frikbot/bot_way.qc:165
void UnlinkWays (int e1, int e2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::UnlinkWays, 6);
	float t0;
	// if((e1 == e2) || (e2 == world) || (e1 == world))
	t0 = (e1 == e2) || (e2 == G->world.ofs ());
	if (t0 || (e1 == G->world.ofs ()))
	{
		// return;
		return;
	}
	// if(!CheckLinked(e1, e2))
	t0 = qc::CheckLinked(e1, e2);
	if (!QI(t0))
	{
		// return;
		return;
	}
	// if(e1.target1 == e2)
	if (E(e1)->target1.ofs () == e2)
	{
		// e1.b_aiflags = e1.b_aiflags - (e1.b_aiflags & AI_TELELINK_1);
		t0 = E(e1)->b_aiflags - (float)((int)E(e1)->b_aiflags & (int)G->TRUE_);
		Ent (e1).set (&qfields::b_aiflags, t0);
		// e1.target1 = world;
		Ent (e1).set (&qfields::target1, G->world);
	}
	// if(e1.target2 == e2)
	if (E(e1)->target2.ofs () == e2)
	{
		// e1.b_aiflags = e1.b_aiflags - (e1.b_aiflags & AI_TELELINK_2);
		t0 = E(e1)->b_aiflags - (float)((int)E(e1)->b_aiflags & (int)G->VR_ATT_DAGGER_);
		Ent (e1).set (&qfields::b_aiflags, t0);
		// e1.target2 = world;
		Ent (e1).set (&qfields::target2, G->world);
	}
	// if(e1.target3 == e2)
	if (E(e1)->target3.ofs () == e2)
	{
		// e1.b_aiflags = e1.b_aiflags - (e1.b_aiflags & AI_TELELINK_3);
		t0 = E(e1)->b_aiflags - (float)((int)E(e1)->b_aiflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		Ent (e1).set (&qfields::b_aiflags, t0);
		// e1.target3 = world;
		Ent (e1).set (&qfields::target3, G->world);
	}
	// if(e1.target4 == e2)
	if (E(e1)->target4.ofs () == e2)
	{
		// e1.b_aiflags = e1.b_aiflags - (e1.b_aiflags & AI_TELELINK_4);
		t0 = E(e1)->b_aiflags - (float)((int)E(e1)->b_aiflags & (int)G->FL_CLIENT_);
		Ent (e1).set (&qfields::b_aiflags, t0);
		// e1.target4 = world;
		Ent (e1).set (&qfields::target4, G->world);
	}
	// };
}

// frikbot/bot_way.qc:209
int FindWayPoint (int start)
{
	QCPP_VM ();
	const FnFrame frame (fnum::FindWayPoint, 2);
	const Ent self = game::self ();
	[[maybe_unused]] float iterations;
	float dst, tdst, t0;
	int best, t;
	glm::vec3 org;
	// vector org = realorigin(self);
	org = qc::realorigin(G->self.ofs ());
	// if(start != world)
	if (start != G->world.ofs ())
	{
		// dst = vlen(start.origin - org);
		dst = qbi::vlen(E(start)->origin - org);
		// best = start;
		best = start;
		// else
		// dst = 100000;
	}
	else
	{
		dst = 100000.0f;
		// best = world;
		best = G->world.ofs ();
		// float iterations = 0;
	}
	iterations = 0.0f;
	// for(entity t = way_head; t; t = t._next)
	t = G->way_head.ofs ();
	for (;;)
	{
		frame.loop (1);
		if (!t) break;
		// if(dst < 20)
		if (dst < 20.0f)
		{
			// return best;
			return best;
		}
		// if(!(t.b_aiflags & AI_IGNORE_TYPES) || self.ishuman)
		if ((!(float)((int)E(t)->b_aiflags & (int)G->AI_IGNORE_TYPES_)) || self->ishuman)
		{
			// float tdst = vlen(t.origin - org);
			tdst = qbi::vlen(E(t)->origin - org);
			// if(tdst < dst)
			if (tdst < dst)
			{
				// if(sisible(t))
				t0 = qc::sisible(t) != 0.0f;
				if (QI(t0))
				{
					// dst = tdst;
					dst = tdst;
					// best = t;
					best = t;
				}
				// }
			}
		}
		t = E(t)->_next.ofs ();
	}
	// return best;
	return best;
}

// frikbot/bot_way.qc:263
int make_waypoint (glm::vec3 org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::make_waypoint, 1);
	int point;
	// point = spawn();
	point = QBUILTINI(qb::spawn);
	// point.classname = "waypoint";
	Ent (point).set (&qfields::classname, game::Str (QSTR(64006, "waypoint")));
	// point.solid = SOLID_TRIGGER;
	Ent (point).set (&qfields::solid, G->TRUE_);
	// point.movetype = MOVETYPE_NONE;
	Ent (point).set (&qfields::movetype, 0.0f);
	// point.items = -1;
	Ent (point).set (&qfields::items, -1.0f);
	// setorigin(point, org);
	QBUILTIN(qb::setorigin, point, org);
	// setsize(point, VEC_HULL_MIN, VEC_HULL_MAX);
	QBUILTIN(qb::setsize, point, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// waypoints = waypoints + 1;
	G->waypoints = G->waypoints + 1.0f;
	// if(!way_head)
	if (!G->way_head)
	{
		// way_head = point;
		G->way_head = Ent (point);
		// way_foot = point;
		G->way_foot = Ent (point);
		// else
		// way_foot._next = point;
	}
	else
	{
		Ent (G->way_foot).set (&qfields::_next, Ent (point));
		// point._last = way_foot;
		Ent (point).set (&qfields::_last, G->way_foot);
		// way_foot = point;
		G->way_foot = Ent (point);
		// point.count = waypoints;
	}
	Ent (point).set (&qfields::count, G->waypoints);
	// if(waypoint_mode > WM_LOADED) // editor modes
	if (G->waypoint_mode > G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// setmodel(point, "progs/s_bubble.spr");
		QBUILTIN(qb::setmodel, point, QSTR(56742, "progs/s_bubble.spr"));
	}
	// return point;
	return point;
}

// frikbot/bot_way.qc:302
void DynamicWaypoint ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DynamicWaypoint, 8);
	const Ent self = game::self ();
	float dist, dynlink, dynpoint, editor, t0, t1;
	int t;
	// float dist = 0, dynlink = 0, dynpoint = 0, editor = 0;
	dist = 0.0f;
	dynlink = 0.0f;
	dynpoint = 0.0f;
	editor = 0.0f;
	// if(self.teleport_time > self.portal_time)
	if (self->teleport_time > self->portal_time)
	{
		// if(!(self.flags & FL_WATERJUMP))
		if (!QI((float)((int)self->flags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_)))
		{
			// self.dyn_flags = 2;
			self.set (&qfields::dyn_flags, 2.0f);
			// if(!self.ishuman)
			if (!QI(self->ishuman))
			{
				// bot_lost(self.target1, TRUE);
				qc::bot_lost(QI(self->target1.bits ()), G->TRUE_);
				// self.enemy = world;
				self.set (&qfields::enemy, G->world);
			}
			// self.portal_time = self.teleport_time;
		}
		self.set (&qfields::portal_time, self->teleport_time);
	}
	// if(waypoint_mode > WM_LOADED)
	if (G->waypoint_mode > G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// if(self.ishuman)
		if (self->ishuman != 0.0f)
		{
			// if(waypoint_mode == WM_EDITOR_DYNLINK)
			if (G->waypoint_mode == G->QVR_HS_RIGHT_HIP_HOLSTER_)
			{
				// dynlink = 1;
				dynlink = 1.0f;
				// else if(waypoint_mode == WM_EDITOR_DYNAMIC)
			}
			else if (G->waypoint_mode == G->AID_LAVA_NAILS_)
			{
				// dynlink = dynpoint = 1;
				dynpoint = 1.0f;
				dynlink = 1.0f;
			}
			// editor = 1;
			editor = 1.0f;
		}
		// else if(waypoint_mode == WM_DYNAMIC)
	}
	else if (G->waypoint_mode == G->TRUE_)
	{
		// dynlink = dynpoint = 1;
		dynpoint = 1.0f;
		dynlink = 1.0f;
	}
	// if(!dynpoint)
	if (!QI(dynpoint))
	{
		// if(!editor)
		if (!QI(editor))
		{
			// return;
			return;
		}
		// if(!self.ishuman)
	}
	if (!QI(self->ishuman))
	{
		// if(coop)
		if (G->coop != 0.0f)
		{
			// return;
			return;
		}
		// if(max_clients < 2)
	}
	if (G->max_clients < 2.0f)
	{
		// return;
		return;
	}
	// else if(self.health <= 0)
	if (self->health <= 0.0f)
	{
		// if(dynpoint)
		if (dynpoint != 0.0f)
		{
			// if(self.current_way)
			if (self->current_way)
			{
				// if(pointcontents(self.origin) < -4)
				t0 = QBUILTINF(qb::pointcontents, self->origin) < -4.0f;
				if (QI(t0))
				{
					// if(self.current_way.b_aiflags & AI_BLIND)
					if ((float)((int)E(self->current_way)->b_aiflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
					{
						// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_PRECISION;
						Ent (self->current_way).set (&qfields::b_aiflags, (float)((int)E(self->current_way)->b_aiflags | (int)G->FL_MONSTER_));
						// else
						// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_BLIND;
					}
					else
					{
						Ent (self->current_way).set (&qfields::b_aiflags, (float)((int)E(self->current_way)->b_aiflags | (int)G->VR_HANDGUARD_MAIN_));
						// self.dyn_dest = '0 0 0';
					}
				}
			}
		}
		self.set (&qfields::dyn_dest, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.current_way = world;
		self.set (&qfields::current_way, G->world);
		// self.dyn_flags = 0;
		self.set (&qfields::dyn_flags, 0.0f);
		// return;
		return;
	}
	// if(dynpoint)
	if (dynpoint != 0.0f)
	{
		// if(!((self.flags & FL_ONGROUND) || self.waterlevel == 3))
		t0 = (float)((int)self->flags & (int)G->FL_ONGROUND_);
		t1 = t0 != 0.0f;
		if (!QI(t1))
		{
			t1 = self->waterlevel == 3.0f;
		}
		if (!(t0 || t1))
		{
			// if(self.dyn_flags != 2)
			if (self->dyn_flags != 2.0f)
			{
				// self.dyn_flags = 1;
				self.set (&qfields::dyn_flags, 1.0f);
			}
			// return;
			return;
		}
		// if(self.dyn_time > time)
	}
	if (self->dyn_time > G->time)
	{
		// return;
		return;
	}
	// self.dyn_time = time + 0.2;
	self.set (&qfields::dyn_time, G->time + 0.200000003f);
	// if(editor)
	if (editor != 0.0f)
	{
		// if(self.current_way)
		if (self->current_way)
		{
			// if(self.current_way.target1)
			if (E(self->current_way)->target1)
			{
				// DeveloperLightning(self.current_way, self.current_way.target1, self.current_way.b_aiflags & AI_TELELINK_1);
				qc::DeveloperLightning(QI(self->current_way.bits ()), QI(E(self->current_way)->target1.bits ()), (float)((int)E(self->current_way)->b_aiflags & (int)G->TRUE_));
			}
			// if(self.current_way.target2)
			if (E(self->current_way)->target2)
			{
				// DeveloperLightning(self.current_way, self.current_way.target2, self.current_way.b_aiflags & AI_TELELINK_2);
				qc::DeveloperLightning(QI(self->current_way.bits ()), QI(E(self->current_way)->target2.bits ()), (float)((int)E(self->current_way)->b_aiflags & (int)G->VR_ATT_DAGGER_));
			}
			// if(self.current_way.target3)
			if (E(self->current_way)->target3)
			{
				// DeveloperLightning(self.current_way, self.current_way.target3, self.current_way.b_aiflags & AI_TELELINK_3);
				qc::DeveloperLightning(QI(self->current_way.bits ()), QI(E(self->current_way)->target3.bits ()), (float)((int)E(self->current_way)->b_aiflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
			}
			// if(self.current_way.target4)
			if (E(self->current_way)->target4)
			{
				// DeveloperLightning(self.current_way, self.current_way.target4, self.current_way.b_aiflags & AI_TELELINK_4);
				qc::DeveloperLightning(QI(self->current_way.bits ()), QI(E(self->current_way)->target4.bits ()), (float)((int)E(self->current_way)->b_aiflags & (int)G->FL_CLIENT_));
			}
			// if(self.b_aiflags & AI_HOLD_SELECT)
		}
		if ((float)((int)self->b_aiflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// return;
			return;
		}
		// t = FindWayPoint(self.current_way);
	}
	t = qc::FindWayPoint(QI(self->current_way.bits ()));
	// if(t)
	if (t)
	{
		// dist = vlen(self.origin - t.origin);
		dist = qbi::vlen(self->origin - E(t)->origin);
		// if(dist < 192)
		if (dist < 192.0f)
		{
			// if(dist < 64)
			if (dist < 64.0f)
			{
				// if(t != self.current_way)
				if (t != self->current_way.ofs ())
				{
					// if(dynlink)
					if (dynlink != 0.0f)
					{
						// if(!self.dyn_flags)
						if (!QI(self->dyn_flags))
						{
							// if(wisible(t, self.current_way))
							t0 = qc::wisible(t, QI(self->current_way.bits ())) != 0.0f;
							if (QI(t0))
							{
								// LinkWays(t, self.current_way);
								qc::LinkWays(t, QI(self->current_way.bits ()));
							}
							// if(self.dyn_flags == 2)
						}
						if (self->dyn_flags == 2.0f)
						{
							// TeleLinkWays(self.current_way, t);
							qc::TeleLinkWays(QI(self->current_way.bits ()), t);
							// else if(wisible(t, self.current_way))
						}
						else
						{
							t0 = qc::wisible(t, QI(self->current_way.bits ())) != 0.0f;
							if (QI(t0))
							{
								// LinkWays(self.current_way, t);
								qc::LinkWays(QI(self->current_way.bits ()), t);
							}
							// if(editor)
						}
					}
					if (editor != 0.0f)
					{
						// setmodel(t, "progs/s_light.spr");
						QBUILTIN(qb::setmodel, t, QSTR(56718, "progs/s_light.spr"));
						// if(self.current_way)
						if (self->current_way)
						{
							// setmodel(self.current_way, "progs/s_bubble.spr");
							QBUILTIN(qb::setmodel, self->current_way.bits (), QSTR(56742, "progs/s_bubble.spr"));
						}
						// self.current_way = t;
					}
				}
				self.set (&qfields::current_way, Ent (t));
				// self.dyn_flags = 0;
				self.set (&qfields::dyn_flags, 0.0f);
			}
			// self.dyn_dest = self.origin + self.view_ofs;
			self.set (&qfields::dyn_dest, self->origin + self->view_ofs);
			// return;
			return;
		}
		// if(frik_recognize_plat(FALSE))
	}
	t0 = qc::frik_recognize_plat(G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		// if(vlen(trace_ent.velocity) > 0)
		t0 = qbi::vlen(E(G->trace_ent)->velocity) > 0.0f;
		if (QI(t0))
		{
			// if(self.dyn_plat)
			if (self->dyn_plat != 0.0f)
			{
				// return;
				return;
			}
			// self.dyn_plat = TRUE;
			self.set (&qfields::dyn_plat, G->TRUE_);
			// if(!self.dyn_flags)
			if (!QI(self->dyn_flags))
			{
				// self.dyn_flags = 1;
				self.set (&qfields::dyn_flags, 1.0f);
			}
			// else
			// self.dyn_plat = FALSE;
		}
		else
		{
			self.set (&qfields::dyn_plat, 0.0f);
			// else
			// self.dyn_plat = FALSE;
		}
	}
	else
	{
		self.set (&qfields::dyn_plat, 0.0f);
		// if(self.dyn_flags == 2)
	}
	if (self->dyn_flags == 2.0f)
	{
		// self.dyn_dest = self.origin + self.view_ofs;
		self.set (&qfields::dyn_dest, self->origin + self->view_ofs);
		// else if(self.dyn_dest == '0 0 0')
	}
	else if (qveq(self->dyn_dest, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// self.dyn_dest = self.origin + self.view_ofs;
		self.set (&qfields::dyn_dest, self->origin + self->view_ofs);
	}
	// if(!dynpoint)
	if (!QI(dynpoint))
	{
		// return;
		return;
	}
	// t = make_waypoint(self.dyn_dest);
	t = qc::make_waypoint(self->dyn_dest);
	// if(!self.dyn_flags)
	if (!QI(self->dyn_flags))
	{
		// if(wisible(t, self.current_way))
		t0 = qc::wisible(t, QI(self->current_way.bits ())) != 0.0f;
		if (QI(t0))
		{
			// LinkWays(t, self.current_way);
			qc::LinkWays(t, QI(self->current_way.bits ()));
		}
		// if(self.dyn_flags == 2)
	}
	if (self->dyn_flags == 2.0f)
	{
		// TeleLinkWays(self.current_way, t);
		qc::TeleLinkWays(QI(self->current_way.bits ()), t);
		// else if(wisible(t, self.current_way))
	}
	else
	{
		t0 = qc::wisible(t, QI(self->current_way.bits ())) != 0.0f;
		if (QI(t0))
		{
			// LinkWays(self.current_way, t);
			qc::LinkWays(QI(self->current_way.bits ()), t);
		}
		// if(editor)
	}
	if (editor != 0.0f)
	{
		// setmodel(t, "progs/s_light.spr");
		QBUILTIN(qb::setmodel, t, QSTR(56718, "progs/s_light.spr"));
		// if(self.current_way)
		if (self->current_way)
		{
			// setmodel(self.current_way, "progs/s_bubble.spr");
			QBUILTIN(qb::setmodel, self->current_way.bits (), QSTR(56742, "progs/s_bubble.spr"));
		}
		// self.current_way = t;
	}
	self.set (&qfields::current_way, Ent (t));
	// self.dyn_flags = 0;
	self.set (&qfields::dyn_flags, 0.0f);
	// self.dyn_dest = self.origin + self.view_ofs;
	self.set (&qfields::dyn_dest, self->origin + self->view_ofs);
	// if(frik_recognize_plat(FALSE))
	t0 = qc::frik_recognize_plat(G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		// if(trace_ent.classname == "door")
		if (QCPP_SEQ(E(G->trace_ent)->classname, QSTR(55536, "door")))
		{
			// t.b_aiflags = t.b_aiflags | AI_DOORFLAG;
			Ent (t).set (&qfields::b_aiflags, (float)((int)E(t)->b_aiflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
		}
		// };
	}
}

// frikbot/bot_way.qc:509
void ClearAllWays ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ClearAllWays, 1);
	int t, n;
	// t = way_head;
	t = G->way_head.ofs ();
	// while(t)
	for (;;)
	{
		frame.loop (1);
		if (!t) break;
		// n = t._next;
		n = E(t)->_next.ofs ();
		// remove(t);
		QBUILTIN(qb::remove, t);
		// t = n;
		t = n;
	}
	// }
	// way_head = world;
	G->way_head = G->world;
	// way_foot = world;
	G->way_foot = G->world;
	// waypoints = 0;
	G->waypoints = 0.0f;
	// };
}

// frikbot/bot_way.qc:525
int WaypointForNum (float num)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WaypointForNum, 1);
	int t;
	// if(!num)
	if (!QI(num))
	{
		// return world;
		return G->world.ofs ();
	}
	// t = way_head;
	t = G->way_head.ofs ();
	// while (t)
	for (;;)
	{
		frame.loop (1);
		if (!t) break;
		// if(t.count == num)
		if (E(t)->count == num)
		{
			// return t;
			return t;
		}
		// t = t._next;
		t = E(t)->_next.ofs ();
	}
	// }
	// return world;
	return G->world.ofs ();
}

// frikbot/bot_way.qc:541
void FixThisWaypoint ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::FixThisWaypoint, 4);
	const Ent self = game::self ();
	int t0;
	// self.enemy.target1 = WaypointForNum(self.enemy.b_pants);
	t0 = self->enemy.ofs ();
	I(OFS_RETURN) = qc::WaypointForNum(E(self->enemy)->b_pants);
	Ent (t0).set (&qfields::target1, Ent (I(OFS_RETURN)));
	// self.enemy.target2 = WaypointForNum(self.enemy.b_skill);
	t0 = self->enemy.ofs ();
	I(OFS_RETURN) = qc::WaypointForNum(E(self->enemy)->b_skill);
	Ent (t0).set (&qfields::target2, Ent (I(OFS_RETURN)));
	// self.enemy.target3 = WaypointForNum(self.enemy.b_shirt);
	t0 = self->enemy.ofs ();
	I(OFS_RETURN) = qc::WaypointForNum(E(self->enemy)->b_shirt);
	Ent (t0).set (&qfields::target3, Ent (I(OFS_RETURN)));
	// self.enemy.target4 = WaypointForNum(self.enemy.b_frags);
	t0 = self->enemy.ofs ();
	I(OFS_RETURN) = qc::WaypointForNum(E(self->enemy)->b_frags);
	Ent (t0).set (&qfields::target4, Ent (I(OFS_RETURN)));
	// self.enemy = self.enemy._next;
	self.set (&qfields::enemy, E(self->enemy)->_next);
	// self.nextthink = time;
	self.set (&qfields::nextthink, G->time);
	// if(self.enemy == world)
	if (self->enemy == G->world)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// fixer = world;
		G->fixer = G->world;
	}
	// };
}

// frikbot/bot_way.qc:556
void FixWaypoints ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::FixWaypoints, 1);
	// if(!fixer)
	if (!G->fixer)
	{
		// fixer = spawn();
		G->fixer = Ent (QBUILTINI(qb::spawn));
	}
	// fixer.nextthink = time;
	Ent (G->fixer).set (&qfields::nextthink, G->time);
	// fixer.think = FixThisWaypoint;
	Ent (G->fixer).set (&qfields::think, G->FixThisWaypoint);
	// fixer.enemy = way_head;
	Ent (G->fixer).set (&qfields::enemy, G->way_head);
	// };
}

// frikbot/bot_way.qc:567
void delete_waypoint (int what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::delete_waypoint, 2);
	const Ent self = game::self ();
	float t0;
	int t;
	// if(way_head == what)
	if (G->way_head.ofs () == what)
	{
		// way_head = what._next;
		G->way_head = E(what)->_next;
	}
	// if(way_foot == what)
	if (G->way_foot.ofs () == what)
	{
		// way_foot = what._last;
		G->way_foot = E(what)->_last;
	}
	// if(what._last)
	if (E(what)->_last)
	{
		// what._last._next = what._next;
		Ent (E(what)->_last).set (&qfields::_next, E(what)->_next);
	}
	// if(what._next)
	if (E(what)->_next)
	{
		// what._next._last = what._last;
		Ent (E(what)->_next).set (&qfields::_last, E(what)->_last);
	}
	// waypoints = 0;
	G->waypoints = 0.0f;
	// t = way_head;
	t = G->way_head.ofs ();
	// while(t)
	for (;;)
	{
		frame.loop (1);
		if (!t) break;
		// t.count = waypoints = waypoints + 1;
		G->waypoints = G->waypoints + 1.0f;
		Ent (t).set (&qfields::count, G->waypoints);
		// if(CheckLinked(t, what))
		t0 = qc::CheckLinked(t, what) != 0.0f;
		if (QI(t0))
		{
			// UnlinkWays(t, what);
			qc::UnlinkWays(t, what);
		}
		// t = t._next;
		t = E(t)->_next.ofs ();
	}
	// }
	// if(self.current_way == what)
	if (self->current_way.ofs () == what)
	{
		// self.current_way = world;
		self.set (&qfields::current_way, G->world);
	}
	// remove(what);
	QBUILTIN(qb::remove, what);
	// };
}

// frikbot/bot_way.qc:603
int FindThing (int s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::FindThing, 6);
	const Ent self = game::self ();
	float tdst, dst;
	int t, best;
	glm::vec3 v0;
	// dst = 100000;
	dst = 100000.0f;
	// best = world;
	best = G->world.ofs ();
	// t = find (world, classname, s);
	t = QBUILTINI(qb::find, G->world, fld::classname, s);
	// while (t != world)
	for (;;)
	{
		frame.loop (2);
		if (!(t != G->world.ofs ())) break;
		// tdst = vlen(((t.absmin + t.absmax) * 0.5) - self.origin);
		v0 = (E(t)->absmin + E(t)->absmax) * 0.5f;
		tdst = qbi::vlen(v0 - self->origin);
		// if(tdst < dst)
		if (tdst < dst)
		{
			// dst = tdst;
			dst = tdst;
			// best = t;
			best = t;
		}
		// t = find(t, classname, s);
		t = QBUILTINI(qb::find, t, fld::classname, s);
	}
	// }
	// return best;
	return best;
}

// frikbot/bot_way.qc:637
int FindRoute (int lastone)
{
	QCPP_VM ();
	const FnFrame frame (fnum::FindRoute, 2);
	const Ent self = game::self ();
	float t1 = F(86398); // (read before written on a path: the VM's slot)
	float dst, tdst, flag;
	int t, best, t0;
	// flag = ClientBitFlag(self.b_clientno);
	flag = qc::ClientBitFlag(self->b_clientno);
	// if(lastone)
	if (lastone)
	{
		// if(lastone.target1.b_sound & flag)
		if ((float)((int)E(E(lastone)->target1)->b_sound & (int)flag) != 0.0f)
		{
			// return lastone.target1;
			return E(lastone)->target1.ofs ();
		}
		// else if(lastone.target2.b_sound & flag)
		if ((float)((int)E(E(lastone)->target2)->b_sound & (int)flag) != 0.0f)
		{
			// return lastone.target2;
			return E(lastone)->target2.ofs ();
		}
		// else if(lastone.target3.b_sound & flag)
		if ((float)((int)E(E(lastone)->target3)->b_sound & (int)flag) != 0.0f)
		{
			// return lastone.target3;
			return E(lastone)->target3.ofs ();
		}
		// else if(lastone.target4.b_sound & flag)
		if ((float)((int)E(E(lastone)->target4)->b_sound & (int)flag) != 0.0f)
		{
			// return lastone.target4;
			return E(lastone)->target4.ofs ();
		}
		// t = way_head;
	}
	t = G->way_head.ofs ();
	// dst = 100000;
	dst = 100000.0f;
	// best = world;
	best = G->world.ofs ();
	// while(t)
	for (;;)
	{
		frame.loop (1);
		if (!t) break;
		// tdst = vlen(t.origin - self.origin);
		tdst = qbi::vlen(E(t)->origin - self->origin);
		// if((tdst < dst) && (t.b_sound & flag))
		t0 = QI(tdst < dst);
		if (t0)
		{
			t1 = (float)((int)E(t)->b_sound & (int)flag);
		}
		if (QF(t0) && t1)
		{
			// dst = tdst;
			dst = tdst;
			// best = t;
			best = t;
		}
		// t = t._next;
		t = E(t)->_next.ofs ();
	}
	// }
	// return best;
	return best;
}

// frikbot/bot_way.qc:679
void ClearRouteTable ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ClearRouteTable, 1);
	int t;
	// t = way_head;
	t = G->way_head.ofs ();
	// while (t)
	for (;;)
	{
		frame.loop (1);
		if (!t) break;
		// t. keys = FALSE;
		Ent (t).set (&qfields::keys, 0.0f);
		// t.enemy = world;
		Ent (t).set (&qfields::enemy, G->world);
		// t.items = -1; // not in table
		Ent (t).set (&qfields::items, -1.0f);
		// t = t._next;
		t = E(t)->_next.ofs ();
	}
	// }
	// };
}

// frikbot/bot_way.qc:694
void ClearMyRoute ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ClearMyRoute, 2);
	const Ent self = game::self ();
	float flag, t0;
	int t;
	// flag = ClientBitFlag(self.b_clientno);
	flag = qc::ClientBitFlag(self->b_clientno);
	// t = way_head;
	t = G->way_head.ofs ();
	// while (t)
	for (;;)
	{
		frame.loop (1);
		if (!t) break;
		// t.b_sound = t.b_sound - (t.b_sound & flag);
		t0 = E(t)->b_sound - (float)((int)E(t)->b_sound & (int)flag);
		Ent (t).set (&qfields::b_sound, t0);
		// t = t._next;
		t = E(t)->_next.ofs ();
	}
	// }
	// };
}

// frikbot/bot_way.qc:723
void mark_path (int this_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::mark_path, 1);
	float flag;
	int t, oself, t0;
	// ClearMyRoute();
	qc::ClearMyRoute();
	// oself = self;
	oself = G->self.ofs ();
	// self = this;
	G->self = Ent (this_);
	// t = FindWayPoint(this.current_way);
	t = qc::FindWayPoint(QI(E(this_)->current_way.bits ()));
	// self = oself;
	G->self = Ent (oself);
	// if(this.classname != "player")
	if (QI(QCPP_SNE(E(this_)->classname, QSTR(53483, "player"))))
	{
		// this.current_way = t;
		Ent (this_).set (&qfields::current_way, Ent (t));
	}
	// if(t.enemy == world)
	if (E(t)->enemy == G->world)
	{
		// if(BotNav_Take(this, 2, 0)) // QVR: no waypoint route there: the navmesh's (vr_bot_navmesh (b))
		t0 = QI(qc::BotNav_Take(this_, 2.0f, 0.0f) != 0.0f);
		if (t0)
		{
			// return;
			return;
		}
		// bot_lost(this, FALSE);
		qc::bot_lost(this_, G->cVR_OffHand);
		// self.route_failed = TRUE;
		game::self ().set (&qfields::route_failed, G->TRUE_);
		// return;
		return;
	}
	// if(BotNav_Take(this, 3, t.items + vlen(realorigin(this) - t.origin)))
	t0 = QI(E(t)->items);
	QSETV(OFS_RETURN, qc::realorigin(this_));
	t0 = QI(QF(t0) + qbi::vlen(QV(OFS_RETURN) - E(t)->origin));
	t0 = QI(qc::BotNav_Take(this_, 3.0f, QF(t0)) != 0.0f);
	if (t0)
	{
		// return;
		return;
	}
	// flag = ClientBitFlag(self.b_clientno);
	flag = qc::ClientBitFlag(E(G->self)->b_clientno);
	// while(t)
	for (;;)
	{
		frame.loop (1);
		if (!t) break;
		// if(t.b_sound & flag)
		if ((float)((int)E(t)->b_sound & (int)flag) != 0.0f)
		{
			// return;
			return;
		}
		// if(t == self.last_way)
		if (t == E(G->self)->last_way.ofs ())
		{
			// return;
			return;
		}
		// t.b_sound = t.b_sound | flag;
		Ent (t).set (&qfields::b_sound, (float)((int)E(t)->b_sound | (int)flag));
		// t = t.enemy;
		t = E(t)->enemy.ofs ();
	}
	// }
	// };
}

// frikbot/bot_way.qc:776
void FollowLink (int e2, float b_bit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::FollowLink, 4);
	const Ent self = game::self ();
	float dist, t0;
	// if(self.b_aiflags & b_bit)
	if ((float)((int)self->b_aiflags & (int)b_bit) != 0.0f)
	{
		// dist = self.items;
		dist = self->items;
		// else
		// dist = vlen(self.origin - e2.origin) + self.items;
	}
	else
	{
		dist = qbi::vlen(self->origin - E(e2)->origin) + self->items;
		// if(e2.b_aiflags & AI_SUPER_JUMP)
	}
	if ((float)((int)E(e2)->b_aiflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		// if(!bot_can_rj(route_table))
		t0 = qc::bot_can_rj(G->route_table.ofs ());
		if (!QI(t0))
		{
			// return;
			return;
		}
		// if(e2.b_aiflags & AI_DIFFICULT)
	}
	if ((float)((int)E(e2)->b_aiflags & (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_) != 0.0f)
	{
		// dist = dist + 1000;
		dist = dist + 1000.0f;
	}
	// if((dist < e2.items) || (e2.items == -1))
	if (dist < E(e2)->items || E(e2)->items == -1.0f)
	{
		// if(!e2.keys)
		if (!QI(E(e2)->keys))
		{
			// busy_waypoints = busy_waypoints + 1;
			G->busy_waypoints = G->busy_waypoints + 1.0f;
		}
		// e2.keys = TRUE;
		Ent (e2).set (&qfields::keys, G->TRUE_);
		// e2.items = dist;
		Ent (e2).set (&qfields::items, dist);
		// e2.think = WaypointThink;
		Ent (e2).set (&qfields::think, G->WaypointThink);
		// e2.nextthink = time;
		Ent (e2).set (&qfields::nextthink, G->time);
		// e2.enemy = self;
		Ent (e2).set (&qfields::enemy, G->self);
	}
	// };
}

// frikbot/bot_way.qc:806
void WaypointThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::WaypointThink, 3);
	int oself;
	// if(self.items == -1)
	if (E(G->self)->items == -1.0f)
	{
		// return;
		return;
	}
	// if(self.b_aiflags & AI_TRACE_TEST)
	if ((float)((int)E(G->self)->b_aiflags & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f)
	{
		// if(self.target1)
		if (E(G->self)->target1)
		{
			// traceline(self.origin, self.target1.origin, TRUE, self);
			QBUILTIN(qb::traceline, E(G->self)->origin, E(E(G->self)->target1)->origin, G->TRUE_, G->self);
			// if(trace_fraction == 1)
			if (G->trace_fraction == 1.0f)
			{
				// FollowLink(self.target1, AI_TELELINK_1);
				qc::FollowLink(QI(E(G->self)->target1.bits ()), G->TRUE_);
			}
			// if(self.target2)
		}
		if (E(G->self)->target2)
		{
			// traceline(self.origin, self.target2.origin, TRUE, self);
			QBUILTIN(qb::traceline, E(G->self)->origin, E(E(G->self)->target2)->origin, G->TRUE_, G->self);
			// if(trace_fraction == 1)
			if (G->trace_fraction == 1.0f)
			{
				// FollowLink(self.target2, AI_TELELINK_2);
				qc::FollowLink(QI(E(G->self)->target2.bits ()), G->VR_ATT_DAGGER_);
			}
			// if(self.target3)
		}
		if (E(G->self)->target3)
		{
			// traceline(self.origin, self.target3.origin, TRUE, self);
			QBUILTIN(qb::traceline, E(G->self)->origin, E(E(G->self)->target3)->origin, G->TRUE_, G->self);
			// if(trace_fraction == 1)
			if (G->trace_fraction == 1.0f)
			{
				// FollowLink(self.target3, AI_TELELINK_3);
				qc::FollowLink(QI(E(G->self)->target3.bits ()), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			}
			// if(self.target4)
		}
		if (E(G->self)->target4)
		{
			// traceline(self.origin, self.target4.origin, TRUE, self);
			QBUILTIN(qb::traceline, E(G->self)->origin, E(E(G->self)->target4)->origin, G->TRUE_, G->self);
			// if(trace_fraction == 1)
			if (G->trace_fraction == 1.0f)
			{
				// FollowLink(self.target4, AI_TELELINK_4);
				qc::FollowLink(QI(E(G->self)->target4.bits ()), G->FL_CLIENT_);
			}
			// else
			// if(self.target1)
		}
	}
	else
	{
		if (E(G->self)->target1)
		{
			// FollowLink(self.target1, AI_TELELINK_1);
			qc::FollowLink(QI(E(G->self)->target1.bits ()), G->TRUE_);
		}
		// if(self.target2)
		if (E(G->self)->target2)
		{
			// FollowLink(self.target2, AI_TELELINK_2);
			qc::FollowLink(QI(E(G->self)->target2.bits ()), G->VR_ATT_DAGGER_);
		}
		// if(self.target3)
		if (E(G->self)->target3)
		{
			// FollowLink(self.target3, AI_TELELINK_3);
			qc::FollowLink(QI(E(G->self)->target3.bits ()), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		// if(self.target4)
		if (E(G->self)->target4)
		{
			// FollowLink(self.target4, AI_TELELINK_4);
			qc::FollowLink(QI(E(G->self)->target4.bits ()), G->FL_CLIENT_);
		}
		// busy_waypoints = busy_waypoints - 1;
	}
	G->busy_waypoints = G->busy_waypoints - 1.0f;
	// self.keys = FALSE;
	game::self ().set (&qfields::keys, 0.0f);
	// if(busy_waypoints <= 0)
	if (G->busy_waypoints <= 0.0f)
	{
		// if(direct_route)
		if (G->direct_route != 0.0f)
		{
			// oself = self;
			oself = G->self.ofs ();
			// self = route_table;
			G->self = G->route_table;
			// bot_get_path(self.target1, FALSE);
			qc::bot_get_path(QI(E(G->self)->target1.bits ()), G->cVR_OffHand);
			// self = oself;
			G->self = Ent (oself);
			// direct_route = FALSE;
			G->direct_route = G->cVR_OffHand;
		}
		// };
	}
}

// frikbot/bot_way.qc:885
float begin_route ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::begin_route, 2);
	const Ent self = game::self ();
	float t0;
	// if(busy_waypoints > 0)
	if (G->busy_waypoints > 0.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(route_table != world)
	if (G->route_table != G->world)
	{
		// if(!route_table.ishuman)
		if (!QI(E(G->route_table)->ishuman))
		{
			// if(route_table.b_clientno != -1)
			if (E(G->route_table)->b_clientno != -1.0f)
			{
				// return FALSE;
				return 0.0f;
			}
			// route_table = self;
		}
	}
	G->route_table = G->self;
	// ClearRouteTable();
	qc::ClearRouteTable();
	// self.last_way = FindWayPoint(self.current_way);
	I(OFS_RETURN) = qc::FindWayPoint(QI(self->current_way.bits ()));
	self.set (&qfields::last_way, Ent (I(OFS_RETURN)));
	// if(self.last_way != world)
	if (self->last_way != G->world)
	{
		// self.last_way.items = vlen(self.last_way.origin - self.origin);
		t0 = self->last_way.bits ();
		F(OFS_RETURN) = qbi::vlen(E(self->last_way)->origin - self->origin);
		Ent (QI(t0)).set (&qfields::items, F(OFS_RETURN));
		// self.last_way.nextthink = time;
		Ent (self->last_way).set (&qfields::nextthink, G->time);
		// self.last_way.think = WaypointThink;
		Ent (self->last_way).set (&qfields::think, G->WaypointThink);
		// self.last_way.keys = TRUE;
		Ent (self->last_way).set (&qfields::keys, G->TRUE_);
		// busy_waypoints = 1;
		G->busy_waypoints = 1.0f;
		// return TRUE;
		return G->TRUE_;
	}
	// route_table = world;
	G->route_table = G->world;
	// busy_waypoints = 0;
	G->busy_waypoints = 0.0f;
	// return FALSE;
	return 0.0f;
}

// frikbot/bot_way.qc:920
void bot_get_path (int this_, float direct)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_get_path, 2);
	bool t0;
	// if(this == world)
	if (this_ == G->world.ofs ())
	{
		// return;
		return;
	}
	// if(route_table == self)
	if (G->route_table == G->self)
	{
		// if(busy_waypoints <= 0)
		if (G->busy_waypoints <= 0.0f)
		{
			// route_table = world;
			G->route_table = G->world;
			// mark_path(this);
			qc::mark_path(this_);
		}
		// return;
		return;
	}
	// if(direct)
	if (direct != 0.0f)
	{
		// if(begin_route())
		t0 = qc::begin_route() != 0.0f;
		if (t0)
		{
			// direct_route = TRUE;
			G->direct_route = G->TRUE_;
			// return;
			return;
		}
		// bot_lost(this, FALSE);
		qc::bot_lost(this_, G->cVR_OffHand);
		// return;
		return;
	}
	// };
}

// frikbot/bot_way.qc:952
void waypoint ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::waypoint, 7);
	const Ent self = game::self ();
	// self.solid = SOLID_TRIGGER;
	self.set (&qfields::solid, G->TRUE_);
	// self.movetype = MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, self->origin);
	// setsize(self, VEC_HULL_MIN, VEC_HULL_MAX);
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// waypoints = waypoints + 1;
	G->waypoints = G->waypoints + 1.0f;
	// if(!way_head)
	if (!G->way_head)
	{
		// way_head = self;
		G->way_head = G->self;
		// way_foot = self;
		G->way_foot = G->self;
		// else
		// way_foot._next = self;
	}
	else
	{
		Ent (G->way_foot).set (&qfields::_next, G->self);
		// self._last = way_foot;
		self.set (&qfields::_last, G->way_foot);
		// way_foot = self;
		G->way_foot = G->self;
		// self.count = waypoints;
	}
	self.set (&qfields::count, G->waypoints);
	// waypoint_mode = WM_LOADED;
	G->waypoint_mode = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	// if(self.count == 1)
	if (self->count == 1.0f)
	{
		// localcmd("echo BSP waypoints detected\n");
		QBUILTIN(qb::localcmd, QSTR(64007, "echo BSP waypoints detected\n"));
		// self.think = FixWaypoints; // wait until all bsp loaded points are spawned
		self.set (&qfields::think, G->FixWaypoints);
		// self.nextthink = time;
		self.set (&qfields::nextthink, G->time);
	}
	// };
}

// frikbot/bot_way.qc:982
void make_way (glm::vec3 org, glm::vec3 bit1, float bit4, float flargs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::make_way, 3);
	int y;
	// waypoint_mode = WM_LOADED;
	G->waypoint_mode = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	// y = make_waypoint(org);
	y = qc::make_waypoint(org);
	// y.b_aiflags = flargs;
	Ent (y).set (&qfields::b_aiflags, flargs);
	// y.b_pants = bit1_x;
	Ent (y).set (&qfields::b_pants, bit1.x);
	// y.b_skill = bit1_y;
	Ent (y).set (&qfields::b_skill, bit1.y);
	// y.b_shirt = bit1_z;
	Ent (y).set (&qfields::b_shirt, bit1.z);
	// y.b_frags = bit4;
	Ent (y).set (&qfields::b_frags, bit4);
	// if(y.count == 1)
	if (E(y)->count == 1.0f)
	{
		// localcmd("echo QuakeC waypoints detected\n");
		QBUILTIN(qb::localcmd, QSTR(64008, "echo QuakeC waypoints detected\n"));
		// y.think = FixWaypoints; // wait until all qc loaded points are spawned
		Ent (y).set (&qfields::think, G->FixWaypoints);
		// y.nextthink = time;
		Ent (y).set (&qfields::nextthink, G->time);
	}
	// };
}

// frikbot/bot_way.qc:1009
void SpawnTempWaypoint (glm::vec3 org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SpawnTempWaypoint, 2);
	int tep;
	// if(!self.temp_way)
	if (!QCPP_LOAD(G->self, I(23527)))
	{
		// self.temp_way = tep = spawn();
		QBUILTIN(qb::spawn);
		tep = I(OFS_RETURN);
		QSETI(G->self, I(23527), 430327, I(OFS_RETURN));
		// else
		// tep = self.temp_way;
	}
	else
	{
		tep = QCPP_LOAD(G->self, I(23527));
		// tep.classname = "temp_waypoint";
	}
	Ent (tep).set (&qfields::classname, game::Str (QSTR(64009, "temp_waypoint")));
	// tep.solid = SOLID_TRIGGER;
	Ent (tep).set (&qfields::solid, G->TRUE_);
	// tep.movetype = MOVETYPE_NOCLIP;
	Ent (tep).set (&qfields::movetype, G->FL_CLIENT_);
	// setorigin(tep, org);
	QBUILTIN(qb::setorigin, tep, org);
	// target_add(tep);
	qc::target_add(tep);
	// setsize(tep, VEC_HULL_MIN, VEC_HULL_MAX); // FIXME: convert these to numerical
	QBUILTIN(qb::setsize, tep, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void CheckLinked ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::CheckLinked (I(OFS_PARM0), I(OFS_PARM1));
}
void LinkWays ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::LinkWays (I(OFS_PARM0), I(OFS_PARM1));
}
void TeleLinkWays ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::TeleLinkWays (I(OFS_PARM0), I(OFS_PARM1));
}
void UnlinkWays ()
{
	float *const qg = qcvm->globals;
	qc::UnlinkWays (I(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
void FindWayPoint ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::FindWayPoint (I(OFS_PARM0));
}
void make_waypoint ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::make_waypoint (QV(OFS_PARM0));
}
void DynamicWaypoint ()
{
	float *const qg = qcvm->globals;
	qc::DynamicWaypoint ();
	QCPP_DONEG();
}
void ClearAllWays ()
{
	float *const qg = qcvm->globals;
	qc::ClearAllWays ();
	QCPP_DONEG();
}
void WaypointForNum ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::WaypointForNum (F(OFS_PARM0));
}
void FixThisWaypoint ()
{
	float *const qg = qcvm->globals;
	qc::FixThisWaypoint ();
	QCPP_DONEG();
}
void FixWaypoints ()
{
	float *const qg = qcvm->globals;
	qc::FixWaypoints ();
	QCPP_DONEG();
}
void delete_waypoint ()
{
	float *const qg = qcvm->globals;
	qc::delete_waypoint (I(OFS_PARM0));
	QCPP_DONEG();
}
void FindThing ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::FindThing (I(OFS_PARM0));
}
void FindRoute ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::FindRoute (I(OFS_PARM0));
}
void ClearRouteTable ()
{
	float *const qg = qcvm->globals;
	qc::ClearRouteTable ();
	QCPP_DONEG();
}
void ClearMyRoute ()
{
	float *const qg = qcvm->globals;
	qc::ClearMyRoute ();
	QCPP_DONEG();
}
void mark_path ()
{
	float *const qg = qcvm->globals;
	qc::mark_path (I(OFS_PARM0));
	QCPP_DONEG();
}
void FollowLink ()
{
	float *const qg = qcvm->globals;
	qc::FollowLink (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void WaypointThink ()
{
	float *const qg = qcvm->globals;
	qc::WaypointThink ();
	QCPP_DONEG();
}
void begin_route ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::begin_route ();
}
void bot_get_path ()
{
	float *const qg = qcvm->globals;
	qc::bot_get_path (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void waypoint ()
{
	float *const qg = qcvm->globals;
	qc::waypoint ();
	QCPP_DONEG();
}
void make_way ()
{
	float *const qg = qcvm->globals;
	qc::make_way (QV(OFS_PARM0), QV(OFS_PARM1), F(OFS_PARM2), F(OFS_PARM3));
	QCPP_DONEG();
}
void SpawnTempWaypoint ()
{
	float *const qg = qcvm->globals;
	qc::SpawnTempWaypoint (QV(OFS_PARM0));
	QCPP_DONEG();
}
} // namespace qct
