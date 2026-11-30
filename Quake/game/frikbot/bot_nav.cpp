// bot_nav.cpp -- the game code of QuakeC's frikbot/bot_nav.qc, as C++ (converted at the source switch, 2026-11-29:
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
constexpr int vr_botnav_foe = 3019;
constexpr int vr_botnav_seen = 3020;
constexpr int vr_botnav = 3017;
constexpr int vr_botnav_why = 3018;
constexpr int last_way = 2987;
constexpr int vr_botnav_left = 3021;
constexpr int search_time = 472;
constexpr int b_aiflags = 2976;
constexpr int keys = 2963;
} // namespace fld
namespace qb
{
constexpr int substring = 62;
constexpr int sprintf = 65;
constexpr int dprint = 22;
constexpr int navbot = 332;
constexpr int findradius = 20;
constexpr int makevectors = 2;
constexpr int navshaftbot = 329;
} // namespace qb
} // namespace

namespace qc
{

// frikbot/bot_nav.qc:12
int BotNav_StackGoal ()
{
	QCPP_ENTERF(9611, 2);
	int t1 = I(86474); // (read before written on a path: the VM's slot)
	int t0;
	// if(self.target1 && self.target1.classname != "waypoint" && self.target1.classname != "temp_waypoint") { return self.target1; }
	t0 = E(G->self)->target1;
	if (t0)
	{
		t1 = QI(QCPP_SNE(E(E(G->self)->target1)->classname, QSTR(64006, "waypoint")));
	}
	t0 = QI(QF(t0) && QF(t1));
	if (t0)
	{
		t1 = QI(QCPP_SNE(E(E(G->self)->target1)->classname, QSTR(64009, "temp_waypoint")));
	}
	if (QF(t0) && QF(t1))
	{
		return QRET(E(G->self)->target1);
	}
	// if(self.target2 && self.target2.classname != "waypoint" && self.target2.classname != "temp_waypoint") { return self.target2; }
	t0 = E(G->self)->target2;
	if (t0)
	{
		t1 = QI(QCPP_SNE(E(E(G->self)->target2)->classname, QSTR(64006, "waypoint")));
	}
	t0 = QI(QF(t0) && QF(t1));
	if (t0)
	{
		t1 = QI(QCPP_SNE(E(E(G->self)->target2)->classname, QSTR(64009, "temp_waypoint")));
	}
	if (QF(t0) && QF(t1))
	{
		return QRET(E(G->self)->target2);
	}
	// if(self.target3 && self.target3.classname != "waypoint" && self.target3.classname != "temp_waypoint") { return self.target3; }
	t0 = E(G->self)->target3;
	if (t0)
	{
		t1 = QI(QCPP_SNE(E(E(G->self)->target3)->classname, QSTR(64006, "waypoint")));
	}
	t0 = QI(QF(t0) && QF(t1));
	if (t0)
	{
		t1 = QI(QCPP_SNE(E(E(G->self)->target3)->classname, QSTR(64009, "temp_waypoint")));
	}
	if (QF(t0) && QF(t1))
	{
		return QRET(E(G->self)->target3);
	}
	// if(self.target4 && self.target4.classname != "waypoint" && self.target4.classname != "temp_waypoint") { return self.target4; }
	t0 = E(G->self)->target4;
	if (t0)
	{
		t1 = QI(QCPP_SNE(E(E(G->self)->target4)->classname, QSTR(64006, "waypoint")));
	}
	t0 = QI(QF(t0) && QF(t1));
	if (t0)
	{
		t1 = QI(QCPP_SNE(E(E(G->self)->target4)->classname, QSTR(64009, "temp_waypoint")));
	}
	if (QF(t0) && QF(t1))
	{
		return QRET(E(G->self)->target4);
	}
	// return world;
	return QRET(G->world);
}

// frikbot/bot_nav.qc:21
int BotNav_Why (float why)
{
	QCPP_ENTERF(9612, 2);
	// if(why == 1) { return "seen"; }
	if (why == 1.0f)
	{
		return QRET(QSTR(64121, "seen"));
	}
	// if(why == 2) { return "no route"; }
	if (why == 2.0f)
	{
		return QRET(QSTR(64122, "no route"));
	}
	// return "shorter";
	return QRET(QSTR(64123, "shorter"));
}

// frikbot/bot_nav.qc:29
void BotNav_NoteSeen ()
{
	QCPP_ENTERF(9613, 5);
	int p, g_, t0;
	// entity p = world;
	p = G->world;
	// if(self.enemy.classname == "player")
	t0 = QI(QCPP_SEQ(E(E(G->self)->enemy)->classname, QSTR(53483, "player")));
	if (t0)
	{
		// p = self.enemy;
		p = E(G->self)->enemy;
		// else
		// entity g = BotNav_StackGoal();
	}
	else
	{
		g_ = qc::BotNav_StackGoal();
		// if(g.classname == "player" && fisible(g))
		t0 = QI(QCPP_SEQ(E(g_)->classname, QSTR(53483, "player")));
		if (t0)
		{
			F(OFS_RETURN) = qc::fisible(g_);
		}
		t0 = QI(QF(t0) && F(OFS_RETURN));
		if (t0)
		{
			// p = g;
			p = g_;
		}
		// if(p && p.health > 0)
	}
	if (p)
	{
		t0 = QI(E(p)->health > 0.0f);
	}
	if (QF(p) && QF(t0))
	{
		// self.vr_botnav_foe = p;
		QSETI(G->self, fld::vr_botnav_foe, 436729, p);
		// self.vr_botnav_seen = time;
		QSETF(G->self, fld::vr_botnav_seen, 436731, G->time);
	}
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_nav.qc:52
void BotNav_Note ()
{
	QCPP_ENTERF(9614, 2);
	bool t0;
	// if(cvar_hget(cvarh_vr_bot_navmesh))
	t0 = qbi::cvar_hget(G->cvarh_vr_bot_navmesh) != 0.0f;
	if (t0)
	{
		// BotNav_NoteSeen();
		qc::BotNav_NoteSeen();
	}
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_nav.qc:61
float BotNav_FoeOk (int p)
{
	QCPP_ENTERF(9615, 4);
	float t0, t1;
	// if(!p || p == self || p.classname != "player" || p.health <= 0 || !p.modelindex)
	t1 = p == G->self;
	t0 = QCPP_ENOT(p) || t1;
	if (!QI(t0))
	{
		t1 = QCPP_SNE(E(p)->classname, QSTR(53483, "player"));
	}
	t0 = t0 || t1;
	if (!QI(t0))
	{
		t1 = E(p)->health <= 0.0f;
	}
	if ((t0 || t1) || !E(p)->modelindex)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(time - self.vr_botnav_seen > cvar_hget(cvarh_vr_bot_navmesh_memory))
	t0 = G->time - E(G->self)->vr_botnav_seen;
	t0 = t0 > qbi::cvar_hget(G->cvarh_vr_bot_navmesh_memory);
	if (QI(t0))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// return (vlen(p.origin - self.origin) <= cvar_hget(cvarh_vr_bot_navmesh_range));
	t0 = qbi::vlen(E(p)->origin - E(G->self)->origin);
	t0 = t0 <= qbi::cvar_hget(G->cvarh_vr_bot_navmesh_range);
	return QRET(t0);
}

// frikbot/bot_nav.qc:75
float BotNav_Needs (int g_)
{
	QCPP_ENTERF(9616, 3);
	float t1 = F(77501); // (read before written on a path: the VM's slot)
	float t0;
	// if(!(g.flags & FL_ITEM))
	if (!QI((float)((int)E(g_)->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADING_)))
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(substring(g.classname, 0, 14) == "item_artifact_")
	t0 = QCPP_SEQ(QBUILTINI(qb::substring, QF(E(g_)->classname), 0.0f, 14.0f), QSTR(64124, "item_artifact_"));
	if (QI(t0))
	{
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// return (self.health < 60 && (substring(g.classname, 0, 11) == "item_health" || substring(g.classname, 0, 10) == "item_armor"));
	t0 = E(G->self)->health < 60.0f;
	if (QI(t0))
	{
		t1 = QCPP_SEQ(QBUILTINI(qb::substring, QF(E(g_)->classname), 0.0f, 11.0f), QSTR(54263, "item_health")) || QCPP_SEQ(QBUILTINI(qb::substring, QF(E(g_)->classname), 0.0f, 10.0f), QSTR(64125, "item_armor"));
	}
	return QRET(t0 && t1);
}

// frikbot/bot_nav.qc:89
void BotNav_Stop (int why)
{
	QCPP_ENTERF(9617, 2);
	// if(!self.vr_botnav)
	if (!E(G->self)->vr_botnav)
	{
		// return;
		QCPP_LEAVE(); return;
	}
	// dprint(sprintf("botnav: %s waypoints (%s)\n", self.netname, why));
	QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(64126, "botnav: %s waypoints (%s)\n"), QF(E(G->self)->netname), why));
	// navbot(self, world, 2);
	QBUILTIN(qb::navbot, G->self, G->world, 2.0f);
	// self.vr_botnav = world;
	QSETI(G->self, fld::vr_botnav, 436814, G->world);
	// self.vr_botnav_why = 0;
	QSETF(G->self, fld::vr_botnav_why, 436816, 0.0f);
	// ClearMyRoute();
	qc::ClearMyRoute();
	// self.last_way = FindWayPoint(self.current_way);
	I(OFS_RETURN) = qc::FindWayPoint(QI(QF(E(G->self)->current_way)));
	QSETI(G->self, fld::last_way, 436821, I(OFS_RETURN));
	// };
	QCPP_LEAVE(); return;
}

// frikbot/bot_nav.qc:105
float BotNav_Take (int g_, float why, float route)
{
	QCPP_ENTERF(9618, 2);
	float t0, t3;
	glm::vec3 pr;
	// if(!cvar_hget(cvarh_vr_bot_navmesh) || !g || self.waterlevel >= 2)
	t0 = !qbi::cvar_hget(G->cvarh_vr_bot_navmesh);
	t3 = QCPP_ENOT(g_);
	t0 = t0 || t3;
	if (!QI(t0))
	{
		t3 = E(G->self)->waterlevel >= 2.0f;
	}
	if (t0 || t3)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// vector pr = navbot(self, g, 3);
	pr = QBUILTINV(qb::navbot, G->self, g_, 3.0f);
	// if(pr_x != 1)
	if (pr.x != 1.0f)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(why == 3 && route <= pr_y * cvar_hget(cvarh_vr_bot_navmesh_detour) + 128)
	t0 = why == 3.0f;
	if (QI(t0))
	{
		t3 = pr.y * qbi::cvar_hget(G->cvarh_vr_bot_navmesh_detour);
		t3 = route <= (t3 + 128.0f);
	}
	if (t0 && t3)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(!target_onstack(g))
	t0 = qc::target_onstack(g_);
	if (!QI(t0))
	{
		// target_add(g);
		qc::target_add(g_);
	}
	// if(self.vr_botnav != g)
	if (E(G->self)->vr_botnav != g_)
	{
		// BotNav_Why(why), pr_y, route));
		I(OFS_RETURN) = qc::BotNav_Why(why);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(64127, "botnav: %s navmesh to %s (%s: path %.0f, route %.0f)\n"), QF(E(G->self)->netname), QF(E(g_)->classname), F(OFS_RETURN), pr.y, route));
	}
	// navbot(self, world, 2);
	QBUILTIN(qb::navbot, G->self, G->world, 2.0f);
	// self.vr_botnav = g;
	QSETI(G->self, fld::vr_botnav, 436877, g_);
	// self.vr_botnav_why = why;
	QSETF(G->self, fld::vr_botnav_why, 436879, why);
	// self.vr_botnav_left = 100000;
	QSETF(G->self, fld::vr_botnav_left, 436881, 100000.0f);
	// return TRUE;
	return QRET(G->TRUE_);
}

