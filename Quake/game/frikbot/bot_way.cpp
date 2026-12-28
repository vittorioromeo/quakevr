// bot_way.cpp -- the game code of QuakeC's frikbot/bot_way.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "decls/frikbot.h"
#include "gview/frikbot/bot_way.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace fld
{
constexpr int classname = 28;
} // namespace fld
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
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm door {55536}; // "door"
constexpr game::StrImm echo_bsp_waypoints_detected_nl {64007}; // "echo BSP waypoints detected\n"
constexpr game::StrImm echo_quakec_waypoints_detected_nl {64008}; // "echo QuakeC waypoints detected\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm progs_s_bubble_spr {56742}; // "progs/s_bubble.spr"
constexpr game::StrImm progs_s_light_spr {56718}; // "progs/s_light.spr"
constexpr game::StrImm temp_waypoint {64009}; // "temp_waypoint"
constexpr game::StrImm waypoint {64006}; // "waypoint"
} // namespace qstr
using game::Ent;
using game::FnFrame;
using game::SelfScope;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// frikbot/bot_way.qc:57
float CheckLinked (Ent e1, Ent e2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CheckLinked);
	if ((e1 == e2) || (e2 == G->world) || (e1 == G->world))
	{
		return 0.0f;
	}
	if (E (e1)->target1 == e2)
	{
		if ((float)((int)E (e1)->b_aiflags & (int)qk::AI_TELELINK_1) != 0.0f)
		{
			return 2.0f;
		}
		return 1.0f;
	}
	if (E (e1)->target2 == e2)
	{
		if ((float)((int)E (e1)->b_aiflags & (int)qk::AI_TELELINK_2) != 0.0f)
		{
			return 2.0f;
		}
		return 1.0f;
	}
	if (E (e1)->target3 == e2)
	{
		if ((float)((int)E (e1)->b_aiflags & (int)qk::AI_TELELINK_3) != 0.0f)
		{
			return 2.0f;
		}
		return 1.0f;
	}
	if (E (e1)->target4 == e2)
	{
		if ((float)((int)E (e1)->b_aiflags & (int)qk::AI_TELELINK_4) != 0.0f)
		{
			return 2.0f;
		}
		return 1.0f;
	}
	return 0.0f;
}

// frikbot/bot_way.qc:90
float LinkWays (Ent e1, Ent e2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::LinkWays);
	if ((e1 == e2) || (e2 == G->world) || (e1 == G->world))
	{
		return 0.0f;
	}
	if (qc::CheckLinked (e1, e2) != 0.0f)
	{
		// already linked!!!
		return 0.0f;
	}
	if (E (e1)->target1 == G->world)
	{
		e1.set (&qfields::target1, e2);
		return 1.0f;
	}
	if (E (e1)->target2 == G->world)
	{
		e1.set (&qfields::target2, e2);
		return 1.0f;
	}
	if (E (e1)->target3 == G->world)
	{
		e1.set (&qfields::target3, e2);
		return 1.0f;
	}
	if (E (e1)->target4 == G->world)
	{
		e1.set (&qfields::target4, e2);
		return 1.0f;
	}
	return 0.0f;
}

// frikbot/bot_way.qc:129
float TeleLinkWays (Ent e1, Ent e2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::TeleLinkWays);
	if ((e1 == e2) || (e2 == G->world) || (e1 == G->world))
	{
		return 0.0f;
	}
	if (qc::CheckLinked (e1, e2) != 0.0f)
	{
		// already linked!!!
		return 0.0f;
	}
	if (E (e1)->target1 == G->world)
	{
		e1.set (&qfields::target1, e2);
		e1.set (&qfields::b_aiflags, (float)((int)E (e1)->b_aiflags | (int)qk::AI_TELELINK_1));
		return 1.0f;
	}
	if (E (e1)->target2 == G->world)
	{
		e1.set (&qfields::target2, e2);
		e1.set (&qfields::b_aiflags, (float)((int)E (e1)->b_aiflags | (int)qk::AI_TELELINK_2));
		return 1.0f;
	}
	if (E (e1)->target3 == G->world)
	{
		e1.set (&qfields::target3, e2);
		e1.set (&qfields::b_aiflags, (float)((int)E (e1)->b_aiflags | (int)qk::AI_TELELINK_3));
		return 1.0f;
	}
	if (E (e1)->target4 == G->world)
	{
		e1.set (&qfields::target4, e2);
		e1.set (&qfields::b_aiflags, (float)((int)E (e1)->b_aiflags | (int)qk::AI_TELELINK_4));
		return 1.0f;
	}
	return 0.0f;
}

