// bot_nav.cpp -- the game code of QuakeC's frikbot/bot_nav.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/frikbot.h"
#include "gview/frikbot/bot_nav.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr_radiuslist.h"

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
constexpr int BotNav_StackGoal = 9611;
constexpr int BotNav_Why = 9612;
constexpr int BotNav_NoteSeen = 9613;
constexpr int BotNav_Note = 9614;
constexpr int BotNav_FoeOk = 9615;
constexpr int BotNav_Needs = 9616;
constexpr int BotNav_Stop = 9617;
constexpr int BotNav_Take = 9618;
constexpr int BotNav_Look = 9619;
constexpr int BotNav_Step = 9620;
constexpr int BotShaft = 9621;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm botnav_s_navmesh_to_s_s {64127}; // "botnav: %s navmesh to %s (%s: path %.0f, route %.0f)\n"
constexpr game::StrImm botnav_s_navmesh_to_s_s_2 {64133}; // "botnav: %s navmesh to %s (%s)\n"
constexpr game::StrImm botnav_s_waypoints_s_nl {64126}; // "botnav: %s waypoints (%s)\n"
constexpr game::StrImm item_armor {64125}; // "item_armor"
constexpr game::StrImm item_artifact {64124}; // "item_artifact_"
constexpr game::StrImm item_health {54263}; // "item_health"
constexpr game::StrImm its_goal_reached_or_dropped {64132}; // "its goal reached or dropped"
constexpr game::StrImm no_navmesh_path {64134}; // "no navmesh path"
constexpr game::StrImm no_route {64122}; // "no route"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm seen {64121}; // "seen"
constexpr game::StrImm shorter {64123}; // "shorter"
constexpr game::StrImm temp_waypoint {64009}; // "temp_waypoint"
constexpr game::StrImm the_player_in_sight {64128}; // "the player in sight"
constexpr game::StrImm the_player_lost_or_far {64131}; // "the player lost or far"
constexpr game::StrImm water_or_a_waypoint_s_way {64130}; // "water or a waypoint's way"
constexpr game::StrImm waypoint {64006}; // "waypoint"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// frikbot/bot_nav.qc:12
Ent BotNav_StackGoal (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotNav_StackGoal);
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	int t0;
	// if(self.target1 && self.target1.classname != "waypoint" && self.target1.classname != "temp_waypoint") { return self.target1; }
	t0 = self->target1.ofs ();
	if (t0)
	{
		t1 = QI (QCPP_SNE (E (self->target1)->classname, qstr::waypoint));
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (QCPP_SNE (E (self->target1)->classname, qstr::temp_waypoint));
	}
	if (QF (t0) && QF (t1))
	{
		return self->target1;
	}
	// if(self.target2 && self.target2.classname != "waypoint" && self.target2.classname != "temp_waypoint") { return self.target2; }
	t0 = self->target2.ofs ();
	if (t0)
	{
		t1 = QI (QCPP_SNE (E (self->target2)->classname, qstr::waypoint));
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (QCPP_SNE (E (self->target2)->classname, qstr::temp_waypoint));
	}
	if (QF (t0) && QF (t1))
	{
		return self->target2;
	}
	// if(self.target3 && self.target3.classname != "waypoint" && self.target3.classname != "temp_waypoint") { return self.target3; }
	t0 = self->target3.ofs ();
	if (t0)
	{
		t1 = QI (QCPP_SNE (E (self->target3)->classname, qstr::waypoint));
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (QCPP_SNE (E (self->target3)->classname, qstr::temp_waypoint));
	}
	if (QF (t0) && QF (t1))
	{
		return self->target3;
	}
	// if(self.target4 && self.target4.classname != "waypoint" && self.target4.classname != "temp_waypoint") { return self.target4; }
	t0 = self->target4.ofs ();
	if (t0)
	{
		t1 = QI (QCPP_SNE (E (self->target4)->classname, qstr::waypoint));
	}
	t0 = QI (QF (t0) && QF (t1));
	if (t0)
	{
		t1 = QI (QCPP_SNE (E (self->target4)->classname, qstr::temp_waypoint));
	}
	if (QF (t0) && QF (t1))
	{
		return self->target4;
	}
	// return world;
	return G->world;
}