// frikbot/bot_nav.qc:138
float BotNav_Look ()
{
	QCPP_ENTERF(9619, 2);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float bestp, p, t0;
	int best, e;
	// if(!cvar_hget(cvarh_vr_bot_navmesh) || self.waterlevel >= 2)
	t0 = !qbi::cvar_hget(G->cvarh_vr_bot_navmesh);
	if (!QI(t0))
	{
		t1 = E(G->self)->waterlevel >= 2.0f;
	}
	if (t0 || t1)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// entity best = world;
	best = G->world;
	// float bestp = 1;
	bestp = 1.0f;
	// for(entity e = findradius(self.origin, cvar_hget(cvarh_vr_bot_navmesh_range)); e; e = e.chain)
	F(OFS_RETURN) = qbi::cvar_hget(G->cvarh_vr_bot_navmesh_range);
	e = QBUILTINI(qb::findradius, E(G->self)->origin, F(OFS_RETURN));
	for (;;)
	{
		QCPP_LOOP(1);
		if (!e) break;
		// if(e.classname == "player" && !fisible(e))
		t0 = QCPP_SEQ(E(e)->classname, QSTR(53483, "player"));
		if (QI(t0))
		{
			t1 = !qc::fisible(e);
		}
		if (t0 && t1)
		{
			// continue;
			// float p = priority_for_thing(e);
		}
		else
		{
			p = qc::priority_for_thing(e);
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
		e = E(e)->chain;
	}
	// if(!best)
	if (!best)
	{
		// return FALSE;
		return QRET(0.0f);
	}
	// if(BotNav_Take(best, 2, 0))
	t0 = qc::BotNav_Take(best, 2.0f, 0.0f) != 0.0f;
	if (QI(t0))
	{
		// return TRUE;
		return QRET(G->TRUE_);
	}
	// if(best.classname != "player")
	if (QI(QCPP_SNE(E(best)->classname, QSTR(53483, "player"))))
	{
		// best.search_time = time + 5;
		QSETF(best, fld::search_time, 436933, G->time + 5.0f);
	}
	// return FALSE;
	return QRET(0.0f);
}

// frikbot/bot_nav.qc:176
float BotNav_Step ()
{
	QCPP_ENTERF(9620, 2);
	float why, t0, t5;
	int g_, goal, ternary, ternary_77503;
	glm::vec3 c, st, way;
	// if(!cvar_hget(cvarh_vr_bot_navmesh))
	t0 = qbi::cvar_hget(G->cvarh_vr_bot_navmesh);
	if (!QI(t0))
	{
		// if(self.vr_botnav)
		if (E(G->self)->vr_botnav)
		{
			// navbot(self, world, 2);
			QBUILTIN(qb::navbot, G->self, G->world, 2.0f);
			// self.vr_botnav = world;
			QSETI(G->self, fld::vr_botnav, 436946, G->world);
		}
		// return FALSE;
		return QRET(0.0f);
	}
	// entity g = BotNav_StackGoal();
	g_ = qc::BotNav_StackGoal();
	// entity goal = world;
	goal = G->world;
	// float why = 0;
	why = 0.0f;
	// if(BotNav_FoeOk(self.vr_botnav_foe) && !BotNav_Needs(g))
	t0 = qc::BotNav_FoeOk(QI(QF(E(G->self)->vr_botnav_foe)));
	t5 = t0 != 0.0f;
	if (QI(t5))
	{
		t5 = !qc::BotNav_Needs(g_);
	}
	if (t0 && t5)
	{
		// if(self.vr_botnav_seen != time)
		if (E(G->self)->vr_botnav_seen != G->time)
		{
			// goal = self.vr_botnav_foe;
			goal = E(G->self)->vr_botnav_foe;
			// why = 1;
			why = 1.0f;
			// else if(self.vr_botnav_why == 1)
		}
		else if (E(G->self)->vr_botnav_why == 1.0f)
		{
			// BotNav_Stop("the player in sight");
			qc::BotNav_Stop(QSTR(64128, "the player in sight"));
			// return FALSE;
			return QRET(0.0f);
		}
		// if(!goal && self.vr_botnav && self.vr_botnav == g && self.vr_botnav_why != 1)
	}
	t5 = QF(E(G->self)->vr_botnav);
	t0 = QCPP_ENOT(goal) && t5;
	if (QI(t0))
	{
		t5 = E(G->self)->vr_botnav == g_;
	}
	t0 = (t0 && t5) && E(G->self)->vr_botnav_why != 1.0f;
	if (QI(t0))
	{
		// goal = g;
		goal = g_;
		// why = self.vr_botnav_why;
		why = E(G->self)->vr_botnav_why;
	}
	// if(goal && (self.waterlevel >= 2 || (self.b_aiflags & (AI_RIDE_TRAIN | AI_SUPER_JUMP | AI_SURFACE))))
	if (goal)
	{
		t0 = E(G->self)->waterlevel >= 2.0f || (float)((int)E(G->self)->b_aiflags & (int)6208.0f);
	}
	if (QF(goal) && t0)
	{
		// BotNav_Stop("water or a waypoint's way");
		qc::BotNav_Stop(QSTR(64130, "water or a waypoint's way"));
		// return FALSE;
		return QRET(0.0f);
	}
	// if(!goal)
	if (!goal)
	{
		// BotNav_Stop(self.vr_botnav_why == 1 ? "the player lost or far" : "its goal reached or dropped");
		if (E(G->self)->vr_botnav_why == 1.0f)
		{
			ternary = QSTR(64131, "the player lost or far");
		}
		else
		{
			ternary = QSTR(64132, "its goal reached or dropped");
		}
		qc::BotNav_Stop(ternary);
		// return FALSE;
		return QRET(0.0f);
	}
	// if(goal != self.vr_botnav)
	if (goal != E(G->self)->vr_botnav)
	{
		// dprint(sprintf("botnav: %s navmesh to %s (%s)\n", self.netname, goal.classname == "player" ? goal.netname :
		if (QCPP_SEQ(E(goal)->classname, QSTR(53483, "player")))
		{
			ternary_77503 = E(goal)->netname;
			// goal.classname, BotNav_Why(why)));
		}
		else
		{
			ternary_77503 = E(goal)->classname;
		}
		I(OFS_RETURN) = qc::BotNav_Why(why);
		QBUILTIN(qb::dprint, QBUILTINF(qb::sprintf, QSTR(64133, "botnav: %s navmesh to %s (%s)\n"), QF(E(G->self)->netname), ternary_77503, F(OFS_RETURN)));
		// navbot(self, world, 2);
		QBUILTIN(qb::navbot, G->self, G->world, 2.0f);
		// self.vr_botnav = goal;
		QSETI(G->self, fld::vr_botnav, 437033, goal);
		// self.vr_botnav_why = why;
		QSETF(G->self, fld::vr_botnav_why, 437035, why);
		// self.vr_botnav_left = 100000;
		QSETF(G->self, fld::vr_botnav_left, 437037, 100000.0f);
	}
	// vector c = navbot(self, goal, 0);
	c = QBUILTINV(qb::navbot, G->self, goal, 0.0f);
	// vector st = navbot(self, goal, 1);
	st = QBUILTINV(qb::navbot, G->self, goal, 1.0f);
	// if(st_x == 2)
	if (st.x == 2.0f)
	{
		// return FALSE; // (the navmesh for its size building: FrikBot's walk meanwhile)
		return QRET(0.0f);
	}
	// if(st_x != 1)
	if (st.x != 1.0f)
	{
		// BotNav_Stop("no navmesh path");
		qc::BotNav_Stop(QSTR(64134, "no navmesh path"));
		// if(why == 1)
		if (why == 1.0f)
		{
			// self.vr_botnav_foe = world;
			QSETI(G->self, fld::vr_botnav_foe, 437058, G->world);
			// return FALSE;
			return QRET(0.0f);
		}
		// bot_lost(goal, FALSE);
		qc::bot_lost(goal, G->cVR_OffHand);
		// return FALSE;
		return QRET(0.0f);
	}
	// self.b_aiflags = self.b_aiflags & AI_DANGER; // (no waypoint's flags: AI_WAIT would hold it still)
	QSETF(G->self, fld::b_aiflags, 437067, (float)((int)E(G->self)->b_aiflags & (int)G->FL_CLIENT_));
	// if(st_y & 4)
	if ((float)((int)st.y & (int)4.0f) != 0.0f)
	{
		// self.keys = self.keys & 960;
		QSETF(G->self, fld::keys, 437074, (float)((int)E(G->self)->keys & (int)960.0f));
		// else
		// vector way = c - self.origin;
	}
	else
	{
		way = c - E(G->self)->origin;
		// way_z = 0;
		way.z = 0.0f;
		// self.keys = (self.keys & 960) + frik_KeysForDir(way);
		t0 = (float)((int)E(G->self)->keys & (int)960.0f);
		t0 = t0 + qc::frik_KeysForDir(way);
		QSETF(G->self, fld::keys, 437085, t0);
		// if((st_y & 2) && (self.flags & FL_ONGROUND))
	}
	t0 = (float)((int)st.y & (int)2.0f);
	t5 = t0 != 0.0f;
	if (QI(t5))
	{
		t5 = (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
	}
	if (t0 && t5)
	{
		// bot_jump();
		qc::bot_jump();
	}
	// if(st_z < self.vr_botnav_left - 8)
	if (st.z < (E(G->self)->vr_botnav_left - 8.0f))
	{
		// self.vr_botnav_left = st_z;
		QSETF(G->self, fld::vr_botnav_left, 437099, st.z);
		// self.search_time = time + 5; // (a long walk that gets on is not given up at 5 s)
		QSETF(G->self, fld::search_time, 437102, G->time + 5.0f);
	}
	// if(why != 1)
	if (why != 1.0f)
	{
		// bot_check_lost(goal); // (an item reached or taken; FrikBot's other rules)
		qc::bot_check_lost(goal);
	}
	// return TRUE;
	return QRET(G->TRUE_);
}

// frikbot/bot_nav.qc:280
void BotShaft ()
{
	QCPP_ENTERF(9621, 2);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float r, t0;
	int g_;
	glm::vec3 wish;
	// if(!cvar_hget(cvarh_vr_shaft) || self.waterlevel >= 3)
	t0 = !qbi::cvar_hget(G->cvarh_vr_shaft);
	if (!QI(t0))
	{
		t1 = E(G->self)->waterlevel >= 3.0f;
	}
	if (t0 || t1)
	{
		// return; // (swimming; wading counts, off the ground in it too: e1m1's lift comes down into water)
		QCPP_LEAVE(); return;
	}
	// entity g = self.target1;
	g_ = E(G->self)->target1;
	// if(g.classname == "waypoint" || g.classname == "temp_waypoint")
	t0 = QCPP_SEQ(E(g_)->classname, QSTR(64006, "waypoint"));
	if (!QI(t0))
	{
		t1 = QCPP_SEQ(E(g_)->classname, QSTR(64009, "temp_waypoint"));
	}
	if (t0 || t1)
	{
		// g = world; // (a point on its route, never a reason to stand under a lift)
		g_ = G->world;
	}
	// makevectors('0 1 0' * self.v_angle_y);
	QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * E(G->self)->v_angle.y);
	// vector wish = '0 0 0';
	wish = glm::vec3(0.0f, 0.0f, 0.0f);
	// if(self.keys & KEY_MOVEFORWARD) { wish = wish + v_forward; }
	if ((float)((int)E(G->self)->keys & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		wish = wish + G->v_forward;
	}
	// if(self.keys & KEY_MOVEBACK) { wish = wish - v_forward; }
	if ((float)((int)E(G->self)->keys & (int)G->FL_MONSTER_) != 0.0f)
	{
		wish = wish - G->v_forward;
	}
	// if(self.keys & KEY_MOVERIGHT) { wish = wish + v_right; }
	if ((float)((int)E(G->self)->keys & (int)G->FL_CLIENT_) != 0.0f)
	{
		wish = wish + G->v_right;
	}
	// if(self.keys & KEY_MOVELEFT) { wish = wish - v_right; }
	if ((float)((int)E(G->self)->keys & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		wish = wish - G->v_right;
	}
	// float r = navshaftbot(self, g, wish, time < self.vr_shaft_flee);
	r = QBUILTINF(qb::navshaftbot, G->self, g_, wish, float(G->time < E(G->self)->vr_shaft_flee));
	// if(r == -2)
	if (r == -2.0f)
	{
		// self.keys = self.keys & 960; // (all but the view keys: it waits at the edge)
		QSETF(G->self, fld::keys, 437163, (float)((int)E(G->self)->keys & (int)960.0f));
		// };
		QCPP_LEAVE(); return;
	}
	// else if(r >= 0)
	if (r >= 0.0f)
	{
		// makevectors('0 1 0' * r);
		QBUILTIN(qb::makevectors, glm::vec3(0.0f, 1.0f, 0.0f) * r);
		// self.keys = (self.keys & 960) + frik_KeysForDir(v_forward);
		t0 = (float)((int)E(G->self)->keys & (int)960.0f);
		t0 = t0 + qc::frik_KeysForDir(G->v_forward);
		QSETF(G->self, fld::keys, 437175, t0);
	}
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void BotNav_StackGoal ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::BotNav_StackGoal ();
}
void BotNav_Why ()
{
	float *const qg = qcvm->globals;
	I(OFS_RETURN) = qc::BotNav_Why (F(OFS_PARM0));
}
void BotNav_NoteSeen ()
{
	float *const qg = qcvm->globals;
	qc::BotNav_NoteSeen ();
	QCPP_DONEG();
}
void BotNav_Note ()
{
	float *const qg = qcvm->globals;
	qc::BotNav_Note ();
	QCPP_DONEG();
}
void BotNav_FoeOk ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::BotNav_FoeOk (I(OFS_PARM0));
}
void BotNav_Needs ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::BotNav_Needs (I(OFS_PARM0));
}
void BotNav_Stop ()
{
	float *const qg = qcvm->globals;
	qc::BotNav_Stop (I(OFS_PARM0));
	QCPP_DONEG();
}
void BotNav_Take ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::BotNav_Take (I(OFS_PARM0), F(OFS_PARM1), F(OFS_PARM2));
}
void BotNav_Look ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::BotNav_Look ();
}
void BotNav_Step ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::BotNav_Step ();
}
void BotShaft ()
{
	float *const qg = qcvm->globals;
	qc::BotShaft ();
	QCPP_DONEG();
}
} // namespace qct