// frikbot/bot_way.qc:165
void UnlinkWays (Ent e1, Ent e2)
{
	QCPP_VM ();
	const FnFrame frame (fnum::UnlinkWays);
	if ((e1 == e2) || (e2 == G->world) || (e1 == G->world))
	{
		return;
	}
	if (!QI (qc::CheckLinked (e1, e2)))
	{
		return;
	}
	if (E (e1)->target1 == e2)
	{
		e1.set (&qfields::b_aiflags, E (e1)->b_aiflags - (float)((int)E (e1)->b_aiflags & (int)qk::AI_TELELINK_1));
		e1.set (&qfields::target1, G->world);
	}
	if (E (e1)->target2 == e2)
	{
		e1.set (&qfields::b_aiflags, E (e1)->b_aiflags - (float)((int)E (e1)->b_aiflags & (int)qk::AI_TELELINK_2));
		e1.set (&qfields::target2, G->world);
	}
	if (E (e1)->target3 == e2)
	{
		e1.set (&qfields::b_aiflags, E (e1)->b_aiflags - (float)((int)E (e1)->b_aiflags & (int)qk::AI_TELELINK_3));
		e1.set (&qfields::target3, G->world);
	}
	if (E (e1)->target4 == e2)
	{
		e1.set (&qfields::b_aiflags, E (e1)->b_aiflags - (float)((int)E (e1)->b_aiflags & (int)qk::AI_TELELINK_4));
		e1.set (&qfields::target4, G->world);
	}
}

// frikbot/bot_way.qc:209
Ent FindWayPoint (Ent self, Ent start)
{
	QCPP_VM ();
	const FnFrame frame (fnum::FindWayPoint);
	[[maybe_unused]] float iterations;
	float dst;
	int best;
	glm::vec3 org = qc::realorigin (self);
	if (start != G->world)
	{
		dst = qbi::vlen (E (start)->origin - org);
		best = start.ofs ();
	}
	else
	{
		dst = 100000.0f;
		best = G->world.ofs ();
	}
	iterations = 0.0f;
	int t = G->way_head.ofs ();
	while (frame.turn () && t)
	{
		if (dst < 20.0f)
		{
			return Ent (best);
		}
		if ((!(float)((int)E (t)->b_aiflags & (int)qk::AI_IGNORE_TYPES)) || self->ishuman)
		{
			float tdst = qbi::vlen (E (t)->origin - org);
			if (tdst < dst)
			{
				if (qc::sisible (self, Ent (t)) != 0.0f)
				{
					dst = tdst;
					best = t;
				}
			}
		}
		t = E (t)->_next.ofs ();
	}
	return Ent (best);
}

// frikbot/bot_way.qc:263
Ent make_waypoint (glm::vec3 org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::make_waypoint);
	int point = bi::spawn ().ofs ();
	Ent (point).set (&qfields::classname, qstr::waypoint);
	Ent (point).set (&qfields::solid, qk::SOLID_TRIGGER);
	Ent (point).set (&qfields::movetype, qk::MOVETYPE_NONE);
	Ent (point).set (&qfields::items, -1.0f);
	bi::setorigin (Ent (point), org);
	bi::setsize (Ent (point), qk::VEC_HULL_MIN, qk::VEC_HULL_MAX);
	G->waypoints = G->waypoints + 1.0f;
	if (!G->way_head)
	{
		G->way_head = Ent (point);
		G->way_foot = Ent (point);
	}
	else
	{
		G->way_foot.set (&qfields::_next, Ent (point));
		Ent (point).set (&qfields::_last, G->way_foot);
		G->way_foot = Ent (point);
	}
	Ent (point).set (&qfields::count, G->waypoints);
	// editor modes
	if (G->waypoint_mode > qk::WM_LOADED)
	{
		bi::setmodel (Ent (point), qstr::progs_s_bubble_spr);
	}
	return Ent (point);
}

