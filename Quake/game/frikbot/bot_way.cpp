// bot_way.cpp -- the game code of QuakeC's frikbot/bot_way.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/frikbot.h"
#include "game_globals.h"
#include "game_fields.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int target1 = 2989;
constexpr int target2 = 2990;
constexpr int target3 = 2991;
constexpr int target4 = 2992;
constexpr int b_aiflags = 2976;
constexpr int classname = 28;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int items = 58;
constexpr int _next = 2993;
constexpr int _last = 2994;
constexpr int count = 527;
constexpr int dyn_flags = 2983;
constexpr int enemy = 75;
constexpr int portal_time = 2973;
constexpr int dyn_dest = 3014;
constexpr int current_way = 2995;
constexpr int dyn_time = 2984;
constexpr int dyn_plat = 2985;
constexpr int nextthink = 46;
constexpr int think = 44;
constexpr int keys = 2963;
constexpr int b_sound = 2971;
constexpr int route_failed = 2982;
constexpr int last_way = 2987;
constexpr int b_pants = 2968;
constexpr int b_skill = 2974;
constexpr int b_shirt = 2967;
constexpr int b_frags = 2965;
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
} // namespace

namespace qc
{

// frikbot/bot_way.qc:57
float CheckLinked (int e1, int e2)
{
	QCPP_ENTERF(9494, 6);
	float t0;
	// if((e1 == e2) || (e2 == world) || (e1 == world))
	t0 = (e1 == e2) || (e2 == G->world);
	if (t0 || (e1 == G->world))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// else if(e1.target1 == e2)
	if (E(e1)->target1 == e2)
	{
		// if(e1.b_aiflags & AI_TELELINK_1)
		if ((float)((int)E(e1)->b_aiflags & (int)G->TRUE_) != 0.0f)
		{
			// return 2;
			return QRET(2.0f);
		}
		// else return TRUE;
		return QRET(G->TRUE_);
	}
	// else if(e1.target2 == e2)
	if (E(e1)->target2 == e2)
	{
		// if(e1.b_aiflags & AI_TELELINK_2)
		if ((float)((int)E(e1)->b_aiflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// return 2;
			return QRET(2.0f);
		}
		// else return TRUE;
		return QRET(G->TRUE_);
	}
	// else if(e1.target3 == e2)
	if (E(e1)->target3 == e2)
	{
		// if(e1.b_aiflags & AI_TELELINK_3)
		if ((float)((int)E(e1)->b_aiflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			// return 2;
			return QRET(2.0f);
		}
		// else return TRUE;
		return QRET(G->TRUE_);
	}
	// else if(e1.target4 == e2)
	if (E(e1)->target4 == e2)
	{
		// if(e1.b_aiflags & AI_TELELINK_4)
		if ((float)((int)E(e1)->b_aiflags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// return 2;
			return QRET(2.0f);
		}
		// else return TRUE;
		return QRET(G->TRUE_);
	}
	// else return FALSE;
	return QRET(0.0f);
}

// frikbot/bot_way.qc:90
float LinkWays (int e1, int e2)
{
	QCPP_ENTERF(9495, 6);
	float t0;
	// if((e1 == e2) || (e2 == world) || (e1 == world))
	t0 = (e1 == e2) || (e2 == G->world);
	if (t0 || (e1 == G->world))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// else if(CheckLinked(e1, e2))
	t0 = qc::CheckLinked(e1, e2) != 0.0f;
	if (QI(t0))
	{
		// return FALSE; // already linked!!!
		return QRET(0.0f);
	}
	// if(e1.target1 == world)
	if (E(e1)->target1 == G->world)
	{
		// e1.target1 = e2;
		QSETI(e1, fld::target1, 429240, e2);
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// else if(e1.target2 == world)
	if (E(e1)->target2 == G->world)
	{
		// e1.target2 = e2;
		QSETI(e1, fld::target2, 429246, e2);
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// else if(e1.target3 == world)
	if (E(e1)->target3 == G->world)
	{
		// e1.target3 = e2;
		QSETI(e1, fld::target3, 429252, e2);
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// else if(e1.target4 == world)
	if (E(e1)->target4 == G->world)
	{
		// e1.target4 = e2;
		QSETI(e1, fld::target4, 429258, e2);
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// return FALSE;
	return QRET(0.0f);
}

// frikbot/bot_way.qc:129
float TeleLinkWays (int e1, int e2)
{
	QCPP_ENTERF(9496, 6);
	float t0;
	// if((e1 == e2) || (e2 == world) || (e1 == world))
	t0 = (e1 == e2) || (e2 == G->world);
	if (t0 || (e1 == G->world))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// else if(CheckLinked(e1, e2))
	t0 = qc::CheckLinked(e1, e2) != 0.0f;
	if (QI(t0))
	{
		// return FALSE; // already linked!!!
		return QRET(0.0f);
	}
	// if(e1.target1 == world)
	if (E(e1)->target1 == G->world)
	{
		// e1.target1 = e2;
		QSETI(e1, fld::target1, 429278, e2);
		// e1.b_aiflags = e1.b_aiflags | AI_TELELINK_1;
		QSETF(e1, fld::b_aiflags, 429282, (float)((int)E(e1)->b_aiflags | (int)G->TRUE_));
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// else if(e1.target2 == world)
	if (E(e1)->target2 == G->world)
	{
		// e1.target2 = e2;
		QSETI(e1, fld::target2, 429288, e2);
		// e1.b_aiflags = e1.b_aiflags | AI_TELELINK_2;
		QSETF(e1, fld::b_aiflags, 429292, (float)((int)E(e1)->b_aiflags | (int)G->VR_ATT_DAGGER_));
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// else if(e1.target3 == world)
	if (E(e1)->target3 == G->world)
	{
		// e1.target3 = e2;
		QSETI(e1, fld::target3, 429298, e2);
		// e1.b_aiflags = e1.b_aiflags | AI_TELELINK_3;
		QSETF(e1, fld::b_aiflags, 429302, (float)((int)E(e1)->b_aiflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// else if(e1.target4 == world)
	if (E(e1)->target4 == G->world)
	{
		// e1.target4 = e2;
		QSETI(e1, fld::target4, 429308, e2);
		// e1.b_aiflags = e1.b_aiflags | AI_TELELINK_4;
		QSETF(e1, fld::b_aiflags, 429312, (float)((int)E(e1)->b_aiflags | (int)G->FL_CLIENT_));
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// return FALSE;
	return QRET(0.0f);
}

// frikbot/bot_way.qc:165
void UnlinkWays (int e1, int e2)
{
	QCPP_ENTERF(9497, 6);
	float t0;
	// if((e1 == e2) || (e2 == world) || (e1 == world))
	t0 = (e1 == e2) || (e2 == G->world);
	if (t0 || (e1 == G->world))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(!CheckLinked(e1, e2))
	t0 = qc::CheckLinked(e1, e2);
	if (!QI(t0))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// if(e1.target1 == e2)
	if (E(e1)->target1 == e2)
	{
		// e1.b_aiflags = e1.b_aiflags - (e1.b_aiflags & AI_TELELINK_1);
		t0 = E(e1)->b_aiflags - (float)((int)E(e1)->b_aiflags & (int)G->TRUE_);
		QSETF(e1, fld::b_aiflags, 429336, t0);
		// e1.target1 = world;
		QSETI(e1, fld::target1, 429338, G->world);
	}
	// if(e1.target2 == e2)
	if (E(e1)->target2 == e2)
	{
		// e1.b_aiflags = e1.b_aiflags - (e1.b_aiflags & AI_TELELINK_2);
		t0 = E(e1)->b_aiflags - (float)((int)E(e1)->b_aiflags & (int)G->VR_ATT_DAGGER_);
		QSETF(e1, fld::b_aiflags, 429347, t0);
		// e1.target2 = world;
		QSETI(e1, fld::target2, 429349, G->world);
	}
	// if(e1.target3 == e2)
	if (E(e1)->target3 == e2)
	{
		// e1.b_aiflags = e1.b_aiflags - (e1.b_aiflags & AI_TELELINK_3);
		t0 = E(e1)->b_aiflags - (float)((int)E(e1)->b_aiflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		QSETF(e1, fld::b_aiflags, 429358, t0);
		// e1.target3 = world;
		QSETI(e1, fld::target3, 429360, G->world);
	}
	// if(e1.target4 == e2)
	if (E(e1)->target4 == e2)
	{
		// e1.b_aiflags = e1.b_aiflags - (e1.b_aiflags & AI_TELELINK_4);
		t0 = E(e1)->b_aiflags - (float)((int)E(e1)->b_aiflags & (int)G->FL_CLIENT_);
		QSETF(e1, fld::b_aiflags, 429369, t0);
		// e1.target4 = world;
		QSETI(e1, fld::target4, 429371, G->world);
	}
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_way.qc:209
int FindWayPoint (int start)
{
	QCPP_ENTERF(9498, 2);
	[[maybe_unused]] float iterations;
	float dst, tdst, t0;
	int best, t;
	glm::vec3 org;
	// vector org = realorigin(self);
	org = qc::realorigin(G->self);
	// if(start != world)
	if (start != G->world)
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
		best = G->world;
		// float iterations = 0;
	}
	iterations = 0.0f;
	// for(entity t = way_head; t; t = t._next)
	t = G->way_head;
	for (;;)
	{
		QCPP_LOOP(1);
		if (!t) break;
		// if(dst < 20)
		if (dst < 20.0f)
		{
			// return best;
			return QRET(best);
		}
		// if(!(t.b_aiflags & AI_IGNORE_TYPES) || self.ishuman)
		if ((!(float)((int)E(t)->b_aiflags & (int)G->AI_IGNORE_TYPES_)) || E(G->self)->ishuman)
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
		t = E(t)->_next;
	}
	// return best;
	return QRET(best);
}

// frikbot/bot_way.qc:263
int make_waypoint (glm::vec3 org)
{
	QCPP_ENTERF(9499, 1);
	int point;
	// point = spawn();
	point = QBUILTINI(qb::spawn);
	// point.classname = "waypoint";
	QSETI(point, fld::classname, 429416, QSTR(64006, "waypoint"));
	// point.solid = SOLID_TRIGGER;
	QSETF(point, fld::solid, 429418, G->TRUE_);
	// point.movetype = MOVETYPE_NONE;
	QSETF(point, fld::movetype, 429420, 0.0f);
	// point.items = -1;
	QSETF(point, fld::items, 429422, -1.0f);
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
		G->way_head = point;
		// way_foot = point;
		G->way_foot = point;
		// else
		// way_foot._next = point;
	}
	else
	{
		QSETI(G->way_foot, fld::_next, 429436, point);
		// point._last = way_foot;
		QSETI(point, fld::_last, 429438, G->way_foot);
		// way_foot = point;
		G->way_foot = point;
		// point.count = waypoints;
	}
	QSETF(point, fld::count, 429441, G->waypoints);
	// if(waypoint_mode > WM_LOADED) // editor modes
	if (G->waypoint_mode > G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// setmodel(point, "progs/s_bubble.spr");
		QBUILTIN(qb::setmodel, point, QSTR(56742, "progs/s_bubble.spr"));
	}
	// return point;
	return QRET(point);
}

// frikbot/bot_way.qc:302
void DynamicWaypoint ()
{
	QCPP_ENTERF(9500, 8);
	float dist, dynlink, dynpoint, editor, t0, t1;
	int t;
	// float dist = 0, dynlink = 0, dynpoint = 0, editor = 0;
	dist = 0.0f;
	dynlink = 0.0f;
	dynpoint = 0.0f;
	editor = 0.0f;
	// if(self.teleport_time > self.portal_time)
	if (E(G->self)->teleport_time > E(G->self)->portal_time)
	{
		// if(!(self.flags & FL_WATERJUMP))
		if (!QI((float)((int)E(G->self)->flags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_)))
		{
			// self.dyn_flags = 2;
			QSETF(G->self, fld::dyn_flags, 429460, 2.0f);
			// if(!self.ishuman)
			if (!QI(E(G->self)->ishuman))
			{
				// bot_lost(self.target1, TRUE);
				qc::bot_lost(QI(QF(E(G->self)->target1)), G->TRUE_);
				// self.enemy = world;
				QSETI(G->self, fld::enemy, 429467, G->world);
			}
			// self.portal_time = self.teleport_time;
		}
		QSETF(G->self, fld::portal_time, 429470, E(G->self)->teleport_time);
	}
	// if(waypoint_mode > WM_LOADED)
	if (G->waypoint_mode > G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		// if(self.ishuman)
		if (E(G->self)->ishuman != 0.0f)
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
			QCPP_LEAVE(); return;
		}
		// if(!self.ishuman)
	}
	if (!QI(E(G->self)->ishuman))
	{
		// if(coop)
		if (G->coop != 0.0f)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// if(max_clients < 2)
	}
	if (G->max_clients < 2.0f)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// else if(self.health <= 0)
	if (E(G->self)->health <= 0.0f)
	{
		// if(dynpoint)
		if (dynpoint != 0.0f)
		{
			// if(self.current_way)
			if (E(G->self)->current_way)
			{
				// if(pointcontents(self.origin) < -4)
				t0 = QBUILTINF(qb::pointcontents, E(G->self)->origin) < -4.0f;
				if (QI(t0))
				{
					// if(self.current_way.b_aiflags & AI_BLIND)
					if ((float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
					{
						// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_PRECISION;
						QSETF(E(G->self)->current_way, fld::b_aiflags, 429522, (float)((int)E(E(G->self)->current_way)->b_aiflags | (int)G->FL_MONSTER_));
						// else
						// self.current_way.b_aiflags = self.current_way.b_aiflags | AI_BLIND;
					}
					else
					{
						QSETF(E(G->self)->current_way, fld::b_aiflags, 429529, (float)((int)E(E(G->self)->current_way)->b_aiflags | (int)G->VR_HANDGUARD_MAIN_));
						// self.dyn_dest = '0 0 0';
					}
				}
			}
		}
		QSETV3(G->self, fld::dyn_dest, 429531, glm::vec3(0.0f, 0.0f, 0.0f));
		// self.current_way = world;
		QSETI(G->self, fld::current_way, 429533, G->world);
		// self.dyn_flags = 0;
		QSETF(G->self, fld::dyn_flags, 429535, 0.0f);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(dynpoint)
	if (dynpoint != 0.0f)
	{
		// if(!((self.flags & FL_ONGROUND) || self.waterlevel == 3))
		t0 = (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
		t1 = t0 != 0.0f;
		if (!QI(t1))
		{
			t1 = E(G->self)->waterlevel == 3.0f;
		}
		if (!(t0 || t1))
		{
			// if(self.dyn_flags != 2)
			if (E(G->self)->dyn_flags != 2.0f)
			{
				// self.dyn_flags = 1;
				QSETF(G->self, fld::dyn_flags, 429551, 1.0f);
			}
			// return;
			QCPP_LEAVE(); return;
		}
		// if(self.dyn_time > time)
	}
	if (E(G->self)->dyn_time > G->time)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// self.dyn_time = time + 0.2;
	QSETF(G->self, fld::dyn_time, 429559, G->time + 0.200000003f);
	// if(editor)
	if (editor != 0.0f)
	{
		// if(self.current_way)
		if (E(G->self)->current_way)
		{
			// if(self.current_way.target1)
			if (E(E(G->self)->current_way)->target1)
			{
				// DeveloperLightning(self.current_way, self.current_way.target1, self.current_way.b_aiflags & AI_TELELINK_1);
				qc::DeveloperLightning(QI(QF(E(G->self)->current_way)), QI(QF(E(E(G->self)->current_way)->target1)), (float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->TRUE_));
			}
			// if(self.current_way.target2)
			if (E(E(G->self)->current_way)->target2)
			{
				// DeveloperLightning(self.current_way, self.current_way.target2, self.current_way.b_aiflags & AI_TELELINK_2);
				qc::DeveloperLightning(QI(QF(E(G->self)->current_way)), QI(QF(E(E(G->self)->current_way)->target2)), (float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->VR_ATT_DAGGER_));
			}
			// if(self.current_way.target3)
			if (E(E(G->self)->current_way)->target3)
			{
				// DeveloperLightning(self.current_way, self.current_way.target3, self.current_way.b_aiflags & AI_TELELINK_3);
				qc::DeveloperLightning(QI(QF(E(G->self)->current_way)), QI(QF(E(E(G->self)->current_way)->target3)), (float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
			}
			// if(self.current_way.target4)
			if (E(E(G->self)->current_way)->target4)
			{
				// DeveloperLightning(self.current_way, self.current_way.target4, self.current_way.b_aiflags & AI_TELELINK_4);
				qc::DeveloperLightning(QI(QF(E(G->self)->current_way)), QI(QF(E(E(G->self)->current_way)->target4)), (float)((int)E(E(G->self)->current_way)->b_aiflags & (int)G->FL_CLIENT_));
			}
			// if(self.b_aiflags & AI_HOLD_SELECT)
		}
		if ((float)((int)E(G->self)->b_aiflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// t = FindWayPoint(self.current_way);
	}
	t = qc::FindWayPoint(QI(QF(E(G->self)->current_way)));
	// if(t)
	if (t)
	{
		// dist = vlen(self.origin - t.origin);
		dist = qbi::vlen(E(G->self)->origin - E(t)->origin);
		// if(dist < 192)
		if (dist < 192.0f)
		{
			// if(dist < 64)
			if (dist < 64.0f)
			{
				// if(t != self.current_way)
				if (t != E(G->self)->current_way)
				{
					// if(dynlink)
					if (dynlink != 0.0f)
					{
						// if(!self.dyn_flags)
						if (!QI(E(G->self)->dyn_flags))
						{
							// if(wisible(t, self.current_way))
							t0 = qc::wisible(t, QI(QF(E(G->self)->current_way))) != 0.0f;
							if (QI(t0))
							{
								// LinkWays(t, self.current_way);
								qc::LinkWays(t, QI(QF(E(G->self)->current_way)));
							}
							// if(self.dyn_flags == 2)
						}
						if (E(G->self)->dyn_flags == 2.0f)
						{
							// TeleLinkWays(self.current_way, t);
							qc::TeleLinkWays(QI(QF(E(G->self)->current_way)), t);
							// else if(wisible(t, self.current_way))
						}
						else
						{
							t0 = qc::wisible(t, QI(QF(E(G->self)->current_way))) != 0.0f;
							if (QI(t0))
							{
								// LinkWays(self.current_way, t);
								qc::LinkWays(QI(QF(E(G->self)->current_way)), t);
							}
							// if(editor)
						}
					}
					if (editor != 0.0f)
					{
						// setmodel(t, "progs/s_light.spr");
						QBUILTIN(qb::setmodel, t, QSTR(56718, "progs/s_light.spr"));
						// if(self.current_way)
						if (E(G->self)->current_way)
						{
							// setmodel(self.current_way, "progs/s_bubble.spr");
							QBUILTIN(qb::setmodel, QF(E(G->self)->current_way), QSTR(56742, "progs/s_bubble.spr"));
						}
						// self.current_way = t;
					}
				}
				QSETI(G->self, fld::current_way, 429667, t);
				// self.dyn_flags = 0;
				QSETF(G->self, fld::dyn_flags, 429669, 0.0f);
			}
			// self.dyn_dest = self.origin + self.view_ofs;
			QSETV3(G->self, fld::dyn_dest, 429674, E(G->self)->origin + E(G->self)->view_ofs);
			// return;
			QCPP_LEAVE(); return;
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
			if (E(G->self)->dyn_plat != 0.0f)
			{
				// return;
				QCPP_LEAVE(); return;
			}
			// self.dyn_plat = TRUE;
			QSETF(G->self, fld::dyn_plat, 429689, G->TRUE_);
			// if(!self.dyn_flags)
			if (!QI(E(G->self)->dyn_flags))
			{
				// self.dyn_flags = 1;
				QSETF(G->self, fld::dyn_flags, 429693, 1.0f);
			}
			// else
			// self.dyn_plat = FALSE;
		}
		else
		{
			QSETF(G->self, fld::dyn_plat, 429696, 0.0f);
			// else
			// self.dyn_plat = FALSE;
		}
	}
	else
	{
		QSETF(G->self, fld::dyn_plat, 429699, 0.0f);
		// if(self.dyn_flags == 2)
	}
	if (E(G->self)->dyn_flags == 2.0f)
	{
		// self.dyn_dest = self.origin + self.view_ofs;
		QSETV3(G->self, fld::dyn_dest, 429707, E(G->self)->origin + E(G->self)->view_ofs);
		// else if(self.dyn_dest == '0 0 0')
	}
	else if (qveq(E(G->self)->dyn_dest, glm::vec3(0.0f, 0.0f, 0.0f)))
	{
		// self.dyn_dest = self.origin + self.view_ofs;
		QSETV3(G->self, fld::dyn_dest, 429716, E(G->self)->origin + E(G->self)->view_ofs);
	}
	// if(!dynpoint)
	if (!QI(dynpoint))
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// t = make_waypoint(self.dyn_dest);
	t = qc::make_waypoint(E(G->self)->dyn_dest);
	// if(!self.dyn_flags)
	if (!QI(E(G->self)->dyn_flags))
	{
		// if(wisible(t, self.current_way))
		t0 = qc::wisible(t, QI(QF(E(G->self)->current_way))) != 0.0f;
		if (QI(t0))
		{
			// LinkWays(t, self.current_way);
			qc::LinkWays(t, QI(QF(E(G->self)->current_way)));
		}
		// if(self.dyn_flags == 2)
	}
	if (E(G->self)->dyn_flags == 2.0f)
	{
		// TeleLinkWays(self.current_way, t);
		qc::TeleLinkWays(QI(QF(E(G->self)->current_way)), t);
		// else if(wisible(t, self.current_way))
	}
	else
	{
		t0 = qc::wisible(t, QI(QF(E(G->self)->current_way))) != 0.0f;
		if (QI(t0))
		{
			// LinkWays(self.current_way, t);
			qc::LinkWays(QI(QF(E(G->self)->current_way)), t);
		}
		// if(editor)
	}
	if (editor != 0.0f)
	{
		// setmodel(t, "progs/s_light.spr");
		QBUILTIN(qb::setmodel, t, QSTR(56718, "progs/s_light.spr"));
		// if(self.current_way)
		if (E(G->self)->current_way)
		{
			// setmodel(self.current_way, "progs/s_bubble.spr");
			QBUILTIN(qb::setmodel, QF(E(G->self)->current_way), QSTR(56742, "progs/s_bubble.spr"));
		}
		// self.current_way = t;
	}
	QSETI(G->self, fld::current_way, 429758, t);
	// self.dyn_flags = 0;
	QSETF(G->self, fld::dyn_flags, 429760, 0.0f);
	// self.dyn_dest = self.origin + self.view_ofs;
	QSETV3(G->self, fld::dyn_dest, 429765, E(G->self)->origin + E(G->self)->view_ofs);
	// if(frik_recognize_plat(FALSE))
	t0 = qc::frik_recognize_plat(G->cVR_OffHand) != 0.0f;
	if (QI(t0))
	{
		// if(trace_ent.classname == "door")
		if (QCPP_SEQ(E(G->trace_ent)->classname, QSTR(55536, "door")))
		{
			// t.b_aiflags = t.b_aiflags | AI_DOORFLAG;
			QSETF(t, fld::b_aiflags, 429776, (float)((int)E(t)->b_aiflags | (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_));
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// frikbot/bot_way.qc:509
void ClearAllWays ()
{
	QCPP_ENTERF(9501, 1);
	int t, n;
	// t = way_head;
	t = G->way_head;
	// while(t)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!t) break;
		// n = t._next;
		n = E(t)->_next;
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
	QCPP_LEAVE(); return;
}

// frikbot/bot_way.qc:525
int WaypointForNum (float num)
{
	QCPP_ENTERF(9502, 1);
	int t;
	// if(!num)
	if (!QI(num))
	{
		// return world;
		return QRET(G->world);
	}
	// t = way_head;
	t = G->way_head;
	// while (t)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!t) break;
		// if(t.count == num)
		if (E(t)->count == num)
		{
			// return t;
			return QRET(t);
		}
		// t = t._next;
		t = E(t)->_next;
	}
	// }
	// return world;
	return QRET(G->world);
}

// frikbot/bot_way.qc:541
void FixThisWaypoint ()
{
	QCPP_ENTERF(9503, 4);
	int t0;
	// self.enemy.target1 = WaypointForNum(self.enemy.b_pants);
	t0 = E(G->self)->enemy;
	I(OFS_RETURN) = qc::WaypointForNum(E(E(G->self)->enemy)->b_pants);
	QSETI(t0, fld::target1, 429805, I(OFS_RETURN));
	// self.enemy.target2 = WaypointForNum(self.enemy.b_skill);
	t0 = E(G->self)->enemy;
	I(OFS_RETURN) = qc::WaypointForNum(E(E(G->self)->enemy)->b_skill);
	QSETI(t0, fld::target2, 429811, I(OFS_RETURN));
	// self.enemy.target3 = WaypointForNum(self.enemy.b_shirt);
	t0 = E(G->self)->enemy;
	I(OFS_RETURN) = qc::WaypointForNum(E(E(G->self)->enemy)->b_shirt);
	QSETI(t0, fld::target3, 429817, I(OFS_RETURN));
	// self.enemy.target4 = WaypointForNum(self.enemy.b_frags);
	t0 = E(G->self)->enemy;
	I(OFS_RETURN) = qc::WaypointForNum(E(E(G->self)->enemy)->b_frags);
	QSETI(t0, fld::target4, 429823, I(OFS_RETURN));
	// self.enemy = self.enemy._next;
	QSETI(G->self, fld::enemy, 429827, E(E(G->self)->enemy)->_next);
	// self.nextthink = time;
	QSETF(G->self, fld::nextthink, 429829, G->time);
	// if(self.enemy == world)
	if (E(G->self)->enemy == G->world)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// fixer = world;
		G->fixer = G->world;
	}
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_way.qc:556
void FixWaypoints ()
{
	QCPP_ENTERF(9504, 1);
	// if(!fixer)
	if (!G->fixer)
	{
		// fixer = spawn();
		G->fixer = QBUILTINI(qb::spawn);
	}
	// fixer.nextthink = time;
	QSETF(G->fixer, fld::nextthink, 429841, G->time);
	// fixer.think = FixThisWaypoint;
	QSETI(G->fixer, fld::think, 429843, G->FixThisWaypoint);
	// fixer.enemy = way_head;
	QSETI(G->fixer, fld::enemy, 429845, G->way_head);
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_way.qc:567
void delete_waypoint (int what)
{
	QCPP_ENTERF(9505, 2);
	float t0;
	int t;
	// if(way_head == what)
	if (G->way_head == what)
	{
		// way_head = what._next;
		G->way_head = E(what)->_next;
	}
	// if(way_foot == what)
	if (G->way_foot == what)
	{
		// way_foot = what._last;
		G->way_foot = E(what)->_last;
	}
	// if(what._last)
	if (E(what)->_last)
	{
		// what._last._next = what._next;
		QSETI(E(what)->_last, fld::_next, 429858, E(what)->_next);
	}
	// if(what._next)
	if (E(what)->_next)
	{
		// what._next._last = what._last;
		QSETI(E(what)->_next, fld::_last, 429864, E(what)->_last);
	}
	// waypoints = 0;
	G->waypoints = 0.0f;
	// t = way_head;
	t = G->way_head;
	// while(t)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!t) break;
		// t.count = waypoints = waypoints + 1;
		G->waypoints = G->waypoints + 1.0f;
		QSETF(t, fld::count, 429870, G->waypoints);
		// if(CheckLinked(t, what))
		t0 = qc::CheckLinked(t, what) != 0.0f;
		if (QI(t0))
		{
			// UnlinkWays(t, what);
			qc::UnlinkWays(t, what);
		}
		// t = t._next;
		t = E(t)->_next;
	}
	// }
	// if(self.current_way == what)
	if (E(G->self)->current_way == what)
	{
		// self.current_way = world;
		QSETI(G->self, fld::current_way, 429885, G->world);
	}
	// remove(what);
	QBUILTIN(qb::remove, what);
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_way.qc:603
int FindThing (int s)
{
	QCPP_ENTERF(9506, 6);
	float tdst, dst;
	int t, best;
	glm::vec3 v0;
	// dst = 100000;
	dst = 100000.0f;
	// best = world;
	best = G->world;
	// t = find (world, classname, s);
	t = QBUILTINI(qb::find, G->world, fld::classname, s);
	// while (t != world)
	for (;;)
	{
		QCPP_LOOP(2);
		if (!(t != G->world)) break;
		// tdst = vlen(((t.absmin + t.absmax) * 0.5) - self.origin);
		v0 = (E(t)->absmin + E(t)->absmax) * 0.5f;
		tdst = qbi::vlen(v0 - E(G->self)->origin);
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
	return QRET(best);
}

// frikbot/bot_way.qc:637
int FindRoute (int lastone)
{
	QCPP_ENTERF(9507, 2);
	float t1 = F(86398); // (read before written on a path: the VM's slot)
	float dst, tdst, flag;
	int t, best, t0;
	// flag = ClientBitFlag(self.b_clientno);
	flag = qc::ClientBitFlag(E(G->self)->b_clientno);
	// if(lastone)
	if (lastone)
	{
		// if(lastone.target1.b_sound & flag)
		if ((float)((int)E(E(lastone)->target1)->b_sound & (int)flag) != 0.0f)
		{
			// return lastone.target1;
			return QRET(E(lastone)->target1);
		}
		// else if(lastone.target2.b_sound & flag)
		if ((float)((int)E(E(lastone)->target2)->b_sound & (int)flag) != 0.0f)
		{
			// return lastone.target2;
			return QRET(E(lastone)->target2);
		}
		// else if(lastone.target3.b_sound & flag)
		if ((float)((int)E(E(lastone)->target3)->b_sound & (int)flag) != 0.0f)
		{
			// return lastone.target3;
			return QRET(E(lastone)->target3);
		}
		// else if(lastone.target4.b_sound & flag)
		if ((float)((int)E(E(lastone)->target4)->b_sound & (int)flag) != 0.0f)
		{
			// return lastone.target4;
			return QRET(E(lastone)->target4);
		}
		// t = way_head;
	}
	t = G->way_head;
	// dst = 100000;
	dst = 100000.0f;
	// best = world;
	best = G->world;
	// while(t)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!t) break;
		// tdst = vlen(t.origin - self.origin);
		tdst = qbi::vlen(E(t)->origin - E(G->self)->origin);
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
		t = E(t)->_next;
	}
	// }
	// return best;
	return QRET(best);
}

// frikbot/bot_way.qc:679
void ClearRouteTable ()
{
	QCPP_ENTERF(9508, 1);
	int t;
	// t = way_head;
	t = G->way_head;
	// while (t)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!t) break;
		// t. keys = FALSE;
		QSETF(t, fld::keys, 429972, 0.0f);
		// t.enemy = world;
		QSETI(t, fld::enemy, 429974, G->world);
		// t.items = -1; // not in table
		QSETF(t, fld::items, 429976, -1.0f);
		// t = t._next;
		t = E(t)->_next;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_way.qc:694
void ClearMyRoute ()
{
	QCPP_ENTERF(9509, 2);
	float flag, t0;
	int t;
	// flag = ClientBitFlag(self.b_clientno);
	flag = qc::ClientBitFlag(E(G->self)->b_clientno);
	// t = way_head;
	t = G->way_head;
	// while (t)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!t) break;
		// t.b_sound = t.b_sound - (t.b_sound & flag);
		t0 = E(t)->b_sound - (float)((int)E(t)->b_sound & (int)flag);
		QSETF(t, fld::b_sound, 429990, t0);
		// t = t._next;
		t = E(t)->_next;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_way.qc:723
void mark_path (int this_)
{
	QCPP_ENTERF(9510, 1);
	float flag;
	int t, oself, t0;
	// ClearMyRoute();
	qc::ClearMyRoute();
	// oself = self;
	oself = G->self;
	// self = this;
	G->self = this_;
	// t = FindWayPoint(this.current_way);
	t = qc::FindWayPoint(QI(QF(E(this_)->current_way)));
	// self = oself;
	G->self = oself;
	// if(this.classname != "player")
	if (QI(QCPP_SNE(E(this_)->classname, QSTR(53483, "player"))))
	{
		// this.current_way = t;
		QSETI(this_, fld::current_way, 430005, t);
	}
	// if(t.enemy == world)
	if (E(t)->enemy == G->world)
	{
		// if(BotNav_Take(this, 2, 0)) // QVR: no waypoint route there: the navmesh's (vr_bot_navmesh (b))
		t0 = QI(qc::BotNav_Take(this_, 2.0f, 0.0f) != 0.0f);
		if (t0)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// bot_lost(this, FALSE);
		qc::bot_lost(this_, G->cVR_OffHand);
		// self.route_failed = TRUE;
		QSETF(G->self, fld::route_failed, 430020, G->TRUE_);
		// return;
		QCPP_LEAVE(); return;
	}
	// if(BotNav_Take(this, 3, t.items + vlen(realorigin(this) - t.origin)))
	t0 = QI(E(t)->items);
	QSETV(OFS_RETURN, qc::realorigin(this_));
	t0 = QI(QF(t0) + qbi::vlen(QV(OFS_RETURN) - E(t)->origin));
	t0 = QI(qc::BotNav_Take(this_, 3.0f, QF(t0)) != 0.0f);
	if (t0)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// flag = ClientBitFlag(self.b_clientno);
	flag = qc::ClientBitFlag(E(G->self)->b_clientno);
	// while(t)
	for (;;)
	{
		QCPP_LOOP(1);
		if (!t) break;
		// if(t.b_sound & flag)
		if ((float)((int)E(t)->b_sound & (int)flag) != 0.0f)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// if(t == self.last_way)
		if (t == E(G->self)->last_way)
		{
			// return;
			QCPP_LEAVE(); return;
		}
		// t.b_sound = t.b_sound | flag;
		QSETF(t, fld::b_sound, 430052, (float)((int)E(t)->b_sound | (int)flag));
		// t = t.enemy;
		t = E(t)->enemy;
	}
	// }
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_way.qc:776
void FollowLink (int e2, float b_bit)
{
	QCPP_ENTERF(9511, 4);
	float dist, t0;
	// if(self.b_aiflags & b_bit)
	if ((float)((int)E(G->self)->b_aiflags & (int)b_bit) != 0.0f)
	{
		// dist = self.items;
		dist = E(G->self)->items;
		// else
		// dist = vlen(self.origin - e2.origin) + self.items;
	}
	else
	{
		dist = qbi::vlen(E(G->self)->origin - E(e2)->origin) + E(G->self)->items;
		// if(e2.b_aiflags & AI_SUPER_JUMP)
	}
	if ((float)((int)E(e2)->b_aiflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		// if(!bot_can_rj(route_table))
		t0 = qc::bot_can_rj(G->route_table);
		if (!QI(t0))
		{
			// return;
			QCPP_LEAVE(); return;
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
		QSETF(e2, fld::keys, 430093, G->TRUE_);
		// e2.items = dist;
		QSETF(e2, fld::items, 430095, dist);
		// e2.think = WaypointThink;
		QSETI(e2, fld::think, 430097, G->WaypointThink);
		// e2.nextthink = time;
		QSETF(e2, fld::nextthink, 430099, G->time);
		// e2.enemy = self;
		QSETI(e2, fld::enemy, 430101, G->self);
	}
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_way.qc:806
void WaypointThink ()
{
	QCPP_ENTERF(9512, 3);
	int oself;
	// if(self.items == -1)
	if (E(G->self)->items == -1.0f)
	{
		// return;
		QCPP_LEAVE(); return;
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
				qc::FollowLink(QI(QF(E(G->self)->target1)), G->TRUE_);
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
				qc::FollowLink(QI(QF(E(G->self)->target2)), G->VR_ATT_DAGGER_);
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
				qc::FollowLink(QI(QF(E(G->self)->target3)), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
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
				qc::FollowLink(QI(QF(E(G->self)->target4)), G->FL_CLIENT_);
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
			qc::FollowLink(QI(QF(E(G->self)->target1)), G->TRUE_);
		}
		// if(self.target2)
		if (E(G->self)->target2)
		{
			// FollowLink(self.target2, AI_TELELINK_2);
			qc::FollowLink(QI(QF(E(G->self)->target2)), G->VR_ATT_DAGGER_);
		}
		// if(self.target3)
		if (E(G->self)->target3)
		{
			// FollowLink(self.target3, AI_TELELINK_3);
			qc::FollowLink(QI(QF(E(G->self)->target3)), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		}
		// if(self.target4)
		if (E(G->self)->target4)
		{
			// FollowLink(self.target4, AI_TELELINK_4);
			qc::FollowLink(QI(QF(E(G->self)->target4)), G->FL_CLIENT_);
		}
		// busy_waypoints = busy_waypoints - 1;
	}
	G->busy_waypoints = G->busy_waypoints - 1.0f;
	// self.keys = FALSE;
	QSETF(G->self, fld::keys, 430186, 0.0f);
	// if(busy_waypoints <= 0)
	if (G->busy_waypoints <= 0.0f)
	{
		// if(direct_route)
		if (G->direct_route != 0.0f)
		{
			// oself = self;
			oself = G->self;
			// self = route_table;
			G->self = G->route_table;
			// bot_get_path(self.target1, FALSE);
			qc::bot_get_path(QI(QF(E(G->self)->target1)), G->cVR_OffHand);
			// self = oself;
			G->self = oself;
			// direct_route = FALSE;
			G->direct_route = G->cVR_OffHand;
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// frikbot/bot_way.qc:885
float begin_route ()
{
	QCPP_ENTERF(9513, 2);
	float t0;
	// if(busy_waypoints > 0)
	if (G->busy_waypoints > 0.0f)
	{
		// return FALSE;
		return QRET(0.0f);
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
				return QRET(0.0f);
			}
			// route_table = self;
		}
	}
	G->route_table = G->self;
	// ClearRouteTable();
	qc::ClearRouteTable();
	// self.last_way = FindWayPoint(self.current_way);
	I(OFS_RETURN) = qc::FindWayPoint(QI(QF(E(G->self)->current_way)));
	QSETI(G->self, fld::last_way, 430215, I(OFS_RETURN));
	// if(self.last_way != world)
	if (E(G->self)->last_way != G->world)
	{
		// self.last_way.items = vlen(self.last_way.origin - self.origin);
		t0 = QF(E(G->self)->last_way);
		F(OFS_RETURN) = qbi::vlen(E(E(G->self)->last_way)->origin - E(G->self)->origin);
		QSETF(QI(t0), fld::items, 430226, F(OFS_RETURN));
		// self.last_way.nextthink = time;
		QSETF(E(G->self)->last_way, fld::nextthink, 430229, G->time);
		// self.last_way.think = WaypointThink;
		QSETI(E(G->self)->last_way, fld::think, 430232, G->WaypointThink);
		// self.last_way.keys = TRUE;
		QSETF(E(G->self)->last_way, fld::keys, 430235, G->TRUE_);
		// busy_waypoints = 1;
		G->busy_waypoints = 1.0f;
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// route_table = world;
	G->route_table = G->world;
	// busy_waypoints = 0;
	G->busy_waypoints = 0.0f;
	// return FALSE;
	return QRET(0.0f);
}

// frikbot/bot_way.qc:920
void bot_get_path (int this_, float direct)
{
	QCPP_ENTERF(9514, 2);
	bool t0;
	// if(this == world)
	if (this_ == G->world)
	{
		// return;
		QCPP_LEAVE(); return;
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
		QCPP_LEAVE(); return;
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
			QCPP_LEAVE(); return;
		}
		// bot_lost(this, FALSE);
		qc::bot_lost(this_, G->cVR_OffHand);
		// return;
		QCPP_LEAVE(); return;
	}
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_way.qc:952
void waypoint ()
{
	QCPP_ENTERF(9515, 7);
	// self.solid = SOLID_TRIGGER;
	QSETF(G->self, fld::solid, 430265, G->TRUE_);
	// self.movetype = MOVETYPE_NONE;
	QSETF(G->self, fld::movetype, 430267, 0.0f);
	// setorigin(self, self.origin);
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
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
		QSETI(G->way_foot, fld::_next, 430281, G->self);
		// self._last = way_foot;
		QSETI(G->self, fld::_last, 430283, G->way_foot);
		// way_foot = self;
		G->way_foot = G->self;
		// self.count = waypoints;
	}
	QSETF(G->self, fld::count, 430286, G->waypoints);
	// waypoint_mode = WM_LOADED;
	G->waypoint_mode = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	// if(self.count == 1)
	if (E(G->self)->count == 1.0f)
	{
		// localcmd("echo BSP waypoints detected\n");
		QBUILTIN(qb::localcmd, QSTR(64007, "echo BSP waypoints detected\n"));
		// self.think = FixWaypoints; // wait until all bsp loaded points are spawned
		QSETI(G->self, fld::think, 430294, G->FixWaypoints);
		// self.nextthink = time;
		QSETF(G->self, fld::nextthink, 430296, G->time);
	}
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_way.qc:982
void make_way (glm::vec3 org, glm::vec3 bit1, float bit4, float flargs)
{
	QCPP_ENTERF(9516, 3);
	int y;
	// waypoint_mode = WM_LOADED;
	G->waypoint_mode = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
	// y = make_waypoint(org);
	y = qc::make_waypoint(org);
	// y.b_aiflags = flargs;
	QSETF(y, fld::b_aiflags, 430303, flargs);
	// y.b_pants = bit1_x;
	QSETF(y, fld::b_pants, 430305, bit1.x);
	// y.b_skill = bit1_y;
	QSETF(y, fld::b_skill, 430307, bit1.y);
	// y.b_shirt = bit1_z;
	QSETF(y, fld::b_shirt, 430309, bit1.z);
	// y.b_frags = bit4;
	QSETF(y, fld::b_frags, 430311, bit4);
	// if(y.count == 1)
	if (E(y)->count == 1.0f)
	{
		// localcmd("echo QuakeC waypoints detected\n");
		QBUILTIN(qb::localcmd, QSTR(64008, "echo QuakeC waypoints detected\n"));
		// y.think = FixWaypoints; // wait until all qc loaded points are spawned
		QSETI(y, fld::think, 430318, G->FixWaypoints);
		// y.nextthink = time;
		QSETF(y, fld::nextthink, 430320, G->time);
	}
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_way.qc:1009
void SpawnTempWaypoint (glm::vec3 org)
{
	QCPP_ENTERF(9517, 2);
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
	QSETI(tep, fld::classname, 430331, QSTR(64009, "temp_waypoint"));
	// tep.solid = SOLID_TRIGGER;
	QSETF(tep, fld::solid, 430333, G->TRUE_);
	// tep.movetype = MOVETYPE_NOCLIP;
	QSETF(tep, fld::movetype, 430335, G->FL_CLIENT_);
	// setorigin(tep, org);
	QBUILTIN(qb::setorigin, tep, org);
	// target_add(tep);
	qc::target_add(tep);
	// setsize(tep, VEC_HULL_MIN, VEC_HULL_MAX); // FIXME: convert these to numerical
	QBUILTIN(qb::setsize, tep, G->VEC_HULL_MIN_, G->VEC_HULL_MAX_);
	// };
	QCPP_LEAVE(); return;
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