// frikbot/bot_nav.qc:21
game::Str BotNav_Why (float why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotNav_Why);
	// if(why == 1) { return "seen"; }
	if (why == 1.0f)
	{
		return qstr::seen;
	}
	// if(why == 2) { return "no route"; }
	if (why == 2.0f)
	{
		return qstr::no_route;
	}
	// return "shorter";
	return qstr::shorter;
}

// frikbot/bot_nav.qc:29
void BotNav_NoteSeen (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotNav_NoteSeen);
	int p, g_, t0;
	// entity p = world;
	p = G->world.ofs ();
	// if(self.enemy.classname == "player")
	t0 = QI (QCPP_SEQ (E (self->enemy)->classname, qstr::player));
	if (t0)
	{
		// p = self.enemy;
		p = self->enemy.ofs ();
		// else
		// entity g = BotNav_StackGoal();
	}
	else
	{
		g_ = qc::BotNav_StackGoal (self).ofs ();
		// if(g.classname == "player" && fisible(g))
		t0 = QI (QCPP_SEQ (E (g_)->classname, qstr::player));
		if (t0)
		{
			F (OFS_RETURN) = qc::fisible (self, Ent (g_));
		}
		t0 = QI (QF (t0) && F (OFS_RETURN));
		if (t0)
		{
			// p = g;
			p = g_;
		}
		// if(p && p.health > 0)
	}
	if (p)
	{
		t0 = QI (E (p)->health > 0.0f);
	}
	if (QF (p) && QF (t0))
	{
		// self.vr_botnav_foe = p;
		self.set (&qfields::vr_botnav_foe, Ent (p));
		// self.vr_botnav_seen = time;
		self.set (&qfields::vr_botnav_seen, G->time);
	}
	// };
}

// frikbot/bot_nav.qc:52
void BotNav_Note (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotNav_Note);
	bool t0;
	// if(cvar_hget(cvarh_vr_bot_navmesh))
	t0 = qbi::cvar_hget (G->cvarh_vr_bot_navmesh) != 0.0f;
	if (t0)
	{
		// BotNav_NoteSeen();
		qc::BotNav_NoteSeen (self);
	}
	// };
}

// frikbot/bot_nav.qc:61
float BotNav_FoeOk (Ent self, Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotNav_FoeOk);
	float t0, t1;
	// if(!p || p == self || p.classname != "player" || p.health <= 0 || !p.modelindex)
	t1 = p == self;
	t0 = QCPP_ENOT (p) || t1;
	if (!QI (t0))
	{
		t1 = QCPP_SNE (E (p)->classname, qstr::player);
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (p)->health <= 0.0f;
	}
	if ((t0 || t1) || !E (p)->modelindex)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(time - self.vr_botnav_seen > cvar_hget(cvarh_vr_bot_navmesh_memory))
	t0 = G->time - self->vr_botnav_seen;
	t0 = t0 > qbi::cvar_hget (G->cvarh_vr_bot_navmesh_memory);
	if (QI (t0))
	{
		// return FALSE;
		return 0.0f;
	}
	// return (vlen(p.origin - self.origin) <= cvar_hget(cvarh_vr_bot_navmesh_range));
	t0 = qbi::vlen (E (p)->origin - self->origin);
	t0 = t0 <= qbi::cvar_hget (G->cvarh_vr_bot_navmesh_range);
	return t0;
}

// frikbot/bot_nav.qc:75
float BotNav_Needs (Ent self, Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotNav_Needs);
	float t1 = F (77501); // (read before written on a path: the VM's slot)
	float t0;
	// if(!(g.flags & FL_ITEM))
	if (!QI ((float)((int)E (g_)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_)))
	{
		// return FALSE;
		return 0.0f;
	}
	// if(substring(g.classname, 0, 14) == "item_artifact_")
	t0 = QCPP_SEQ (bi::substring (E (g_)->classname, 0.0f, 14.0f).id (), qstr::item_artifact);
	if (QI (t0))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// return (self.health < 60 && (substring(g.classname, 0, 11) == "item_health" || substring(g.classname, 0, 10) == "item_armor"));
	t0 = self->health < 60.0f;
	if (QI (t0))
	{
		t1 = QCPP_SEQ (bi::substring (E (g_)->classname, 0.0f, 11.0f).id (), qstr::item_health) ||
		     QCPP_SEQ (bi::substring (E (g_)->classname, 0.0f, 10.0f).id (), qstr::item_armor);
	}
	return t0 && t1;
}