// frikbot/bot_way.qc:302
void DynamicWaypoint (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DynamicWaypoint);
	float dist = 0.0f;
	float dynlink = 0.0f;
	float dynpoint = 0.0f;
	float editor = 0.0f;
	if (self->teleport_time > self->portal_time)
	{
		if (!QI ((float)((int)self->flags & (int)qk::FL_WATERJUMP)))
		{
			self.set (&qfields::dyn_flags, 2.0f);
			if (!QI (self->ishuman))
			{
				qc::bot_lost (self, self->target1, 1.0f);
				self.set (&qfields::enemy, G->world);
			}
		}
		self.set (&qfields::portal_time, self->teleport_time);
	}
	if (G->waypoint_mode > qk::WM_LOADED)
	{
		if (self->ishuman != 0.0f)
		{
			if (G->waypoint_mode == qk::WM_EDITOR_DYNLINK)
			{
				dynlink = 1.0f;
			}
			else if (G->waypoint_mode == qk::WM_EDITOR_DYNAMIC)
			{
				dynpoint = 1.0f;
				dynlink = 1.0f;
			}
			editor = 1.0f;
		}
	}
	else if (G->waypoint_mode == qk::WM_DYNAMIC)
	{
		dynpoint = 1.0f;
		dynlink = 1.0f;
	}
	if (!QI (dynpoint))
	{
		if (!QI (editor))
		{
			return;
		}
	}
	if (!QI (self->ishuman))
	{
		if (G->coop != 0.0f)
		{
			return;
		}
	}
	if (G->max_clients < 2.0f)
	{
		return;
	}
	if (self->health <= 0.0f)
	{
		if (dynpoint != 0.0f)
		{
			if (self->current_way)
			{
				if (bi::pointcontents (self->origin) < -4.0f)
				{
					if ((float)((int)E (self->current_way)->b_aiflags & (int)qk::AI_BLIND) != 0.0f)
					{
						self->current_way.set (&qfields::b_aiflags,
						                       (float)((int)E (self->current_way)->b_aiflags | (int)qk::AI_PRECISION));
					}
					else
					{
						self->current_way.set (&qfields::b_aiflags,
						                       (float)((int)E (self->current_way)->b_aiflags | (int)qk::AI_BLIND));
					}
				}
			}
		}
		self.set (&qfields::dyn_dest, glm::vec3 (0.0f, 0.0f, 0.0f));
		self.set (&qfields::current_way, G->world);
		self.set (&qfields::dyn_flags, 0.0f);
		return;
	}
	if (dynpoint != 0.0f)
	{
		if (!((float)((int)self->flags & (int)qk::FL_ONGROUND) || (self->waterlevel == 3.0f)))
		{
			if (self->dyn_flags != 2.0f)
			{
				self.set (&qfields::dyn_flags, 1.0f);
			}
			return;
		}
	}
	if (self->dyn_time > G->time)
	{
		return;
	}
	self.set (&qfields::dyn_time, G->time + 0.200000003f);
	if (editor != 0.0f)
	{
		if (self->current_way)
		{
			if (E (self->current_way)->target1)
			{
				qc::DeveloperLightning (self->current_way,
				                        Ent (QI (E (self->current_way)->target1.bits ())),
				                        (float)((int)E (self->current_way)->b_aiflags & (int)qk::AI_TELELINK_1));
			}
			if (E (self->current_way)->target2)
			{
				qc::DeveloperLightning (self->current_way,
				                        Ent (QI (E (self->current_way)->target2.bits ())),
				                        (float)((int)E (self->current_way)->b_aiflags & (int)qk::AI_TELELINK_2));
			}
			if (E (self->current_way)->target3)
			{
				qc::DeveloperLightning (self->current_way,
				                        Ent (QI (E (self->current_way)->target3.bits ())),
				                        (float)((int)E (self->current_way)->b_aiflags & (int)qk::AI_TELELINK_3));
			}
			if (E (self->current_way)->target4)
			{
				qc::DeveloperLightning (self->current_way,
				                        Ent (QI (E (self->current_way)->target4.bits ())),
				                        (float)((int)E (self->current_way)->b_aiflags & (int)qk::AI_TELELINK_4));
			}
		}
		if ((float)((int)self->b_aiflags & (int)qk::AI_HOLD_SELECT) != 0.0f)
		{
			return;
		}
	}
	int t = qc::FindWayPoint (self, self->current_way).ofs ();
	if (t)
	{
		dist = qbi::vlen (self->origin - E (t)->origin);
		if (dist < 192.0f)
		{
			if (dist < 64.0f)
			{
				if (t != self->current_way.ofs ())
				{
					if (dynlink != 0.0f)
					{
						if (!QI (self->dyn_flags))
						{
							if (qc::wisible (self, Ent (t), self->current_way) != 0.0f)
							{
								qc::LinkWays (Ent (t), self->current_way);
							}
						}
						if (self->dyn_flags == 2.0f)
						{
							qc::TeleLinkWays (self->current_way, Ent (t));
						}
						else
						{
							if (qc::wisible (self, Ent (t), self->current_way) != 0.0f)
							{
								qc::LinkWays (self->current_way, Ent (t));
							}
						}
					}
					if (editor != 0.0f)
					{
						bi::setmodel (Ent (t), qstr::progs_s_light_spr);
						if (self->current_way)
						{
							bi::setmodel (self->current_way, qstr::progs_s_bubble_spr);
						}
					}
				}
				self.set (&qfields::current_way, Ent (t));
				self.set (&qfields::dyn_flags, 0.0f);
			}
			self.set (&qfields::dyn_dest, self->origin + self->view_ofs);
			return;
		}
	}
	if (qc::frik_recognize_plat (self, 0.0f) != 0.0f)
	{
		if (qbi::vlen (E (G->trace_ent)->velocity) > 0.0f)
		{
			if (self->dyn_plat != 0.0f)
			{
				return;
			}
			self.set (&qfields::dyn_plat, 1.0f);
			if (!QI (self->dyn_flags))
			{
				self.set (&qfields::dyn_flags, 1.0f);
			}
		}
		else
		{
			self.set (&qfields::dyn_plat, 0.0f);
		}
	}
	else
	{
		self.set (&qfields::dyn_plat, 0.0f);
	}
	if (self->dyn_flags == 2.0f)
	{
		self.set (&qfields::dyn_dest, self->origin + self->view_ofs);
	}
	else if (qveq (self->dyn_dest, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		self.set (&qfields::dyn_dest, self->origin + self->view_ofs);
	}
	if (!QI (dynpoint))
	{
		return;
	}
	t = qc::make_waypoint (self->dyn_dest).ofs ();
	if (!QI (self->dyn_flags))
	{
		if (qc::wisible (self, Ent (t), self->current_way) != 0.0f)
		{
			qc::LinkWays (Ent (t), self->current_way);
		}
	}
	if (self->dyn_flags == 2.0f)
	{
		qc::TeleLinkWays (self->current_way, Ent (t));
	}
	else
	{
		if (qc::wisible (self, Ent (t), self->current_way) != 0.0f)
		{
			qc::LinkWays (self->current_way, Ent (t));
		}
	}
	if (editor != 0.0f)
	{
		bi::setmodel (Ent (t), qstr::progs_s_light_spr);
		if (self->current_way)
		{
			bi::setmodel (self->current_way, qstr::progs_s_bubble_spr);
		}
	}
	self.set (&qfields::current_way, Ent (t));
	self.set (&qfields::dyn_flags, 0.0f);
	self.set (&qfields::dyn_dest, self->origin + self->view_ofs);
	if (qc::frik_recognize_plat (self, 0.0f) != 0.0f)
	{
		if (QCPP_SEQ (E (G->trace_ent)->classname, qstr::door))
		{
			Ent (t).set (&qfields::b_aiflags, (float)((int)E (t)->b_aiflags | (int)qk::AI_DOORFLAG));
		}
	}
}

// frikbot/bot_way.qc:509
void ClearAllWays ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ClearAllWays);
	int t = G->way_head.ofs ();
	while (frame.turn () && t)
	{
		int n = E (t)->_next.ofs ();
		bi::remove (Ent (t));
		t = n;
	}
	G->way_head = G->world;
	G->way_foot = G->world;
	G->waypoints = 0.0f;
}

// frikbot/bot_way.qc:525
Ent WaypointForNum (float num)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WaypointForNum);
	if (!QI (num))
	{
		return G->world;
	}
	int t = G->way_head.ofs ();
	while (frame.turn () && t)
	{
		if (E (t)->count == num)
		{
			return Ent (t);
		}
		t = E (t)->_next.ofs ();
	}
	return G->world;
}

// frikbot/bot_way.qc:541
void FixThisWaypoint (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::FixThisWaypoint);
	int t0 = self->enemy.ofs ();
	Ent (t0).set (&qfields::target1, qc::WaypointForNum (E (self->enemy)->b_pants));
	t0 = self->enemy.ofs ();
	Ent (t0).set (&qfields::target2, qc::WaypointForNum (E (self->enemy)->b_skill));
	t0 = self->enemy.ofs ();
	Ent (t0).set (&qfields::target3, qc::WaypointForNum (E (self->enemy)->b_shirt));
	t0 = self->enemy.ofs ();
	Ent (t0).set (&qfields::target4, qc::WaypointForNum (E (self->enemy)->b_frags));
	self.set (&qfields::enemy, E (self->enemy)->_next);
	self.set (&qfields::nextthink, G->time);
	if (self->enemy == G->world)
	{
		bi::remove (self);
		G->fixer = G->world;
	}
}