// frikbot/bot_nav.qc:89
void BotNav_Stop (Ent self, game::Str why)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotNav_Stop);
	// if(!self.vr_botnav)
	if (!self->vr_botnav)
	{
		// return;
		return;
	}
	// dprint(sprintf("botnav: %s waypoints (%s)\n", self.netname, why));
	bi::dprint (bi::sprintf (qstr::botnav_s_waypoints_s_nl, self->netname.bits (), why));
	// navbot(self, world, 2);
	bi::navbot (self, G->world, 2.0f);
	// self.vr_botnav = world;
	self.set (&qfields::vr_botnav, G->world);
	// self.vr_botnav_why = 0;
	self.set (&qfields::vr_botnav_why, 0.0f);
	// ClearMyRoute();
	qc::ClearMyRoute (self);
	// self.last_way = FindWayPoint(self.current_way);
	self.set (&qfields::last_way, qc::FindWayPoint (self, self->current_way));
	// };
}

// frikbot/bot_nav.qc:105
float BotNav_Take (Ent self, Ent g_, float why, float route)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotNav_Take);
	float t0, t3;
	glm::vec3 pr;
	// if(!cvar_hget(cvarh_vr_bot_navmesh) || !g || self.waterlevel >= 2)
	t0 = !qbi::cvar_hget (G->cvarh_vr_bot_navmesh);
	t3 = QCPP_ENOT (g_);
	t0 = t0 || t3;
	if (!QI (t0))
	{
		t3 = self->waterlevel >= 2.0f;
	}
	if (t0 || t3)
	{
		// return FALSE;
		return 0.0f;
	}
	// vector pr = navbot(self, g, 3);
	pr = bi::navbot (self, g_, 3.0f);
	// if(pr_x != 1)
	if (pr.x != 1.0f)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(why == 3 && route <= pr_y * cvar_hget(cvarh_vr_bot_navmesh_detour) + 128)
	t0 = why == 3.0f;
	if (QI (t0))
	{
		t3 = pr.y * qbi::cvar_hget (G->cvarh_vr_bot_navmesh_detour);
		t3 = route <= (t3 + 128.0f);
	}
	if (t0 && t3)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(!target_onstack(g))
	t0 = qc::target_onstack (self, g_);
	if (!QI (t0))
	{
		// target_add(g);
		qc::target_add (self, g_);
	}
	// if(self.vr_botnav != g)
	if (self->vr_botnav != g_)
	{
		// BotNav_Why(why), pr_y, route));
		I (OFS_RETURN) = qc::BotNav_Why (why).id ();
		bi::dprint (bi::sprintf (qstr::botnav_s_navmesh_to_s_s,
		                         self->netname.bits (),
		                         E (g_)->classname.bits (),
		                         F (OFS_RETURN),
		                         pr.y,
		                         route));
	}
	// navbot(self, world, 2);
	bi::navbot (self, G->world, 2.0f);
	// self.vr_botnav = g;
	self.set (&qfields::vr_botnav, g_);
	// self.vr_botnav_why = why;
	self.set (&qfields::vr_botnav_why, why);
	// self.vr_botnav_left = 100000;
	self.set (&qfields::vr_botnav_left, 100000.0f);
	// return TRUE;
	return G->TRUE_;
}