// frikbot/bot_way.qc:556
void FixWaypoints ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::FixWaypoints);
	if (!G->fixer)
	{
		G->fixer = Ent (bi::spawn ().ofs ());
	}
	G->fixer.set (&qfields::nextthink, G->time);
	G->fixer.set (&qfields::think, game::Fn (fnum::FixThisWaypoint));
	G->fixer.set (&qfields::enemy, G->way_head);
}

// frikbot/bot_way.qc:567
void delete_waypoint (Ent self, Ent what)
{
	QCPP_VM ();
	const FnFrame frame (fnum::delete_waypoint);
	if (G->way_head == what)
	{
		G->way_head = E (what)->_next;
	}
	if (G->way_foot == what)
	{
		G->way_foot = E (what)->_last;
	}
	if (E (what)->_last)
	{
		E (what)->_last.set (&qfields::_next, E (what)->_next);
	}
	if (E (what)->_next)
	{
		E (what)->_next.set (&qfields::_last, E (what)->_last);
	}
	G->waypoints = 0.0f;
	int t = G->way_head.ofs ();
	while (frame.turn () && t)
	{
		G->waypoints = G->waypoints + 1.0f;
		Ent (t).set (&qfields::count, G->waypoints);
		if (qc::CheckLinked (Ent (t), what) != 0.0f)
		{
			qc::UnlinkWays (Ent (t), what);
		}
		t = E (t)->_next.ofs ();
	}
	if (self->current_way == what)
	{
		self.set (&qfields::current_way, G->world);
	}
	bi::remove (what);
}

// frikbot/bot_way.qc:603
Ent FindThing (Ent self, Str s)
{
	QCPP_VM ();
	const FnFrame frame (fnum::FindThing);
	float dst = 100000.0f;
	int best = G->world.ofs ();
	int t = bi::find (G->world, fld::classname, s).ofs ();
	while (frame.turn () && (t != G->world.ofs ()))
	{
		glm::vec3 v0 = (E (t)->absmin + E (t)->absmax) * 0.5f;
		float tdst = qbi::vlen (v0 - self->origin);
		if (tdst < dst)
		{
			dst = tdst;
			best = t;
		}
		t = bi::find (Ent (t), fld::classname, s).ofs ();
	}
	return Ent (best);
}

// frikbot/bot_way.qc:637
Ent FindRoute (Ent self, Ent lastone)
{
	QCPP_VM ();
	const FnFrame frame (fnum::FindRoute);
	float t1 = F (86398); // (read before written on a path: the VM's slot)
	float flag = qc::ClientBitFlag (self->b_clientno);
	if (lastone)
	{
		if ((float)((int)E (E (lastone)->target1)->b_sound & (int)flag) != 0.0f)
		{
			return E (lastone)->target1;
		}
		if ((float)((int)E (E (lastone)->target2)->b_sound & (int)flag) != 0.0f)
		{
			return E (lastone)->target2;
		}
		if ((float)((int)E (E (lastone)->target3)->b_sound & (int)flag) != 0.0f)
		{
			return E (lastone)->target3;
		}
		if ((float)((int)E (E (lastone)->target4)->b_sound & (int)flag) != 0.0f)
		{
			return E (lastone)->target4;
		}
	}
	int t = G->way_head.ofs ();
	float dst = 100000.0f;
	int best = G->world.ofs ();
	while (frame.turn () && t)
	{
		float tdst = qbi::vlen (E (t)->origin - self->origin);
		int t0 = QI (tdst < dst);
		if (t0)
		{
			t1 = (float)((int)E (t)->b_sound & (int)flag);
		}
		if (QF (t0) && t1)
		{
			dst = tdst;
			best = t;
		}
		t = E (t)->_next.ofs ();
	}
	return Ent (best);
}

// frikbot/bot_way.qc:679
void ClearRouteTable ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ClearRouteTable);
	int t = G->way_head.ofs ();
	while (frame.turn () && t)
	{
		Ent (t).set (&qfields::keys, 0.0f);
		Ent (t).set (&qfields::enemy, G->world);
		// not in table
		Ent (t).set (&qfields::items, -1.0f);
		t = E (t)->_next.ofs ();
	}
}

// frikbot/bot_way.qc:694
void ClearMyRoute (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ClearMyRoute);
	float flag = qc::ClientBitFlag (self->b_clientno);
	int t = G->way_head.ofs ();
	while (frame.turn () && t)
	{
		Ent (t).set (&qfields::b_sound, E (t)->b_sound - (float)((int)E (t)->b_sound & (int)flag));
		t = E (t)->_next.ofs ();
	}
}

// frikbot/bot_way.qc:723
void mark_path (Ent this_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::mark_path);
	int t;
	qc::ClearMyRoute (game::self ());
	{
		const SelfScope selfScope (this_);
		t = qc::FindWayPoint (game::self (), E (this_)->current_way).ofs ();
	}
	if (QI (QCPP_SNE (E (this_)->classname, qstr::player)))
	{
		this_.set (&qfields::current_way, Ent (t));
	}
	if (E (t)->enemy == G->world)
	{
		// QVR: no waypoint route there: the navmesh's (vr_bot_navmesh (b))
		if (qc::BotNav_Take (game::self (), this_, 2.0f, 0.0f) != 0.0f)
		{
			return;
		}
		qc::bot_lost (game::self (), this_, 0.0f);
		game::self ().set (&qfields::route_failed, 1.0f);
		return;
	}
	int t0 = QI (E (t)->items);
	QSETV (OFS_RETURN, qc::realorigin (this_));
	if (qc::BotNav_Take (game::self (), this_, 3.0f, QF (t0) + qbi::vlen (QV (OFS_RETURN) - E (t)->origin)) != 0.0f)
	{
		return;
	}
	float flag = qc::ClientBitFlag (E (G->self)->b_clientno);
	while (frame.turn () && t)
	{
		if ((float)((int)E (t)->b_sound & (int)flag) != 0.0f)
		{
			return;
		}
		if (t == E (G->self)->last_way.ofs ())
		{
			return;
		}
		Ent (t).set (&qfields::b_sound, (float)((int)E (t)->b_sound | (int)flag));
		t = E (t)->enemy.ofs ();
	}
}