// frikbot/bot_nav.qc:138
float BotNav_Look ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotNav_Look);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float bestp, p, t0;
	int best, e;
	// if(!cvar_hget(cvarh_vr_bot_navmesh) || self.waterlevel >= 2)
	t0 = !qbi::cvar_hget (G->cvarh_vr_bot_navmesh);
	if (!QI (t0))
	{
		t1 = E (G->self)->waterlevel >= 2.0f;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return 0.0f;
	}
	// entity best = world;
	best = G->world.ofs ();
	// float bestp = 1;
	bestp = 1.0f;
	// for(entity e = findradius(self.origin, cvar_hget(cvarh_vr_bot_navmesh_range)); e; e = e.chain)
	F (OFS_RETURN) = qbi::cvar_hget (G->cvarh_vr_bot_navmesh_range);
	RadiusList inRange (E (G->self)->origin, F (OFS_RETURN));
	e = inRange.next ();
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// if(e.classname == "player" && !fisible(e))
		t0 = QCPP_SEQ (E (e)->classname, qstr::player);
		if (QI (t0))
		{
			t1 = !qc::fisible (game::self (), Ent (e));
		}
		if (t0 && t1)
		{
			// continue;
			// float p = priority_for_thing(e);
		}
		else
		{
			p = qc::priority_for_thing (Ent (e));
			// if(p > bestp)
			if (p > bestp)
			{
				// bestp = p;
				bestp = p;
				// best = e;
				best = e;
			}
			// }
		}
		e = inRange.next ();
	}
	// if(!best)
	if (!best)
	{
		// return FALSE;
		return 0.0f;
	}
	// if(BotNav_Take(best, 2, 0))
	t0 = qc::BotNav_Take (game::self (), Ent (best), 2.0f, 0.0f) != 0.0f;
	if (QI (t0))
	{
		// return TRUE;
		return G->TRUE_;
	}
	// if(best.classname != "player")
	if (QI (QCPP_SNE (E (best)->classname, qstr::player)))
	{
		// best.search_time = time + 5;
		Ent (best).set (&qfields::search_time, G->time + 5.0f);
	}
	// return FALSE;
	return 0.0f;
}