// frikbot/bot_way.qc:776
void FollowLink (Ent self, Ent e2, float b_bit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::FollowLink);
	float dist;
	if ((float)((int)self->b_aiflags & (int)b_bit) != 0.0f)
	{
		dist = self->items;
	}
	else
	{
		dist = qbi::vlen (self->origin - E (e2)->origin) + self->items;
	}
	if ((float)((int)E (e2)->b_aiflags & (int)qk::AI_SUPER_JUMP) != 0.0f)
	{
		if (!QI (qc::bot_can_rj (G->route_table)))
		{
			return;
		}
	}
	if ((float)((int)E (e2)->b_aiflags & (int)qk::AI_DIFFICULT) != 0.0f)
	{
		dist = dist + 1000.0f;
	}
	if (dist < E (e2)->items || E (e2)->items == -1.0f)
	{
		if (!QI (E (e2)->keys))
		{
			G->busy_waypoints = G->busy_waypoints + 1.0f;
		}
		e2.set (&qfields::keys, 1.0f);
		e2.set (&qfields::items, dist);
		e2.set (&qfields::think, game::Fn (fnum::WaypointThink));
		e2.set (&qfields::nextthink, G->time);
		e2.set (&qfields::enemy, self);
	}
}

// frikbot/bot_way.qc:806
void WaypointThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::WaypointThink);
	if (E (G->self)->items == -1.0f)
	{
		return;
	}
	if ((float)((int)E (G->self)->b_aiflags & (int)qk::AI_TRACE_TEST) != 0.0f)
	{
		if (E (G->self)->target1)
		{
			bi::traceline (E (G->self)->origin, E (E (G->self)->target1)->origin, 1.0f, G->self);
			if (G->trace_fraction == 1.0f)
			{
				qc::FollowLink (game::self (), Ent (QI (E (G->self)->target1.bits ())), qk::AI_TELELINK_1);
			}
		}
		if (E (G->self)->target2)
		{
			bi::traceline (E (G->self)->origin, E (E (G->self)->target2)->origin, 1.0f, G->self);
			if (G->trace_fraction == 1.0f)
			{
				qc::FollowLink (game::self (), Ent (QI (E (G->self)->target2.bits ())), qk::AI_TELELINK_2);
			}
		}
		if (E (G->self)->target3)
		{
			bi::traceline (E (G->self)->origin, E (E (G->self)->target3)->origin, 1.0f, G->self);
			if (G->trace_fraction == 1.0f)
			{
				qc::FollowLink (game::self (), Ent (QI (E (G->self)->target3.bits ())), qk::AI_TELELINK_3);
			}
		}
		if (E (G->self)->target4)
		{
			bi::traceline (E (G->self)->origin, E (E (G->self)->target4)->origin, 1.0f, G->self);
			if (G->trace_fraction == 1.0f)
			{
				qc::FollowLink (game::self (), Ent (QI (E (G->self)->target4.bits ())), qk::AI_TELELINK_4);
			}
		}
	}
	else
	{
		if (E (G->self)->target1)
		{
			qc::FollowLink (game::self (), Ent (QI (E (G->self)->target1.bits ())), qk::AI_TELELINK_1);
		}
		if (E (G->self)->target2)
		{
			qc::FollowLink (game::self (), Ent (QI (E (G->self)->target2.bits ())), qk::AI_TELELINK_2);
		}
		if (E (G->self)->target3)
		{
			qc::FollowLink (game::self (), Ent (QI (E (G->self)->target3.bits ())), qk::AI_TELELINK_3);
		}
		if (E (G->self)->target4)
		{
			qc::FollowLink (game::self (), Ent (QI (E (G->self)->target4.bits ())), qk::AI_TELELINK_4);
		}
	}
	G->busy_waypoints = G->busy_waypoints - 1.0f;
	game::self ().set (&qfields::keys, 0.0f);
	if (G->busy_waypoints <= 0.0f)
	{
		if (G->direct_route != 0.0f)
		{
			{
				const SelfScope selfScope (G->route_table);
				qc::bot_get_path (Ent (QI (E (G->self)->target1.bits ())), 0.0f);
			}
			G->direct_route = 0.0f;
		}
	}
}

// frikbot/bot_way.qc:885
float begin_route (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::begin_route);
	if (G->busy_waypoints > 0.0f)
	{
		return 0.0f;
	}
	if (G->route_table != G->world)
	{
		if (!QI (E (G->route_table)->ishuman))
		{
			if (E (G->route_table)->b_clientno != -1.0f)
			{
				return 0.0f;
			}
		}
	}
	G->route_table = self;
	qc::ClearRouteTable ();
	self.set (&qfields::last_way, qc::FindWayPoint (self, self->current_way));
	if (self->last_way != G->world)
	{
		float t0 = self->last_way.bits ();
		Ent (QI (t0)).set (&qfields::items, qbi::vlen (E (self->last_way)->origin - self->origin));
		self->last_way.set (&qfields::nextthink, G->time);
		self->last_way.set (&qfields::think, game::Fn (fnum::WaypointThink));
		self->last_way.set (&qfields::keys, 1.0f);
		G->busy_waypoints = 1.0f;
		return 1.0f;
	}
	G->route_table = G->world;
	G->busy_waypoints = 0.0f;
	return 0.0f;
}

// frikbot/bot_way.qc:920
void bot_get_path (Ent this_, float direct)
{
	QCPP_VM ();
	const FnFrame frame (fnum::bot_get_path);
	if (this_ == G->world)
	{
		return;
	}
	if (G->route_table == G->self)
	{
		if (G->busy_waypoints <= 0.0f)
		{
			G->route_table = G->world;
			qc::mark_path (this_);
		}
		return;
	}
	if (direct != 0.0f)
	{
		if (qc::begin_route (game::self ()) != 0.0f)
		{
			G->direct_route = 1.0f;
			return;
		}
		qc::bot_lost (game::self (), this_, 0.0f);
		return;
	}
}

// frikbot/bot_way.qc:952
void waypoint (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::waypoint);
	self.set (&qfields::solid, qk::SOLID_TRIGGER);
	self.set (&qfields::movetype, qk::MOVETYPE_NONE);
	bi::setorigin (self, self->origin);
	bi::setsize (self, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX);
	G->waypoints = G->waypoints + 1.0f;
	if (!G->way_head)
	{
		G->way_head = self;
		G->way_foot = self;
	}
	else
	{
		G->way_foot.set (&qfields::_next, self);
		self.set (&qfields::_last, G->way_foot);
		G->way_foot = self;
	}
	self.set (&qfields::count, G->waypoints);
	G->waypoint_mode = qk::WM_LOADED;
	if (self->count == 1.0f)
	{
		bi::localcmd (qstr::echo_bsp_waypoints_detected_nl);
		// wait until all bsp loaded points are spawned
		self.set (&qfields::think, game::Fn (fnum::FixWaypoints));
		self.set (&qfields::nextthink, G->time);
	}
}

// frikbot/bot_way.qc:982
void make_way (glm::vec3 org, glm::vec3 bit1, float bit4, float flargs)
{
	QCPP_VM ();
	const FnFrame frame (fnum::make_way);
	G->waypoint_mode = qk::WM_LOADED;
	int y = qc::make_waypoint (org).ofs ();
	Ent (y).set (&qfields::b_aiflags, flargs);
	Ent (y).set (&qfields::b_pants, bit1.x);
	Ent (y).set (&qfields::b_skill, bit1.y);
	Ent (y).set (&qfields::b_shirt, bit1.z);
	Ent (y).set (&qfields::b_frags, bit4);
	if (E (y)->count == 1.0f)
	{
		bi::localcmd (qstr::echo_quakec_waypoints_detected_nl);
		// wait until all qc loaded points are spawned
		Ent (y).set (&qfields::think, game::Fn (fnum::FixWaypoints));
		Ent (y).set (&qfields::nextthink, G->time);
	}
}

// frikbot/bot_way.qc:1009
void SpawnTempWaypoint (Ent self, glm::vec3 org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SpawnTempWaypoint);
	int tep;
	if (!QCPP_LOAD (self, I (23527)))
	{
		tep = bi::spawn ().ofs ();
		QSETI (self, I (23527), 430327, I (OFS_RETURN));
	}
	else
	{
		tep = QCPP_LOAD (self, I (23527));
	}
	Ent (tep).set (&qfields::classname, qstr::temp_waypoint);
	Ent (tep).set (&qfields::solid, qk::SOLID_TRIGGER);
	Ent (tep).set (&qfields::movetype, qk::MOVETYPE_NOCLIP);
	bi::setorigin (Ent (tep), org);
	qc::target_add (self, Ent (tep));
	// FIXME: convert these to numerical
	bi::setsize (Ent (tep), qk::VEC_HULL_MIN, qk::VEC_HULL_MAX);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