// frikbot/bot_nav.qc:176
float BotNav_Step (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotNav_Step);
	float why, t0, t5;
	int g_, goal, ternary, ternary_77503;
	glm::vec3 c, st, way;
	// if(!cvar_hget(cvarh_vr_bot_navmesh))
	t0 = qbi::cvar_hget (G->cvarh_vr_bot_navmesh);
	if (!QI (t0))
	{
		// if(self.vr_botnav)
		if (self->vr_botnav)
		{
			// navbot(self, world, 2);
			bi::navbot (self, G->world, 2.0f);
			// self.vr_botnav = world;
			self.set (&qfields::vr_botnav, G->world);
		}
		// return FALSE;
		return 0.0f;
	}
	// entity g = BotNav_StackGoal();
	g_ = qc::BotNav_StackGoal (self).ofs ();
	// entity goal = world;
	goal = G->world.ofs ();
	// float why = 0;
	why = 0.0f;
	// if(BotNav_FoeOk(self.vr_botnav_foe) && !BotNav_Needs(g))
	t0 = qc::BotNav_FoeOk (self, self->vr_botnav_foe);
	t5 = t0 != 0.0f;
	if (QI (t5))
	{
		t5 = !qc::BotNav_Needs (self, Ent (g_));
	}
	if (t0 && t5)
	{
		// if(self.vr_botnav_seen != time)
		if (self->vr_botnav_seen != G->time)
		{
			// goal = self.vr_botnav_foe;
			goal = self->vr_botnav_foe.ofs ();
			// why = 1;
			why = 1.0f;
			// else if(self.vr_botnav_why == 1)
		}
		else if (self->vr_botnav_why == 1.0f)
		{
			// BotNav_Stop("the player in sight");
			qc::BotNav_Stop (self, qstr::the_player_in_sight);
			// return FALSE;
			return 0.0f;
		}
		// if(!goal && self.vr_botnav && self.vr_botnav == g && self.vr_botnav_why != 1)
	}
	t5 = self->vr_botnav.bits ();
	t0 = QCPP_ENOT (goal) && t5;
	if (QI (t0))
	{
		t5 = self->vr_botnav.ofs () == g_;
	}
	t0 = (t0 && t5) && self->vr_botnav_why != 1.0f;
	if (QI (t0))
	{
		// goal = g;
		goal = g_;
		// why = self.vr_botnav_why;
		why = self->vr_botnav_why;
	}
	// if(goal && (self.waterlevel >= 2 || (self.b_aiflags & (AI_RIDE_TRAIN | AI_SUPER_JUMP | AI_SURFACE))))
	if (goal)
	{
		t0 = self->waterlevel >= 2.0f || (float)((int)self->b_aiflags & (int)6208.0f);
	}
	if (QF (goal) && t0)
	{
		// BotNav_Stop("water or a waypoint's way");
		qc::BotNav_Stop (self, qstr::water_or_a_waypoint_s_way);
		// return FALSE;
		return 0.0f;
	}
	// if(!goal)
	if (!goal)
	{
		// BotNav_Stop(self.vr_botnav_why == 1 ? "the player lost or far" : "its goal reached or dropped");
		if (self->vr_botnav_why == 1.0f)
		{
			ternary = qstr::the_player_lost_or_far.id ();
		}
		else
		{
			ternary = qstr::its_goal_reached_or_dropped.id ();
		}
		qc::BotNav_Stop (self, game::Str (ternary));
		// return FALSE;
		return 0.0f;
	}
	// if(goal != self.vr_botnav)
	if (goal != self->vr_botnav.ofs ())
	{
		// dprint(sprintf("botnav: %s navmesh to %s (%s)\n", self.netname, goal.classname == "player" ? goal.netname :
		if (QCPP_SEQ (E (goal)->classname, qstr::player))
		{
			ternary_77503 = E (goal)->netname.id ();
			// goal.classname, BotNav_Why(why)));
		}
		else
		{
			ternary_77503 = E (goal)->classname.id ();
		}
		I (OFS_RETURN) = qc::BotNav_Why (why).id ();
		bi::dprint (bi::sprintf (qstr::botnav_s_navmesh_to_s_s_2, self->netname.bits (), ternary_77503, F (OFS_RETURN)));
		// navbot(self, world, 2);
		bi::navbot (self, G->world, 2.0f);
		// self.vr_botnav = goal;
		self.set (&qfields::vr_botnav, Ent (goal));
		// self.vr_botnav_why = why;
		self.set (&qfields::vr_botnav_why, why);
		// self.vr_botnav_left = 100000;
		self.set (&qfields::vr_botnav_left, 100000.0f);
	}
	// vector c = navbot(self, goal, 0);
	c = bi::navbot (self, Ent (goal), 0.0f);
	// vector st = navbot(self, goal, 1);
	st = bi::navbot (self, Ent (goal), 1.0f);
	// if(st_x == 2)
	if (st.x == 2.0f)
	{
		// return FALSE; // (the navmesh for its size building: FrikBot's walk meanwhile)
		return 0.0f;
	}
	// if(st_x != 1)
	if (st.x != 1.0f)
	{
		// BotNav_Stop("no navmesh path");
		qc::BotNav_Stop (self, qstr::no_navmesh_path);
		// if(why == 1)
		if (why == 1.0f)
		{
			// self.vr_botnav_foe = world;
			self.set (&qfields::vr_botnav_foe, G->world);
			// return FALSE;
			return 0.0f;
		}
		// bot_lost(goal, FALSE);
		qc::bot_lost (self, Ent (goal), G->cVR_OffHand);
		// return FALSE;
		return 0.0f;
	}
	// self.b_aiflags = self.b_aiflags & AI_DANGER; // (no waypoint's flags: AI_WAIT would hold it still)
	self.set (&qfields::b_aiflags, (float)((int)self->b_aiflags & (int)G->FL_CLIENT_));
	// if(st_y & 4)
	if ((float)((int)st.y & (int)4.0f) != 0.0f)
	{
		// self.keys = self.keys & 960;
		self.set (&qfields::keys, (float)((int)self->keys & (int)960.0f));
		// else
		// vector way = c - self.origin;
	}
	else
	{
		way = c - self->origin;
		// way_z = 0;
		way.z = 0.0f;
		// self.keys = (self.keys & 960) + frik_KeysForDir(way);
		t0 = (float)((int)self->keys & (int)960.0f);
		t0 = t0 + qc::frik_KeysForDir (self, way);
		self.set (&qfields::keys, t0);
		// if((st_y & 2) && (self.flags & FL_ONGROUND))
	}
	t0 = (float)((int)st.y & (int)2.0f);
	t5 = t0 != 0.0f;
	if (QI (t5))
	{
		t5 = (float)((int)self->flags & (int)G->FL_ONGROUND_);
	}
	if (t0 && t5)
	{
		// bot_jump();
		qc::bot_jump (self);
	}
	// if(st_z < self.vr_botnav_left - 8)
	if (st.z < (self->vr_botnav_left - 8.0f))
	{
		// self.vr_botnav_left = st_z;
		self.set (&qfields::vr_botnav_left, st.z);
		// self.search_time = time + 5; // (a long walk that gets on is not given up at 5 s)
		self.set (&qfields::search_time, G->time + 5.0f);
	}
	// if(why != 1)
	if (why != 1.0f)
	{
		// bot_check_lost(goal); // (an item reached or taken; FrikBot's other rules)
		qc::bot_check_lost (self, Ent (goal));
	}
	// return TRUE;
	return G->TRUE_;
}

// frikbot/bot_nav.qc:280
void BotShaft (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::BotShaft);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float r, t0;
	int g_;
	glm::vec3 wish;
	// if(!cvar_hget(cvarh_vr_shaft) || self.waterlevel >= 3)
	t0 = !qbi::cvar_hget (G->cvarh_vr_shaft);
	if (!QI (t0))
	{
		t1 = self->waterlevel >= 3.0f;
	}
	if (t0 || t1)
	{
		// return; // (swimming; wading counts, off the ground in it too: e1m1's lift comes down into water)
		return;
	}
	// entity g = self.target1;
	g_ = self->target1.ofs ();
	// if(g.classname == "waypoint" || g.classname == "temp_waypoint")
	t0 = QCPP_SEQ (E (g_)->classname, qstr::waypoint);
	if (!QI (t0))
	{
		t1 = QCPP_SEQ (E (g_)->classname, qstr::temp_waypoint);
	}
	if (t0 || t1)
	{
		// g = world; // (a point on its route, never a reason to stand under a lift)
		g_ = G->world.ofs ();
	}
	// makevectors('0 1 0' * self.v_angle_y);
	bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * self->v_angle.y);
	// vector wish = '0 0 0';
	wish = glm::vec3 (0.0f, 0.0f, 0.0f);
	// if(self.keys & KEY_MOVEFORWARD) { wish = wish + v_forward; }
	if ((float)((int)self->keys & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		wish = wish + G->v_forward;
	}
	// if(self.keys & KEY_MOVEBACK) { wish = wish - v_forward; }
	if ((float)((int)self->keys & (int)G->FL_MONSTER_) != 0.0f)
	{
		wish = wish - G->v_forward;
	}
	// if(self.keys & KEY_MOVERIGHT) { wish = wish + v_right; }
	if ((float)((int)self->keys & (int)G->FL_CLIENT_) != 0.0f)
	{
		wish = wish + G->v_right;
	}
	// if(self.keys & KEY_MOVELEFT) { wish = wish - v_right; }
	if ((float)((int)self->keys & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		wish = wish - G->v_right;
	}
	// float r = navshaftbot(self, g, wish, time < self.vr_shaft_flee);
	r = bi::navshaftbot (self, Ent (g_), wish, float (G->time < self->vr_shaft_flee));
	// if(r == -2)
	if (r == -2.0f)
	{
		// self.keys = self.keys & 960; // (all but the view keys: it waits at the edge)
		self.set (&qfields::keys, (float)((int)self->keys & (int)960.0f));
		// };
		return;
	}
	// else if(r >= 0)
	if (r >= 0.0f)
	{
		// makevectors('0 1 0' * r);
		bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * r);
		// self.keys = (self.keys & 960) + frik_KeysForDir(v_forward);
		t0 = (float)((int)self->keys & (int)960.0f);
		t0 = t0 + qc::frik_KeysForDir (self, G->v_forward);
		self.set (&qfields::keys, t0);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void BotNav_StackGoal ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::BotNav_StackGoal (game::self ()).ofs ();
}
void BotNav_Why ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::BotNav_Why (F (OFS_PARM0)).id ();
}
void BotNav_NoteSeen ()
{
	float* const qg = qcvm->globals;
	qc::BotNav_NoteSeen (game::self ());
	QCPP_DONEG ();
}
void BotNav_Note ()
{
	float* const qg = qcvm->globals;
	qc::BotNav_Note (game::self ());
	QCPP_DONEG ();
}
void BotNav_FoeOk ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::BotNav_FoeOk (game::self (), Ent (I (OFS_PARM0)));
}
void BotNav_Needs ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::BotNav_Needs (game::self (), Ent (I (OFS_PARM0)));
}
void BotNav_Stop ()
{
	float* const qg = qcvm->globals;
	qc::BotNav_Stop (game::self (), game::Str (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void BotNav_Take ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::BotNav_Take (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2));
}
void BotNav_Look ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::BotNav_Look ();
}
void BotNav_Step ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::BotNav_Step (game::self ());
}
void BotShaft ()
{
	float* const qg = qcvm->globals;
	qc::BotShaft (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
